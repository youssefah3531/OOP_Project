#pragma once
#include "User.h"
class Staff : public User
{
private:
	double discountRate;
public:
	void setDiscountRate(double newRate);
	double getDiscountRate();
	void displayInfo() override;
	double calculateDiscount(double amount) override;
};

