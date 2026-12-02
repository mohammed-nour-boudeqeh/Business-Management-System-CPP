#include "EmployeeRepository.h"
#include "EmployeeStoragetxt.h"

#include <algorithm>
#include <exception>
#include <iterator>

std::vector<Entity> EmployeeRepository::_Employees{};

bool EmployeeRepository::Load()
{
    try
    {
        _Employees = EmployeeStorage::Load();

        return true;
    }
    catch (const std::exception&)
    {
        return false;
    }
}

bool EmployeeRepository::Add(const Entity& employee)
{
    _Employees.push_back(employee);

    if (!EmployeeStorage::Save(_Employees))
    {
        _Employees.pop_back();

        return false;
    }

    return true;
}

bool EmployeeRepository::Update(const Entity& employee)
{
    std::vector<Entity>::iterator it =
        std::ranges::find_if(
            _Employees,
            [&employee](const Entity& current)
            {
                return current.GetID() == employee.GetID();
            });

    if (it == _Employees.end())
        return false;

    const Entity oldEmployee = *it;

    *it = employee;

    if (!EmployeeStorage::Save(_Employees))
    {
        *it = oldEmployee;

        return false;
    }

    return true;
}

bool EmployeeRepository::Delete(short ID)
{
    std::vector<Entity>::iterator it =
        std::ranges::find_if(
            _Employees,
            [ID](const Entity& employee)
            {
                return employee.GetID() == ID;
            });

    if (it == _Employees.end())
        return false;

    const std::vector<Entity>::difference_type position =
        std::distance(_Employees.begin(), it);

    const Entity deletedEmployee = *it;

    _Employees.erase(it);

    if (!EmployeeStorage::Save(_Employees))
    {
        _Employees.insert(
            _Employees.begin() + position,
            deletedEmployee);

        return false;
    }

    return true;
}

const std::vector<Entity>& EmployeeRepository::GetAll()
{
    return _Employees;
}

const Entity* EmployeeRepository::FindByID(short ID)
{
    std::vector<Entity>::const_iterator it =
        std::ranges::find_if(
            _Employees,
            [ID](const Entity& employee)
            {
                return employee.GetID() == ID;
            });

    if (it != _Employees.end())
        return &(*it);

    return nullptr;
}