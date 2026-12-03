#include "Demos.h"

#include <iostream>
#include <vector>

void seedTestData(Storage& storage)
{
    using namespace sqlite_orm;

    storage.remove_all<TestResult>();
    storage.remove_all<Student>();

    std::vector<Student> students = {
        {0, "Ivan Petrenko", "KN-31", "ivan.petrenko@example.com"},
        {0, "Olena Kovalenko", "KN-31", "olena.kovalenko@example.com"},
        {0, "Andrii Shevchenko", "KN-32", "andrii.shevchenko@example.com"},
        {0, "Maria Bondarenko", "KN-32", "maria.bondarenko@example.com"},
        {0, "Dmytro Melnyk", "KN-33", "dmytro.melnyk@example.com"}
    };

    std::vector<int> ids;
    for (const auto& student : students)
    {
        ids.push_back(storage.insert(student));
    }

    std::vector<TestResult> results = {
        {0, ids[0], "Algorithms", "2026-09-10", 88.0, 100.0},
        {0, ids[0], "Databases", "2026-09-17", 92.0, 100.0},
        {0, ids[0], "Networks", "2026-09-24", 75.0, 100.0},
        {0, ids[1], "Algorithms", "2026-09-10", 54.0, 100.0},
        {0, ids[1], "Databases", "2026-09-17", 67.0, 100.0},
        {0, ids[1], "Networks", "2026-09-24", 81.0, 100.0},
        {0, ids[2], "Algorithms", "2026-10-01", 95.0, 100.0},
        {0, ids[2], "Databases", "2026-10-08", 71.0, 100.0},
        {0, ids[2], "Networks", "2026-10-15", 58.0, 100.0},
        {0, ids[3], "Algorithms", "2026-10-01", 63.0, 100.0},
        {0, ids[3], "Databases", "2026-10-08", 49.0, 100.0},
        {0, ids[3], "Networks", "2026-10-15", 90.0, 100.0},
        {0, ids[4], "Algorithms", "2026-11-05", 77.0, 100.0},
        {0, ids[4], "Databases", "2026-11-12", 85.0, 100.0},
        {0, ids[4], "Networks", "2026-11-19", 69.0, 100.0}
    };

    for (const auto& result : results)
    {
        storage.insert(result);
    }

    std::cout << "\nTest database prepared\n";
    std::cout << "Students: " << storage.count<Student>() << '\n';
    std::cout << "Test results: " << storage.count<TestResult>() << '\n';
}

void runModelDemo(Storage& storage)
{
    std::cout << "\n=== MODEL AND SCHEMA CHECK ===\n";
    std::cout << std::boolalpha;
    std::cout << "Table Student exists: "
              << storage.table_exists("Student") << '\n';
    std::cout << "Table TestResult exists: "
              << storage.table_exists("TestResult") << '\n';

    try
    {
        storage.insert(TestResult{0, -1, "Algorithms", "2026-12-01", 50.0, 100.0});
        std::cout << "Foreign key check failed: unexpected success\n";
    }
    catch (const std::exception& ex)
    {
        std::cout << "Foreign key check passed, insertion rejected: "
                  << ex.what() << '\n';
    }

    std::cout << "Students: " << storage.count<Student>() << '\n';
    std::cout << "Test results: " << storage.count<TestResult>() << '\n';
}
