#!/usr/bin/env python3
"""Build self-contained UnholyPrism Windows and AppImage packages.

Themes and catpacks are read from a local UnholyPrism data directory and
embedded in the packages. No personal configuration, instances or accounts are
included.
"""
import argparse
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess
import tempfile

MAGIC = b"UPARCH1\0"
DATA_DIRS = ("themes", "catpacks")
SCRIPT_DIR = Path(__file__).resolve().parent


def run(command, **kwargs):
    subprocess.run([str(part) for part in command], check=True, **kwargs)


def data_files(data_dir):
    for name in DATA_DIRS:
        base = data_dir / name
        if not base.is_dir():
            continue
        for path in sorted(base.rglob("*")):
            if path.is_file():
                yield path.relative_to(data_dir).as_posix(), path


def pe_dll_names(path):
    output = subprocess.check_output(
        ["x86_64-w64-mingw32-objdump", "-p", str(path)], text=True, errors="replace"
    )
    return re.findall(r"DLL Name:\s*(\S+)", output)


def windows_runtime_files(real_binary, msys2_bin, qt_plugins):
    """Return the recursive DLL closure and Qt plugins needed by the exe."""
    search_dirs = [Path(msys2_bin).expanduser().resolve()]
    entries = []
    queued = list(pe_dll_names(real_binary))
    seen = set()

    while queued:
        name = queued.pop(0)
        if name in seen:
            continue
        seen.add(name)
        source = next((directory / name for directory in search_dirs if (directory / name).is_file()), None)
        if source is None:
            # API sets and Windows system DLLs are already present on Windows.
            continue
        entries.append((name, source))
        queued.extend(pe_dll_names(source))

    plugin_root = Path(qt_plugins).expanduser().resolve()
    if plugin_root.is_dir():
        for path in sorted(plugin_root.rglob("*")):
            if not path.is_file():
                continue
            archive_name = (Path("plugins") / path.relative_to(plugin_root)).as_posix()
            entries.append((archive_name, path))
            if path.suffix.lower() == ".dll":
                queued.extend(pe_dll_names(path))
        # Dependencies of plugins may add more DLLs.
        while queued:
            name = queued.pop(0)
            if name in seen:
                continue
            seen.add(name)
            source = next((directory / name for directory in search_dirs if (directory / name).is_file()), None)
            if source is None:
                continue
            entries.append((name, source))
            queued.extend(pe_dll_names(source))

    return entries


def make_windows(args):
    data_dir = Path(args.data_dir).expanduser().resolve()
    real_binary = Path(args.windows_binary).expanduser().resolve()
    jars_dir = Path(args.jars_dir).expanduser().resolve()
    output = Path(args.output).expanduser().resolve()
    output.parent.mkdir(parents=True, exist_ok=True)

    with tempfile.TemporaryDirectory(prefix="up-windows-", dir=args.work_dir) as temp:
        temp = Path(temp)
        stripped = temp / "unholyprism.exe"
        stub = temp / "stub.exe"
        run(["x86_64-w64-mingw32-strip", "--strip-unneeded", "-o", stripped, real_binary])
        run([
            "x86_64-w64-mingw32-gcc", "-Os", "-s", "-mwindows", "-o", stub,
            SCRIPT_DIR / "windows_stub.c",
        ])

        entries = [("unholyprism.exe", stripped)]
        entries.extend(windows_runtime_files(stripped, args.msys2_bin, args.qt_plugins))
        for jar in sorted(jars_dir.glob("*.jar")):
            entries.append((f"jars/{jar.name}", jar))
        entries.extend((f"data/{name}", path) for name, path in data_files(data_dir))

        archive = bytearray(struct.pack("<I", len(entries)))
        for archive_name, path in entries:
            name = archive_name.encode("utf-8")
            payload = path.read_bytes()
            archive.extend(struct.pack("<II", len(name), len(payload)))
            archive.extend(name)
            archive.extend(payload)

        offset = stub.stat().st_size
        with output.open("wb") as target:
            target.write(stub.read_bytes())
            target.write(archive)
            target.write(MAGIC + struct.pack("<QQ", offset, len(archive)))

    print(f"Windows package: {output} ({output.stat().st_size} bytes, {len(entries)} embedded files)")


