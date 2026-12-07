#include <chrono>
#include <iostream>
#include <string>
#include "Dates.h"
using namespace std;



int main(){
 
    Dates assessment;
    int day, month, year;

    cout << "Enter the due date: ";
    cin >> day;
    cout << "Enter the due month: ";
    cin >> month;
    cout << "Enter the due year: ";
    cin >> year;
   
    


    if(assessment.set_due_date(day, month, year)){
        cout << "Due date: "<< assessment.getDue_Day() << "/"
             << assessment.getDue_Month() << "/"
             << assessment.getDue_Year() << endl;

        cout << "Days remaining for the deadline: " << assessment.day_remaining() << endl;
    }
    return 0;
}