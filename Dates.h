#include <iostream>
using namespace std;
#ifndef DATES_H
#define DATES_H

class Dates
{
    private:
        int day, month, year;
        int due_day,due_month,due_year;

    public:
        
        Dates();
        Dates(int d, int m, int y, int dday, int dmonth, int dyear);
        void printcurrentdate();
        friend ostream& operator<<(ostream& os, const Dates& date);
        bool is_leapyear(int year);// for febuary month
        int days_in_month(int month, int year); // for months with 30 and 31 days
        int day_remaining(int day, int month, int year, int dday, int dmonth, int dyear); // to calculate the days remaining for the deadline
        
        // Setters
        bool set_Day(int a_day);
        bool set_Month(int a_month);
        bool set_Year(int a_year);
        bool set_Due_Day(int a_dday);
        bool set_Due_Month(int a_dmonth);
        bool set_Due_Year(int a_dyear);

        // Getters
        int getDay();
        int getMonth();
        int getYear();
        int getDue_Day();
        int getDue_Month();
        int getDue_Year();
        
};

#endif