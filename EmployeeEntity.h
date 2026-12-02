#pragma once

#include <cctype>
#include <cmath>
#include <string>
#include <string_view>

class Entity
{
public:

    enum class OperationResult
    {
        Success,
        InvalidID,
        InvalidName,
        InvalidDepartment,
        InvalidPosition,
        InvalidPhone,
        InvalidEmail,
        InvalidSalary
    };

private:
    short       _ID{};
    std::string _Name{};
    std::string _Department{};
    std::string _Position{};
    std::string _Phone{};
    std::string _Email{};
    double      _Salary{ 300.0 };

private:

    static bool _IsValidText(std::string_view text)
    {
        if (text.empty() ||
            text.front() == ' ' ||
            text.back() == ' ')
        {
            return false;
        }

        bool previousWasSpace = false;

        for (char c : text)
        {
            const unsigned char uc =
                static_cast<unsigned char>(c);

            if (std::isalpha(uc))
            {
                previousWasSpace = false;
                continue;
            }

            if (c == ' ')
            {
                if (previousWasSpace)
                    return false;

                previousWasSpace = true;
                continue;
            }

            return false;
        }

        return true;
    }

    static bool _IsValidPhone(std::string_view phone)
    {
        if (phone.size() < 10 || phone.size() > 15)
            return false;

        for (char c : phone)
        {
            if (!std::isdigit(
                static_cast<unsigned char>(c)))
            {
                return false;
            }
        }

        return true;
    }

    static bool _IsValidEmailUser(std::string_view user)
    {
        if (user.empty() || user.size() > 64)
            return false;

        if (!std::isalpha(
            static_cast<unsigned char>(user.front())))
        {
            return false;
        }

        if (!std::isalnum(
            static_cast<unsigned char>(user.back())))
        {
            return false;
        }

        bool previousWasDot = false;

        for (char c : user)
        {
            const unsigned char uc =
                static_cast<unsigned char>(c);

            if (std::isalnum(uc))
            {
                previousWasDot = false;
                continue;
            }

            if (c == '.')
            {
                if (previousWasDot)
                    return false;

                previousWasDot = true;
                continue;
            }

            if (c == '_' || c == '-')
            {
                previousWasDot = false;
                continue;
            }

            return false;
        }

        return true;
    }

public:

    Entity() = default;

    OperationResult SetID(short ID)
    {
        if (ID <= 0 || ID > 1000)
            return OperationResult::InvalidID;

        _ID = ID;

        return OperationResult::Success;
    }

    OperationResult SetName(std::string_view name)
    {
        if (name.size() < 3 ||
            name.size() > 50 ||
            !_IsValidText(name))
        {
            return OperationResult::InvalidName;
        }

        _Name = name;

        return OperationResult::Success;
    }

    OperationResult SetDepartment(std::string_view department)
    {
        if (department.size() < 2 ||
            department.size() > 50 ||
            !_IsValidText(department))
        {
            return OperationResult::InvalidDepartment;
        }

        _Department = department;

        return OperationResult::Success;
    }

    OperationResult SetPosition(std::string_view position)
    {
        if (position.size() < 2 ||
            position.size() > 50 ||
            !_IsValidText(position))
        {
            return OperationResult::InvalidPosition;
        }

        _Position = position;

        return OperationResult::Success;
    }

    OperationResult SetPhone(std::string_view phone)
    {
        if (!_IsValidPhone(phone))
            return OperationResult::InvalidPhone;

        _Phone = phone;

        return OperationResult::Success;
    }

    OperationResult SetEmail(std::string_view email)
    {
        constexpr std::string_view domain = "@gmail.com";

        if (email.size() <= domain.size())
            return OperationResult::InvalidEmail;

        if (!email.ends_with(domain))
            return OperationResult::InvalidEmail;

        const std::string_view user =
            email.substr(
                0,
                email.size() - domain.size());

        if (!_IsValidEmailUser(user))
            return OperationResult::InvalidEmail;

        _Email = email;

        return OperationResult::Success;
    }

    OperationResult SetSalary(double salary)
    {
        if (!std::isfinite(salary) || salary <= 0.0)
            return OperationResult::InvalidSalary;

        _Salary = salary;

        return OperationResult::Success;
    }

    short GetID() const
    {
        return _ID;
    }

    const std::string& GetName() const
    {
        return _Name;
    }

    const std::string& GetDepartment() const
    {
        return _Department;
    }

    const std::string& GetPosition() const
    {
        return _Position;
    }

    const std::string& GetPhone() const
    {
        return _Phone;
    }

    const std::string& GetEmail() const
    {
        return _Email;
    }

    double GetSalary() const
    {
        return _Salary;
    }

    static constexpr std::string_view
        GetErrorMessage(OperationResult code)
    {
        switch (code)
        {
        case OperationResult::Success:
            return "Success";

        case OperationResult::InvalidID:
            return "Invalid ID.";

        case OperationResult::InvalidName:
            return "Invalid Name.";

        case OperationResult::InvalidDepartment:
            return "Invalid Department.";

        case OperationResult::InvalidPosition:
            return "Invalid Position.";

        case OperationResult::InvalidPhone:
            return "Invalid Phone.";

        case OperationResult::InvalidEmail:
            return "Invalid Email.";

        case OperationResult::InvalidSalary:
            return "Invalid Salary.";

        default:
            return "Unknown Error.";
        }
    }
};
