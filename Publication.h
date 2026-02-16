#ifndef PUBLICATION_H
#define PUBLICATION_H

#include "Author.h"
#include <string>
#include <vector>

class Publication {
private:
    std::string title;
    std::string venue;
    int year;
    std::vector<Author> authors;
    std::string doi;

public:
    Publication(const std::string& title, const std::string& venue, int year, const std::string& doi = "");
    void addAuthor(const Author& author);
    bool validateInstituteAffiliation(const std::string& institute) const;
    void displayDetails() const;

    std::string getTitle() const { return title; }
    std::string getVenue() const { return venue; }
    int getYear() const { return year; }
    std::string getDOI() const { return doi; }
    size_t getNumberOfAuthors() const { return authors.size(); }
    std::vector<Author> getAuthors() const { return authors; }
    
};

#endif // PUBLICATION_H
