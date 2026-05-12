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
