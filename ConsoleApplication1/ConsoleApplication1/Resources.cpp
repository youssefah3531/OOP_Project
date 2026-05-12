#include "Resources.h"

Resources::Resources()
{
}

Resources::Resources(int rid, string n, int p, int s)
{
	resourcesID = rid;
	name = n;
	price = p;
	stock = s;
}

void Resources::set_id(int id)
{
	resourcesID = id;
}

void Resources::set_name(string n)
{
	name = n;
}

void Resources::set_price(int p)
{
	price = p;
}

void Resources::set_stock(int q)
{
	if (q < 0)
		throw invalid_argument("Quantity cannot be negative");
	stock = q;
}

void Resources::set_new_quantity(int q)
{
	if (q <= 0)
		throw invalid_argument("Quantity must be positive");
	if (q > stock)
		throw runtime_error("Not enough stock");
	stock-= q;
}

int Resources::get_id()
{
	return resourcesID;
}

int Resources::get_price()
{
	return price;
}

int Resources::get_stock()
{
	return stock;
}

string Resources::get_name()
{
	return name;
}
