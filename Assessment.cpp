#include "Assessment.h"
#include <algorithm>
#include <cmath>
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
    if (!std::isfinite(m) || m < 0.0 || m > 100.0)
    {
        return false;
    }
    mark = m;
    return true;
}

bool Assessment::log_hours(double logged_hours)
{
    if (submitted || !std::isfinite(logged_hours) || logged_hours < 0.0 ||
        !std::isfinite(hours_done + logged_hours))
    {
        return false;
    }
    hours_done += logged_hours;
    return true;
}
void Assessment::submit()
{
    submitted = true;
}

double Assessment::remaining_hours() const
{
    return submitted ? 0.0 : std::max(0.0, estimated_hours - hours_done);
}

double Assessment::contribution() const
{
    if (!mark.has_value())
    {
        return 0;
    }
    double contribution = (*mark * weight) / 100.0;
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
