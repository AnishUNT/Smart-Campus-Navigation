// FacilityDatabase.cpp
// Purpose: Loading, display, and ID search for facilities.
// Author:  Anish Sandaka

#include "FacilityDatabase.h"
#include "StringUtils.h"

#include <iomanip>
#include <iostream>
#include <sstream>

// Starts with an empty list and an empty hash table.
FacilityDatabase::FacilityDatabase() : table(HashTable::DEFAULT_CAPACITY) {}

// Reads facilities.txt (ID|Name|Building|Category).
LoadStats FacilityDatabase::loadFromFile(const std::string& path, const std::string& fileName,
                                         const CampusGraph& graph) {
    LoadStats stats;
    std::ifstream input;
    if (!FileLoader::openFile(input, path, fileName)) {
        return stats;
    }
    std::vector<std::string> fields;
    int lineNumber = 0;
    while (FileLoader::readRecord(input, lineNumber, fields)) {
        std::string reason = FileLoader::checkFields(fields, 4);
        if (reason.empty()) {
            reason = addFacilityRecord(fields, graph);
        }
        FileLoader::countRecord(stats, fileName, lineNumber, reason);
    }
    return stats;
}

// Checks one record in this order: ID format, unknown building, duplicate ID.
// Adds it if it is OK. Returns "" if accepted, otherwise the reason.
std::string FacilityDatabase::addFacilityRecord(const std::vector<std::string>& fields,
                                                const CampusGraph& graph) {
    std::string id = Facility::normalizeId(fields[0]);
    std::string name = fields[1];
    std::string buildingInput = fields[2];
    std::string category = fields[3];

    if (!Facility::isValidId(id)) {
        return "invalid facility ID '" + fields[0] +
               "' (must be F followed by exactly three digits)";
    }
    int buildingIndex = graph.findBuilding(buildingInput);
    if (buildingIndex < 0) {
        return "unknown building '" + buildingInput + "' for facility " + id;
    }
    Facility facility(id, name, graph.getBuildingName(buildingIndex), category);
    if (!table.insert(facility)) {
        return "duplicate facility ID " + id + " (first record kept)";
    }
    facilities.push_back(facility);
    return "";
}

// Prints facilities in the order they were accepted.
void FacilityDatabase::displayAll() const {
    if (facilities.empty()) {
        std::cout << "No facilities are loaded." << std::endl;
        std::cout << "Total facilities: 0" << std::endl;
        return;
    }
    std::cout << "ID | Name | Building | Category" << std::endl;
    for (std::size_t i = 0; i < facilities.size(); ++i) {
        std::cout << facilities[i].toString() << std::endl;
    }
    std::cout << "Total facilities: " << facilities.size() << std::endl;
}

// Normalizes, validates, then uses the hash table (never a scan).
void FacilityDatabase::searchById(const std::string& rawInput) const {
    std::string id = Facility::normalizeId(rawInput);
    if (id.empty()) {
        std::cout << "Error: facility ID cannot be blank." << std::endl;
        return;
    }
    if (!Facility::isValidId(id)) {
        std::cout << "Invalid format: '" << StringUtils::trim(rawInput)
                  << "'. An ID is F followed by exactly three digits (e.g. F001)." << std::endl;
        return;
    }
    const Facility* found = table.find(id);
    if (found == nullptr) {
        std::cout << "Not found: no facility with ID " << id << "." << std::endl;
        return;
    }
    std::cout << "Found: " << found->getId() << " | " << found->getName() << " | "
              << found->getBuilding() << " | " << found->getCategory() << std::endl;
}

