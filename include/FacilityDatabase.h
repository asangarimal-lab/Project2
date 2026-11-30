// FacilityDatabase.h
// Purpose: Holds the facilities and looks them up by ID.
// Author: Asanga Rimal
//
// I keep a vector so "view all" stays in facilities.txt order.
// ID search uses the hash table. Name and category search walk the vector.

#ifndef FACILITYDATABASE_H
#define FACILITYDATABASE_H

#include <string>
#include <vector>
#include "Facility.h"
#include "HashTable.h"
using namespace std;

class FacilityDatabase {
private:
    vector<Facility> facilities;
    HashTable table;

public:
    FacilityDatabase();

    // Reads facilities.txt. buildings is the accepted names, spelled the
    // way buildings.txt had them. Prints a warning for each bad line.
    void loadFromFile(const string& path, const vector<string>& buildings);

    // Prints the accepted facilities and the total. Says so if the list is empty.
    void displayAll() const;

    // Trims the typed ID, uppercases it, then asks the hash table.
    void searchById(const string& rawId) const;

    // Partial name match, ignoring case and outer spaces. File order.
    // A full name still matches, because the whole name is part of itself.
    void searchByName(const string& rawName) const;

    // Whole category only, ignoring case and outer spaces. File order.
    void searchByCategory(const string& rawCategory) const;

    // Groups categories ignoring case. Uses the first spelling we accepted.
    void displayCategoryReport() const;

    int getCount() const;
    int getHashCapacity() const;
    int getHashEntries() const;
    int getHashCollisions() const;
};

#endif
