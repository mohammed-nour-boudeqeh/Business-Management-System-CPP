#pragma once

#include <ctime>
#include <iostream>
#include <limits>
#include <string>

#include "EmployeeEntity.h"
#include "InputValidate.h"

class Utils
{
public:

    template <typename T>
    static T ReadingOptions(T from, T to)
    {
        return InputValidate<T>::ReadNumberBetween(from, to);
    }

    static void ShowSuccessMessage()
    {
        std::cout
            << "\n\nOperation completed successfully.\n";

        WaitForKey();
    }

    static std::string GetTodayDate()
    {
        std::time_t now = std::time(nullptr);

        std::tm local{};

        localtime_s(&local, &now);

        char buffer[11]{};

        std::strftime(
            buffer,
            sizeof(buffer),
            "%Y-%m-%d",
            &local);

        return std::string(buffer);
    }

    static std::string GetCurrentTime()
    {
        std::time_t now = std::time(nullptr);

        std::tm local{};

        localtime_s(&local, &now);

        char buffer[9]{};

        std::strftime(
            buffer,
            sizeof(buffer),
            "%H:%M:%S",
            &local);

        return std::string(buffer);
    }

    static bool ConfirmOperation(
        const std::string& message)
    {
        char answer;

        std::cout
            << message
            << " (Y/N): ";

        std::cin >> answer;

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n');

        return answer == 'Y' || answer == 'y';
    }

    static void WaitForKey()
    {
        std::cout
            << "\nPress Enter to continue...";

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n');

        std::cin.get();
    }
};