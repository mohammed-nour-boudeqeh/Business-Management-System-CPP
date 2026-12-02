#pragma once

#include "DisplayUtils.h"
#include "Utils.h"
#include "EmployeeValidation.h"

class SearchScreen
{
public:

    static void ShowSearchEmployee()
    {
        DisplayUtils::PrintHeader("Search Employee");

        const Entity* employee =
            EmployeeValidation::ReadExistingEmployee();

        if (employee == nullptr)
        {
            DisplayUtils::PrintError(
                "Employee not found.");

            return;
        }

        DisplayUtils::PrintEmployeePtr(employee);

    }
};