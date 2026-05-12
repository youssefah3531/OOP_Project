#include "Staff.h"
#include <iostream>
#include <string>
using namespace std;
void Staff::setDiscountRate(double newRate)
{
    discountRate = newRate;
}

double Staff::getDiscountRate()
{
    return discountRate;
}

void Staff::displayInfo()
{
    cout << "Premium Customer:" << endl;
    cout << "  ID: " << getCustomerId() << endl;
    cout << "  Name: " << getName() << endl;
    cout << "  Discount Rate: " << (discountRate * 100) << "%" << endl;
}

double Staff::calculateDiscount(double amount)
{
    return amount * discountRate;
}