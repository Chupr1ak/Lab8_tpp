#pragma once

#include "Database.h"
#include "IStudentRepository.h"

class SQLiteStudentRepository : public IStudentRepository
{
public:
    explicit SQLiteStudentRepository(Storage& storage);

    int add(const Student& student) override;
    std::optional<Student> findById(int id) override;
    std::vector<Student> findAll() override;
    bool update(const Student& student) override;
    bool remove(int id) override;

private:
    Storage& storage_;
};
