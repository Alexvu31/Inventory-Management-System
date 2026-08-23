Project title & author(s)
C++ Inventory Management System
By Alex Vu

System requirements & setup (e.g., Nana library)
Visual Studio 2022
Nana library
Data in .txt or .json
x64 Operating System
 
Build & run instructions
Open Developer Command Prompt for VS 2025
Navigate to project folder 
    cd C:\Users\AlexV\source\repos\InventoryManagementSystem
Build using MSBuild
    msbuild YourProject.sln /p:Configuration=Debug /p:Platform=x64
Run .exe
    cd x64\Debug
    YourProject.exe

Usage notes & known issues
There is an error that is causing the entire project to fail: 
'nana::basic_event<nana::arg_click>::connect<`showMainWindow'::`2'::<lambda_2> >': must return a value
I have literally tried everything but I still cant fix the error.

The Inventory Management System is a desktop application developed in C++. The system provides functionality for managing products and inventory while keeping track of purchasing and sales transactions.

The project is designed to demonstrate object-oriented programming, data management, GUI development, and software organization in C++.

✨ Features
Product Management
Add and manage products
Store product information
Track product quantities
Inventory Management
Monitor inventory levels
Update product quantities
Manage available stock
Purchase Transactions
Record product purchases
Update inventory after purchases
Track purchasing information
Sales Transactions
Record product sales
Automatically update inventory
Track sales information
Transaction Management
Manage purchase and sales transactions
Maintain transaction records
Connect transactions with inventory data
Graphical User Interface
User-friendly desktop interface
Navigation between inventory and transaction functionality
🛠️ Technologies Used
C++
Object-Oriented Programming (OOP)
Visual Studio
CMake
C++ GUI framework
Data management classesThe Inventory Management System is a desktop application developed in C++. The system provides functionality for managing products and inventory while keeping track of purchasing and sales transactions.

The project is designed to demonstrate object-oriented programming, data management, GUI development, and software organization in C++.

✨ Features
Product Management
Add and manage products
Store product information
Track product quantities
Inventory Management
Monitor inventory levels
Update product quantities
Manage available stock
Purchase Transactions
Record product purchases
Update inventory after purchases
Track purchasing information
Sales Transactions
Record product sales
Automatically update inventory
Track sales information
Transaction Management
Manage purchase and sales transactions
Maintain transaction records
Connect transactions with inventory data
Graphical User Interface
User-friendly desktop interface
Navigation between inventory and transaction functionality
🛠️ Technologies Used
C++
Object-Oriented Programming (OOP)
Visual Studio
CMake
C++ GUI framework
Data management classes
