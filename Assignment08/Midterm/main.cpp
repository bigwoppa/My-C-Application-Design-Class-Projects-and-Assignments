// C++ Midway Project: Reseller Inventory Manager
//
// Tracks items I buy to resell: what each one cost, what I sell it for,
// how many are in stock, and how many have sold. Data is saved to
// inventory.txt, and a profit report can be written to report.txt.
//
// Required concepts and where they are:
//   Data types & sizes  -> showDataTypes() in this file
//   File types (.txt)   -> inventory.txt (data), report.txt (report)
//   Pointers            -> Inventory::findById() returns Item*; pointer loop in findByName()
//   Dynamic memory      -> Inventory uses new[] / delete[] and grows its array
//   Arrays              -> Item array, CATEGORIES[], per-category totals, fields[] in Item::fromLine()
//   Binary search       -> Inventory::findById()
//   Strings             -> names, categories, name search, parsing file lines
//   File I/O            -> Inventory::loadFromFile(), saveToFile(), writeReport()
//   Two+ classes        -> Item, Inventory
//
// Build: g++ -std=c++17 -Wall main.cpp Item.cpp Inventory.cpp -o inventory

#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "Inventory.h"
#include "Item.h"

using namespace std;

const string DATA_FILE = "inventory.txt";
const string REPORT_FILE = "report.txt";

// ---------------- Input helpers ----------------

string trim(const string& text) {
    const auto first = text.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    const auto last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

string readLine(const string& prompt) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) throw runtime_error("Input closed.");
    return trim(line);
}

// Whole line must be one whole number in range, so "12abc" and "1.5" fail.
int readInt(const string& prompt, int minimum, int maximum) {
    while (true) {
        istringstream input(readLine(prompt));
        int value;
        char extra;
        if ((input >> value) && !(input >> extra) && value >= minimum && value <= maximum) {
            return value;
        }
        cout << "Enter a whole number from " << minimum << " to " << maximum << ".\n";
    }
}

double readMoney(const string& prompt) {
    while (true) {
        istringstream input(readLine(prompt));
        double value;
        char extra;
        if ((input >> value) && !(input >> extra) && value >= 0 && value <= 100000) {
            return value;
        }
        cout << "Enter an amount from 0 to 100000, like 45 or 19.99.\n";
    }
}

// '|' separates fields in inventory.txt, so it is not allowed in a name.
string readName(const string& prompt) {
    while (true) {
        string name = readLine(prompt);
        if (!name.empty() && name.size() <= 40 && name.find('|') == string::npos) {
            return name;
        }
        cout << "Name must be 1-40 characters and cannot contain '|'.\n";
    }
}

string readCategory() {
    cout << "Categories:";
    for (int i = 0; i < CATEGORY_COUNT; ++i) {
        cout << "  " << i + 1 << ". " << CATEGORIES[i];
    }
    cout << '\n';
    return CATEGORIES[readInt("Category number: ", 1, CATEGORY_COUNT) - 1];
}

// ---------------- Menu actions ----------------

void saveOrWarn(const Inventory& inventory) {
    if (!inventory.saveToFile()) {
        cout << "Warning: could not save to " << DATA_FILE << ".\n";
    }
}

void addItem(Inventory& inventory) {
    int id = readInt("New item ID: ", 1, 99999);
    if (inventory.findById(id) != nullptr) {
        cout << "ID " << id << " is already used. Nothing was added.\n";
        return;
    }
    string name = readName("Item name: ");
    string category = readCategory();
    double cost = readMoney("Cost per unit: $");
    double price = readMoney("Selling price per unit: $");
    int quantity = readInt("Quantity: ", 0, 10000);

    if (price < cost) {
        cout << "Note: price is below cost, so each sale loses money.\n";
    }
    inventory.addItem(Item(id, name, category, cost, price, quantity));
    saveOrWarn(inventory);
    cout << "Added and saved.\n";
}

void searchById(Inventory& inventory) {
    Item* item = inventory.findById(readInt("ID to find: ", 1, 99999));
    if (item == nullptr) {
        cout << "No item with that ID.\n";
        return;
    }
    cout << '\n';
    Item::printHeader();
    item->print();
    cout << fixed << setprecision(2) << "Profit per unit: $" << item->profitPerUnit()
         << " | Profit earned so far: $" << item->profitEarned() << '\n';
}

void searchByName(const Inventory& inventory) {
    string text = readLine("Name or part of a name: ");
    if (text.empty()) {
        cout << "Search text cannot be blank.\n";
        return;
    }
    int found = inventory.findByName(text);
    cout << found << " match(es).\n";
}

void recordSale(Inventory& inventory) {
    Item* item = inventory.findById(readInt("ID of item sold: ", 1, 99999));
    if (item == nullptr) {
        cout << "No item with that ID.\n";
        return;
    }
    if (item->getQuantity() == 0) {
        cout << item->getName() << " is out of stock.\n";
        return;
    }
    int units = readInt("Units sold: ", 1, item->getQuantity());
    item->sell(units);   // the pointer changes the item inside the array
    saveOrWarn(inventory);
    cout << fixed << setprecision(2) << "Sale saved. Profit on this sale: $"
         << item->profitPerUnit() * units << ". " << item->getQuantity() << " left.\n";
}

