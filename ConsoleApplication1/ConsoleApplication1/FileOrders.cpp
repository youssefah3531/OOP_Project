#include "FileOrders.h"
#include "Resources.h"
#include "User.h"
#include <fstream>
#include "CardPayment.h"
#include "CashPayment.h"

static void trimCarriageReturn(string& s)
{
    if (!s.empty() && s.back() == '\r')
        s.pop_back();
}

static bool tryParseInt(const string& s, int& out)
{
    try
    {
        size_t idx = 0;
        int value = stoi(s, &idx);
        if (idx != s.size())
            return false;
        out = value;
        return true;
    }
    catch (...)
    {
        return false;
    }
}

static bool tryParseDouble(const string& s, double& out)
{
    try
    {
        size_t idx = 0;
        double value = stod(s, &idx);
        if (idx != s.size())
            return false;
        out = value;
        return true;
    }
    catch (...)
    {
        return false;
    }
}

static User* findUserById(int id, const vector<User*>& users)
{
    if (id < 0)
        return nullptr;
    for (User* u : users)
    {
        if (u != nullptr && u->getCustomerId() == id)
            return u;
    }
    return nullptr;
}

static Resources* findResourceById(int id, const vector<Resources*>& resources)
{
    for (Resources* r : resources)
    {
        if (r != nullptr && r->get_id() == id)
            return r;
    }
    return nullptr;
}

void FileOrders::saveOrders(const std::vector<Order*>& orders)
{
    ofstream out("Orders.txt");
    if (!out)
        return;

    for (Order* ord : orders)
    {
        if (ord == nullptr)
            continue;

        out << "BEGIN_ORDER\n";
        out << ord->getOrderId() << "\n";
        out << ord->getOrderDate() << "\n";
        out << ord->getStatus() << "\n";

        int uid = ord->getUser() != nullptr ? ord->getUser()->getCustomerId() : -1;
        out << uid << "\n";

        Delivery* d = ord->getDelivery();
        if (d != nullptr)
        {
            out << "1\n";
            out << d->getDeliveryId() << "\n";
            out << d->getAddress() << "\n";
            out << d->getDeliveryFee() << "\n";
            out << d->getDriverName() << "\n";
        }
        else
        {
            out << "0\n";
        }

        Payment* pay = ord->getPayment();
        if (auto* cp = dynamic_cast<CardPayment*>(pay))
        {
            out << "Card\n";
            out << cp->getCardNumber() << "\n";  
        }
        else if (dynamic_cast<CashPayment*>(pay) != nullptr)
        {
            out << "Cash\n";
        }
        else
        {
            out << "None\n";
        }

        const vector<OrderItem*>& items = ord->getItems();
        out << static_cast<int>(items.size()) << "\n";
        for (OrderItem* it : items)
        {
            if (it == nullptr)
                continue;
            out << it->getResourceId() << "\n";
            out << it->getQuantity() << "\n";
            out << it->getUnitPriceAtPurchase() << "\n";
        }
        out << "END_ORDER\n";
    }
    out.close();
}

void FileOrders::loadOrders(std::vector<Order*>& orders, const std::vector<User*>& users, const std::vector<Resources*>& resources)
{
    for (Order* o : orders)
        delete o;
    orders.clear();

    ifstream in("Orders.txt");
    if (!in)
        return;

    string line;
    while (getline(in, line))
    {
        trimCarriageReturn(line);
        if (line.empty())
            continue;
        if (line != "BEGIN_ORDER")
            continue;

        string idLine, dateLine, statusLine, userIdLine, delivFlagLine;
        if (!getline(in, idLine))       break;
        if (!getline(in, dateLine))     break;
        if (!getline(in, statusLine))   break;
        if (!getline(in, userIdLine))   break;
        if (!getline(in, delivFlagLine)) break;

        trimCarriageReturn(idLine);
        trimCarriageReturn(dateLine);
        trimCarriageReturn(statusLine);
        trimCarriageReturn(userIdLine);
        trimCarriageReturn(delivFlagLine);

        int orderId = 0, userId = 0, delivFlag = 0;
        if (!tryParseInt(idLine, orderId) || !tryParseInt(userIdLine, userId) || !tryParseInt(delivFlagLine, delivFlag))
            continue;

        User* orderUser = findUserById(userId, users);
        Order* ord = new Order(orderId, dateLine, statusLine, orderUser);

        if (delivFlag == 1)
        {
            string didLine, addrLine, feeLine, driverLine;
            if (!getline(in, didLine) || !getline(in, addrLine) ||
                !getline(in, feeLine) || !getline(in, driverLine))
            {
                delete ord;
                continue;
            }
            trimCarriageReturn(didLine);
            trimCarriageReturn(addrLine);
            trimCarriageReturn(feeLine);
            trimCarriageReturn(driverLine);

            int did = 0;
            double fee = 0;
            if (!tryParseInt(didLine, did) || !tryParseDouble(feeLine, fee))
            {
                delete ord;
                continue;
            }
            ord->setDelivery(new Delivery(did, addrLine, fee, driverLine));
        }

        string payKind;
        if (!getline(in, payKind))
        {
            delete ord;
            break;
        }
        trimCarriageReturn(payKind);

        if (payKind == "Card")
        {
            string cardLine;
            if (!getline(in, cardLine))
            {
                delete ord;
                break;
            }
            trimCarriageReturn(cardLine);
            CardPayment* cp = new CardPayment();
            cp->setCardNumber(cardLine);
            ord->setPayment(cp);
        }
        else if (payKind == "Cash")
        {
            ord->setPayment(new CashPayment());
        }

        string itemCountLine;
        if (!getline(in, itemCountLine))
        {
            delete ord;
            break;
        }
        trimCarriageReturn(itemCountLine);
        int itemCount = 0;
        if (!tryParseInt(itemCountLine, itemCount) || itemCount < 0)
        {
            delete ord;
            continue;
        }

        bool itemsOk = true;
        for (int i = 0; i < itemCount; ++i)
        {
            string ridLine, qtyLine, priceLine;
            if (!getline(in, ridLine) || !getline(in, qtyLine) || !getline(in, priceLine))
            {
                itemsOk = false;
                break;
            }
            trimCarriageReturn(ridLine);
            trimCarriageReturn(qtyLine);
            trimCarriageReturn(priceLine);

            int rid = 0, qty = 0;
            double price = 0;
            if (!tryParseInt(ridLine, rid) || !tryParseInt(qtyLine, qty) || !tryParseDouble(priceLine, price))
            {
                itemsOk = false;
                break;
            }
            Resources* res = findResourceById(rid, resources);
            if (res == nullptr)
            {
                itemsOk = false;
                break;
            }
            ord->restoreItem(res, qty, price);
        }
        if (!itemsOk)
        {
            delete ord;
            continue;
        }

        string endMark;
        if (!getline(in, endMark))
        {
            delete ord;
            break;
        }
        trimCarriageReturn(endMark);
        if (endMark != "END_ORDER")
        {
            delete ord;
            continue;
        }

        orders.push_back(ord);
    }
    in.close();
}
