#ifndef FILEMANAGER_H
#define FILEMANAGER_H
#include <string>
#include <fstream>
#include "Student.h"
using namespace std;

class FileManager
{
    public:
        static bool save_Student_To_File(const student& s, const string& filename);
        static bool load_Student_From_File(student& s, const string& filename);
};


#endif 