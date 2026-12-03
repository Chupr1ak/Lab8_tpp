cmake_minimum_required(VERSION 3.21)

if(NOT DEFINED CMAKE_TOOLCHAIN_FILE AND DEFINED ENV{VCPKG_ROOT})
    set(CMAKE_TOOLCHAIN_FILE
        "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake"
        CACHE STRING "")
endif()

project(StudentTestORM LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SqliteOrm CONFIG REQUIRED)
find_package(unofficial-sqlite3 CONFIG REQUIRED)

add_executable(StudentTestORM
    src/main.cpp
    src/ComparisonDemo.cpp
    src/SQLiteStudentRepository.cpp
    src/TestResultDao.cpp
    src/TestData.cpp
    src/RepositoryDemo.cpp
    src/QueryDemo.cpp
    src/TransactionDemo.cpp
)

target_include_directories(StudentTestORM
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(StudentTestORM
    PRIVATE
        sqlite_orm::sqlite_orm
        unofficial::sqlite3::sqlite3
)

if(MSVC)
    target_compile_options(StudentTestORM PRIVATE /utf-8)
endif()
