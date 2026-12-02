#include <iostream>

#include "EmployeeMenuScreen.h"
#include "EmployeeRepository.h"

int main()
{
   EmployeeRepository::Load();

   EmployeeMenuScreen::Show();

    return 0;
}