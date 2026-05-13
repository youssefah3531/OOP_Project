#pragma once
#include <vector>
#include "User.h"
#include "Order.h"
using namespace std;
class FileOrders
{
public:
	void saveOrders(const std::vector<Order*>& orders);
	void loadOrders(std::vector<Order*>& orders, const std::vector<User*>& users, const std::vector<Resources*>& resources);
};

