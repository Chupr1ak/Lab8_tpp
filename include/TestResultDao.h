#pragma once

#include <vector>

#include "Database.h"

class TestResultDao
{
public:
    explicit TestResultDao(Storage& storage);

    int add(const TestResult& result);
    std::vector<TestResult> findByStudentId(int studentId);
    void removeByStudentId(int studentId);

private:
    Storage& storage_;
};
