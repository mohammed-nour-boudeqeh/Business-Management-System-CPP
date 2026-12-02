#pragma once
#include "EmployeeDisplay.h"
#include "AddScreen.h"
#include "DeleteScreen.h"
#include "UpdateScreen.h"
#include "ShowScreen.h"
#include "UpdateSalaryScreen.h"
#include "SearchScreen.h"

class EmployeeMenuScreen
{
    static void _HandleChoice(short choice)
    {
        switch (choice)
        {
        case 1:
            AddScreen::ShowAddEmployee();
            break;
        case 2:
            DeleteScreen::ShowDeleteEmployee();
            break;

        case 3:
            SearchScreen::ShowSearchEmployee();
            break;

        case 4:
            UpdateScreen::ShowUpdateEmployee();
            break;

        case 5:
            UpdateSalaryScreen::ShowUpdateSalary();
            break;

        case 6:
            ShowScreen::ShowAllEmployees();
            break;

        case 7:
            return;
        }

        system("pause");
    }

public:

    static void Show()
    {
        short choice = 0;

        do
        {
            system("cls");

            DisplayUtils::PrintHeader("Employee Management");

            DisplayUtils::PrintEmployeeOptions();

            choice = Utils::ReadingOptions(1, 7);

            system("cls");

            _HandleChoice(choice);

        } while (choice >=1 && choice <=6);
    }
};
