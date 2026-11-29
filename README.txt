Smart Campus Navigation and Facility Analytics System - Final Submission
========================================================================

PURPOSE
-------
A C++ console program that loads campus data from four text files and lets
the user:
  - view facilities and search them by ID (custom hash table), by name, and
    by category,
  - view the campus building graph, its counts and degrees,
  - find reachable buildings and shortest paths with Breadth-First Search,
  - add, search, display, and traverse departments in a general tree
    (preorder, postorder, level-order) and view tree statistics,
  - view a facility category report and a graph connectivity report.

BUILD (UNT CSE CELL machines, Linux, or macOS)
----------------------------------------------
Using the Makefile:
    make

Without make (equivalent command):
    g++ -std=c++11 -Wall -Wextra -pedantic -Iinclude src/*.cpp -o campus

Remove compiled files:
    make clean

RUN
---
Run from the project root so the relative data/ path resolves:
    ./campus                         (loads data/ by default)
    ./campus testdata/collision      (optional data-directory argument)
    ./campus testdata/path_tie

The program loads buildings.txt, connections.txt, facilities.txt, and
departments.txt (in that order) from the data directory, prints any warnings
and one summary line per file, then shows the menu:

     1. View all facilities
     2. Search facility by ID
     3. Search facility by name
     4. Search facility by category
     5. View campus graph
     6. Display graph counts and degrees
     7. Find reachable buildings (BFS)
     8. Find shortest path (BFS)
     9. Add department
    10. Search department
    11. Display department hierarchy
    12. Preorder traversal
    13. Postorder traversal
    14. Level-order traversal
    15. Department statistics
    16. Facility category report
    17. Graph connectivity report
     0. Exit

Scripted testing example:
    printf '2\nf004\n8\nLibrary\nGym\n0\n' | ./campus

Memory check (on CELL, if Valgrind is installed):
    valgrind --leak-check=full ./campus < some_input.txt

DIRECTORY LAYOUT
----------------
    include/                Header files
    src/                    Implementation files (.cpp), including main.cpp
    data/                   The four instructor-provided input files
    testdata/               Our own test data directories:
        collision/          IDs F001, F014, F027 collide (bucket 11 of 17)
        validation/         malformed, duplicate, unknown-reference records
        empty_fields/       empty required fields in every file
        empty_files/        all four files present but empty
        missing_files/      only buildings.txt present
        empty_tree/         empty departments.txt (add root from menu)
        components/         graph with three connected components
        path_tie/           two equally short routes; highest-degree tie
        category_case/      categories differing only by capitalization
        windows_crlf/       sample data with CRLF endings and extra spaces
    Makefile
    README.txt
    CONTRIBUTIONS.txt
    design_document.txt
    code_review.txt
    test_results.txt
    .gitignore

MODULE OVERVIEW
---------------
    StringUtils        trim (spaces, tabs, \r), case conversion,
                       case-insensitive compare, split on '|'
    FileLoader         shared helpers: open file, read next record,
                       check field count / empty fields, warnings, summary
    Facility           one facility record; ID normalize/validate
    HashTable          custom separate-chaining hash table keyed by ID
    FacilityDatabase   facility list (file order) + hash table; ID, name,
                       and category search; category report
    CampusGraph        adjacency-list graph; display, degrees, BFS
                       reachability, BFS shortest path, connectivity report
    DepartmentTree     general tree (DepartmentNode); add, search,
                       hierarchy, preorder/postorder/level-order, statistics
    main.cpp           data directory, load order, menu, input handling

DESIGN SUMMARY (details in design_document.txt)
-----------------------------------------------
  Hash function:      h = 0; for each char c of the uppercase ID:
                      h = (h * 31 + c) mod capacity
  Collision strategy: separate chaining, capacity 17
                      (HashTable::DEFAULT_CAPACITY); a collision is an
                      accepted insert into a nonempty bucket
  Graph:              adjacency list (vector of neighbor-index vectors),
                      neighbors kept in connection order
  Tree:               general tree, each node holds a parent pointer and a
                      vector of child pointers in insertion order