void restockItem(Inventory& inventory) {
    Item* item = inventory.findById(readInt("ID to restock: ", 1, 99999));
    if (item == nullptr) {
        cout << "No item with that ID.\n";
        return;
    }
    item->restock(readInt("Units to add: ", 1, 10000));
    saveOrWarn(inventory);
    cout << "Restocked. " << item->getName() << " now has " << item->getQuantity() << ".\n";
}

void removeItem(Inventory& inventory) {
    int id = readInt("ID to remove: ", 1, 99999);
    Item* item = inventory.findById(id);
    if (item == nullptr) {
        cout << "No item with that ID.\n";
        return;
    }
    string answer = readLine("Remove " + item->getName() + "? (y/n): ");
    if (answer == "y" || answer == "Y") {
        inventory.removeItem(id);
        saveOrWarn(inventory);
        cout << "Removed and saved.\n";
    } else {
        cout << "Cancelled.\n";
    }
}

void writeReport(const Inventory& inventory) {
    if (inventory.writeReport(REPORT_FILE)) {
        cout << "Report written to " << REPORT_FILE << ":\n\n";
        ifstream report(REPORT_FILE);
        string line;
        while (getline(report, line)) cout << line << '\n';
    } else {
        cout << "Could not write " << REPORT_FILE << ".\n";
    }
}

// Shows the size in bytes of the data types this program uses.
void showDataTypes(const Inventory& inventory) {
    cout << "\nData types used in this program\n";
    cout << left << setw(14) << "Type" << setw(8) << "Bytes" << "Used for\n";
    cout << string(60, '-') << '\n';
    cout << setw(14) << "char"        << setw(8) << sizeof(char)   << "reading file lines one character at a time\n";
    cout << setw(14) << "bool"        << setw(8) << sizeof(bool)   << "results of sell(), restock(), file loading\n";
    cout << setw(14) << "int"         << setw(8) << sizeof(int)    << "IDs, quantities, units sold\n";
    cout << setw(14) << "double"      << setw(8) << sizeof(double) << "cost, price, profit\n";
    cout << setw(14) << "std::string" << setw(8) << sizeof(string) << "names, categories, file lines\n";
    cout << setw(14) << "Item"        << setw(8) << sizeof(Item)   << "one inventory item (class)\n";
    cout << setw(14) << "Item*"       << setw(8) << sizeof(Item*)  << "pointer returned by binary search\n";
    cout << string(60, '-') << '\n';
    cout << "Dynamic array: " << inventory.getCount() << " of " << inventory.getCapacity()
         << " slots used = " << inventory.getCapacity() * sizeof(Item) << " bytes allocated\n";
}

int main() {
    try {
        Inventory inventory(DATA_FILE);

        cout << "=== Reseller Inventory Manager ===\n";
        if (!inventory.loadFromFile()) {
            cout << "No " << DATA_FILE << " found. Starting with sample items.\n";
            inventory.addItem(Item(104, "Carhartt Hoodie", "Clothing", 22.00, 55.00, 3));
            inventory.addItem(Item(101, "Nike Dunk Low", "Shoes", 80.00, 140.00, 2));
            inventory.addItem(Item(103, "Vintage Band Tee", "Clothing", 8.00, 35.00, 5));
            inventory.addItem(Item(102, "AirPods Pro Case", "Electronics", 4.50, 18.00, 10));
            inventory.addItem(Item(105, "Silver Chain", "Accessories", 12.00, 40.00, 4));
            saveOrWarn(inventory);
        }

        int choice;
        do {
            cout << "\nMain Menu\n"
                 << "1. View inventory\n"
                 << "2. Search by ID (binary search)\n"
                 << "3. Search by name\n"
                 << "4. Add item\n"
                 << "5. Record a sale\n"
                 << "6. Restock item\n"
                 << "7. Remove item\n"
                 << "8. Write profit report\n"
                 << "9. Show data types and sizes\n"
                 << "0. Exit\n";
            choice = readInt("Choice: ", 0, 9);

            switch (choice) {
                case 1: inventory.showAll(); break;
                case 2: searchById(inventory); break;
                case 3: searchByName(inventory); break;
                case 4: addItem(inventory); break;
                case 5: recordSale(inventory); break;
                case 6: restockItem(inventory); break;
                case 7: removeItem(inventory); break;
                case 8: writeReport(inventory); break;
                case 9: showDataTypes(inventory); break;
                default: break;
            }
        } while (choice != 0);

        saveOrWarn(inventory);
        cout << "Saved. Goodbye!\n";
    } catch (const runtime_error& error) {
        cout << '\n' << error.what() << " Exiting.\n";
    }
    return 0;
}
