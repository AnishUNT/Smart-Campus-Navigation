// FacilityDatabase.h
// Purpose: Holds all accepted facilities in file order (for display) and the
//          custom ID hash table (for lookup). Loads facilities.txt and
//          provides ID, name, and category search and the category report.
// Author:  Anish Sandaka

#ifndef FACILITY_DATABASE_H
#define FACILITY_DATABASE_H

#include "CampusGraph.h"
#include "Facility.h"
#include "FileLoader.h"
#include "HashTable.h"

#include <string>
#include <vector>

class FacilityDatabase {
public:
    // Creates an empty database; the hash table uses its default capacity.
    FacilityDatabase();

    // Loads facilities.txt. Buildings are validated against the graph and
    // stored with the spelling from buildings.txt.
    LoadStats loadFromFile(const std::string& path, const std::string& fileName,
                           const CampusGraph& graph);

    // Displays every facility in file order with a total (FAC-2).
    void displayAll() const;

    // Searches by ID using the hash table and prints one of three outcomes:
    // invalid format, not found, or found (FAC-3).
    void searchById(const std::string& rawInput) const;

    // Searches by complete name ignoring case and outer whitespace (FAC-4).
    // Prints exact matches in file order with a count, then any facilities
    // whose name contains the text (partial matches) with their own count.
    void searchByName(const std::string& rawInput) const;

    // Searches by complete category ignoring case and outer whitespace
    // (FAC-5). Prints matching facilities in file order and the count.
    void searchByCategory(const std::string& rawInput) const;

    // Prints each distinct category (grouped ignoring case, first accepted
    // spelling kept) with its count and percentage, then the total (RPT-1).
    void displayCategoryReport() const;

    // Returns "(hash capacity C, entries N, collisions K)" for the summary.
    std::string diagnosticText() const;

    // Number of accepted facilities.
    int count() const;

    // Read-only access to the hash table (diagnostics).
    const HashTable& getTable() const;

private:
    // Validates and adds one record from facilities.txt.
    std::string addFacilityRecord(const std::vector<std::string>& fields,
                                  const CampusGraph& graph);

    std::vector<Facility> facilities;   // file order
    HashTable table;                    // ID lookup
};

#endif
