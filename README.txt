Smart Campus Navigation and Facility Analytics System
Project 2, Milestone 1

Purpose
This program can read in campus text files and look up facilities by ID, as well as show how the various campus buildings are connected.
The ID lookup uses a custom hash table with separate chaining. Building names
are loaded first so a facility can only refer to an accepted building.
The campus is represented as an undirected graph, stored as an adjacency list. The user can view the graph, get counts and degrees of vertices, and perform a BFS to find out which other buildings are reachable from a given building.

The department hierarchy is a general tree. The user can add a department, search for one, print the indented hierarchy, and run a preorder traversal.

Directory layout
include/     header files
src/         implementation files, including main.cpp
data/        instructor files (do not edit)
testdata/    our own test directories
    collision/   IDs that share a bucket, plus a duplicate ID
    bad/         duplicate buildings, bad facility lines, a Windows line ending
    graph_bad/   bad connections: duplicates, reversed, self, unknown, wrong fields
    graph_multi/ several connected components
    graph_empty/ buildings with an empty connections file
    graph_nobuildings/ an empty buildings file
    department-empty/   empty departments.txt
    department-invalid/ bad department lines
    department-missing/ departments.txt is absent

Build
From the project root, on a CELL machine or locally:

    make

Or without make:

    g++ -std=c++11 -Wall -Wextra -Iinclude -o campus src/main.cpp src/StringUtil.cpp src/Facility.cpp src/HashTable.cpp src/FacilityDatabase.cpp src/CampusGraph.cpp src/DepartmentTree.cpp

Run
The data directory is optional. If you leave it off, the program reads data/.

    ./campus
    ./campus data
    ./campus testdata/collision
    ./campus testdata/bad
    ./campus testdata/graph_bad
    ./campus testdata/department-invalid

Menu
This branch uses the Final menu numbers.
1 view facilities. 2 search by ID. 3 search by name. 4 search by category.
5, 6, and 7 are the graph options. 16 is the facility category report.
9 through 12 are the department options that are already built.
8, 13, 14, 15, and 17 are Final options still to be added.
0 exits.
Type a full line at every prompt. Names and IDs can include spaces.
A blank line, a word, or a number that is not on the menu prints an error
and shows the menu again.
