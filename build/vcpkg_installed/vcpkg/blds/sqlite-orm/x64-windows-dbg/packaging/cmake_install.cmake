# Install script for directory: C:/dev/StudentTestORM/build/vcpkg_installed/vcpkg/blds/sqlite-orm/src/v1.9.1-54e9b26d9b.clean/packaging

# Set the install prefix
if(NOT DEFINED CMAKE_INSTALL_PREFIX)
  set(CMAKE_INSTALL_PREFIX "C:/dev/StudentTestORM/build/vcpkg_installed/vcpkg/pkgs/sqlite-orm_x64-windows/debug")
endif()
string(REGEX REPLACE "/$" "" CMAKE_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}")

# Set the install configuration name.
if(NOT DEFINED CMAKE_INSTALL_CONFIG_NAME)
  if(BUILD_TYPE)
    string(REGEX REPLACE "^[^A-Za-z0-9_]+" ""
           CMAKE_INSTALL_CONFIG_NAME "${BUILD_TYPE}")
  else()
    set(CMAKE_INSTALL_CONFIG_NAME "Debug")
  endif()
  message(STATUS "Install configuration: \"${CMAKE_INSTALL_CONFIG_NAME}\"")
endif()

# Set the component getting installed.
if(NOT CMAKE_INSTALL_COMPONENT)
  if(COMPONENT)
    message(STATUS "Install component: \"${COMPONENT}\"")
    set(CMAKE_INSTALL_COMPONENT "${COMPONENT}")
  else()
    set(CMAKE_INSTALL_COMPONENT)
  endif()
endif()

# Is this installation the result of a crosscompile?
if(NOT DEFINED CMAKE_CROSSCOMPILING)
  set(CMAKE_CROSSCOMPILING "OFF")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/cmake/SqliteOrm" TYPE FILE FILES
    "C:/dev/StudentTestORM/build/vcpkg_installed/vcpkg/blds/sqlite-orm/x64-windows-dbg/packaging/SqliteOrmConfig.cmake"
    "C:/dev/StudentTestORM/build/vcpkg_installed/vcpkg/blds/sqlite-orm/x64-windows-dbg/packaging/SqliteOrmConfigVersion.cmake"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include" TYPE DIRECTORY FILES "C:/dev/StudentTestORM/build/vcpkg_installed/vcpkg/blds/sqlite-orm/src/v1.9.1-54e9b26d9b.clean/include/sqlite_orm")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "sqlite_orm_development" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/SqliteOrm/SqliteOrmTargets.cmake")
    file(DIFFERENT _cmake_export_file_changed FILES
         "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/SqliteOrm/SqliteOrmTargets.cmake"
         "C:/dev/StudentTestORM/build/vcpkg_installed/vcpkg/blds/sqlite-orm/x64-windows-dbg/packaging/CMakeFiles/Export/4379529fbd8b850a56509b9dc1486c56/SqliteOrmTargets.cmake")
    if(_cmake_export_file_changed)
      file(GLOB _cmake_old_config_files "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/SqliteOrm/SqliteOrmTargets-*.cmake")
      if(_cmake_old_config_files)
        string(REPLACE ";" ", " _cmake_old_config_files_text "${_cmake_old_config_files}")
        message(STATUS "Old export file \"$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/cmake/SqliteOrm/SqliteOrmTargets.cmake\" will be replaced.  Removing files [${_cmake_old_config_files_text}].")
        unset(_cmake_old_config_files_text)
        file(REMOVE ${_cmake_old_config_files})
      endif()
      unset(_cmake_old_config_files)
    endif()
    unset(_cmake_export_file_changed)
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib/cmake/SqliteOrm" TYPE FILE FILES "C:/dev/StudentTestORM/build/vcpkg_installed/vcpkg/blds/sqlite-orm/x64-windows-dbg/packaging/CMakeFiles/Export/4379529fbd8b850a56509b9dc1486c56/SqliteOrmTargets.cmake")
endif()

string(REPLACE ";" "\n" CMAKE_INSTALL_MANIFEST_CONTENT
       "${CMAKE_INSTALL_MANIFEST_FILES}")
if(CMAKE_INSTALL_LOCAL_ONLY)
  file(WRITE "C:/dev/StudentTestORM/build/vcpkg_installed/vcpkg/blds/sqlite-orm/x64-windows-dbg/packaging/install_local_manifest.txt"
     "${CMAKE_INSTALL_MANIFEST_CONTENT}")
endif()