def make_appimage(args):
    base = Path(args.base_appimage).expanduser().resolve()
    tool = Path(args.appimagetool).expanduser().resolve()
    native = Path(args.native_binary).expanduser().resolve()
    data_dir = Path(args.data_dir).expanduser().resolve()
    jars_dir = Path(args.jars_dir).expanduser().resolve()
    output = Path(args.output).expanduser().resolve()
    output.parent.mkdir(parents=True, exist_ok=True)
    base.chmod(base.stat().st_mode | 0o111)
    tool.chmod(tool.stat().st_mode | 0o111)

    with tempfile.TemporaryDirectory(prefix="up-appimage-", dir=args.work_dir) as temp:
        temp = Path(temp)
        run([base, "--appimage-extract"], cwd=temp, stdout=subprocess.DEVNULL)
        root = temp / "squashfs-root"

        # The base AppRun is a symlink to usr/bin/unholyprism. Replace both with
        # our wrapper and the newly built binary.
        app_run = root / "AppRun"
        if app_run.is_symlink() or app_run.exists():
            app_run.unlink()
        old_binary = root / "usr/bin/unholyprism"
        if old_binary.exists():
            old_binary.unlink()
        shutil.copy2(native, root / "usr/bin/unholyprism-bin")
        (root / "usr/bin/unholyprism-bin").chmod(0o755)
        shutil.copy2(SCRIPT_DIR / "app-run.sh", app_run)
        app_run.chmod(0o755)

        jar_dest = root / "usr/share/UnholyPrism"
        if jar_dest.exists():
            shutil.rmtree(jar_dest)
        jar_dest.mkdir(parents=True, exist_ok=True)
        for jar in sorted(jars_dir.glob("*.jar")):
            shutil.copy2(jar, jar_dest / jar.name)

        bundled = root / "usr/share/unholyprism"
        for name in (*DATA_DIRS, "flags"):
            old = bundled / name
            if old.exists():
                shutil.rmtree(old)
        for name in DATA_DIRS:
            source = data_dir / name
            if source.is_dir():
                shutil.copytree(source, bundled / name, dirs_exist_ok=True)

        if output.exists():
            output.unlink()
        env = dict(os.environ, ARCH="x86_64")
        run([tool, "--appimage-extract-and-run", root, output], cwd=temp, env=env)

    print(f"AppImage package: {output} ({output.stat().st_size} bytes)")


def main():
    parser = argparse.ArgumentParser()
    sub = parser.add_subparsers(dest="command", required=True)

    windows = sub.add_parser("windows")
    windows.add_argument("--windows-binary", required=True)
    windows.add_argument("--data-dir", required=True)
    windows.add_argument("--jars-dir", required=True)
    windows.add_argument("--output", required=True)
    windows.add_argument("--msys2-bin", default=str(Path.home() / "msys2/mingw64/bin"))
    windows.add_argument("--qt-plugins", default=str(Path.home() / "msys2/mingw64/share/qt6/plugins"))
    windows.add_argument("--work-dir", default=".")
    windows.set_defaults(function=make_windows)

    appimage = sub.add_parser("appimage")
    appimage.add_argument("--base-appimage", required=True)
    appimage.add_argument("--appimagetool", required=True)
    appimage.add_argument("--native-binary", required=True)
    appimage.add_argument("--data-dir", required=True)
    appimage.add_argument("--jars-dir", required=True)
    appimage.add_argument("--output", required=True)
    appimage.add_argument("--work-dir", default=".")
    appimage.set_defaults(function=make_appimage)

    args = parser.parse_args()
    args.function(args)


if __name__ == "__main__":
    main()
