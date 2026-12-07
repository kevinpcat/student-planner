#include "Dates.h"
#include <ctime>

Dates::Dates(){
    day = 0;
    month = 0;
    year = 0;
    due_day = 0;
    due_month = 0;
    due_year = 0;

    set_current_date();
}

Dates::Dates(int dday, int dmonth, int dyear)
{
    day = 0;
    month = 0;
    year = 0;
    due_day = 0;
    due_month = 0;
    due_year = 0;

    set_due_date(dday, dmonth, dyear);
    set_current_date(); // todays date is set as the default date when the object is created
}

//setters
void Dates::set_current_date() // using the 'ctime' library to get the current date from the computer
{
    time_t now = time(nullptr);
    tm* local_time = localtime(&now);
    
    if (local_time != nullptr) {
        day = local_time->tm_mday;
        month = local_time->tm_mon + 1; // tm_mon is zero-based
        year = local_time->tm_year + 1900; // tm_year is years since 1900
    }
}



bool Dates::set_date(int d, int m, int y)
{
    if (is_valid_date(d, m, y)) {
        day = d;
        month = m;
        year = y;
        return true;
    }
    else {
        cerr << "INVALID ENTRY: Please enter a valid date." << endl;
        return false;
    }
    
}

bool Dates::set_due_date(int dday, int dmonth, int dyear)
{
    if (is_valid_date(dday, dmonth, dyear)) {
        due_day = dday;
        due_month = dmonth;
        due_year = dyear;
        return true;
    }
    else {
        cerr << "INVALID ENTRY: Please enter a valid due date." << endl;
        return false;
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

/*void Dates::printduedate(){

    cout << "It isdue on the " << day << "/" << month << "/" << year << "." << endl;
}
*/


//functions to check if the date entered is valid or not
bool Dates::is_valid_date(int day, int month, int year)
{
    if (year < 1 || month < 1 || month > 12 || day < 1 || day > days_in_month(month, year)) {
       // cerr << "INVALID ENTRY: Please enter a valid date." << endl;
        return false;
    }
    return true;
}

int Dates::days_in_month(int month, int year)
{
    int month_days[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (month < 1 || month > 12) {
        return 0;
    }
    if (month == 2 && is_leapyear(year)) {
        return 29;
    }
    else {
        return month_days[month - 1];
    }
    //return 0;
}

bool Dates::is_leapyear(int year) // check if the year is leap year, this will decide the number days in febuary month
{
    if ((year % 4 == 0 && year % 100 !=0)|| year % 400 == 0) {
        return true;

    }
    else{
    return false;
    }
}

int Dates::day_in_year(int year) // to calculate the day for the year
{
    if (is_leapyear(year)){
        return 366;
}
else {
    return 365;}
}





bool Dates::has_valid_due_date() // to check if the due date is valid or not
{
    if (is_valid_date(day, month, year) && is_valid_date(due_day, due_month, due_year)) {
        return true;
    }
    else {
        return false;
    }
}


// calculating the days remaining for the deadline
int Dates::day_remaining() // to calculate the days remaining for the deadline
{
    int current = total_days(day, month, year);
    int due = total_days(due_day, due_month, due_year);
    
    int day_remaining = due - current;
    
    return day_remaining;
}


int Dates::total_days(int d, int m, int y) // to calculate the total days between two dates
{
    int total_days = 0;
   

    for (int i = 1; i < y; i++){
        total_days += day_in_year(i);// add days in the years before the current year
    }


    for (int i = 1; i < m; i++) {
        total_days += days_in_month(i, y); // add days in the months between current month and due month
    }   

    total_days += d; // add days  

    return total_days;
}


ostream &operator<<(ostream &os, const Dates &date)
{
    os << date.day << "/" << date.month << "/" << date.year;
    os << date.due_day << "/" << date.due_month << "/" << date.due_year;
    return os;
    // TODO: insert return statement here
}

//void Dates::printcurrentdate(){
 //   cout << "It is the " << day << "/" << month << "/" << year << "." << endl;}
