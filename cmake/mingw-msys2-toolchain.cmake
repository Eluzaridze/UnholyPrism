set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR x86_64)

set(MSYS2_PREFIX /home/eluzar/msys2/mingw64)

# Native Arch MinGW compilers (Linux ELF, no Wine needed)
set(CMAKE_C_COMPILER /usr/bin/x86_64-w64-mingw32-gcc)
set(CMAKE_CXX_COMPILER /usr/bin/x86_64-w64-mingw32-g++)
set(CMAKE_RC_COMPILER /usr/bin/x86_64-w64-mingw32-windres)

set(CMAKE_FIND_ROOT_PATH ${MSYS2_PREFIX} /usr/x86_64-w64-mingw32)
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE BOTH)

# Host Qt6 tools (moc/uic/rcc) from native installation
set(QT_HOST_PATH /usr)

# MSYS2 Qt6 libs are UCRT-based; GCC16 headers expect _UCRT declarations.
# winrt-include exposes C++/WinRT headers without shadowing system C headers.
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -D_UCRT -isystem /home/eluzar/msys2/winrt-include -isystem /home/eluzar/msys2/case-include")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -D_UCRT -isystem /home/eluzar/msys2/winrt-include -isystem /home/eluzar/msys2/case-include")

# Help the linker find MSYS2 libs and case-variant symlinks (e.g. libWindowsApp.a).
# Arch MinGW lib dir comes first so implicit libs (libstdc++) match the Arch headers.
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -L/usr/x86_64-w64-mingw32/lib -L${MSYS2_PREFIX}/lib")
set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} -L/usr/x86_64-w64-mingw32/lib -L${MSYS2_PREFIX}/lib")
set(CMAKE_MODULE_LINKER_FLAGS "${CMAKE_MODULE_LINKER_FLAGS} -L/usr/x86_64-w64-mingw32/lib -L${MSYS2_PREFIX}/lib")
