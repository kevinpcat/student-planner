#ifndef ASSESSMENT_H
#define ASSESSMENT_H

#include <string>
#include <optional>
#include "Dates.h"
#ifndef ASSESSMENT_H
#define ASSESSMENT_H

using namespace std;

enum AssessmentType
{
    Class_Assessment,
    Project,
    Exam,
    Homework,
    Presentation, 
    Other
};

class Assessment
{
private:
    string name, description;
    AssessmentType type;

    double weight, estimated_hours, hours_done, mark;

    bool submitted;

    Dates deadline;
public:

    // Constructor
    Assessment(const string& n, AssessmentType t, const string& d, double w, const Dates& dd, double eh);

    // Setters
    bool set_mark(double m);
    bool log_hours(double logged_hours);

    // Getters
    const string& get_name(){return name;}
    const string& get_description(){return description;}
    AssessmentType get_type(){return type;}
    const Dates& get_deadline(){return deadline;}

    double get_weight(){return weight;}
    double get_estimated_hours(){return estimated_hours;}
    double get_hour_done(){return hours_done;}

    optional<double> getMark(){return mark;}

    bool get_submitted(){return submitted;}
    bool is_outstanding(){return !submitted;}
    // Other functions
    void submit();

    double remaining_hours() const;
    double contribution() const;

    int remaining_days(const Dates& today);
    double priority(const Dates& today);
};

#endif