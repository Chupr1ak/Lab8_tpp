#include "TestResultDao.h"

TestResultDao::TestResultDao(Storage& storage)
    : storage_(storage)
{
}

int TestResultDao::add(const TestResult& result)
{
    return storage_.insert(result);
}

std::vector<TestResult> TestResultDao::findByStudentId(int studentId)
{
    using namespace sqlite_orm;
    return storage_.get_all<TestResult>(
        where(c(&TestResult::studentId) == studentId),
        order_by(&TestResult::id)
    );
}

void TestResultDao::removeByStudentId(int studentId)
{
    using namespace sqlite_orm;
    storage_.remove_all<TestResult>(
        where(c(&TestResult::studentId) == studentId)
    );
}
