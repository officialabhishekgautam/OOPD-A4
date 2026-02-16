#include "Publication.h"
#include <iostream>
#include <set>
#include <cassert>

Publication::Publication(const std::string& title, const std::string& venue, int year, const std::string& doi)
    : title(title), venue(venue), year(year), doi(doi) {}

void Publication::addAuthor(const Author& author) {
    authors.push_back(author);
}

bool Publication::validateInstituteAffiliation(const std::string& institute) const {
    bool validAffiliation = false;  // Start by assuming no valid affiliation.
    std::set<std::string> uniqueAuthors;
    
    // Iterate over authors to check for duplicates and institute affiliation
    for (const auto& author : authors) {
        // Check for duplicate authors
        if (uniqueAuthors.find(author.getName()) != uniqueAuthors.end()) {
            assert(false && "Invalid bib file: Duplicate author in publication.");
        }
        uniqueAuthors.insert(author.getName());

        std::string affiliation = author.getAffiliation();
        
        // If affiliation is "Unknown", it's considered invalid
        if (affiliation == "Unknown") {
            std::cout << "Error: Author " << author.getName() << " has no valid affiliation (Unknown).\n";
            return false;  // Invalid case: author has "Unknown" as affiliation
        }

        // Check if the affiliation matches the passed-in institute name
        if (affiliation == institute) {
            validAffiliation = true;  // Set to true if we find an author from the passed-in institute
        }
    }

    // If no author from the passed-in institute was found, print an error and raise an assertion
    if (!validAffiliation) {
        std::cout << "Error: No author from " << institute << " found in this publication.\n";
    }

    assert(validAffiliation && "Invalid bib file: No author belongs to the specified institute.");
    
    return validAffiliation;
}

void Publication::displayDetails() const {
    std::cout << "Title: " << title << "\n"
              << "Venue: " << venue << "\n"
              << "Year: " << year << "\n"
              << "DOI: " << (doi.empty() ? "None" : doi) << "\n"
              << "Number of Authors: " << authors.size() << "\n"
              << "Authors:\n";
    for (const auto& author : authors) {
        std::cout << "- " << author.getName() << " (" << author.getAffiliation() << ")\n";
    }
}
