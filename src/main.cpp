// main.cpp
// Purpose: Load the data files and run the Milestone 1 menu.
// Author: Asanga Rimal
//
// This file loads buildings, connections, facilities, and departments in that
// order, then runs the menu. Building names are loaded here because a facility
// has to name an accepted building. The facility, graph, and department tree
// work is done in their own classes.

#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "CampusGraph.h"
#include "DepartmentTree.h"
#include "FacilityDatabase.h"
#include "StringUtil.h"
using namespace std;

// Reads buildings.txt into names, using the spelling of the first good line.
// Later lines that match ignoring case are rejected.
void loadBuildings(const string& path, vector<string>& buildings) {
    string label = "buildings.txt";
    ifstream input(path.c_str());
    int accepted = 0;
    int rejected = 0;

    if (!input) {
        cout << "Error: cannot open file " << label << endl;
        cout << label << ": 0 accepted, 0 rejected" << endl;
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
        if (trimmed[0] == '#') {
            continue;
        }

        vector<string> fields = splitFields(line);
        if (fields.size() != 1) {
            cout << "Warning: " << label << " line " << lineNumber
                 << ": expected 1 field (a building name)" << endl;
            rejected++;
            continue;
        }
        if (fields[0].empty()) {
            cout << "Warning: " << label << " line " << lineNumber
                 << ": empty building name" << endl;
            rejected++;
            continue;
        }

        bool duplicate = false;
        for (int i = 0; i < (int)buildings.size(); i++) {
            if (equalsIgnoreCase(buildings[i], fields[0])) {
                duplicate = true;
                break;
            }
        }
        if (duplicate) {
            cout << "Warning: " << label << " line " << lineNumber
                 << ": duplicate building name " << fields[0] << endl;
            rejected++;
            continue;
        }

        buildings.push_back(fields[0]);
        accepted++;
    }

    cout << label << ": " << accepted << " accepted, " << rejected << " rejected" << endl;
}

void printMenu() {
    cout << endl;
    cout << "Smart Campus Menu" << endl;
    cout << "1. View all facilities" << endl;
    cout << "2. Search facility by ID" << endl;
    cout << "3. Search facility by name" << endl;
    cout << "4. Search facility by category" << endl;
    cout << "5. View campus graph" << endl;
    cout << "6. Display graph counts and degrees" << endl;
    cout << "7. Find reachable buildings (BFS)" << endl;
    cout << "8. Find shortest path (BFS)" << endl;
    cout << "9. Add department" << endl;
    cout << "10. Search department" << endl;
    cout << "11. Display department hierarchy" << endl;
    cout << "12. Preorder traversal" << endl;
    cout << "13. Postorder traversal" << endl;
    cout << "14. Level-order traversal" << endl;
    cout << "15. Department statistics" << endl;
    cout << "16. Facility category report" << endl;
    cout << "17. Graph connectivity report" << endl;
    cout << "0. Exit" << endl;
    cout << "Enter choice: ";
}

// Reads a menu line ourselves so a word like "abc" does not break cin.
// Returns false when the line is blank or not a plain number.
bool readChoice(const string& raw, int& choice) {
    string text = trim(raw);
    if (text.empty()) {
        return false;
    }

    int value = 0;
    for (int i = 0; i < (int)text.size(); i++) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
        value = value * 10 + (text[i] - '0');
        // Final menu is 0 through 17. Anything bigger is just invalid.
        if (value > 17) {
            return false;
        }
    }
    choice = value;
    return true;
}

void searchFacilityByName(const FacilityDatabase& facilities) {
    cout << "Enter facility name: ";
    string rawName;
    if (!getline(cin, rawName)) {
        return;
    }
    facilities.searchByName(rawName);
}

void searchFacilityByCategory(const FacilityDatabase& facilities) {
    cout << "Enter category: ";
    string rawCategory;
    if (!getline(cin, rawCategory)) {
        return;
    }
    facilities.searchByCategory(rawCategory);
}

void searchFacilityById(const FacilityDatabase& facilities) {
    cout << "Enter facility ID: ";
    string rawId;
    if (!getline(cin, rawId)) {
        return;
    }
    if (trim(rawId).empty()) {
        cout << "Error: facility ID cannot be blank." << endl;
        return;
    }
    facilities.searchById(rawId);
}

