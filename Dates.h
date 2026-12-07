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
<<<<<<< Updated upstream
        int day_remaining(int day, int month, int year, int dday, int dmonth, int dyear); // to calculate the days remaining for the deadline
        bool is_valid_date(int day, int month, int year); // to check if the date entered is valid or not
       
       
       
=======
        int day_remaining(); // to calculate the days remaining for the deadline
        
>>>>>>> Stashed changes
        // Setters
       bool set_date(int d, int m, int y);
       bool set_due_date(int dday, int dmonth, int dyear);

       /*
       So this was the original code that was commented out. I have replaced it with the new set_date and set_due_date functions.
       if the user enters an invalid date, the function will return false and print an error message. If the date is valid, it will set the date and return true.
       then i will use the set_date and set_due_date functions in the Assessment class to set the dates for the assessments.
       also i will use the getDue_Day, getDue_Month, getDue_Year functions to get the due date of the assessment and print it in the main.cpp file.
       */
       
       
       
        /* bool set_Day(int a_day);
        bool set_Month(int a_month);
        bool set_Year(int a_year);

        bool set_Due_Day(int a_dday);
        bool set_Due_Month(int a_dmonth);
        bool set_Due_Year(int a_dyear);
        */
        // Getters
        int getDay();
        int getMonth();
        int getYear();

        int getDue_Day();
        int getDue_Month();
        int getDue_Year();
        
};

#endif