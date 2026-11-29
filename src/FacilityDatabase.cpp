// FacilityDatabase.cpp
// Purpose: Load, list, and ID-search facilities. ID search goes through the hash table.
// Author: Asanga Rimal

#include "FacilityDatabase.h"
#include "StringUtil.h"
#include <fstream>
#include <iomanip>
#include <iostream>
using namespace std;

// True when part shows up inside text, ignoring letter case.
// "room" matches "Main Reading Room" and also "Room 101".
static bool containsIgnoreCase(const string& text, const string& part) {
    string haystack = toUpper(text);
    string needle = toUpper(part);
    if (needle.empty() || needle.size() > haystack.size()) {
        return false;
    }
    for (int i = 0; i + (int)needle.size() <= (int)haystack.size(); i++) {
        bool same = true;
        for (int j = 0; j < (int)needle.size(); j++) {
            if (haystack[i + j] != needle[j]) {
                same = false;
                break;
            }
        }
        if (same) {
            return true;
        }
    }
    return false;
}

// ID has to look like F001. Already uppercased before this check.
// F00A, 004, and F0001 all fail here.
static bool isValidId(const string& id) {
    if (id.size() != 4) {
        return false;
    }
    if (id[0] != 'F') {
        return false;
    }
    for (int i = 1; i <= 3; i++) {
        if (id[i] < '0' || id[i] > '9') {
            return false;
        }
    }
    return true;
}

// "library" should match the Library line from buildings.txt.
// I return that original spelling, or "" if the building was never accepted.
static string canonicalBuilding(const vector<string>& buildings, const string& name) {
    for (int i = 0; i < (int)buildings.size(); i++) {
        if (equalsIgnoreCase(buildings[i], name)) {
            return buildings[i];
        }
    }
    return "";
}

FacilityDatabase::FacilityDatabase() {
}

// One bad line should not stop the rest of the file.
// I check field count first, then empty fields, then the ID, then the
// building, then a duplicate ID. Whichever fails first is the warning I print.
void FacilityDatabase::loadFromFile(const string& path, const vector<string>& buildings) {
    string label = "facilities.txt";
    ifstream input(path.c_str());
    int accepted = 0;
    int rejected = 0;

    if (!input) {
        cout << "Error: cannot open file " << label << endl;
        cout << label << ": 0 accepted, 0 rejected (hash capacity "
             << table.getCapacity() << ", entries " << table.getEntryCount()
             << ", collisions " << table.getCollisionCount() << ")" << endl;
        return;
    }

    string line;
    int lineNumber = 0;
    while (getline(input, line)) {
        lineNumber++;
        string trimmed = trim(line);
        if (trimmed.empty()) {
            continue;
        }
        // "Room #5" is not a comment. Only a line that starts with # is.
        if (trimmed[0] == '#') {
            continue;
        }

        vector<string> fields = splitFields(line);
        if (fields.size() != 4) {
            cout << "Warning: " << label << " line " << lineNumber
                 << ": expected 4 fields separated by |" << endl;
            rejected++;
            continue;
        }

        if (fields[0].empty() || fields[1].empty() ||
            fields[2].empty() || fields[3].empty()) {
            cout << "Warning: " << label << " line " << lineNumber
                 << ": empty field" << endl;
            rejected++;
            continue;
        }

        string id = toUpper(fields[0]);
        if (!isValidId(id)) {
            cout << "Warning: " << label << " line " << lineNumber
                 << ": invalid ID format, expected F followed by exactly three digits"
                 << endl;
            rejected++;
            continue;
        }

        string buildingName = canonicalBuilding(buildings, fields[2]);
        if (buildingName.empty()) {
            cout << "Warning: " << label << " line " << lineNumber
                 << ": unknown building " << fields[2] << endl;
            rejected++;
            continue;
        }

        // Keep the name and category as they were written.
        // The building name comes from buildings.txt, not from this line's caps.
        Facility facility(id, fields[1], buildingName, fields[3]);
        if (!table.insert(facility)) {
            cout << "Warning: " << label << " line " << lineNumber
                 << ": duplicate facility ID " << id << endl;
            rejected++;
            continue;
        }

        facilities.push_back(facility);
        accepted++;
    }

    cout << label << ": " << accepted << " accepted, " << rejected
         << " rejected (hash capacity " << table.getCapacity()
         << ", entries " << table.getEntryCount()
         << ", collisions " << table.getCollisionCount() << ")" << endl;
}

