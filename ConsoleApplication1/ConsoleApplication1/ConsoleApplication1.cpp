#include "Resources.h"
#include "BookStoreMedia.h"
#include "CafeteriaPerishables.h"
#include "LabHardware.h"
#include "User.h"
#include "Student.h"
#include "Staff.h"
#include "Order.h"
#include "OrderItem.h"
#include "Payment.h"
#include "CashPayment.h"
#include "CardPayment.h"
#include "Delivery.h"
#include "FileInventory.h"
#include "FileUsers.h"
#include "FileOrders.h"
#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <mutex>
#include <atomic>
#include <chrono>
using namespace std;

mutex coutMutex;
mutex inventoryMutex;
atomic<bool> running(true);
atomic<int> sessionSeconds(0);

void sessionTimer()
{
    while (running)
    {
        this_thread::sleep_for(chrono::seconds(1));
        sessionSeconds++;
    }
}

void inventoryMonitor(vector<Resources*>& inventory)
{
    const int LOW_STOCK_THRESHOLD = 3;
    const int CHECK_INTERVAL_SECONDS = 15;

    while (running)
    {
        this_thread::sleep_for(chrono::seconds(CHECK_INTERVAL_SECONDS));
        if (!running) break;

        lock_guard<mutex> lock(inventoryMutex);
        bool anyLow = false;
        for (auto r : inventory)
        {
            if (r->get_stock() <= LOW_STOCK_THRESHOLD)
            {
                if (!anyLow)
                {
                    lock_guard<mutex> coutLock(coutMutex);
                    cout << "\n[Monitor] Low stock alert:" << endl;
                    anyLow = true;
                }
                lock_guard<mutex> coutLock(coutMutex);
                cout << "[Monitor] Resource ID " << r->get_id()
                    << " has only " << r->get_stock() << " unit(s) left." << endl;
            }
        }
    }
}

