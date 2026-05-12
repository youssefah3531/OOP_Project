#include "BookStoreMedia.h"
#include <fstream>
BookStoreMedia::BookStoreMedia()
{
}

BookStoreMedia::BookStoreMedia(int id, string n, int p, int s, string a, string t):Resources(id,n,p,s)
{
	author = a;
	type = t;
}

void BookStoreMedia::add_product()
{
	cout << "Enter the Resource ID" << endl;
	cin >> resourcesID;
	cout << "Enter the name of the book" << endl;
	cin >> name;
	cout << "Enter the Price" << endl;
	int p;
	cin >> p;
	if (p < 0) throw invalid_argument("Price cannot be negative");
	price = p;
	int q;
	cout << "Enter the quantity of this Item" << endl;
	cin >> q;
	if (q < 0) throw invalid_argument("Quantity cannot be negative");
	stock = q;
	cout << "Enter the author name" << endl;
	cin >> author;
	cout << "Enter the type of the book" << endl;
	cin >> type;
}

void BookStoreMedia::display()
{
	cout << "----------------------" << endl;
	cout << "Type: Book" << endl;
	cout << "Id: " << resourcesID << endl;
	cout << "Name: " << name << endl;
	cout << "Price: " << price << endl;
	cout << "Stock: " << stock << endl;
	cout << "Author: " << author << endl;
	cout << "Type: " << type << endl;
	cout << "----------------------" << endl;
}

void BookStoreMedia::save(std::ofstream& out)
{
	out << "BookStoreMedia" << endl;
	out << resourcesID << endl;
	out << name << endl;
	out << price << endl;
	out << stock << endl;
	out << author << endl;
	out << type << endl;
}
