# MSYS2: pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-cmake mingw-w64-x86_64-ninja mingw-w64-x86_64-gdb

set(MSYS2_ROOT "C:/msys64" CACHE PATH "MSYS2 install directory")
set(MINGW64_BIN "${MSYS2_ROOT}/mingw64/bin")

set(CMAKE_C_COMPILER    "${MINGW64_BIN}/gcc.exe")
set(CMAKE_CXX_COMPILER  "${MINGW64_BIN}/g++.exe")
set(CMAKE_AR            "${MINGW64_BIN}/ar.exe" CACHE FILEPATH "")
set(CMAKE_RC_COMPILER   "${MINGW64_BIN}/windres.exe")

if(NOT CMAKE_MAKE_PROGRAM)
    find_program(CMAKE_MAKE_PROGRAM ninja HINTS "${MINGW64_BIN}" REQUIRED)
endif()
