# StudentTestORM

Requirements: Visual Studio 2022+ (C++ and CMake components), vcpkg (VCPKG_ROOT set; `vcpkg integrate install`).

1. File > Open > Folder, select this directory.
2. Wait for CMake configuration (vcpkg installs sqlite3 and sqlite-orm from vcpkg.json).
3. Select StudentTestORM.exe as the startup item and run.

Command line:

    cmake --preset default
    cmake --build build
    build/StudentTestORM.exe
