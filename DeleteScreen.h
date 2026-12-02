#pragma once

#include "DisplayUtils.h"
#include "Utils.h"
#include "EmployeeRepository.h"
#include "EmployeeValidation.h"

class DeleteScreen
{
public:

    static void ShowDeleteEmployee()
    {
        DisplayUtils::PrintHeader(
            "Delete Employee");

        if (EmployeeRepository::GetAll().empty())
        {
            DisplayUtils::PrintError(
                "No employees found.");

            return;
        }

        const Entity* employee =
            EmployeeValidation::ReadExistingEmployee();

        if (employee == nullptr)
        {
            DisplayUtils::PrintError(
                "Employee not found.");

            return;
        }

        const short ID =
            employee->GetID();

        if (!Utils::ConfirmOperation(
            "Are you sure you want to delete this employee?"))
        {
            DisplayUtils::PrintError(
                "Delete operation cancelled.");

            return;
        }

        const bool deleted =
            EmployeeRepository::Delete(ID);

        DisplayUtils::PrintOperationResult(
            deleted,
            "Delete Employee");

    }
};