//#pragma once
//#include <iostream>
//
//using namespace std;
//
//#include "Utils.h"
//#include "Search.h"
//#include "EmployeeEntity.h"
//
//class UpdateSalaryLogic
//{
//public:
//
//    static void UpdateSalary()
//    {
//        short ID = Utils::ReadID("Enter Employee ID: ");
//
//        Entity* emp = SearchLogic::FindByID(ID);
//
//        if (emp == nullptr)
//        {
//            cout << "\nEmployee not found.\n";
//            return;
//        }
//
//        cout << "\nCurrent Salary: " << emp->GetSalary() << "\n";
//
//        float newSalary;
//        cout << "Enter new salary: ";
//        cin >> newSalary;
//
//        Entity::OperationResult r = emp->SetSalary(newSalary);
//
//        if (r == Entity::OperationResult::Success)
//            cout << "\nSalary updated successfully.\n";
//        else
//            cout << Entity::GetErrorMessage(r) << "\n";
//    }
//};
