/*
 * UnholyPrism self-extracting Windows launcher.
 *
 * The packaging script appends a simple archive and a 24-byte footer:
 *   archive: uint32 count, then for each entry:
 *            uint32 name_len, uint32 data_len, name bytes, data bytes
 *   footer:  8-byte magic "UPARCH1", uint64 archive_offset, uint64 archive_size
 *
 * On first run (or when the archive size changes), files are extracted to
 *   %LOCALAPPDATA%\UnholyPrism\Portable
 * and the real launcher is started with --dir %LOCALAPPDATA%\UnholyPrism\Portable\data
 */
#include <windows.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FOOTER_SIZE 24
#define PATH_CAP 4096

static const unsigned char footer_magic[8] = { 'U', 'P', 'A', 'R', 'C', 'H', '1', 0 };

static uint64_t read_u64(const unsigned char *p)
{
    uint64_t value = 0;
    int i;
    for (i = 7; i >= 0; --i)
        value = (value << 8) | p[i];
    return value;
}

static int read_u32(FILE *f, uint32_t *value)
{
    unsigned char b[4];
    if (fread(b, 1, 4, f) != 4)
        return 0;
    *value = (uint32_t)b[0] | ((uint32_t)b[1] << 8) | ((uint32_t)b[2] << 16) | ((uint32_t)b[3] << 24);
    return 1;
}

static int file_exists(const char *path)
{
    DWORD attrs = GetFileAttributesA(path);
    return attrs != INVALID_FILE_ATTRIBUTES && !(attrs & FILE_ATTRIBUTE_DIRECTORY);
}

static void ensure_dirs(char *path)
{
    char *p;
    for (p = path + 1; *p; ++p) {
        if (*p == '\\' || *p == '/') {
            char saved = *p;
            *p = 0;
            CreateDirectoryA(path, NULL);
            *p = saved;
        }
    }
    CreateDirectoryA(path, NULL);
}

static void ensure_parent(char *path)
{
    char *slash = strrchr(path, '\\');
    if (slash) {
        *slash = 0;
        ensure_dirs(path);
        *slash = '\\';
    }
}

static int fail(const char *message)
{
    MessageBoxA(NULL, message, "Unholy Prism", MB_OK | MB_ICONERROR);
    return 1;
}

static int already_extracted(const char *real_exe, const char *marker, uint64_t archive_size)
{
    char buffer[64];
    unsigned long long saved = 0;
    FILE *f;
    if (!file_exists(real_exe) || !file_exists(marker))
        return 0;
    f = fopen(marker, "r");
    if (!f)
        return 0;
    if (fgets(buffer, sizeof(buffer), f))
        saved = strtoull(buffer, NULL, 10);
    fclose(f);
    return saved == archive_size;
}

static void write_marker(const char *marker, uint64_t archive_size)
{
    FILE *f = fopen(marker, "w");
    if (f) {
        fprintf(f, "%llu\n", (unsigned long long)archive_size);
        fclose(f);
    }
}

