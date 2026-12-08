# student-planner
We are creating a college planner for students, aiming to make college life easy with everything all together.

## Build and run

Requirements: CMake 4.4 or newer and a C++20 compiler.

### macOS and Linux

Run these commands from the repository root:

```sh
cmake -S . -B build
cmake --build build
./build/student_planner
```

### Windows (PowerShell)

Install Visual Studio 2022 or Visual Studio 2022 Build Tools with the **Desktop development with C++** workload. Make sure `cmake --version` reports 4.4 or newer. From the repository root:

```powershell
cmake -S . -B cmake-build-win -G "Visual Studio 17 2022" -A x64
cmake --build cmake-build-win --config Release
.\cmake-build-win\Release\student_planner.exe
```

### Using the app

In the terminal menu, create or load a student profile, then add modules and assessments. Use **Save and exit** to keep your changes. Profiles are stored in `data/students/`, and CSV exports are written to `exports/`.

### UML class diagram

![Student Planner UML class diagram](student-planner-uml-Class.drawio.png)

### App flowcharts

![1. Start and select a profile](student-planner-flowcharts-1.png)

![2. Work in the active menu](student-planner-flowcharts-2.png)

![3. Save, exit, and end of input](student-planner-flowcharts-3.png)

![4. View and export planner data](student-planner-flowcharts-4.png)

## Original plan

*General planner - Enter modules, assignments and deadlines. Calculate workload (include how long) and recommend which task to work on first.

*Student grade calculator - Track assesments, calculated weighted grades and determine what mark is needed in the final exam.


- Potential additional ideas
    - Create a TUI using FTXUI https://github.com/ArthurSonzogni/FTXUI
