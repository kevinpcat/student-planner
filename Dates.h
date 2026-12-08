#include <iostream>
using namespace std;
#ifndef DATES_H
#define DATES_H

class Dates
{   
    private:
        int day, month, year;
        int due_day,due_month,due_year;
    
        int total_days(int d, int m, int y); // to calculate the total days between two dates
        bool is_leapyear(int year);// for febuary month
        int days_in_month(int month, int year); // for months with 30 and 31 days
        int day_in_year(int year); // to calculate the day of the year
    
    public:
        
        Dates();
        Dates(int dday, int dmonth, int dyear);
        

        friend ostream& operator<<(ostream& os, const Dates& date);
        
        
        int day_remaining(); // to calculate the days remaining for the deadline
        bool is_valid_date(int day, int month, int year); // to check if the date entered is valid or not
       
       void set_current_date(); // to set the current date using the system date
        bool has_valid_due_date(); // to check if the due date is valid or not


        // Setters
       bool set_date(int d, int m, int y);
       bool set_due_date(int dday, int dmonth, int dyear);

        // Getters
        int getDay();
        int getMonth();
        int getYear();

        int getDue_Day() const;
        int getDue_Month() const;
        int getDue_Year() const;
        
};

#endif