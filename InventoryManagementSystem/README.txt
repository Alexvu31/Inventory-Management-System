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
There is an error that is preventing the entire project to fail: 
'nana::basic_event<nana::arg_click>::connect<`showMainWindow'::`2'::<lambda_2> >': must return a value
I have literally tried everything but I still cant fix the error.