// Simple scan over all facilities, comparing names ignoring case.
void FacilityDatabase::searchByName(const std::string& rawInput) const {
    std::string target = StringUtils::trim(rawInput);
    std::string targetLower = StringUtils::toLower(target);

    // Exact matches first (whole name, ignoring case).
    int exactCount = 0;
    for (int i = 0; i < (int)facilities.size(); i++) {
        if (StringUtils::equalsIgnoreCase(facilities[i].getName(), target)) {
            if (exactCount == 0) {
                std::cout << "Facilities named \"" << target << "\":" << std::endl;
            }
            std::cout << facilities[i].toString() << std::endl;
            exactCount++;
        }
    }
    if (exactCount == 0) {
        std::cout << "No facility is named \"" << target << "\"." << std::endl;
    }
    std::cout << "Matches: " << exactCount << std::endl;

    // Partial matches: the name contains the text but is not an exact match.
    int partialCount = 0;
    for (int i = 0; i < (int)facilities.size(); i++) {
        std::string nameLower = StringUtils::toLower(facilities[i].getName());
        bool isExact = StringUtils::equalsIgnoreCase(facilities[i].getName(), target);
        if (!isExact && nameLower.find(targetLower) != std::string::npos) {
            if (partialCount == 0) {
                std::cout << "Partial matches (name contains \"" << target << "\"):" << std::endl;
            }
            std::cout << facilities[i].toString() << std::endl;
            partialCount++;
        }
    }
    if (partialCount > 0) {
        std::cout << "Partial matches: " << partialCount << std::endl;
    }
}

// Simple scan over all facilities, comparing categories ignoring case.
void FacilityDatabase::searchByCategory(const std::string& rawInput) const {
    std::string target = StringUtils::trim(rawInput);
    int matchCount = 0;
    for (int i = 0; i < (int)facilities.size(); i++) {
        if (StringUtils::equalsIgnoreCase(facilities[i].getCategory(), target)) {
            if (matchCount == 0) {
                std::cout << "Facilities in category \"" << facilities[i].getCategory()
                          << "\":" << std::endl;
            }
            std::cout << facilities[i].toString() << std::endl;
            matchCount++;
        }
    }
    if (matchCount == 0) {
        std::cout << "No facilities found in category \"" << target << "\"." << std::endl;
    }
    std::cout << "Matches: " << matchCount << std::endl;
}

// Groups categories ignoring case. categoryNames keeps the first accepted
// spelling and categoryCounts the matching count (same index).
void FacilityDatabase::displayCategoryReport() const {
    std::cout << "Facility Category Report" << std::endl;
    if (facilities.empty()) {
        std::cout << "No facilities are available." << std::endl;
        std::cout << "Total: 0" << std::endl;
        return;
    }

    std::vector<std::string> categoryNames;
    std::vector<int> categoryCounts;
    for (int i = 0; i < (int)facilities.size(); i++) {
        const std::string& category = facilities[i].getCategory();
        int found = -1;
        for (int j = 0; j < (int)categoryNames.size(); j++) {
            if (StringUtils::equalsIgnoreCase(categoryNames[j], category)) {
                found = j;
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

    int total = (int)facilities.size();   // never 0 here (checked above)
    std::cout << std::left << std::setw(28) << "Category" << std::right
              << std::setw(7) << "Count" << std::setw(12) << "Percentage" << std::endl;
    std::cout << std::fixed << std::setprecision(1);
    for (int i = 0; i < (int)categoryNames.size(); i++) {
        double percent = 100.0 * categoryCounts[i] / total;
        std::cout << std::left << std::setw(28) << categoryNames[i] << std::right
                  << std::setw(7) << categoryCounts[i]
                  << std::setw(11) << percent << "%" << std::endl;
    }
    std::cout << std::left << std::setw(28) << "Total" << std::right
              << std::setw(7) << total << std::setw(11) << 100.0 << "%" << std::endl;
    // Restore default number formatting for later output.
    std::cout.unsetf(std::ios::fixed);
    std::cout << std::setprecision(6);
}

// Builds the HASH-7 diagnostic text.
std::string FacilityDatabase::diagnosticText() const {
    std::ostringstream out;
    out << "(hash capacity " << table.getCapacity() << ", entries " << table.getSize()
        << ", collisions " << table.getCollisions() << ")";
    return out.str();
}

// Number of accepted facilities.
int FacilityDatabase::count() const {
    return static_cast<int>(facilities.size());
}

// Read-only access to the table.
const HashTable& FacilityDatabase::getTable() const {
    return table;
}