void addDepartment(DepartmentTree& departments) {
    cout << "Enter department name: ";

    string name;
    if (!getline(cin, name)) {
        return;
    }

    if (trim(name).empty()) {
        cout << "Error: department name cannot be blank." << endl;
        return;
    }

    string parentName = "NONE";

    if (!departments.isEmpty()) {
        cout << "Enter parent department name: ";

        if (!getline(cin, parentName)) {
            return;
        }
    }

    string error;

    if (departments.addDepartment(name, parentName, error)) {
        cout << "Department added: " << trim(name) << endl;
    } else {
        cout << "Error: " << error << "." << endl;
    }
}

void searchDepartment(const DepartmentTree& departments) {
    if (departments.isEmpty()) {
        cout << "Department tree is empty." << endl;
        return;
    }

    cout << "Enter department name: ";

    string name;
    if (!getline(cin, name)) {
        return;
    }

    departments.searchDepartment(name);
}

// Asks for a start building, then runs BFS from it.
void findReachableBuildings(const CampusGraph& graph) {
    cout << "Enter starting building: ";
    string startName;
    if (!getline(cin, startName)) {
        return;
    }
    if (trim(startName).empty()) {
        cout << "Error: building name cannot be blank." << endl;
        return;
    }
    graph.bfsReachable(startName);
}

// Asks for a start and a destination, then finds the shortest route.
void findShortestPath(const CampusGraph& graph) {
    cout << "Enter starting building: ";
    string startName;
    if (!getline(cin, startName)) {
        return;
    }
    if (trim(startName).empty()) {
        cout << "Error: building name cannot be blank." << endl;
        return;
    }

    cout << "Enter destination building: ";
    string destName;
    if (!getline(cin, destName)) {
        return;
    }
    if (trim(destName).empty()) {
        cout << "Error: building name cannot be blank." << endl;
        return;
    }

    graph.shortestPath(startName, destName);
}

int main(int argc, char* argv[]) {
    // Default folder is data/. Example: ./campus testdata/collision
    string dataDir = "data";
    if (argc >= 2) {
        dataDir = argv[1];
    }

    vector<string> buildings;
    FacilityDatabase facilities;
    CampusGraph graph;
    DepartmentTree departments;

    // Required load order starts with buildings, then connections,
    // then facilities, then departments.
    loadBuildings(joinPath(dataDir, "buildings.txt"), buildings);

    graph.setBuildings(buildings);
    graph.loadConnections(joinPath(dataDir, "connections.txt"));

    facilities.loadFromFile(joinPath(dataDir, "facilities.txt"), buildings);

    departments.loadFromFile(joinPath(dataDir, "departments.txt"));

    bool running = true;
    while (running) {
        printMenu();
        string line;
        if (!getline(cin, line)) {
            break;
        }

        int choice = -1;
        if (!readChoice(line, choice)) {
            cout << "Invalid menu choice. Enter a number from the menu." << endl;
            continue;
        }

        if (choice == 1) {
            facilities.displayAll();
        } else if (choice == 2) {
            searchFacilityById(facilities);
        } else if (choice == 3) {
            searchFacilityByName(facilities);
        } else if (choice == 4) {
            searchFacilityByCategory(facilities);
        } else if (choice == 5) {
            graph.displayGraph();
        } else if (choice == 6) {
            graph.displayCountsAndDegrees();
        } else if (choice == 7) {
            findReachableBuildings(graph);
        } else if (choice == 8) {
            findShortestPath(graph);
        } else if (choice == 9) {
            addDepartment(departments);
        } else if (choice == 10) {
            searchDepartment(departments);
        } else if (choice == 11) {
            departments.displayHierarchy();
        } else if (choice == 12) {
            departments.displayPreorder();
        } else if (choice == 13) {
            departments.displayPostorder();
        } else if (choice == 14) {
            departments.displayLevelOrder();
        } else if (choice == 15) {
            departments.displayStatistics();
        } else if (choice == 16) {
            facilities.displayCategoryReport();
        } else if (choice == 17) {
            graph.connectivityReport();
        } else if (choice == 0) {
            running = false;
        } else {
            cout << "Invalid menu choice. Enter a number from the menu." << endl;
        }
    }

    return 0;
}
