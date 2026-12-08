#ifndef MODULE_H
#define MODULE_H

using namespace std;
#include <iostream>
#include <string>
#include "Assessment.h"
#ifndef MODULE_H
#define MODULE_H

enum class TargetStatus{
    InvalidTarget,
    Secured,
    NoRemaining,
    Impossible,
    Required
};

struct RequiredGrade{
    TargetStatus status;
    double ungraded_weight;
    double unassigned_weight;
    optional<double> mark;
};

struct GradeProjection
{
    double earned_points;
    double graded_weight;
    optional<double> current_grade;
};

class Module{
private:
    // declaring variables
    string code,title;
    int credits;
    Assessment** assessments;
    size_t count,capacity; // how many assessments there are: how many assessments can fit before the array grows

    // Helper functions
    void grow(); // makes assessment array bigger
    void edit_details(const string& c, const string& t, int cr);
    // changes module information

    friend class Student; //allows student class to access module's private data

public:
   
    Module(const string& code, const string& title, int credits); // Parameterised constructor
    ~Module(); // Constructor 
    Module(); // Destructor

    // Getters
    const string& get_code(){return code;}
    const string& get_title(){return title;}
    int get_credits(){return credits;}
    size_t get_count(){return count;} // number of modules itself
    const Assessment* assessment_at(size_t index) const; 
    // gets an assessment at position, e.g. assessmentAt(0) returns the first assessment

    // Assessment management
    bool add_assessment(Assessment* assessment, string& error);
    bool remove_assessment(size_t index);
    bool edit_assessment(size_t index, Assessment updated);

    // Updating assessments
    bool record_mark(size_t index, double mark);
    bool log_hours(size_t index, double hours);
    bool submit_assessment(size_t index);

    // Grade calculations
    double graded_weight() const;
    double earned_points() const;
    double remaining_weight() const;
    double remaining_hours() const; 

    optional<double> current_grade() const; // optional<double> instead of double because a mark might not be there yet.

    RequiredGrade required_grade(double target) const;
    optional<RequiredGrade> required_exam_mark(size_t examIndex, double target, double otherUngradedAverage) const;

    // Disables copying
    Module(const Module&) = delete;
    Module& operator=(const Module&) = delete;
    Module(Module&&) = delete;
    Module& operator=(Module&&) = delete;
};
#endif
