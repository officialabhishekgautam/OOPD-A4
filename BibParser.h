#ifndef BIB_PARSER_H
#define BIB_PARSER_H

#include <string>
#include <vector>
#include <map>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <set>

class BibParseError : public std::runtime_error {
public:
    explicit BibParseError(const std::string& msg) : std::runtime_error(msg) {}
};

class BibEntry {
public:
    std::string tag;
    std::string pin;
    std::map<std::string, std::string> fields;
};

// First include the BibParser class definition

class BibParser {
public:
    BibParser() = default;
    std::vector<BibEntry> parse(const std::string& filename);
    // Load faculty names from a CSV file
    void loadFacultyList(const std::string& filename);
    // New validation method to check if at least one author is from the faculty list
    void validateFacultyAuthor(const std::string& authors);
    bool saveToCSV(const std::vector<BibEntry>& entries, const std::string& filename);
    void displayEntries(const std::vector<BibEntry>& entries);

private:
    std::string trim(const std::string& str);
    std::string cleanValue(const std::string& value);
    BibEntry parseEntry(std::string& content);
    std::vector<std::string> getAllFields(const std::vector<BibEntry>& entries);
    std::set<std::string> facultyList;  // Store faculty names
    void validateBraces(const std::string& content);
    void validateCommas(const std::string& content);
    void validateEntry(const std::string& content);
    void validateAuthors(const std::string& authors);
    std::vector<std::string> splitAuthors(const std::string& authorString);
};

#endif // BIB_PARSER_H