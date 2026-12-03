// Item.h - one product in the reseller's inventory.
#ifndef ITEM_H
#define ITEM_H

#include <string>

class Item {
private:
    int id;                 // unique item number
    std::string name;       // e.g. "Nike Dunk Low"
    std::string category;   // one of the CATEGORIES in Inventory.cpp
    double cost;            // what I paid per unit
    double price;           // what I sell it for per unit
    int quantity;           // units in stock
    int unitsSold;          // units sold so far

public:
    Item();
    Item(int id, const std::string& name, const std::string& category,
         double cost, double price, int quantity, int unitsSold = 0);

    int getId() const { return id; }
    const std::string& getName() const { return name; }
    const std::string& getCategory() const { return category; }
    double getCost() const { return cost; }
    double getPrice() const { return price; }
    int getQuantity() const { return quantity; }
    int getUnitsSold() const { return unitsSold; }

    double profitPerUnit() const { return price - cost; }
    double stockValue() const { return price * quantity; }
    double profitEarned() const { return profitPerUnit() * unitsSold; }

    bool sell(int units);       // false if not enough stock
    bool restock(int units);    // false if units is not positive

    void print() const;
    static void printHeader();   // column titles that line up with print()

    // File format: id|name|category|cost|price|quantity|unitsSold
    std::string toLine() const;
    static bool fromLine(const std::string& line, Item& result);
};

#endif
