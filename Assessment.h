#ifndef ASSESSMENT_H
#define ASSESSMENT_H

#include <string>
#include <optional>
#include "Dates.h"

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

    double weight, estimated_hours;
    double hours_done = 0.0;
    optional<double> mark;

    bool submitted = false;

    Dates deadline;
public:

    // Constructor
    Assessment(const string& n, AssessmentType t, const string& d, double w, const Dates& dd, double eh);

    // Setters
    bool set_mark(double m);
    bool log_hours(double logged_hours);

    // Getters
    const string& get_name() const {return name;}
    const string& get_description() const {return description;}
    AssessmentType get_type() const {return type;}
    const Dates& get_deadline() const {return deadline;}

    double get_weight() const {return weight;}
    double get_estimated_hours() const {return estimated_hours;}
    double get_hour_done() const {return hours_done;}

    optional<double> getMark() const {return mark;}

    bool get_submitted() const {return submitted;}
    bool is_outstanding() const {return !submitted;}
    // Other functions
    void submit();

    double remaining_hours() const;
    double contribution() const;

    int remaining_days(const Dates& today);
    double priority(const Dates& today);
};

#endif