#include "Demos.h"

#include <filesystem>
#include <iostream>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>

#include <sqlite3.h>

namespace
{
using DbPtr = std::unique_ptr<sqlite3, decltype(&sqlite3_close)>;
using StmtPtr = std::unique_ptr<sqlite3_stmt, decltype(&sqlite3_finalize)>;

void check(int rc, sqlite3* db)
{
    if (rc != SQLITE_OK)
    {
        throw std::runtime_error(sqlite3_errmsg(db));
    }
}

StmtPtr prepare(sqlite3* db, const char* sql)
{
    sqlite3_stmt* stmt = nullptr;
    check(sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr), db);
    return StmtPtr(stmt, sqlite3_finalize);
}

std::string columnText(sqlite3_stmt* stmt, int index)
{
    const unsigned char* text = sqlite3_column_text(stmt, index);
    return text ? reinterpret_cast<const char*>(text) : "";
}

int rawInsertStudent(sqlite3* db, const Student& student)
{
    auto stmt = prepare(db,
        "INSERT INTO Student (fullName, groupName, email) VALUES (?, ?, ?);");
    check(sqlite3_bind_text(stmt.get(), 1, student.fullName.c_str(), -1, SQLITE_TRANSIENT), db);
    check(sqlite3_bind_text(stmt.get(), 2, student.groupName.c_str(), -1, SQLITE_TRANSIENT), db);
    check(sqlite3_bind_text(stmt.get(), 3, student.email.c_str(), -1, SQLITE_TRANSIENT), db);
    if (sqlite3_step(stmt.get()) != SQLITE_DONE)
    {
        throw std::runtime_error(sqlite3_errmsg(db));
    }
    return static_cast<int>(sqlite3_last_insert_rowid(db));
}

std::optional<Student> rawFindStudentById(sqlite3* db, int id)
{
    auto stmt = prepare(db,
        "SELECT id, fullName, groupName, email FROM Student WHERE id = ?;");
    check(sqlite3_bind_int(stmt.get(), 1, id), db);
    int rc = sqlite3_step(stmt.get());
    if (rc == SQLITE_ROW)
    {
        Student student;
        student.id = sqlite3_column_int(stmt.get(), 0);
        student.fullName = columnText(stmt.get(), 1);
        student.groupName = columnText(stmt.get(), 2);
        student.email = columnText(stmt.get(), 3);
        return student;
    }
    if (rc != SQLITE_DONE)
    {
        throw std::runtime_error(sqlite3_errmsg(db));
    }
    return std::nullopt;
}

void printStudent(const char* label, const std::optional<Student>& student)
{
    if (!student)
    {
        std::cout << '[' << label << "] Student not found\n";
        return;
    }
    std::cout << '[' << label << "] Found: "
              << student->id << " | "
              << student->fullName << " | "
              << student->groupName << " | "
              << student->email << '\n';
}

void runRawPart()
{
    const std::string file = "students_raw.db";
    std::filesystem::remove(file);

    sqlite3* raw = nullptr;
    int rc = sqlite3_open(file.c_str(), &raw);
    DbPtr db(raw, sqlite3_close);
    check(rc, db.get());

    check(sqlite3_exec(db.get(),
        "CREATE TABLE IF NOT EXISTS Student ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "fullName TEXT NOT NULL,"
        "groupName TEXT NOT NULL,"
        "email TEXT NOT NULL);",
        nullptr, nullptr, nullptr), db.get());

    Student student{0, "Ivan Petrenko", "KN-31", "ivan.petrenko@example.com"};
    int id = rawInsertStudent(db.get(), student);
    std::cout << "[C API] Inserted student ID: " << id << '\n';
    printStudent("C API", rawFindStudentById(db.get(), id));
}

void runOrmPart()
{
    const std::string file = "students_orm.db";
    std::filesystem::remove(file);

    auto storage = createStorage(file);
    configureStorage(storage);

    Student student{0, "Ivan Petrenko", "KN-31", "ivan.petrenko@example.com"};
    int id = storage.insert(student);
    std::cout << "[ORM] Inserted student ID: " << id << '\n';
    printStudent("ORM", storage.get_optional<Student>(id));
}
}

void runComparisonDemo()
{
    std::cout << "=== SQLITE C API VS ORM ===\n";
    runRawPart();
    runOrmPart();
}
