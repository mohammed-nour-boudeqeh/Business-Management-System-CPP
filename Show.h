#pragma once

#include <iostream>

#include "EmployeeRepository.h"
#include "DisplayUtils.h"

class Show
{
public:

    static void ShowAll()
    {
        const std::vector<Entity>& employees =
            EmployeeRepository::GetAll();

        if (employees.empty())
        {
            std::cout << "\nNo employees found.\n";
            return;
        }

        std::cout
            << "\n=== Employees List ===\n\n";

        for (const Entity& employee : employees)
        {
            DisplayUtils::PrintEmployeePtr(&employee);
        }
    }
};