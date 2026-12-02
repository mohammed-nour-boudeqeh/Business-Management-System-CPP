#pragma once

#include <algorithm>
#include <iostream>
#include <limits>
#include <string>
#include <type_traits>
#include <vector>

#include "EmployeeEntity.h"
#include "EmployeeRepository.h"

class EmployeeValidation
{
private:

    static bool _Check(Entity::OperationResult code)
    {
        if (code == Entity::OperationResult::Success)
            return true;

        std::cout << Entity::GetErrorMessage(code) << '\n';
        return false;
    }

    static bool _IsEmployeeExists(short ID)
    {
        const std::vector<Entity>& employees =
            EmployeeRepository::GetAll();

        std::vector<Entity>::const_iterator it =
            std::ranges::find_if(
                employees,
                [ID](const Entity& employee)
                {
                    return employee.GetID() == ID;
                });

        return it != employees.end();
    }

    template<typename T, typename Setter>
    static T _ReadField(
        const std::string& message,
        Setter setter)
    {
        T value;
        Entity temp;

        while (true)
        {
            std::cout << message;

            if constexpr (std::is_same_v<T, short> ||
                std::is_same_v<T, double>)
            {
                while (!(std::cin >> value))
                {
                    std::cin.clear();

                    std::cin.ignore(
                        std::numeric_limits<std::streamsize>::max(),
                        '\n');

                    std::cout
                        << "Invalid input. Try again.\n";
                }

                std::cin.ignore(
                    std::numeric_limits<std::streamsize>::max(),
                    '\n');
            }
            else
            {
                std::getline(std::cin, value);
            }

            if (_Check(setter(temp, value)))
                return value;

            std::cout
                << "Please enter a valid value.\n\n";
        }
    }

public:

    static const Entity* ReadExistingEmployee()
    {
        while (true)
        {
            short ID;

            std::cout << "Enter Employee ID: ";

            if (!(std::cin >> ID))
            {
                std::cin.clear();

                std::cin.ignore(
                    std::numeric_limits<std::streamsize>::max(),
                    '\n');

                std::cout
                    << "Invalid input. Employee ID must be a number.\n";

                continue;
            }

            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(),
                '\n');

            if (ID <= 0 || ID > 1000)
            {
                std::cout
                    << "Invalid Employee ID. "
                    << "ID must be between 1 and 1000.\n\n";

                continue;
            }

            const Entity* employee =
                EmployeeRepository::FindByID(ID);

            if (employee == nullptr)
            {
                return nullptr;
            }

            return employee;
        }
    }

    static short ReadID()
    {
        while (true)
        {
            short ID =
                _ReadField<short>(
                    "Enter Employee ID: ",
                    [](Entity& employee, const short& ID)
                    {
                        return employee.SetID(ID);
                    });

            if (_IsEmployeeExists(ID))
            {
                std::cout
                    << "Error: Employee ID already exists! "
                    << "Please enter a new ID.\n\n";

                continue;
            }

            return ID;
        }
    }

    static std::string ReadName()
    {
        return _ReadField<std::string>(
            "Enter Name: ",
            [](Entity& employee, const std::string& name)
            {

                return employee.SetName(name);
            });
    }

    static std::string ReadDepartment()
    {
        return _ReadField<std::string>(
            "Enter Department: ",
            [](Entity& employee, const std::string& department)
            {
                return employee.SetDepartment(department);
            });
    }

    static std::string ReadPosition()
    {
        return _ReadField<std::string>(
            "Enter Position: ",
            [](Entity& employee, const std::string& position)
            {
                return employee.SetPosition(position);
            });
    }

    static std::string ReadPhone()
    {
        return _ReadField<std::string>(
            "Enter Phone: ",
            [](Entity& employee, const std::string& phone)
            {
                return employee.SetPhone(phone);
            });
    }

    static std::string ReadEmail()
    {
        return _ReadField<std::string>(
            "Enter Email: ",
            [](Entity& employee, const std::string& email)
            {
                return employee.SetEmail(email);
            });
    }

    static double ReadSalary()
    {
        return _ReadField<double>(
            "Enter Salary: ",
            [](Entity& employee, const double& salary)
            {
                return employee.SetSalary(salary);
            });
    }

    static Entity ReadEmployeeInfo()
    {
        Entity employee;

        employee.SetID(ReadID());
        std::cout << '\n';

        employee.SetName(ReadName());
        std::cout << '\n';

        employee.SetDepartment(ReadDepartment());
        std::cout << '\n';

        employee.SetPosition(ReadPosition());
        std::cout << '\n';

        employee.SetPhone(ReadPhone());
        std::cout << '\n';

        employee.SetEmail(ReadEmail());
        std::cout << '\n';

        employee.SetSalary(ReadSalary());
        std::cout << '\n';

        return employee;
    }
};