#include "Assessment.h"

Assessment::Assessment()
{
    name = "N/s";
    weight = 0.0;
    estimatedHours = 0.0;
    mark = 0.0;
    
}

Assessment::Assessment(string n, double w, double est_hour, Dates deadline)
{
    name = n;
    weight = w;
    estimatedHours = est_hour;
    mark = 0.0;
}

void Assessment::setMark(double mark)
{
    
}

void Assessment::logHours(double hours)
{
}

double Assessment::set_RemainingHours()
{
    return 0.0;
}

double Assessment::get_RemainingHours()
{
    return 0.0;
}

int Assessment::get_Daysleft(Dates today)
{
    return 0;
}

int Assessment::get_Hours_per_day_needed(Dates today)
{
    return 0;
}

int Assessment::get_Priority_score(Dates today)
{
    return 0;
}

double Assessment::get_contribution()
{
    return 0.0;
}

string Assessment::get_Name()
{
    return string();
}

double Assessment::get_Weight()
{
    return 0.0;
}

double Assessment::get_Mark()
{
    return 0.0;
}

double Assessment::get_completed()
{
    return 0.0;
}

Dates Assessment::get_deadline()
{
    return Dates();
}

double Assessment::get_estimatedHours()
{
    return 0.0;
}

double Assessment::get_hoursDone()
{
    return 0.0;
}
