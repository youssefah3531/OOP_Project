#pragma once
#include <iostream>
#include "Resources.h"
#include "LabHardware.h"
#include "BookStoreMedia.h"
#include "CafeteriaPerishables.h"
using namespace std;
class User
{
private:
	int userid;
	string name;
public:
	void setCustomerId(int i);
	void setCustomerName(string n);
	int getCustomerId();
	string getName();
	virtual ~User() = default;
	virtual void displayInfo() = 0;
	virtual double calculateDiscount(double amount) = 0;
};

