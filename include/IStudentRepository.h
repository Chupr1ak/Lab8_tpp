#pragma once

#include <optional>
#include <vector>

#include "Student.h"

class IStudentRepository
{
public:
    virtual ~IStudentRepository() = default;

    virtual int add(const Student& student) = 0;
    virtual std::optional<Student> findById(int id) = 0;
    virtual std::vector<Student> findAll() = 0;
    virtual bool update(const Student& student) = 0;
    virtual bool remove(int id) = 0;
};
