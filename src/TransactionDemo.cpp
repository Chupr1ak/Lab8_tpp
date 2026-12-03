#include "Demos.h"

#include <filesystem>
#include <iostream>

namespace
{
void printCounts(Storage& storage, const char* title)
{
    std::cout << '\n' << title << ":\n";
    std::cout << "Students: " << storage.count<Student>() << '\n';
    std::cout << "Test results: " << storage.count<TestResult>() << '\n';
}
}

void runTransactionDemo(Storage& storage)
{
    using namespace sqlite_orm;

    std::cout << "\n=== TRANSACTION (COMMIT) ===\n";
    std::cout << std::boolalpha;
    printCounts(storage, "Before transaction");

    bool committed = storage.transaction([&]()
    {
        int studentId = storage.insert(
            Student{0, "Taras Savchenko", "KN-33", "taras.savchenko@example.com"});
        storage.insert(
            TestResult{0, studentId, "Algorithms", "2026-12-02", 72.0, 100.0});
        std::cout << "\nStudent inserted, ID: " << studentId << '\n';
        return true;
    });
    std::cout << "Transaction committed: " << committed << '\n';
    printCounts(storage, "After transaction");

    std::cout << "\n=== TRANSACTION (ROLLBACK) ===\n";
    printCounts(storage, "Before transaction");

    try
    {
        storage.transaction([&]()
        {
            int studentId = storage.insert(
                Student{0, "Sofia Lysenko", "KN-33", "sofia.lysenko@example.com"});
            std::cout << "\nStudent inserted, ID: " << studentId << '\n';
            storage.insert(
                TestResult{0, -1, "Algorithms", "2026-12-02", 65.0, 100.0});
            return true;
        });
    }
    catch (const std::exception& ex)
    {
        std::cout << "\nTransaction failed: " << ex.what() << '\n';
        std::cout << "Changes rolled back\n";
    }

    printCounts(storage, "After transaction");
    auto found = storage.get_all<Student>(
        where(c(&Student::fullName) == "Sofia Lysenko"));
    std::cout << "\nSofia Lysenko exists: " << !found.empty() << '\n';
}

void runWithoutTransactionDemo()
{
    const std::string file = "students_no_transaction.db";
    std::filesystem::remove(file);

    auto storage = createStorage(file);
    configureStorage(storage);

    std::cout << "\n=== WITHOUT TRANSACTION ===\n";
    printCounts(storage, "Before operations");

    try
    {
        int studentId = storage.insert(
            Student{0, "Sofia Lysenko", "KN-33", "sofia.lysenko@example.com"});
        std::cout << "\nStudent inserted, ID: " << studentId << '\n';
        storage.insert(
            TestResult{0, -1, "Algorithms", "2026-12-02", 65.0, 100.0});
    }
    catch (const std::exception& ex)
    {
        std::cout << "\nOperation failed: " << ex.what() << '\n';
    }

    printCounts(storage, "After operations");
}
