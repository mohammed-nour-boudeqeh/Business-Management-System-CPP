#pragma once

#include <fstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

#include "EmployeeEntity.h"

class EmployeeStorage
{
private:

    static constexpr std::string_view _FileName =
        "EmployeesData.txt";

    static constexpr std::string_view _Separator =
        "#//#";

private:

    static std::vector<std::string> _Split(
        std::string_view text,
        std::string_view delimiter)
    {
        std::vector<std::string> parts;

        std::size_t start = 0;
        std::size_t position = 0;

        while ((position = text.find(delimiter, start))
            != std::string_view::npos)
        {
            parts.emplace_back(
                text.substr(
                    start,
                    position - start));

            start = position + delimiter.size();
        }

        parts.emplace_back(text.substr(start));

        return parts;
    }

    static Entity _ConvertLineToEmployee(
        std::string_view line)
    {
        const std::vector<std::string> parts =
            _Split(line, _Separator);

        if (parts.size() != 7)
            throw std::runtime_error(
                "Invalid employee record.");

        Entity employee;

        const int id = std::stoi(parts[0]);

        if (employee.SetID(static_cast<short>(id))
            != Entity::OperationResult::Success)
        {
            throw std::runtime_error(
                "Invalid employee ID.");
        }

        if (employee.SetName(parts[1])
            != Entity::OperationResult::Success)
        {
            throw std::runtime_error(
                "Invalid employee name.");
        }

        if (employee.SetDepartment(parts[2])
            != Entity::OperationResult::Success)
        {
            throw std::runtime_error(
                "Invalid employee department.");
        }

        if (employee.SetPosition(parts[3])
            != Entity::OperationResult::Success)
        {
            throw std::runtime_error(
                "Invalid employee position.");
        }

        if (employee.SetPhone(parts[4])
            != Entity::OperationResult::Success)
        {
            throw std::runtime_error(
                "Invalid employee phone.");
        }

        if (employee.SetEmail(parts[5])
            != Entity::OperationResult::Success)
        {
            throw std::runtime_error(
                "Invalid employee email.");
        }

        if (employee.SetSalary(std::stod(parts[6]))
            != Entity::OperationResult::Success)
        {
            throw std::runtime_error(
                "Invalid employee salary.");
        }

        return employee;
    }

    static std::string _ConvertEmployeeToLine(
        const Entity& employee)
    {
        return
            std::to_string(employee.GetID()) +
            std::string(_Separator) +
            employee.GetName() +
            std::string(_Separator) +
            employee.GetDepartment() +
            std::string(_Separator) +
            employee.GetPosition() +
            std::string(_Separator) +
            employee.GetPhone() +
            std::string(_Separator) +
            employee.GetEmail() +
            std::string(_Separator) +
            std::to_string(employee.GetSalary());
    }

public:

    static std::vector<Entity> Load()
    {
        std::vector<Entity> employees;

        std::ifstream file(_FileName.data());

        if (!file.is_open())
            return employees;

        std::string line;

        while (std::getline(file, line))
        {
            if (line.empty())
                continue;

            employees.push_back(
                _ConvertLineToEmployee(line));
        }

        return employees;
    }

    static bool Save(
        const std::vector<Entity>& employees)
    {
        std::ofstream file(
            _FileName.data(),
            std::ios::out);

        if (!file.is_open())
            return false;

        for (const Entity& employee : employees)
        {
            file << _ConvertEmployeeToLine(employee)
                << '\n';

            if (!file)
                return false;
        }

        file.close();

        return true;
    }
};