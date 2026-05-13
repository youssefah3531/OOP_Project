#pragma once
#include <iostream>
#include<string>
using namespace std;
class Resources
{
protected:
	int resourcesID;
	string name;
	int price;
	int stock;
public:
	Resources();
	Resources(int rid, string n, int p, int s);
	virtual void add_product() = 0;
	virtual void display() = 0;
	void set_id(int id);
	void set_name(string n);
	void set_price(int p);
	void set_stock(int q);
	void set_new_quantity(int q);
	int get_id();
	int get_price();
	int get_stock();
	string get_name();
	virtual void save(std::ofstream& out) = 0;
};
