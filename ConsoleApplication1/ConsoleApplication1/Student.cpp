#include "Student.h"
#include <iostream>
#include <string>
using namespace std;

void Student::displayInfo()
{
    cout << "Student:" << endl;
    cout << "  ID: " << getCustomerId() << endl;
    cout << "  Name: " << getName() << endl;
}

double Student::calculateDiscount(double amount)
{
    return amount ;
}