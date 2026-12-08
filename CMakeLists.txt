cmake_minimum_required(VERSION 4.4)
project(student_planner)

set(CMAKE_CXX_STANDARD 20)

include_directories(.)

add_executable(student_planner
        Assessment.cpp
        Assessment.h
        Dates.cpp
        Dates.h
        FileManager.cpp
        main.cpp
        Module.cpp
        Module.h
        Student.cpp
        StudyPlanner.cpp
        StudyPlanner.h)
