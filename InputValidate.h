#pragma once

#include <iostream>
#include <limits>
#include <string>
#include <string_view>

template <typename T>
class InputValidate
{
public:

    static bool IsNumberBetween(
        T number,
        T from,
        T to)
    {
        return number >= from && number <= to;
    }

    static T ReadNumber(
        std::string_view errorMessage =
        "Invalid Number, Enter again\n")
    {
        T number{};

        while (!(std::cin >> number))
        {
            std::cin.clear();

            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(),
                '\n');

            std::cout << errorMessage;
        }

        return number;
    }

    static T ReadNumberBetween(
        T from,
        T to,
        std::string_view errorMessage =
        "Number is not within range, Enter again:\n")
    {
        std::cout
            << "Enter the desired option number ("
            << from << " to " << to << "): ";

        T number = ReadNumber();

        while (!IsNumberBetween(number, from, to))
        {
            std::cout << errorMessage;
            number = ReadNumber();
        }

        return number;
    }

    static std::string ReadString()
    {
        std::string str;

        std::getline(std::cin >> std::ws, str);

        return str;
    }
};
