#include "OrderItem.h"
#include "Resources.h"
void OrderItem::setProduct(Resources* p)
{
	resources = p;
}

void OrderItem::setquantity(int q)
{
	if (resources != nullptr) {
		int currentQty = resources->get_stock();
		resources->set_stock(currentQty - q);
		quantity = q;
	}
	else {
		quantity = 0;
	}
}

void OrderItem::setUnitPrice(double price)
{
	unitPriceAtPurchase = price;
}

int OrderItem::getResourceId()
{
	return resources != nullptr ? resources->get_id() : -1;
}

int OrderItem::getQuantity()
{
	return quantity;
}

int OrderItem::getUnitPriceAtPurchase()
{
	return unitPriceAtPurchase;
}

void OrderItem::restoreFromFile(Resources* p, int quantity, double unitPrice)
{
	resources = p;
	this-> quantity = quantity;
	unitPriceAtPurchase = unitPrice;
}

int OrderItem::calculateItemTotal()
{
	return quantity * unitPriceAtPurchase;
}

void OrderItem::displayItem()
{
	if (resources != nullptr)
		cout << "  - " << resources->get_name()
		<< " | Quantity: " << quantity
		<< " | Unit Price: " << unitPriceAtPurchase << " EGP"
		<< " | Total: " << calculateItemTotal() << " EGP" << endl;
}
