#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <set>
#include <cassert>
#include <regex>
#include <stack>
#include <algorithm>

#include "BibParser.h"

// Implementation of all member functions

std::string BibParser::trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\n\r");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \t\n\r");
    return str.substr(first, (last - first + 1));
}

std::string BibParser::cleanValue(const std::string& value) {
    return trim(value);
}

void BibParser::loadFacultyList(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error opening faculty file: " << filename << std::endl;
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        // Assuming faculty names are in the first column in faculty.csv
        // Each name is on a new line
        facultyList.insert(trim(line));  // Add faculty name to the set
    }

    file.close();
}

void BibParser::validateBraces(const std::string& content) {
    std::stack<char> braces;
    bool inQuote = false;
    
    for (size_t i = 0; i < content.length(); i++) {
        char c = content[i];
        
        if (c == '"') {
            inQuote = !inQuote;
            continue;
        }
        
        if (inQuote) continue;
        
        if (c == '{') {
            braces.push(c);
        } else if (c == '}') {
            if (braces.empty()) {
                throw BibParseError("Unmatched closing brace at position " + std::to_string(i));
            }
            braces.pop();
        }
    }
    
    if (!braces.empty()) {
        throw BibParseError("Unmatched opening brace(s): " + std::to_string(braces.size()) + " remaining");
    }
}

void BibParser::validateCommas(const std::string& content) {
    bool inBrace = false;
    bool inQuote = false;
    bool afterComma = false;
    
    for (size_t i = 0; i < content.length(); i++) {
        char c = content[i];
        
        if (c == '"') {
            inQuote = !inQuote;
            continue;
        }
        
        if (c == '{') {
            inBrace = true;
        } else if (c == '}') {
            inBrace = false;
        } else if (c == ',') {
            if (!inBrace && !inQuote) {
                if (afterComma) {
                    throw BibParseError("Consecutive commas found at position " + std::to_string(i));
                }
                afterComma = true;
            }
        } else if (!std::isspace(c)) {
            afterComma = false;
        }
    }
}

void BibParser::validateEntry(const std::string& content) {
    validateBraces(content);
    validateCommas(content);
}

std::vector<std::string> BibParser::getAllFields(const std::vector<BibEntry>& entries) {
    std::vector<std::string> fields;
    for (const auto& entry : entries) {
        for (const auto& field : entry.fields) {
            if (std::find(fields.begin(), fields.end(), field.first) == fields.end()) {
                fields.push_back(field.first);
            }
        }
    }
    std::sort(fields.begin(), fields.end());
    return fields;
}

std::vector<std::string> BibParser::splitAuthors(const std::string& authorString) {
    std::vector<std::string> authors;
    std::string currentAuthor;
    
    // Split by comma but handle spaces
    for (size_t i = 0; i < authorString.length(); i++) {
        if (authorString[i] == ',') {
            if (!currentAuthor.empty()) {
                authors.push_back(trim(currentAuthor));
                currentAuthor.clear();
            }
        } else {
            currentAuthor += authorString[i];
        }
    }
    
    // Don't forget the last author
    if (!currentAuthor.empty()) {
        authors.push_back(trim(currentAuthor));
    }
    
    return authors;
}

void BibParser::validateFacultyAuthor(const std::string& authors) {
    std::vector<std::string> authorList = splitAuthors(authors);

    bool validAuthorFound = false;
    for (const auto& author : authorList) {
        // Check if the author is in the faculty list
        if (facultyList.find(author) != facultyList.end()) {
            validAuthorFound = true;
            break;
        }
    }

    if (!validAuthorFound) {
        throw BibParseError("No author from the affiliated faculty found: " + authors);
    }
}


void BibParser::validateAuthors(const std::string& authors) {
    std::vector<std::string> authorList = splitAuthors(authors);
    
    // Create a set to track unique authors
    std::set<std::string> uniqueAuthors;
    
    for (const auto& author : authorList) {
        // If author is already in the set, it's a duplicate
        if (uniqueAuthors.find(author) != uniqueAuthors.end()) {
            throw BibParseError("Duplicate author found: " + author);
        }
        uniqueAuthors.insert(author);
    }
}

