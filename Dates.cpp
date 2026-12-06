#include "Dates.h"

Dates::Dates(){
    day = 0;
    month = 0;
    year = 0;
    due_day = 0;
    due_month = 0;
    due_year = 0;
}

Dates::Dates(int d, int m, int y, int dday, int dmonth, int dyear)
{
    day = d;
    month = m;
    year = y;
    due_day = dday;
    due_month = dmonth;
    due_year = dyear;
}

//setters
bool Dates::set_Day(int a_day){
    if (a_day < 1 || a_day > 31){
        cerr << "INVALID ENTRY: Please enter a valid day." << endl;
        return false;
    }   
    else{
    day = a_day;
    return true;
    }
}


bool Dates::set_Month(int a_month){
    if (a_month < 1 || a_month > 12){
        cerr << "INVALID ENTRY: Please enter a valid month." << endl;
        return false;
    }   
    else{
    month = a_month;
    return true;
    }
}


bool Dates::set_Year(int a_year){
    if (a_year < 0){
        cerr << "INVALID ENTRY: Please enter a valid year." << endl;
        return false;
    }
    else{
        year = a_year;
        return true;
    }
}


bool Dates::set_Due_Year(int a_dyear){
    if (a_dyear < 0){
        cerr << "INVALID ENTRY: Please enter a valid year." << endl;
        return false;
    }   
    else{
        due_year = a_dyear;
        return true;
    }
}


bool Dates::set_Due_Day(int a_dday){
    if (a_dday < 1 || a_dday > 31){
        cerr << "INVALID ENTRY: Please enter a valid day." << endl;
        return false;
    }   
    else{
    due_day = a_dday;
    return true;
    }
}

bool Dates::set_Due_Month(int a_dmonth){
    if (a_dmonth < 1 || a_dmonth > 12){
        cerr << "INVALID ENTRY: Please enter a valid month." << endl;
        return false;
    }   
    else{
    due_month = a_dmonth;
    return true;
    }
}



// Getters
int Dates::getDay(){
    return day;
}


int Dates::getMonth(){
    return month;
}


int Dates::getYear(){
    return year;
}


int Dates::getDue_Day(){
    return due_day;
}


int Dates::getDue_Month(){
    return due_month;
}

int Dates::getDue_Year(){
    return due_year;
}


void Dates::printcurrentdate(){
    cout << "It is the " << day << "/" << month << "/" << year << "." << endl;
}

/*void Dates::printduedate(){

    cout << "It isdue on the " << day << "/" << month << "/" << year << "." << endl;
}
*/


bool Dates::is_leapyear(int year)
{
    if (year % 4 == 0 || year % 400 == 0 && year % 100 !=0) {
        return true;

    }
    else{
        cout << "This is not a leap year." << endl;
    return false;
    }
}

int Dates::days_in_month(int month, int year)
{
    int month_days[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (month == 2 && is_leapyear(year)) {
        return 29;
    }
    else {
        return month_days[month - 1];
    }
    return 0;
}

int Dates::day_remaining(int day, int month, int year, int dday, int dmonth, int dyear)
{
    int day_remaining, month_remaining, year_remaining;
    day_remaining = dday - day;
    month_remaining = dmonth - month;
    year_remaining = dyear - year;
    return day_remaining + (month_remaining * 30) + (year_remaining * 365);
}

ostream &operator<<(ostream &os, const Dates &date)
{
    os << date.day << "/" << date.month << "/" << date.year;
    return os;
    // TODO: insert return statement here
}
