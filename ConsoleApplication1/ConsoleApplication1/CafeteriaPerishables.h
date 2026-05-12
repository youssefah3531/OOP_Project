#pragma once
#include "Resources.h"
#include <string>
#include<iostream>
using namespace std;
class CafeteriaPerishables :public Resources
{
private:
	string expirydate;
	int calories;
public:
	CafeteriaPerishables();
	CafeteriaPerishables(int id, string n, int p, int s, string e, int c);
	void add_product()override;
	void display()override;
	void save(std::ofstream& out)override;

};

