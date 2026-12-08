#include "Assessment.h"
// Constructor
Assessment::Assessment(const string& n, AssessmentType t, const string& d, double w, const Dates& dd, double eh){
    name = n;
    type = t;
    description = d;
    weight = w;
    deadline = dd;
    estimated_hours = eh;
}

bool Assessment::set_mark(double m)
{
    mark = m;
    return true;
}

bool Assessment::log_hours(double logged_hours)
{
    return false;
}
void Assessment::submit()
{
    submitted = true;
}

double Assessment::remaining_hours() const
{
    int remaining_hours = estimated_hours - hours_done;
    return remaining_hours;
}

double Assessment::contribution() const
{
    if (mark < 0)
    {
        return 0;
    }
    double contribution = (mark * weight) / 100.0;
    return contribution;
}


int Assessment::remaining_days(const Dates &today)
{
    return deadline.day_remaining();
}

double Assessment::priority(const Dates &today)
{
    int days = remaining_days(today);

    if (days <= 0){
        return remaining_hours() * weight; 
    }
    return ((remaining_hours()*weight)/days);

}
