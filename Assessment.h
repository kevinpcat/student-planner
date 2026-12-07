#include "Dates.h"
#ifndef ASSESSMENT_H
#define ASSESSMENT_H

class Assessment 
{
private:
    string assessment_name,assessment_type;
    double weight, mark;
    Dates dueDate; // date is a user-defined class type
 
    bool completed;
    double estimated_hours,completed_hours;
    double remaining_hours;
    
public:
    Assessment();
    Assessment(string n,string t, double w, double estimatedHours, Dates deadline);
    void setMark(double assessment_mark);
    void logHours(double hours);

    // Setters
    //double set_RemainingHours();
    void set_assessment_name(string a_name){assessment_name = a_name;}
    void set_assessment_type(string a_type){assessment_type = a_type;}
    void set_weighting(double weighs){weight = weighs;}
    void set_mark(double assessment_mark){mark = assessment_mark;}
    void set_estimated_hours(int e_hours){estimated_hours = e_hours;}
    void set_completed_hours(int c_hours){completed_hours = c_hours;}
    
    void set_complete(bool status){completed = status;}

    // Getters
    //double get_RemainingHours();
    int get_Daysleft();
    int get_Hours_per_day_needed();
    int get_Priority_score(Dates today);
    double get_remaining_hours();
    string get_Name();
    string get_type();
    double get_Weight();
    double get_Mark();
    bool get_completed();
    Dates get_deadline();
    double get_estimatedHours();
    double get_hoursDone();

};

#endif
