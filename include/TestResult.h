#pragma once

#include <string>

struct TestResult
{
    int id = 0;
    int studentId = 0;
    std::string subject;
    std::string testDate;
    double score = 0.0;
    double maxScore = 100.0;
};
