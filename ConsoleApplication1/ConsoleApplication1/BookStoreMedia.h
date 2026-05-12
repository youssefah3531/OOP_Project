#pragma once
#include "Resources.h"
#include <iostream>
#include <string>
using namespace std;
class BookStoreMedia :public Resources
{
private:
	string author;
	string type;
public:
	BookStoreMedia();
	BookStoreMedia(int id, string n, int p, int s, string a,string t);
	void add_product() override;
	void display() override;
	void save(std::ofstream& out)override;
};

