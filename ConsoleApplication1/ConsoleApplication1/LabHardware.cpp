#include "LabHardware.h"
#include <iostream>
#include <fstream>
using namespace std;
LabHardware::LabHardware()
{
}

LabHardware::LabHardware(int id, string n, int p, int s, int w) :Resources(id, n, p, s)
{
	warranty = w;
}

void LabHardware::add_product()
{
	cout << "Enter the Resources ID" << endl;
	cin >> resourcesID;
	cout << "Enter the brand name of the labtop" << endl;
	cin >> name;
	int p;
	cout << "Enter the Price" << endl;
	cin >> p;
	if (p < 0) throw invalid_argument("Price cannot be negative");
	price = p;
	int q;
	cout << "Enter the quantity of this Item" << endl;
	cin >> q;
	if (q < 0) throw invalid_argument("Quantity cannot be negative");
	stock = q;
	cout << "Enter the warranty period" << endl;
	cin >> warranty;
}

void LabHardware::display()
{
	cout << "----------------------" << endl;
	cout << "Type: Labtops" << endl;
	cout << "Id: " << resourcesID << endl;
	cout << "brand: " << name << endl;
	cout << "Price: " << price << endl;
	cout << "Stock: " << stock << endl;
	cout << "warranty: " << warranty << endl;
	cout << "----------------------" << endl;
}
void LabHardware::save(std::ofstream& out)
{
	out << "LabHardware" << endl;
	out << resourcesID << endl;
	out << name << endl;
	out << price << endl;
	out << stock << endl;
	out << warranty << endl;
}

