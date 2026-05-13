#pragma once
#include <vector>

class User;
class FileUsers
{
public:
	void saveUsers(const std::vector<User*>& users);
	void loadUsers(std::vector<User*>& users);
};

