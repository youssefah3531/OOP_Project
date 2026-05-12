#include "CafeteriaPerishables.h"
#include <fstream>
CafeteriaPerishables::CafeteriaPerishables()
{
}

CafeteriaPerishables::CafeteriaPerishables(int id, string n, int p, int s, string e, int c):Resources(id,n,p,s)
{
	expirydate = e;
	calories = c;
}

void CafeteriaPerishables::add_product()
{
	cout << "Enter the Resources ID" << endl;
	cin >> resourcesID;
	cout << "Enter the Product name" << endl;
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
	cout << "Enter the expiry date"<<endl;
	cin >> expirydate;
	cout << "Enter the product calories" << endl;
	cin >> calories;
}

void CafeteriaPerishables::display()
{
	cout << "----------------------" << endl;
	cout << "Type: CafeteriaPerishables" << endl;
	cout << "Id: " << resourcesID << endl;
	cout << "Product " << name << endl;
	cout << "Price: " << price << endl;
	cout << "Stock: " << stock << endl;
	cout << "Expiry date: " << expirydate << endl;
	cout << "Calories: " << calories << endl;
	cout << "----------------------" << endl;
}
void CafeteriaPerishables::save(std::ofstream& out)
{
	out << "CafeteriaPerishables" << endl;
	out << resourcesID << endl;
	out << name << endl;
	out << price << endl;
	out << stock << endl;
	out << expirydate << endl;
	out << calories << endl;
}
