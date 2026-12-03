#include "Demos.h"

#include <iomanip>
#include <iostream>

void runQueryDemo(Storage& storage)
{
    using namespace sqlite_orm;

    std::cout << "\n=== ORM QUERY DEMONSTRATION ===\n";
    std::cout << std::fixed << std::setprecision(2);

    std::cout << "\n1. Filter: Databases results with score >= 60:\n";
    auto filtered = storage.get_all<TestResult>(
        where(c(&TestResult::subject) == "Databases"
              && c(&TestResult::score) >= 60.0),
        order_by(&TestResult::id)
    );
    for (const auto& item : filtered)
    {
        std::cout << item.id << " | student " << item.studentId << " | "
                  << item.subject << " | " << item.score << '\n';
    }

    std::cout << "\n2. Top 5 scores:\n";
    auto top = storage.get_all<TestResult>(
        order_by(&TestResult::score).desc(),
        limit(5)
    );
    for (const auto& item : top)
    {
        std::cout << item.id << " | student " << item.studentId << " | "
                  << item.subject << " | " << item.score << '\n';
    }

    std::cout << "\n3. Aggregation:\n";
    std::cout << "Total results: " << storage.count<TestResult>() << '\n';
    std::cout << "Passed (score >= 60): "
              << storage.count<TestResult>(where(c(&TestResult::score) >= 60.0))
              << '\n';
    std::cout << "Average score: " << storage.avg(&TestResult::score) << '\n';

    std::cout << "\nAverage score by student:\n";
    auto averages = storage.select(
        columns(&TestResult::studentId, avg(&TestResult::score)),
        group_by(&TestResult::studentId)
    );
    for (const auto& [studentId, average] : averages)
    {
        std::cout << "Student ID: " << studentId
                  << " | Average: " << average << '\n';
    }

    std::cout << "\n4. JOIN: Networks results with student data:\n";
    auto rows = storage.select(
        columns(
            &Student::fullName,
            &Student::groupName,
            &TestResult::subject,
            &TestResult::score
        ),
        inner_join<TestResult>(
            on(c(&Student::id) == &TestResult::studentId)
        ),
        where(c(&TestResult::subject) == "Networks"),
        order_by(&TestResult::score).desc()
    );
    for (const auto& [name, group, subject, score] : rows)
    {
        std::cout << name << " | " << group << " | "
                  << subject << " | " << score << '\n';
    }
}
