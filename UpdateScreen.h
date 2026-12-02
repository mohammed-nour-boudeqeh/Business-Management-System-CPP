#pragma once

#include <cstdlib>
#include <iostream>

#include "DisplayUtils.h"
#include "EmployeeEntity.h"
#include "EmployeeValidation.h"
#include "EmployeeRepository.h"
#include "Utils.h"

class UpdateScreen
{
private:

    static Entity UpdateEmployeeInfo(
        const Entity& employee)
    {
        Entity updatedEmployee = employee;

        std::cout << '\n';
        updatedEmployee.SetName(
            EmployeeValidation::ReadName());
        std::cout << '\n';

        updatedEmployee.SetDepartment(
            EmployeeValidation::ReadDepartment());
        std::cout << '\n';

        updatedEmployee.SetPosition(
            EmployeeValidation::ReadPosition());
        std::cout << '\n';

        updatedEmployee.SetPhone(
            EmployeeValidation::ReadPhone());
        std::cout << '\n';

        updatedEmployee.SetEmail(
            EmployeeValidation::ReadEmail());
        std::cout << '\n';

        updatedEmployee.SetSalary(
            EmployeeValidation::ReadSalary());
        std::cout << '\n';

        return updatedEmployee;
    }

public:

    static void ShowUpdateEmployee()
    {
        DisplayUtils::PrintHeader(
            "Update Employee");

        const Entity* employee =
            EmployeeValidation::ReadExistingEmployee();

        if (employee == nullptr)
        {
            DisplayUtils::PrintError(
                "Employee not found.");

            return;
        }

        Entity updatedEmployee =
            UpdateEmployeeInfo(*employee);

        if (!Utils::ConfirmOperation(
            "Are you sure you want to update this employee?"))
        {
            DisplayUtils::PrintError(
                "Update operation cancelled.");

            return;
        }

        const bool updated =
            EmployeeRepository::Update(
                updatedEmployee);

        system("cls");

        DisplayUtils::PrintOperationResult(
            updated,
            "Update Employee");

        if (updated)
        {
            DisplayUtils::PrintEmployee(
                updatedEmployee);
        }

    }
};