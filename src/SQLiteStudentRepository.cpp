#include "SQLiteStudentRepository.h"

SQLiteStudentRepository::SQLiteStudentRepository(Storage& storage)
    : storage_(storage)
{
}

int SQLiteStudentRepository::add(const Student& student)
{
    return storage_.insert(student);
}

std::optional<Student> SQLiteStudentRepository::findById(int id)
{
    return storage_.get_optional<Student>(id);
}

std::vector<Student> SQLiteStudentRepository::findAll()
{
    return storage_.get_all<Student>();
}

bool SQLiteStudentRepository::update(const Student& student)
{
    if (!storage_.get_optional<Student>(student.id))
    {
        return false;
    }
    storage_.update(student);
    return true;
}

bool SQLiteStudentRepository::remove(int id)
{
    if (!storage_.get_optional<Student>(id))
    {
        return false;
    }
    storage_.remove<Student>(id);
    return true;
}
