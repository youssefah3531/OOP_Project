#pragma once
#include "User.h"
class Student : public User
{
public:
	void displayInfo() override;
	double calculateDiscount(double amount) override;
};

