using namespace std;
#include <string>
#include "Assessment.h"
#ifndef MODULE_H
#define MODULE_H

class Module
{
    private:
        
        Assessment* assessments;

        string Code, title; // Code is the module code, title is the module title
        int count, capacity; // count is the number of assessments currently in the module, capacity is the size of the assessments array
        void grow(); // doubles the capacity of the assessments array when needed

    
    public:
        
        Module(string Code, string title); // constructor that initializes the module with a code and title, and sets the initial count and capacity of assessments
        ~Module(); // destructor that deallocates the assessment array and sets the count and capacity to 0
        bool add_Assessment(Assessment*); // adds an assessment to the module, return true if successful, false if the assessment could not be added (e.g. if the assessment already exists in the module)
        bool Remove_Assessment(Assessment*); // removes an assessment from the module, return true if successful, false if the assessment could not be removed (e.g. if the assessment does not exist in the module)
        Assessment* find_Assessment(string name); // finds an assessment in the module by name, returns a pointer to the assessment if found, nullptr if not found
        double required_onfinalGrade(double target);

        
        // Getters
        string get_Code();
        string get_Title();
        int get_count();
        double get_ReamainingHours();
        double get_currentGrade();
        Assessment* get_assessmentsAt(int i);
};

#endif
