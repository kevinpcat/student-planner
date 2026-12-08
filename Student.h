#pragma once

#include<iostream>  
#include "Module.h"
#include <cstddef>
#include <optional>
using namespace std;

class student
{
    private:
    
        string studentID;
        string name;
        string course;
        int AcademicYear;
        float hours_Available_per_day;
        
        size_t moduleCount = 0; // Number of modules the student is currently enrolled in
        size_t moduleCapacity = 10; // Maximum number of modules a student can enroll in

        Module** modules = new Module*[moduleCapacity]; // Array to hold pointers to Module objects
        void grow(); // Function to increase the capacity of the modules array if needed
        

    public:
        student();
        student(string ID, string n, string crs, float hours);
        ~student();

        // Getters
        string get_studentID() const {return studentID;}
        string get_name() const {return name;}
        string get_course() const {return course;}
        int get_AcademicYear(){return AcademicYear;}
        float get_hours_Available_per_day() const {return hours_Available_per_day;}
        size_t get_moduleCount(){return moduleCount;}
        size_t get_moduleCapacity(){return moduleCapacity;}
        Module* module_at(std::size_t index) { return index < moduleCount ? modules[index] : nullptr; }

        void edit_profile(string n, string crs, float hours);
        bool add_module(Module* module);
        bool remove_module(string Code);
        bool edit_module(string Code, string newTitle); // Function to edit a module's title based on its code
        double overall_Average();
        //optional<double> get_overall_Average();

};