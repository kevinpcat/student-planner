#include<iostream>  
#include <Module.h>
using namespace std;

class student
{
    private:
        string studentID;
        string name;
        string course;
        int AcademicYear;
        float hours_Available_per_day;

    public:
        student();
        student(string ID, string n, string crs, float hours);

        // Getters
        string get_studentID(){return studentID;}
        string get_name(){return name;}
        string get_course(){return course;}
        float get_hours_Available_per_day(){return hours_Available_per_day;}

        void edit_profile(string n, string crs, float hours);
        void add_module(Module* module);
        void remove_module(string Code);

};