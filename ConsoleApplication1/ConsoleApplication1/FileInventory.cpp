#include "FileInventory.h"
#include <fstream>
#include "BookStoreMedia.h"
#include "CafeteriaPerishables.h"
#include "Resources.h"
#include "LabHardware.h"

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

void saveToFile(vector<Resources*>& resources)
{
    ofstream out("Inventory.txt");

    for (auto p : resources)
    {
        p->save(out);
    }

    out.close();
}

void loadFromFile(vector<Resources*>& resources)
{
    ifstream in("Inventory.txt");

    if (!in)
        return;

    string type;

    while (getline(in, type))
    {
        if (type.empty())
            continue;

        string idLine, name, priceLine, quantityLine, extra1, extra2;

        if (!getline(in, idLine)) break;
        if (!getline(in, name)) break;
        if (!getline(in, priceLine)) break;
        if (!getline(in, quantityLine)) break;
        if (!getline(in, extra1)) break;
        if (!getline(in, extra2)) break;

        int id = 0, price = 0, quantity = 0;

        if (!tryParseInt(idLine, id) ||
            !tryParseInt(priceLine, price) ||
            !tryParseInt(quantityLine, quantity))
        {
            continue;
        }

        Resources* r = nullptr;

        if (type == "BookStoreMedia")
        {
            r = new BookStoreMedia(id,name,price,quantity,extra1,extra2);
        }
        else if (type == "LabHardware")
        {
            int warranty = 0;

            if (!tryParseInt(extra2, warranty))
                continue;

            r = new LabHardware(id,name,price,quantity,warranty);
        }
        else if (type == "CafeteriaPerishables")
        {
            int calories = 0;

            if (!tryParseInt(extra2, calories))
                continue;

            r = new CafeteriaPerishables(id,name,price,quantity,extra1,calories);
        }
        else
        {
            continue;
        }

        r->set_stock(quantity);

        resources.push_back(r);
    }

    in.close();
}