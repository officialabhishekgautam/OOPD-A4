#include "Publication.h"
#include "Author.h"
#include <iostream>
#include <fstream>
#include <vector>

// Function to save valid publications to a CSV file
void savePublicationsToCSV(const std::vector<Publication>& publications, const std::string& filePath) {
    std::ofstream file(filePath);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filePath << " for writing.\n";
        return;
    }

    // Write the header row
    file << "Title,Venue,Year,DOI,Number of Authors,Authors\n";

    for (const auto& pub : publications) {
        file << "\"" << pub.getTitle() << "\",";    // Title
        file << "\"" << pub.getVenue() << "\",";   // Venue
        file << pub.getYear() << ",";              // Year
        file << "\"" << pub.getDOI() << "\",";     // DOI
        file << pub.getNumberOfAuthors() << ",";   // Number of Authors

        // Write authors
        file << "\"";
        for (const auto& author : pub.getAuthors()) {
            file << author.getName() << " (" << author.getAffiliation() << "), ";
        }
        file.seekp(-2, std::ios_base::cur); // Remove the trailing ", "
        file << "\"\n";
    }

    file.close();
    std::cout << "Publications saved to " << filePath << "\n\n";
}

int main() {
    std::vector<Publication> validPublications;
    std::string institute = "IIITD";

    ///*

    std::cout << "\nAffiliation are IIITD & DTU. VALID CASE \n\n" ;

    // Create a publication pub1
    Publication pub1("Advanced C++ Programming", "IEEE Conference", 2024, "10.1234/example.doi");

    pub1.addAuthor(Author("Abhishek", "IIITD"));
    pub1.addAuthor(Author("Raftaar", "DTU"));
    pub1.validateInstituteAffiliation("IIITD");

    if (!pub1.validateInstituteAffiliation(institute)) {
        std::cerr << "Error: At least one author must have the institute's affiliation.\n";
    }

    else {
        pub1.displayDetails();
        validPublications.push_back(pub1); // Add to valid publications if valid
        std::cout << "\npublication added for saving!\n\n" ;
    } 

    //*/

    /*

    std::cout << "\nAffiliation are IIITD & Missing Affiliation. NOT VALID CASE \n\n" ;

    // Create a publication pub2
    Publication pub2("Sample Name 2", "IEEE Conference", 2024, "10.1234/example2.doi");

    pub2.addAuthor(Author("Ayush", "IIITD"));
    pub2.addAuthor(Author("Prajwal", ""));  //missing affiliation
    pub2.validateInstituteAffiliation(institute);

    if (!pub2.validateInstituteAffiliation(institute)) {
        std::cerr << "Error: At least one author must have the institute's affiliation.\n";
    }
    pub2.displayDetails();

    */

    /*

    std::cout << "\nAffiliation are NSUT & DTU. NOT VALID CASE \n\n" ;

    // Create a publication pub3
    Publication pub3("Sample Name 3", "IEEE Conference", 2024, "10.1234/example.doi");

    pub3.addAuthor(Author("Charlie Johnson", "NSUT")); //not from validation institute
    pub3.addAuthor(Author("Bob Brown", "DTU")); //not from validation institute
    pub3.validateInstituteAffiliation(institute);

    if (!pub3.validateInstituteAffiliation(institute)) {
        std::cerr << "Error: At least one author must have the institute's affiliation.\n";
    }
    pub3.displayDetails();

    */

    // Create a publication pub4
    Publication pub4("Research Paper 1", "IEEE Conference", 2023, "10.1234/example4.doi");

    pub4.addAuthor(Author("Yash", "IIITD"));
    pub4.addAuthor(Author("Sumit Panwar", "KIIT"));
    pub4.validateInstituteAffiliation("IIITD");

    if (!pub4.validateInstituteAffiliation(institute)) {
        std::cerr << "Error: At least one author must have the institute's affiliation.\n";
    }

    else {
        pub4.displayDetails();
        validPublications.push_back(pub4); // Add to valid publications if valid
        std::cout << "\npublication added for saving!\n\n" ;
    }

    // Create a publication pub5
    Publication pub5("Research Paper 2", "IEEE Conference", 2024, "10.1234/example5.doi");

    pub5.addAuthor(Author("TBSM", "IIITD"));
    pub5.addAuthor(Author("Ash Patil", "GDG"));
    pub5.validateInstituteAffiliation("IIITD");

    if (!pub5.validateInstituteAffiliation(institute)) {
        std::cerr << "Error: At least one author must have the institute's affiliation.\n";
    }

    else {
        pub5.displayDetails();
        validPublications.push_back(pub5); // Add to valid publications if valid
        std::cout << "\npublication added for saving!\n\n" ;
    }

    // Create a publication pub6
    Publication pub6("UX Paper", "IEEE Conference", 2024, "10.1234/example6.doi");

    pub6.addAuthor(Author("Sharad Verma", "IIITD"));
    pub6.addAuthor(Author("Aditi Singh", "NSUT"));
    pub6.validateInstituteAffiliation("IIITD");

    if (!pub6.validateInstituteAffiliation(institute)) {
        std::cerr << "Error: At least one author must have the institute's affiliation.\n";
    }

    else {
        pub6.displayDetails();
        validPublications.push_back(pub6); // Add to valid publications if valid
        std::cout << "\npublication added for saving!\n\n" ;
    }

    std::cout << "\n" ;

    // Save valid publications to a CSV file
    savePublicationsToCSV(validPublications, "valid_publications.csv");

    return 0;
}
