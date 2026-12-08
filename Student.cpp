#include "Student.h"

student::student()
{
    name = "N/A";
    course = "N/A";
    studentID = "N/A";
    hours_Available_per_day = 0.0;
    AcademicYear = 0;
}

student::student(string ID, string n, string crs, float hours)
{
            studentID = ID;
            name = n;
            course = crs;
            hours_Available_per_day = hours;
            AcademicYear = 0;
}

void student::edit_profile(string n, string crs, float hours)
{
    name = n;
    course = crs;
    hours_Available_per_day = hours;
}

void student::add_module(Module *module)
{
    
}

void student::remove_module(string Code)
{
}
