# student-planner
We are creating a college planner for students, aiming to make college life easy with everything all together.

## Build and run

Requirements: CMake 4.4 or newer and a C++20 compiler.

Run these commands from the repository root:

```sh
cmake -S . -B build
cmake --build build
./build/student_planner
```

In the terminal menu, create or load a student profile, then add modules and assessments. Use **Save and exit** to keep your changes. Profiles are stored in `data/students/`, and CSV exports are written to `exports/`.

Open [student-planner-uml.drawio](student-planner-uml.drawio) in draw.io to see the class tables and relationships.

## Original plan

*General planner - Enter modules, assignments and deadlines. Calculate workload (include how long) and recommend which task to work on first.

*Student grade calculator - Track assesments, calculated weighted grades and determine what mark is needed in the final exam.


- Potential additional ideas
    - Create a TUI using FTXUI https://github.com/ArthurSonzogni/FTXUI
