#include "Assessment.h"

Assessment::Assessment()
{
    assessment_name = "N/A";
    assessment_type = "N/A";
    weight = 0.0;
    estimated_hours = 0;
    completed_hours = 0;
    mark = 0.0;
    completed = false;
    
}

Assessment::Assessment(string n,string t, double w, double est_hour, Dates deadline)
{
    assessment_name = n;
    assessment_type = t;
    weight = w;
    estimated_hours = est_hour;
    completed_hours = 0;
    completed = false;
    mark = 0.0;
    dueDate = deadline;
}

void Assessment::setMark(double assessment_mark)
{
    mark = assessment_mark;
}

void Assessment::logHours(double hours)
{
    if (hours > 0){
        completed_hours = completed_hours + hours;
    }
    else{
        cerr << "Invalid study hours." << endl;
    }
}


double Assessment::get_remaining_hours()
{
    double remaining = estimated_hours - completed_hours;
    if (remaining < 0){
        return 0;
    }
    return remaining;
}

int Assessment::get_Daysleft()
{
    return dueDate.day_remaining();
}

int Assessment::get_Hours_per_day_needed()
{
    int days_left = get_Daysleft();
    if (days_left <= 0){
        return 0;
    }
    else
    {
        return get_remaining_hours();
    }

}

int Assessment::get_Priority_score()
{
    int days_left = get_Daysleft();
    if (days_left <= 0){
        return 0;
    }
    else 
    {
        weight = ((weight)*(get_remaining_hours()))/days_left;
        return weight;
    }

}
string Assessment::get_Name()
{
    return assessment_name;
}

string Assessment::get_type(){
    return assessment_type;
}

double Assessment::get_Weight()
{
    return weight;
}

double Assessment::get_Mark()
{
    return mark;
}

bool Assessment::get_completed()
{
    return completed;
}

Dates Assessment::get_deadline()
{
    return Dates();
}

double Assessment::get_estimatedHours()
{
    return estimated_hours;
}

double Assessment::get_hoursDone()
{
    return completed_hours;
}
