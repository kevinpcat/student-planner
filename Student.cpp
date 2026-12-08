#include "Student.h"



student::student()
{
    name = "N/A";
    course = "N/A";
    studentID = "N/A";
    hours_Available_per_day = 0.0;
    AcademicYear = 0;
    //moduleCount = 0;
}

student::student(string ID, string n, string crs, float hours)
{
            studentID = ID;
            name = n;
            course = crs;
            hours_Available_per_day = hours;
            AcademicYear = 0;
           // moduleCount = 0;
}

student::~student() // Destructor to free memory allocated for modules
{
    for (size_t i = 0; i < moduleCount; i++)
    {
        delete modules[i]; // Free each module object
    }
    delete[] modules; // Free the array of module pointers
}



void student::edit_profile(string n, string crs, float hours)
{
    name = n;
    course = crs;
    hours_Available_per_day = hours;
}

// Function to increase the capacity of the modules array if needed
void student::grow() //grows the array of modules when the capacity is reached
{
        const size_t new_Capacity = moduleCapacity * 2; // Double the capacity
        Module** new_expand = new Module*[new_Capacity]; // Create a new array of pointers
        
        for (size_t i = 0; i < moduleCount; i++)
        {
            new_expand[i] = modules[i]; // Copy existing module pointers to the new array               
        }
        delete[] modules; // Free the old array
        modules = new_expand; // Point to the new array
        moduleCapacity = new_Capacity; // Update the capacity


}



// Function to add a module to the student's list of modules
bool student::add_module(Module* module)
{
    if (module == nullptr){ // Check if the module pointer is null
        return false;
    }
    
    for (size_t i = 0; i < moduleCount; i++){ // Check if the module already exists in the student's modules
        if (modules[i]->get_code() == module->get_code()){ // Compare module codes to determine if they are the same
                cerr << "Module already exists."<< endl;
                return false;
            }
        }
        if (moduleCount == moduleCapacity) // Check if the student has reached the maximum module capacity
        {
            grow(); // Increase the capacity of the modules array
        }   
        modules[moduleCount] = module;
        moduleCount++;
        return true;
    }
    


// Function to remove a module from the student's list of modules
bool student::remove_module(string Code)
{
    for (size_t i = 0; i < moduleCount; i++) // Loop through the student's modules to find the module with the specified code
    {
        if (modules[i]->get_code() == Code) // Check if the module code matches the specified code
        {
            delete modules[i]; // Free the memory allocated for the module
            for (size_t j = i; j < moduleCount - 1; j++)
            {
                modules[j] = modules[j + 1]; // Shift remaining modules left
            }
            modules[moduleCount - 1] = nullptr; // Set the last pointer to nullptr
            moduleCount--;
            return true;
        }
    }
    cerr << "Module not found." << endl;
    return false;
}


// Function to edit a module's title based on its code
bool student::edit_module(string Code, string newTitle)// Function to edit a module's title based on its code
{
    for (size_t i = 0; i < moduleCount; i++) // Loop through the student's modules to find the module with the specified code
    {
        if (modules[i]->get_code() == Code) // Check if the module code matches the specified code
        {
            modules[i]->edit_details(Code, newTitle, modules[i]->get_credits()); // Update the module's title using the Module class's edit_details function
            return true;
        }
    }
    cerr << "Module not found." << endl;
    return false;
}

/*double student::overall_Average()
{
    double totalGrade = 0.0;
    size_t gradedmodules = 0;
    for (size_t i = 0; i < moduleCount; i++){
        optional<double> moduleGrade = modules[i]->get_currentGrade(); // Assuming get_currentGrade returns an optional<double>
        if (moduleGrade.has_value()) {
            totalGrade += moduleGrade.value();
            gradedmodules++;
    }

    }
    if (gradedmodules > 0) {
        return totalGrade / gradedmodules;
    }
    return 0.0;
}*/
