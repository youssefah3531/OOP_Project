#pragma once
#include "Resources.h"
#include <string>
#include <iostream>
class Resources;
class LabHardware :public Resources
{
private:
	int warranty;
public:
	LabHardware();
	LabHardware(int id, string n, int p,int s, int w);
	void add_product() override;
	void display() override;
	void save(std::ofstream& out)override;
};

