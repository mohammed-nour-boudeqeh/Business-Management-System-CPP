# Business Management System (C++)

A modular console-based **Employee Management System** built in modern C++ following **Layered Architecture** and the **Repository Pattern** with atomic rollback support.

## Architecture Overview

The project separates data representation, persistence, and user interface into distinct layers:

* **Domain Layer (EmployeeEntity.h):** Encapsulates employee attributes, business validation rules, and operation result codes.
* **Infrastructure Layer (EmployeeRepository, EmployeeTextStorage.h):** Manages in-memory state (std::vector), CRUD operations, file persistence, and state rollback upon storage failure.
* **UI Layer (Screens/, DisplayUtils.h):** Handles console rendering, user input validation, and screen navigation.

## Features (v1.0.0)

* **Full CRUD Operations:** Add, Search (by ID), Update details, Update salary, Delete, and List all employees.
* **Atomic Rollback Mechanism:** Automatically reverts in-memory changes (Add, Update, Delete) if disk persistence (Save) fails.
* **Input Sanitization:** Strict validation for IDs, names, phone numbers, emails, and salaries.

## Build & Run

1. Open Business Management System.sln in **Visual Studio 2022** (or newer).
2. Set the C++ Language Standard to **C++17** or **C++20** (Project Properties > C/C++ > Language > C++ Language Standard).
3. Build and run (Ctrl + F5).

## Known Limitations & Roadmap (v2.0.0)

* [ ] Replace raw pointers (const Entity*) in FindByID with std::optional<Employee> to eliminate dangling pointer risks upon vector reallocation.
* [ ] Decouple error message formatting (GetErrorMessage) and console output completely from the domain/validation layers into the UI layer.
* [ ] Migrate persistence from delimiter-based .txt files to structured **JSON** or **SQLite** with Unit of Work batch saving.
* [ ] Introduce a Factory Method (Employee::Create) to enforce object invariants at construction time.
