#pragma once
#include <iostream>
#include "Resources.h"
#include "Order.h"
using namespace std;
class OrderItem
{
private:
	Resources* resources;
	int quantity;
	double unitPriceAtPurchase;
public:
	void setProduct(Resources* p);
	void setquantity(int q);
	void setUnitPrice(double price);
	int calculateItemTotal();
	void displayItem();
};

