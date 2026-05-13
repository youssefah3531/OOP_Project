#include "FileUsers.h"
#include <fstream>
#include "Staff.h"
#include "Student.h"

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

void FileUsers::saveUsers(const std::vector<User*>& users)
{
    ofstream out("Users.txt");
    if (!out)
        return;

    for (User* u : users)
    {
        if (auto* s = dynamic_cast<Student*>(u))
        {
            out << "Student\n";
            out << s->getCustomerId() << "\n";
            out << s->getName() << "\n";
        }
        else if (auto* st = dynamic_cast<Staff*>(u))
        {
            out << "Staff\n";
            out << st->getCustomerId() << "\n";
            out << st->getName() << "\n";
            out << st->getDiscountRate() << "\n";
        }
    }
    out.close();
}

void FileUsers::loadUsers(std::vector<User*>& users)
{
    for (User* u : users)
        delete u;
    users.clear();

    ifstream in("Users.txt");
    if (!in)
        return;

    string kind;
    while (getline(in, kind))
    {
        trimCarriageReturn(kind);
        if (kind.empty())
            continue;

        string idLine, nameLine, rateLine;

        if (kind == "Student")
        {
            if (!getline(in, idLine))   break;
            if (!getline(in, nameLine)) break;

            trimCarriageReturn(idLine);
            trimCarriageReturn(nameLine);

            int id = 0;
            if (!tryParseInt(idLine, id))
                continue;

            Student* s = new Student();
            s->setCustomerId(id);
            s->setCustomerName(nameLine);
            users.push_back(s);
        }
        else if (kind == "Staff")
        {
            if (!getline(in, idLine))   break;
            if (!getline(in, nameLine)) break;
            if (!getline(in, rateLine)) break;

            trimCarriageReturn(idLine);
            trimCarriageReturn(nameLine);
            trimCarriageReturn(rateLine);

            int id = 0;
            if (!tryParseInt(idLine, id))
                continue;

            double rate = 0;
            if (!tryParseDouble(rateLine, rate))
                continue;

            Staff* st = new Staff();
            st->setCustomerId(id);
            st->setCustomerName(nameLine);
            st->setDiscountRate(rate);
            users.push_back(st);
        }
    }
    in.close();
}
