#pragma once
#include<iostream>

using namespace std;

class EmployeeDisplay
{
public:

    static void PrintEmployeeMenu()
    {
        cout << "\n=============================================\n";
        cout << "            Employee Management              \n";
        cout << "=============================================\n";

        cout << "1) Add New Employee\n";
        cout << "2) Update Employee\n";
        cout << "3) Delete Employee\n";
        cout << "4) Show All Employees\n";
        cout << "5) Search Employee\n";
        cout << "6) Calculate Monthly Salary\n";
        cout << "7) Back\n";

        cout << "=============================================\n";
    }


};

