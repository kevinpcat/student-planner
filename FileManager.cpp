#include "FileManager.h"

bool FileManager::save_Student_To_File(const student &s, const string &filename)
{
   ofstream output(filename);
   if (!output){
    return false;
   }

   output << s.get_studentID()<< endl;
   output << s.get_name() << endl;
   output << s.get_course() << endl;
   output << s.get_hours_Available_per_day() << endl;

   output.close();
   return !output.fail();
}


bool FileManager::load_Student_From_File(student &s, const string &filename)
{
    ifstream input(filename);
    string id, name, course;
    float hours = 0.0f;

    if (!getline(input, id)|| !getline(input, name) || !getline(input, course) || !(input >> hours)) {
        return false;

    }

    if (id.empty()||id != s.get_studentID() || name.empty() || course.empty() || !(hours >= 0.0f && hours <= 24.0f)){
        return false;
    }

    s.edit_profile(name, course, hours);
    return true;
}

