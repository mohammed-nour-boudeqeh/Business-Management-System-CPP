#pragma once

#include <vector>

#include "EmployeeEntity.h"

class EmployeeRepository
{
private:

    static std::vector<Entity> _Employees;

public:

    static bool Load();

    static bool Add(const Entity& employee);

    static bool Update(const Entity& employee);

    static bool Delete(short ID);

    static const std::vector<Entity>& GetAll();

    static const Entity* FindByID(short ID);
};