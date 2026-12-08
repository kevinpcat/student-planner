#include "Module.h"

void Module::grow()
{
    const size_t new_capacity = capacity * 2;
    Assessment** new_assessments = new Assessment*[new_capacity]; // creates a new array of pointers
    for (size_t i = 0; i < count; i++){
        new_assessments[i] = assessments[i];
    }
    delete[] assessments;
    assessments = new_assessments;
    capacity = new_capacity;
} /*this runs when add assessment runs and the array is full, 
    creates a bigger array and copies old pointers into new array*/

void Module::edit_details(const string &c, const string &t, int cr)
{
    code = c;
    title = t;
    credits = cr;
} // edits current details

Module::Module(const string &c, const string &t, int cr)
    : assessments(new Assessment*[2]), count(0), capacity(2)
{
    code = c;
    title = t;
    credits = cr;
} // details given

Module::Module()
{
    code = "N/A";
    title = "N/A";
    credits = 0;

    capacity = 2;
    count = 0;
    assessments = new Assessment*[capacity];

} // default constructor

Module::~Module()
{
    for (size_t i = 0; i < count; i++){
        delete assessments[i]; // destroys each individual assessment object
    }
    delete[] assessments; // deletes the assessment array holding the pointers
} //

const Assessment *Module::assessment_at(size_t index) const
{
    if (index >= count){
        return nullptr;
    }
    return assessments[index];
} // gets assessment at position

bool Module::add_assessment(Assessment *assessment, string &error)
{
    if(assessment == nullptr){ //checks for assessment
        error = "Assessment not available.";
        return false;
    }
    if (count == capacity){ // makes array bigger if full
        grow();
    }
    assessments[count] = assessment; // stores assessment
    count++; // moves onto next space

    return true;
}

bool Module::remove_assessment(size_t index)
{
    if(index >= count){ 
        return false;
    }
    delete assessments[index];
    for (size_t i = index; i < count - 1; i++){
        assessments[i] = assessments[i + 1]; // copies first assessment to the next one
    } 
    count--; // moves onto space before

    return true;
} // removes assessment from array

bool Module::edit_assessment(size_t index, Assessment updated)
{
    if (index >= count)
    {
        return false;
    }
    *assessments[index] = updated;

    return true;
} 

bool Module::record_mark(size_t index, double mark)
{
    if (index >= count)
    {
        return false;
    }
    return assessments[index]->set_mark(mark); // gives grade to specific assessment
}

bool Module::log_hours(size_t index, double hours)
{
    if (index >= count)
    {
        return false;
    }
    return assessments[index]->log_hours(hours); // logs hours to specific assessment
}
bool Module::submit_assessment(size_t index)
{
    if (index >= count)
    {
        return false;
    }
    assessments[index]->submit(); // submits specific assessment
    return true;
}

double Module::graded_weight() const
{
    {
    double total = 0;

    for (size_t i = 0; i < count; i++)
    {
        if (assessments[i]->getMark().has_value())
        {
            total += assessments[i]->get_weight();
        }
    }

    return total;
}
}

double Module::earned_points() const
{
    double total = 0;

    for (size_t i = 0; i < count; i++)
    {
        total += assessments[i]->contribution();
    }
    return total;
}

double Module::remaining_weight() const
{
    double g_weight = 100 - graded_weight();
    return g_weight;
}

double Module::remaining_hours() const
{
    double total = 0;
    for (size_t i = 0; i < count; i++)
    {
        total += assessments[i]->remaining_hours();
    }
    return total;
}

optional<double> Module::current_grade() const
{
    if (graded_weight() == 0)
    {
        return {};
    }
    double c_grade = (earned_points() / graded_weight()) * 100;
    return c_grade;
}

RequiredGrade Module::required_grade(double target) const
{
    RequiredGrade result;

    result.status = TargetStatus::Required;
    result.ungraded_weight = remaining_weight();
    result.unassigned_weight = 0;
    result.mark = target;

    return result;
} /* users target, ungraded weight is how much left of module to be grade,
 and result mark is how much uneed to get*/

optional<RequiredGrade> Module::required_exam_mark(size_t examIndex, double target, double otherUngradedAverage) const
{
    if (examIndex >= count)
    {
        return nullopt;
    }

    return required_grade(target);
}