int main()
{
    vector<Resources*> inventory;
    vector<User*>      users;
    vector<Order*>     orders;
    int orderCounter = 0;

    thread timerThread(sessionTimer);
    thread monitorThread(inventoryMonitor, ref(inventory));

    try {
        loadFromFile(inventory);
        if (!inventory.empty())
            cout << "[File] Loaded " << inventory.size() << " resource(s)." << endl;
    }
    catch (exception& e) {
        cout << "Error loading inventory: " << e.what() << endl;
    }

    try {
        FileUsers fu;
        fu.loadUsers(users);
        if (!users.empty())
            cout << "[File] Loaded " << users.size() << " user(s)." << endl;
    }
    catch (exception& e) {
        cout << "Error loading users: " << e.what() << endl;
    }

    try {
        FileOrders fo;
        fo.loadOrders(orders, users, inventory);
        if (!orders.empty()) {
            cout << "[File] Loaded " << orders.size() << " order(s)." << endl;
            orderCounter = (int)orders.size();
        }
    }
    catch (exception& e) {
        cout << "Error loading orders: " << e.what() << endl;
    }

    int choice;
    cout << "\nWelcome to University Store System" << endl;
    cout << "What do you want to do?" << endl;

    do
    {
        try
        {
            cout << "\n1- Add Resource" << endl;
            cout << "2- Display All Resources" << endl;
            cout << "3- Add User" << endl;
            cout << "4- Display All Users" << endl;
            cout << "5- Create Order & Print Invoice" << endl;
            cout << "6- Display All Orders" << endl;
            cout << "0- Exit" << endl;

            if (!(cin >> choice))
                throw runtime_error("Invalid input");

            switch (choice)
            {
            case 1:
            {
                int type;
                cout << "Which resource do you want to add?" << endl;
                cout << "1- Book / Media\n2- Cafeteria Perishable\n3- Lab Hardware" << endl;
                if (!(cin >> type))
                    throw runtime_error("Invalid input");

                Resources* r = nullptr;

                if (type == 1)
                {
                    r = new BookStoreMedia();
                }
                else if (type == 2)
                    r = new CafeteriaPerishables();
                else if (type == 3)
                    r = new LabHardware();
                else
                    throw runtime_error("Invalid resource type");

                lock_guard<mutex> lock(inventoryMutex);
                if (inventory.size() == 0)
                {
                    r->add_product();
                    inventory.push_back(r);
                }
                else {
                    cout << "What do you want to add\n1- Exist Product\n2- New Product " << endl;
                    int addchoice;
                    cin >> addchoice;
                    if (addchoice == 1)
                    {
                        int setid;
                        int setqunat;
                        cout << "Enter the id of the resource: " << endl;
                        cin >> setid;
                        cout << "Enter the quantity: " << endl;
                        cin >> setqunat;
                        r->set_id(setid);
                        r->set_stock(setqunat);
                        for (size_t i = 0; i < inventory.size(); i++)
                        {
                            if (r->get_id() == inventory[i]->get_id())
                            {
                                inventory[i]->set_stock(r->get_stock() + inventory[i]->get_stock());
                            }
                        }
                    }
                    else if (addchoice == 2)
                    {
                        r->add_product();
                        inventory.push_back(r);
                    }
                }
                saveToFile(inventory);
                cout << "Resource added successfully." << endl;
                break;
            }

            case 2:
            {
                if (inventory.empty()) {
                    cout << "No resources available." << endl;
                    break;
                }
                lock_guard<mutex> lock(inventoryMutex);
                for (auto r : inventory)
                    r->display();
                break;
            }

            case 3:
            {
                int type;
                cout << "1- Student\n2- Staff" << endl;
                do {
                    if (!(cin >> type)) {
                        cout << "Invalid input." << endl;
                        cin.clear(); cin.ignore(1000, '\n');
                        continue;
                    }
                    if (type != 1 && type != 2)
                        cout << "Please enter 1 or 2: ";
                } while (type != 1 && type != 2);

                int id;
                string name;
                cout << "Enter User ID: ";
                if (!(cin >> id)) throw runtime_error("Invalid ID");
                cout << "Enter Name: ";
                cin >> name;

                User* u = nullptr;
                if (type == 1)
                {
                    Student* s = new Student();
                    s->setCustomerId(id);
                    s->setCustomerName(name);
                    u = s;
                    cout << "Student added." << endl;
                }
                else
                {
                    Staff* st = new Staff();
                    st->setCustomerId(id);
                    st->setCustomerName(name);
                    st->setDiscountRate(0.1);
                    u = st;
                    cout << "Staff member added." << endl;
                }
                users.push_back(u);
                u->displayInfo();

                FileUsers fu;
                fu.saveUsers(users);
                break;
            }

            case 4:
            {
                if (users.empty()) {
                    cout << "No users registered." << endl;
                    break;
                }
                for (auto u : users)
                    u->displayInfo();
                break;
            }

            case 5:
            {
                if (inventory.empty())
                    throw runtime_error("No resources available to order");
                if (users.empty())
                    throw runtime_error("No users found. Please add a user first (option 3)");

                cout << "\nAvailable Users:" << endl;
                for (size_t i = 0; i < users.size(); i++) {
                    cout << i + 1 << "- ";
                    users[i]->displayInfo();
                }
                int userIdx;
                cout << "Choose user number: ";
                if (!(cin >> userIdx) || userIdx < 1 || (size_t)userIdx > users.size())
                    throw runtime_error("Invalid user selection");

                User* selectedUser = users[userIdx - 1];
                Order* order = new Order(++orderCounter, "2026-05-13", "Confirmed", selectedUser);

                {
                    lock_guard<mutex> lock(inventoryMutex);
                    for (auto r : inventory)
                        r->display();
                }

                int more = 1;
                while (more == 1) {
                    int rid, qty;
                    cout << "Enter resource ID to add: ";
                    if (!(cin >> rid)) throw runtime_error("Invalid ID");
                    cout << "Enter quantity: ";
                    if (!(cin >> qty)) throw runtime_error("Invalid quantity");

                    bool found = false;
                    lock_guard<mutex> lock(inventoryMutex);
                    for (auto r : inventory) {
                        if (r->get_id() == rid) {
                            found = true;
                            try {
                                order->addItem(r, qty);
                                cout << "Item added." << endl;
                            }
                            catch (exception& e) {
                                cout << "Error: " << e.what() << endl;
                            }
                            break;
                        }
                    }
                    if (!found) cout << "Resource not found." << endl;

                    cout << "Add another item? 1-Yes  0-No: ";
                    cin >> more;
                }

                int payType;
                cout << "Payment method:\n1- Cash\n2- Card\nChoice: ";
                if (!(cin >> payType)) throw runtime_error("Invalid payment choice");

                Payment* pay = nullptr;
                if (payType == 2) {
                    string cardNum;
                    cout << "Enter 16-digit card number: ";
                    cin >> cardNum;
                    CardPayment* cp = new CardPayment();
                    cp->setCardNumber(cardNum);
                    if (!cp->validateCard()) {
                        delete cp;
                        delete order;
                        throw runtime_error("Invalid card number. Must be exactly 16 digits.");
                    }
                    pay = cp;
                }
                else {
                    pay = new CashPayment();
                }
                order->setPayment(pay);

                int hasDelivery;
                cout << "Delivery:\n1- Shipped (with delivery fee)\n0- Pickup (no fee)\nChoice: ";
                cin >> hasDelivery;
                if (hasDelivery == 1) {
                    string addr;
                    cout << "Delivery Address: ";
                    cin.ignore();
                    getline(cin, addr);
                    try {
                        Delivery* del = new Delivery(orderCounter, addr, 50.0, "Driver");
                        order->setDelivery(del);
                    }
                    catch (exception& e) {
                        cout << "Delivery error: " << e.what() << endl;
                    }
                }

                order->printInvoice();
                orders.push_back(order);
                {
                    lock_guard<mutex> lock(inventoryMutex);
                    saveToFile(inventory);
                }

                FileOrders fo;
                fo.saveOrders(orders);
                break;
            }

            case 6:
            {
                if (orders.empty()) {
                    cout << "No orders found." << endl;
                    break;
                }
                for (auto o : orders)
                    o->printInvoice();
                break;
            }

            case 0:
            {
                int mins = sessionSeconds / 60;
                int secs = sessionSeconds % 60;
                cout << "Session duration: " << mins << " min(s) " << secs << " sec(s)." << endl;
                cout << "Saving data..." << endl;
                try {
                    lock_guard<mutex> lock(inventoryMutex);
                    saveToFile(inventory);
                    FileUsers fu;
                    fu.saveUsers(users);
                    FileOrders fo;
                    fo.saveOrders(orders);
                    cout << "Data saved successfully." << endl;
                }
                catch (exception& e) {
                    cout << "Save error: " << e.what() << endl;
                }
                cout << "Goodbye!" << endl;
                break;
            }

            default:
            {
                throw runtime_error("Invalid choice. Please enter 0-6");
            }
            }
        }
        catch (exception& e) {
            cout << "Error: " << e.what() << endl;
            cin.clear();
            cin.ignore(1000, '\n');
        }

    } while (choice != 0);

    running = false;
    timerThread.join();
    monitorThread.join();

    for (auto o : orders)    delete o;
    for (auto u : users)     delete u;
    for (auto r : inventory) delete r;

    return 0;
}