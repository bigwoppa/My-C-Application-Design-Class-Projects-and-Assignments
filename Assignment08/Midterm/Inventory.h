// Inventory.h - stores Items in a dynamic array kept sorted by ID.
#ifndef INVENTORY_H
#define INVENTORY_H

#include <string>
#include "Item.h"

extern const std::string CATEGORIES[];
extern const int CATEGORY_COUNT;

class Inventory {
private:
    Item* items;        // dynamic array created with new[]
    int count;          // items currently stored
    int capacity;       // size of the allocated array
    std::string fileName;

    void grow();        // doubles the array size

public:
    explicit Inventory(const std::string& file);
    ~Inventory();                                   // frees the array

    // Copying would make two objects delete the same array, so it is disabled.
    Inventory(const Inventory&) = delete;
    Inventory& operator=(const Inventory&) = delete;

    bool loadFromFile();        // false if the file does not exist yet
    bool saveToFile() const;
    bool writeReport(const std::string& reportFile) const;

    bool addItem(const Item& item);     // false if the ID is taken
    bool removeItem(int id);
    Item* findById(int id);             // binary search, nullptr if not found
    int findByName(const std::string& text) const;  // prints matches, returns count

    void showAll() const;
    void showSummary() const;

    int getCount() const { return count; }
    int getCapacity() const { return capacity; }
};

#endif