static int extract_archive(FILE *self, uint64_t offset, const char *root)
{
    uint32_t count, i;
    if (fseek(self, (long)offset, SEEK_SET) != 0 || !read_u32(self, &count))
        return 0;

    for (i = 0; i < count; ++i) {
        uint32_t name_len, data_len;
        char *name;
        char target[PATH_CAP];
        char buffer[65536];
        FILE *out;
        uint32_t remaining;

        if (!read_u32(self, &name_len) || !read_u32(self, &data_len))
            return 0;
        if (name_len == 0 || name_len > 2048 || data_len > 104857600)
            return 0;

        name = (char *)malloc(name_len + 1);
        if (!name)
            return 0;
        if (fread(name, 1, name_len, self) != name_len) {
            free(name);
            return 0;
        }
        name[name_len] = 0;

        if (name[0] == '/' || name[0] == '\\' || strstr(name, "..")) {
            free(name);
            return 0;
        }
        {
            char *p;
            for (p = name; *p; ++p) {
                if (*p == '/')
                    *p = '\\';
            }
        }

        if (snprintf(target, sizeof(target), "%s\\%s", root, name) >= (int)sizeof(target)) {
            free(name);
            return 0;
        }
        free(name);

        ensure_parent(target);
        out = fopen(target, "wb");
        if (!out)
            return 0;

        remaining = data_len;
        while (remaining) {
            size_t chunk = remaining < sizeof(buffer) ? remaining : sizeof(buffer);
            if (fread(buffer, 1, chunk, self) != chunk || fwrite(buffer, 1, chunk, out) != chunk) {
                fclose(out);
                return 0;
            }
            remaining -= (uint32_t)chunk;
        }
        fclose(out);
    }
    return 1;
}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE prev, LPSTR command_line, int show)
{
    char own_path[MAX_PATH];
    char root[PATH_CAP], data_dir[PATH_CAP], real_exe[PATH_CAP], marker[PATH_CAP];
    char footer[FOOTER_SIZE];
    char command[8192];
    char plugins_dir[PATH_CAP], platform_dir[PATH_CAP];
    const char *local;
    uint64_t archive_offset, archive_size;
    FILE *self;
    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    DWORD exit_code = 1;

    (void)instance;
    (void)prev;
    (void)command_line;
    (void)show;

    if (!GetModuleFileNameA(NULL, own_path, MAX_PATH))
        return fail("Cannot determine the launcher path.");
    self = fopen(own_path, "rb");
    if (!self)
        return fail("Cannot open the launcher archive.");
    if (fseek(self, -FOOTER_SIZE, SEEK_END) != 0 || fread(footer, 1, FOOTER_SIZE, self) != FOOTER_SIZE ||
        memcmp(footer, footer_magic, 8) != 0) {
        fclose(self);
        return fail("The embedded UnholyPrism data archive is missing or damaged.");
    }
    archive_offset = read_u64(footer + 8);
    archive_size = read_u64(footer + 16);

    local = getenv("LOCALAPPDATA");
    if (!local || !*local)
        local = ".";
    if (snprintf(root, sizeof(root), "%s\\UnholyPrism\\Portable", local) >= (int)sizeof(root) ||
        snprintf(data_dir, sizeof(data_dir), "%s\\data", root) >= (int)sizeof(data_dir) ||
        snprintf(real_exe, sizeof(real_exe), "%s\\unholyprism.exe", root) >= (int)sizeof(real_exe) ||
        snprintf(marker, sizeof(marker), "%s\\archive.size", root) >= (int)sizeof(marker)) {
        fclose(self);
        return fail("The extraction path is too long.");
    }

    if (!already_extracted(real_exe, marker, archive_size)) {
        ensure_dirs(root);
        ensure_dirs(data_dir);
        if (!extract_archive(self, archive_offset, root)) {
            fclose(self);
            return fail("Cannot extract the embedded UnholyPrism files.");
        }
        write_marker(marker, archive_size);
    }
    fclose(self);

    if (snprintf(plugins_dir, sizeof(plugins_dir), "%s\\plugins", root) >= (int)sizeof(plugins_dir) ||
        snprintf(platform_dir, sizeof(platform_dir), "%s\\platforms", plugins_dir) >= (int)sizeof(platform_dir))
        return fail("The Qt plugin path is too long.");
    SetEnvironmentVariableA("QT_PLUGIN_PATH", plugins_dir);
    SetEnvironmentVariableA("QT_QPA_PLATFORM_PLUGIN_PATH", platform_dir);

    if (snprintf(command, sizeof(command), "\"%s\" --dir \"%s\"", real_exe, data_dir) >= (int)sizeof(command))
        return fail("The launcher command line is too long.");

    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));
    if (!CreateProcessA(NULL, command, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi))
        return fail("Cannot start the extracted UnholyPrism launcher.");

    WaitForSingleObject(pi.hProcess, INFINITE);
    GetExitCodeProcess(pi.hProcess, &exit_code);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    return (int)exit_code;
}
