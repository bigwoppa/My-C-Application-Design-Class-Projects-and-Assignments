// Item.cpp - Item member functions.
#include "Item.h"

#include <iomanip>
#include <iostream>
#include <sstream>

using namespace std;

Item::Item() : id(0), cost(0.0), price(0.0), quantity(0), unitsSold(0) {}

Item::Item(int id, const string& name, const string& category,
           double cost, double price, int quantity, int unitsSold)
    : id(id), name(name), category(category), cost(cost), price(price),
      quantity(quantity), unitsSold(unitsSold) {}

bool Item::sell(int units) {
    if (units <= 0 || units > quantity) return false;
    quantity -= units;
    unitsSold += units;
    return true;
}

bool Item::restock(int units) {
    if (units <= 0) return false;
    quantity += units;
    return true;
}

void Item::print() const {
    cout << left << setw(6) << id
         << setw(26) << name.substr(0, 25)
         << setw(13) << category
         << right << fixed << setprecision(2)
         << " $" << setw(8) << cost
         << " $" << setw(8) << price
         << setw(6) << quantity
         << setw(6) << unitsSold << '\n';
}

void Item::printHeader() {
    cout << left << setw(6) << "ID" << setw(26) << "Name" << setw(13) << "Category"
         << right << setw(10) << "Cost" << setw(10) << "Price"
         << setw(6) << "Qty" << setw(6) << "Sold" << '\n';
}

string Item::toLine() const {
    ostringstream out;
    out << id << '|' << name << '|' << category << '|'
        << fixed << setprecision(2) << cost << '|' << price << '|'
        << quantity << '|' << unitsSold;
    return out.str();
}

// Splits a line on '|' and checks every field. Returns false for a bad line
// so the caller can skip it instead of loading broken data.
bool Item::fromLine(const string& line, Item& result) {
    string fields[7];   // fixed-size array: one slot per field
    int fieldCount = 0;
    string current;

    for (char ch : line) {
        if (ch == '|') {
            if (fieldCount >= 6) return false;   // too many fields
            fields[fieldCount++] = current;
            current.clear();
        } else if (ch != '\r') {
            current += ch;
        }
    }
    fields[fieldCount++] = current;
    if (fieldCount != 7) return false;

    try {
        size_t used = 0;
        int id = stoi(fields[0], &used);           if (used != fields[0].size()) return false;
        double cost = stod(fields[3], &used);      if (used != fields[3].size()) return false;
        double price = stod(fields[4], &used);     if (used != fields[4].size()) return false;
        int quantity = stoi(fields[5], &used);     if (used != fields[5].size()) return false;
        int unitsSold = stoi(fields[6], &used);    if (used != fields[6].size()) return false;

        if (id <= 0 || fields[1].empty() || fields[2].empty() || cost < 0 ||
            price < 0 || quantity < 0 || unitsSold < 0) {
            return false;
        }
        result = Item(id, fields[1], fields[2], cost, price, quantity, unitsSold);
        return true;
    } catch (const exception&) {
        return false;   // stoi/stod throw on text that is not a number
    }
}
