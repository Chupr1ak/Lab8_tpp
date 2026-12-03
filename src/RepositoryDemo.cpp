#include "Demos.h"

#include <iostream>

#include "IStudentRepository.h"
#include "SQLiteStudentRepository.h"
#include "TestResultDao.h"

void runRepositoryDemo(Storage& storage)
{
    SQLiteStudentRepository sqliteRepository(storage);
    IStudentRepository& repository = sqliteRepository;
    TestResultDao dao(storage);

    std::cout << "\n=== REPOSITORY DEMONSTRATION ===\n";
    std::cout << std::boolalpha;

    std::cout << "\nCREATE\n";
    Student student{0, "Temp Student", "KN-34", "temp.student@example.com"};
    int id = repository.add(student);
    std::cout << "Inserted student ID: " << id << '\n';

    std::cout << "\nREAD\n";
    auto found = repository.findById(id);
    if (found)
    {
        std::cout << found->id << " | " << found->fullName << " | "
                  << found->groupName << " | " << found->email << '\n';
    }

    std::cout << "\nUPDATE\n";
    if (found)
    {
        found->groupName = "KN-35";
        std::cout << "Updated: " << repository.update(*found) << '\n';
        auto afterUpdate = repository.findById(id);
        if (afterUpdate)
        {
            std::cout << "New group: " << afterUpdate->groupName << '\n';
        }
    }
    Student missing{9999, "Nobody", "KN-00", "nobody@example.com"};
    std::cout << "Updated nonexistent: " << repository.update(missing) << '\n';

    std::cout << "\nDEPENDENT ENTITY (TestResultDao)\n";
    dao.add({0, id, "Algorithms", "2026-12-01", 70.0, 100.0});
    dao.add({0, id, "Databases", "2026-12-02", 80.0, 100.0});
    for (const auto& result : dao.findByStudentId(id))
    {
        std::cout << result.id << " | " << result.subject << " | "
                  << result.score << '\n';
    }

    std::cout << "\nREAD ALL\n";
    for (const auto& item : repository.findAll())
    {
        std::cout << item.id << " | " << item.fullName << " | "
                  << item.groupName << '\n';
    }

    std::cout << "\nDELETE\n";
    dao.removeByStudentId(id);
    std::cout << "Removed: " << repository.remove(id) << '\n';
    std::cout << "Removed again: " << repository.remove(id) << '\n';
    std::cout << "Record exists after deletion: "
              << repository.findById(id).has_value() << '\n';
}
