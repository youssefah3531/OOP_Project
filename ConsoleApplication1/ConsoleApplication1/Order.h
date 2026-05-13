#pragma once
#include <iostream>
#include <vector>
#include <string>
#include "Resources.h"
#include "User.h"
#include "Payment.h"
#include "Delivery.h"
#include "OrderItem.h"
using namespace std;
class User;
class Payment;
class Delivery;
class OrderItem;
class Resources;
class Order
{
private:
    int orderId;
    string orderDate;
    string status;
    User* user;
    Payment* payment;
    Delivery* delivery;
    vector<OrderItem*> items;
public:
    Order(int id, string date, string status, User* u);
    ~Order();
    void setPayment(Payment* p);
    void setDelivery(Delivery* d);
    int getOrderId();
    string getOrderDate();
    string getStatus();
    User* getUser();
    void addItem(Resources* resource, int quantity);
    void restoreItem(Resources* resource, int quantity, double unitPrice);
    Payment* getPayment();
    Delivery* getDelivery();
    const vector<OrderItem*>& getItems() const;
    double calculateSubtotal();
    double calculateFinalTotal();
    void printInvoice();
};

