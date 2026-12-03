// Inventory.cpp - dynamic array storage, binary search, and file I/O.
#include "Inventory.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>

using namespace std;

const string CATEGORIES[] = {"Clothing", "Shoes", "Accessories", "Electronics", "Other"};
const int CATEGORY_COUNT = sizeof(CATEGORIES) / sizeof(CATEGORIES[0]);

static string toLower(string text) {
    transform(text.begin(), text.end(), text.begin(),
              [](unsigned char ch) { return static_cast<char>(tolower(ch)); });
    return text;
}

Inventory::Inventory(const string& file)
    : items(new Item[4]), count(0), capacity(4), fileName(file) {}

Inventory::~Inventory() {
    delete[] items;
}

// When the array is full: allocate a bigger one, copy, free the old one.
void Inventory::grow() {
    int newCapacity = capacity * 2;
    Item* bigger = new Item[newCapacity];
    for (int i = 0; i < count; ++i) {
        bigger[i] = items[i];
    }
    delete[] items;
    items = bigger;
    capacity = newCapacity;
}

// Inserts in ID order so binary search keeps working.
bool Inventory::addItem(const Item& item) {
    if (findById(item.getId()) != nullptr) return false;
    if (count == capacity) grow();

    int position = count;
    while (position > 0 && items[position - 1].getId() > item.getId()) {
        items[position] = items[position - 1];   // shift right to make room
        --position;
    }
    items[position] = item;
    ++count;
    return true;
}

bool Inventory::removeItem(int id) {
    Item* target = findById(id);
    if (target == nullptr) return false;

    int index = static_cast<int>(target - items);   // pointer subtraction gives the index
    for (int i = index; i < count - 1; ++i) {
        items[i] = items[i + 1];
    }
    --count;
    return true;
}

// Binary search on the sorted array. Returns a pointer to the item so the
// caller can change it (sell, restock) without copying it.
Item* Inventory::findById(int id) {
    int low = 0;
    int high = count - 1;
    while (low <= high) {
        int middle = low + (high - low) / 2;
        if (items[middle].getId() == id) return &items[middle];
        if (items[middle].getId() < id) {
            low = middle + 1;
        } else {
            high = middle - 1;
        }
    }
    return nullptr;
}

// Case-insensitive partial match on the name, e.g. "dunk" finds "Nike Dunk Low".
int Inventory::findByName(const string& text) const {
    const string target = toLower(text);
    int matches = 0;
    // Walk the array with a pointer instead of an index.
    for (const Item* p = items; p < items + count; ++p) {
        if (toLower(p->getName()).find(target) != string::npos) {
            if (matches == 0) {
                cout << '\n';
                Item::printHeader();
            }
            p->print();
            ++matches;
        }
    }
    return matches;
}

void Inventory::showAll() const {
    if (count == 0) {
        cout << "Inventory is empty.\n";
        return;
    }
    cout << '\n';
    Item::printHeader();
    cout << string(80, '-') << '\n';
    for (int i = 0; i < count; ++i) {
        items[i].print();
    }
    showSummary();
}

void Inventory::showSummary() const {
    int units = 0;
    double value = 0.0;
    double profit = 0.0;
    for (int i = 0; i < count; ++i) {
        units += items[i].getQuantity();
        value += items[i].stockValue();
        profit += items[i].profitEarned();
    }
    cout << string(80, '-') << '\n' << fixed << setprecision(2)
         << count << " item(s), " << units << " unit(s) in stock | Stock value: $" << value
         << " | Profit earned: $" << profit << '\n';
}

bool Inventory::loadFromFile() {
    ifstream input(fileName);
    if (!input) return false;

    count = 0;
    string line;
    int skipped = 0;
    while (getline(input, line)) {
        if (line.empty() || line[0] == '#') continue;   // blank line or comment
        Item item;
        if (!Item::fromLine(line, item) || !addItem(item)) {
            ++skipped;
        }
    }
    cout << "Loaded " << count << " item(s) from " << fileName << ".\n";
    if (skipped > 0) {
        cout << "Warning: skipped " << skipped << " invalid line(s).\n";
    }
    return true;
}

bool Inventory::saveToFile() const {
    ofstream output(fileName);
    if (!output) return false;
    output << "# id|name|category|cost|price|quantity|unitsSold\n";
    for (int i = 0; i < count; ++i) {
        output << items[i].toLine() << '\n';
    }
    return static_cast<bool>(output);
}

// Writes a profit report per category to a separate text file.
bool Inventory::writeReport(const string& reportFile) const {
    ofstream out(reportFile);
    if (!out) return false;

    double categoryProfit[CATEGORY_COUNT] = {};   // one total per category
    int categorySold[CATEGORY_COUNT] = {};
    double totalProfit = 0.0;
    double totalValue = 0.0;

    for (int i = 0; i < count; ++i) {
        for (int c = 0; c < CATEGORY_COUNT; ++c) {
            if (items[i].getCategory() == CATEGORIES[c]) {
                categoryProfit[c] += items[i].profitEarned();
                categorySold[c] += items[i].getUnitsSold();
            }
        }
        totalProfit += items[i].profitEarned();
        totalValue += items[i].stockValue();
    }

    out << fixed << setprecision(2);
    out << "RESELLER PROFIT REPORT\n======================\n\n";
    out << left << setw(14) << "Category" << right << setw(8) << "Sold" << setw(14) << "Profit" << '\n';
    for (int c = 0; c < CATEGORY_COUNT; ++c) {
        out << left << setw(14) << CATEGORIES[c] << right << setw(8) << categorySold[c]
            << "     $" << setw(8) << categoryProfit[c] << '\n';
    }
    out << "\nTotal profit earned:      $" << totalProfit << '\n';
    out << "Value of stock on hand:   $" << totalValue << '\n';

    // Best seller = item with the most profit earned.
    const Item* best = nullptr;
    for (int i = 0; i < count; ++i) {
        if (best == nullptr || items[i].profitEarned() > best->profitEarned()) {
            best = &items[i];
        }
    }
    if (best != nullptr && best->getUnitsSold() > 0) {
        out << "Top earner:               " << best->getName() << " ($"
            << best->profitEarned() << ")\n";
    }
    return static_cast<bool>(out);
}
