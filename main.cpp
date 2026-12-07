#include <chrono>
#include <iostream>
#include <string>
#include "Dates.cpp"
using namespace std;

int main(){
 
    Dates assessment;

    assessment.set_date(7, 12, 2026);

    assessment.set_due_date(31, 2, 2026);

    assessment.set_due_date(20, 12, 2026);

    cout << "Current date: " << assessment << endl;

    cout << "Due date: "
         << assessment.getDue_Day() << "/"
         << assessment.getDue_Month() << "/"
         << assessment.getDue_Year() << endl;



    return 0;
}