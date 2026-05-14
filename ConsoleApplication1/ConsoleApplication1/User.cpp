#include "User.h"
#include <iostream>
void User::setCustomerId(int i)
{
	userid = i;
}

void User::setCustomerName(string n)
{
	name = n;
}

int User::getCustomerId()
{
	return userid;
}

string User::getName()
{
	return name;
}
