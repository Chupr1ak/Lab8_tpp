#pragma once

#include <stdexcept>
#include <string>

#include <sqlite_orm/sqlite_orm.h>

#include "Student.h"
#include "TestResult.h"

inline auto createStorage(const std::string& filename)
{
    using namespace sqlite_orm;

    return make_storage(
        filename,
        make_table(
            "Student",
            make_column("id", &Student::id, primary_key().autoincrement()),
            make_column("fullName", &Student::fullName, not_null()),
            make_column("groupName", &Student::groupName, not_null()),
            make_column("email", &Student::email, not_null())
        ),
        make_table(
            "TestResult",
            make_column("id", &TestResult::id, primary_key().autoincrement()),
            make_column("studentId", &TestResult::studentId, not_null()),
            make_column("subject", &TestResult::subject, not_null()),
            make_column("testDate", &TestResult::testDate, not_null()),
            make_column("score", &TestResult::score, not_null()),
            make_column("maxScore", &TestResult::maxScore, not_null()),
            foreign_key(&TestResult::studentId).references(&Student::id)
        )
    );
}

using Storage = decltype(createStorage(""));

inline void configureStorage(Storage& storage)
{
    storage.on_open = [](sqlite3* db)
    {
        if (sqlite3_exec(db, "PRAGMA foreign_keys = ON;",
                         nullptr, nullptr, nullptr) != SQLITE_OK)
        {
            throw std::runtime_error("Cannot enable foreign keys");
        }
    };
    storage.open_forever();
    storage.sync_schema();
}
