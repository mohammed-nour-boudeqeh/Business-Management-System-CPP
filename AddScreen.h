#pragma once

#include "DisplayUtils.h"
#include "EmployeeEntity.h"
#include "EmployeeValidation.h"
#include "EmployeeRepository.h"
#include "Utils.h"

class AddScreen
{
public:

    static void ShowAddEmployee()
    {
        DisplayUtils::PrintHeader(
            "Add Employee");

        Entity employee =
            EmployeeValidation::ReadEmployeeInfo();

        const bool added =
            EmployeeRepository::Add(employee);

        system("cls");

        DisplayUtils::PrintOperationResult(
            added,
            "Add Employee");

        if (added)
        {
            DisplayUtils::PrintEmployee(
                employee);
        }

    }
};