// Walk the vector, not the chains. Bucket order is not file order.
void FacilityDatabase::displayAll() const {
    if (facilities.empty()) {
        cout << "No facilities are loaded." << endl;
        return;
    }

    for (int i = 0; i < (int)facilities.size(); i++) {
        facilities[i].display();
        cout << endl;
    }
    cout << "Total facilities: " << facilities.size() << endl;
}

// Three answers: the ID is shaped wrong, it is a real ID we do not have,
// or we found it. lookup() is the hash table, not a loop over facilities.
void FacilityDatabase::searchById(const string& rawId) const {
    string id = toUpper(trim(rawId));
    if (!isValidId(id)) {
        cout << "Invalid format: an ID is F followed by exactly three digits." << endl;
        return;
    }

    const Facility* found = table.lookup(id);
    if (found == nullptr) {
        cout << "Not found: no facility with ID " << id << endl;
        return;
    }

    cout << "Found: ";
    found->display();
    cout << endl;
}

// Walks the vector on purpose. Name search is not the hash table.
// ID lookup still goes through the table.
void FacilityDatabase::searchByName(const string& rawName) const {
    string name = trim(rawName);
    if (name.empty()) {
        cout << "Error: facility name cannot be blank." << endl;
        return;
    }

    int matches = 0;
    for (int i = 0; i < (int)facilities.size(); i++) {
        if (containsIgnoreCase(facilities[i].getName(), name)) {
            facilities[i].display();
            cout << endl;
            matches++;
        }
    }

    if (matches == 0) {
        cout << "No facilities matched that name." << endl;
    }
    cout << "Matches: " << matches << endl;
}

// Exact category, aside from case and spaces around the word.
// "Lab" does not match "Computer Lab".
void FacilityDatabase::searchByCategory(const string& rawCategory) const {
    string category = trim(rawCategory);
    if (category.empty()) {
        cout << "Error: category cannot be blank." << endl;
        return;
    }

    int matches = 0;
    for (int i = 0; i < (int)facilities.size(); i++) {
        if (equalsIgnoreCase(facilities[i].getCategory(), category)) {
            facilities[i].display();
            cout << endl;
            matches++;
        }
    }

    if (matches == 0) {
        cout << "No facilities matched that category." << endl;
    }
    cout << "Matches: " << matches << endl;
}

// One decimal, computed from the loaded count. Nothing here is hard-coded.
static void printOneDecimal(double value) {
    cout << fixed << setprecision(1) << value;
}

void FacilityDatabase::displayCategoryReport() const {
    if (facilities.empty()) {
        cout << "No facilities are available." << endl;
        cout << "Total: 0" << endl;
        return;
    }

    vector<string> categoryNames;
    vector<int> categoryCounts;

    for (int i = 0; i < (int)facilities.size(); i++) {
        string category = facilities[i].getCategory();
        int found = -1;
        for (int g = 0; g < (int)categoryNames.size(); g++) {
            if (equalsIgnoreCase(categoryNames[g], category)) {
                found = g;
                break;
            }
        }
        if (found == -1) {
            categoryNames.push_back(category);
            categoryCounts.push_back(1);
        } else {
            categoryCounts[found]++;
        }
    }

    int total = (int)facilities.size();
    cout << "Facility category report" << endl;
    for (int g = 0; g < (int)categoryNames.size(); g++) {
        double percent = (categoryCounts[g] * 100.0) / total;
        cout << categoryNames[g] << ": " << categoryCounts[g] << " (";
        printOneDecimal(percent);
        cout << "%)" << endl;
    }
    cout << "Total: " << total << " (";
    printOneDecimal((total * 100.0) / total);
    cout << "%)" << endl;
}

int FacilityDatabase::getCount() const {
    return (int)facilities.size();
}

int FacilityDatabase::getHashCapacity() const {
    return table.getCapacity();
}

int FacilityDatabase::getHashEntries() const {
    return table.getEntryCount();
}

int FacilityDatabase::getHashCollisions() const {
    return table.getCollisionCount();
}
