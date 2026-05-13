#include "Order.h"
#include "Delivery.h"
#include "Payment.h"
#include "CardPayment.h"
#include "CashPayment.h"
#include "OrderItem.h"
#include "Resources.h"
Order::Order(int id, string date, string stat, User* u)
{
    orderId = id;
    orderDate = date;
    status = stat;
    user = u;
    payment = nullptr;
    delivery = nullptr;
}
Order::~Order()
{
    for (auto item : items)
        delete item;
    delete payment;
    delete delivery;
}
void Order::setPayment(Payment* p)
{
    payment = p;
}
void Order::setDelivery(Delivery* d)
{
    delivery = d;
}
int Order::getOrderId()
{
    return orderId;
}

string Order::getOrderDate()
{
    return orderDate;
}

string Order::getStatus()
{
    return status;
}

User* Order::getUser()
{
    return user;
}

void Order::addItem(Resources* resource, int quantity)
{
    if (quantity <= 0)
        throw invalid_argument("Quantity must be positive");
    if (quantity > resource->get_stock())
        throw runtime_error("Insufficient stock for: " + resource->get_name());
    OrderItem* item = new OrderItem();
    item->setProduct(resource);
    item->setquantity(quantity);
    item->setUnitPrice(resource->get_price());
    items.push_back(item);
}
void Order::restoreItem(Resources* resource, int quantity, double unitPrice)
{
    if (resource == nullptr || quantity <= 0)
        return;
    OrderItem* item = new OrderItem();
    item->restoreFromFile(resource, quantity, unitPrice);
    items.push_back(item);
}
Payment* Order::getPayment()
{
    return payment;
}
Delivery* Order::getDelivery()
{
    return delivery;
}
const vector<OrderItem*>& Order::getItems() const
{
    return items;
}
double Order::calculateSubtotal()
{
    double total = 0;
    for (OrderItem* item : items)
        total += item->calculateItemTotal();
    return total;
}

double Order::calculateFinalTotal()
{
    double total = calculateSubtotal();
    if (delivery != nullptr)
        total += delivery->getDeliveryFee();
    if (user != nullptr)
        total -= user->calculateDiscount(calculateSubtotal());
    return total;
}

void Order::printInvoice()
{
    cout << "INVOICE" << endl;
    cout << "Order ID:   " << orderId << endl;
    cout << "Date:       " << orderDate << endl;
    cout << "Status:     " << status << endl;
    if (user != nullptr) {
        cout << "Customer:   " << user->getName() << endl;
    }
    cout << "----- Items -----" << endl;
    for (OrderItem* item : items)
        item->displayItem();
    cout << "-----------------" << endl;
    double subtotal = calculateSubtotal();
    double discount = (user != nullptr) ? user->calculateDiscount(subtotal) : 0;
    double deliveryFee = (delivery != nullptr) ? delivery->getDeliveryFee() : 0;
    cout << "Subtotal:      " << subtotal << " EGP" << endl;
    cout << "Discount:      " << discount << " EGP" << endl;
    if (delivery != nullptr)
        cout << "Delivery:   " << delivery->getDeliveryFee() << " EGP" << endl;
    cout << "Total:      " << calculateFinalTotal() << " EGP" << endl;
    cout << "Payment:       ";
    if (payment != nullptr)
        payment->pay();
    else
        cout << "Not set" << endl;
    if (delivery != nullptr)
        delivery->displayDeliveryInfo();
    cout << "=============================" << endl;
}