BibEntry BibParser::parseEntry(std::string& content) {
    try {
        validateEntry(content);
    } catch (const BibParseError& e) {
        std::cerr << "Invalid BibTeX entry: " << e.what() << std::endl;
        assert(false && "Invalid BibTeX entry");
    }
    
    BibEntry entry;
    
    std::regex tagRegex("@([^{]+)\\{([^,]+),");
    std::smatch match;
    if (std::regex_search(content, match, tagRegex)) {
        entry.tag = "@" + match[1].str();
        entry.pin = match[2].str();
    }
    
    size_t pos = content.find(entry.pin) + entry.pin.length();
    std::string fieldsContent = content.substr(pos);
    
    std::regex fieldRegex("(\\w+)\\s*=\\s*\\{([^}]+)\\}");
    std::string::const_iterator searchStart(fieldsContent.cbegin());
    while (std::regex_search(searchStart, fieldsContent.cend(), match, fieldRegex)) {
        std::string key = trim(match[1].str());
        std::string value = cleanValue(match[2].str());
        
        // Check for duplicate authors in the author field
        if (key == "author") {
            try {
                validateAuthors(value);
                validateFacultyAuthor(value);  // Check if the author is in the faculty list
            } catch (const BibParseError& e) {
                std::cerr << "Invalid BibTeX entry: " << e.what() << std::endl;
                assert(false);
            }
        }
        
        entry.fields[key] = value;
        searchStart = match.suffix().first;
    }
    
    return entry;
}

std::vector<BibEntry> BibParser::parse(const std::string& filename) {
    std::vector<BibEntry> entries;
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error opening file: " << filename << std::endl;
        return entries;
    }

    std::string content;
    std::string line;
    while (std::getline(file, line)) {
        if (line.find("@") == 0) {
            if (!content.empty()) {
                entries.push_back(parseEntry(content));
            }
            content = line + "\n";
        } else if (!line.empty()) {
            content += line + "\n";
        }
    }
    
    if (!content.empty()) {
        entries.push_back(parseEntry(content));
    }
    
    file.close();
    return entries;
}

void BibParser::displayEntries(const std::vector<BibEntry>& entries) {
    for (const auto& entry : entries) {
        std::cout << "Tag: " << entry.tag << "\n";
        std::cout << "Pin: " << entry.pin << "\n";
        std::cout << "Fields:\n";
        for (const auto& field : entry.fields) {
            std::cout << "  " << field.first << " = " << field.second << "\n";
        }
        std::cout << "\n";
    }
}

bool BibParser::saveToCSV(const std::vector<BibEntry>& entries, const std::string& filename) {
    if (entries.empty()) return false;
    
    std::ofstream file(filename);
    if (!file.is_open()) return false;
    
    std::vector<std::string> allFields = getAllFields(entries);
    
    file << "tag,pin";
    for (const auto& field : allFields) {
        file << "," << field;
    }
    file << "\n";
    
    for (const auto& entry : entries) {
        file << entry.tag << "," << entry.pin;
        for (const auto& field : allFields) {
            file << ",";
            auto it = entry.fields.find(field);
            if (it != entry.fields.end()) {
                // Escape quotes and wrap in quotes
                std::string value = it->second;
                std::string::size_type pos = 0;
                while ((pos = value.find("\"", pos)) != std::string::npos) {
                    value.replace(pos, 1, "\"\"");
                    pos += 2;
                }
                file << "\"" << value << "\"";
            }
        }
        file << "\n";
    }
    
    file.close();
    return true;
}

int main() {
    BibParser parser;

    // Load the faculty list from the CSV file
    parser.loadFacultyList("faculty.csv");

    std::vector<BibEntry> entries = parser.parse("sample.bib");
    
    std::cout << "Parsed Entries:\n\n";
    parser.displayEntries(entries);
    
    if (parser.saveToCSV(entries, "publications.csv")) {
        std::cout << "\nEntries successfully saved to publications.csv\n";
    } else {
        std::cout << "\nError saving to CSV file\n";
    }
    
    return 0;
}