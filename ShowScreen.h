#pragma once

#include <vector>

#include "DisplayUtils.h"
#include "EmployeeRepository.h"

class ShowScreen
{
public:

    static void ShowAllEmployees()
    {
        DisplayUtils::PrintHeader(
            "Employees List");

        const std::vector<Entity>& employees =
            EmployeeRepository::GetAll();

        if (employees.empty())
        {
            DisplayUtils::PrintError(
                "No employees found.");

            return;
        }

        for (const Entity& employee : employees)
        {
            DisplayUtils::PrintEmployee(
                employee);
        }
    }
};