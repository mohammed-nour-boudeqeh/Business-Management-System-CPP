#pragma once

#include <cstdlib>
#include <iostream>

#include "DisplayUtils.h"
#include "EmployeeValidation.h"
#include "EmployeeRepository.h"
#include "Utils.h"

class UpdateSalaryScreen
{
public:

    static void ShowUpdateSalary()
    {
        DisplayUtils::PrintHeader(
            "Update Employee Salary");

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
                "Employee not found.\n");

            return;
        }

        std::cout << '\n';

        const double salary =
            EmployeeValidation::ReadSalary();

        Entity updatedEmployee = *employee;

        updatedEmployee.SetSalary(salary);

        if (!Utils::ConfirmOperation(
            "Are you sure you want to update this employee's salary?"))
        {
            DisplayUtils::PrintError(
                "Salary update cancelled.");

            return;
        }

        const bool updated =
            EmployeeRepository::Update(
                updatedEmployee);

        system("cls");

        DisplayUtils::PrintOperationResult(
            updated,
            "Update Employee Salary");

        if (updated)
        {
            std::cout
                << "\nNew Salary: "
                << updatedEmployee.GetSalary()
                << "\n\n";
        }

  }
};