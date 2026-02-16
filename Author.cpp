#include "Author.h"
#include <iostream>

Author::Author(const std::string& name, const std::string& affiliation)
    : name(name), affiliation(affiliation) {
    // Assert that the affiliation is provided
    assert(!affiliation.empty() && "Author must have an affiliation.");
}

std::string Author::getName() const {
    return name;
}

std::string Author::getAffiliation() const {
    return affiliation;
}

bool Author::isFromInstitute(const std::string& institute) const {
    return affiliation == institute;
}
