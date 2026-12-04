#include "Module.h"

void Module::grow()
{
    capacity *= 2;
    Assessment* newAssessments = new Assessment[capacity];
    for (int i = 0; i < count; i++)
    {
        newAssessments[i] = assessments[i];
    }
    delete[] assessments;
    assessments = newAssessments;
}

Module::Module(string Code, string title)
{
    this->Code = Code;
    this->title = title;
    this->count = 0;
    this->capacity = 2;
    this->assessments = new Assessment[capacity];
}

Module::~Module()
{
    this->count = 0;
    this->capacity = 0;
    delete[] assessments;
    assessments = nullptr;
}

bool Module::add_Assessment(Assessment *)
{
    if (count >= capacity)
    {
        grow();
    }
    else
    {
        assessments[count] = *assessments;
        count++;
        return true;
    }
    return false;
}
