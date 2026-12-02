#pragma once

#include <iostream>
#include <string>

#include "EmployeeEntity.h"

class DisplayUtils
{
private:

    static void PrintField(
        const std::string& label,
        const std::string& value)
    {
        std::cout << label << ": " << value << '\n';
    }

    static void PrintField(
        const std::string& label,
        float value)
    {
        std::cout << label << ": " << value << '\n';
    }

    static void PrintField(
        const std::string& label,
        int value)
    {
        std::cout << label << ": " << value << '\n';
    }

    static void PrintField(
        const std::string& label,
        double value)
    {
        std::cout << label << ": " << value << '\n';
    }

    static void PrintSeparator()
    {
        std::cout
            << "-----------------------------\n";
    }

public:
    static void PrintEmployeeOptions()
    {
        std::cout
            << "1) Add New Employee\n"
            << "2) Delete Employee\n"
            << "3) Search Employee\n"
            << "4) Update Employee Data\n"
            << "5) Update Employee Salary\n"
            << "6) Show All Employees\n"
            << "7) Exit\n"
            << "========================================\n";
    }


    static void PrintOperationResult(
        bool success,
        const std::string& operationName)
    {
        if (success)
        {
            PrintSuccess(
                operationName +
                " completed successfully.\n");
        }
        else
        {
            PrintError(
                operationName +
                " failed.\n");
        }
    }

    static void PrintEmployee(const Entity& employee)
    {
        std::cout << '\n';
        PrintField("ID", employee.GetID());
        PrintField("Name", employee.GetName());
        PrintField("Department", employee.GetDepartment());
        PrintField("Position", employee.GetPosition());
        PrintField("Phone", employee.GetPhone());
        PrintField("Email", employee.GetEmail());
        PrintField("Salary", employee.GetSalary());

        PrintSeparator();
    }

    static void PrintEmployeePtr(const Entity* employee)
    {
        if (employee == nullptr)
        {
            PrintError("Null employee pointer.");
            return;
        }

        PrintEmployee(*employee);
    }

 
    

  

    static void PrintHeader(
        const std::string& title)
    {
        std::cout
            << "\n========== "
            << title
            << " ==========\n\n";
    }

    static void PrintSuccess(
        const std::string& message)
    {
        std::cout
            << "\n[SUCCESS] "
            << message
            << '\n';
    }

    static void PrintError(
        const std::string& message)
    {
        std::cout
            << "\n[ERROR] "
            << message
            << '\n';
    }


};