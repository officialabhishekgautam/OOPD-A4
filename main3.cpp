#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>

// Structure to hold the publication data
struct Publication {
    std::string tag;
    std::string pin;
    std::string author;
    std::string doi;
    std::string journal;
    std::string pages;
    std::string title;
    std::string venue;
    std::string year;
};

// Function to trim whitespace from the start and end of a string
std::string trim(const std::string &str) {
    size_t start = str.find_first_not_of(" \t");
    size_t end = str.find_last_not_of(" \t");
    return (start == std::string::npos) ? "" : str.substr(start, end - start + 1);
}

// Function to convert a string to lowercase (for case-insensitive comparison)
std::string toLower(const std::string &str) {
    std::string lowerStr = str;
    std::transform(lowerStr.begin(), lowerStr.end(), lowerStr.begin(), ::tolower);
    return lowerStr;
}

// Function to split a CSV line into fields while properly handling commas inside quotes
std::vector<std::string> parseCSVLine(const std::string &line) {
    std::vector<std::string> fields;
    std::string field;
    bool insideQuote = false;

    for (char ch : line) {
        if (ch == '"' && (field.empty() || field.back() != '\\')) {
            insideQuote = !insideQuote; // Toggle inside quote flag
        } else if (ch == ',' && !insideQuote) {
            fields.push_back(trim(field));
            field.clear();
        } else {
            field.push_back(ch);
        }
    }

    if (!field.empty()) {
        fields.push_back(trim(field)); // Add the last field
    }

    return fields;
}

// Function to parse the CSV file into a vector of Publication structures
std::vector<Publication> parseCSV(const std::string &filename) {
    std::vector<Publication> publications;
    std::ifstream file(filename);
    
    if (!file.is_open()) {
        std::cerr << "Error opening file!" << std::endl;
        return publications;
    }

    std::string line;
    std::getline(file, line); // Skip the header

    while (std::getline(file, line)) {
        std::vector<std::string> fields = parseCSVLine(line);
        if (fields.size() >= 9) {
            Publication pub;
            pub.tag = fields[0];
            pub.pin = fields[1];
            pub.author = fields[2];
            pub.doi = fields[3];
            pub.journal = fields[4];
            pub.pages = fields[5];
            pub.title = fields[6];
            pub.venue = fields[7];
            pub.year = fields[8];

            // Trim any extra spaces in the fields
            pub.tag = trim(pub.tag);
            pub.pin = trim(pub.pin);
            pub.author = trim(pub.author);
            pub.doi = trim(pub.doi);
            pub.journal = trim(pub.journal);
            pub.pages = trim(pub.pages);
            pub.title = trim(pub.title);
            pub.venue = trim(pub.venue);
            pub.year = trim(pub.year);

            publications.push_back(pub);
        }
    }

    file.close();
    return publications;
}

// Function to split authors into a list of individual authors
std::vector<std::string> getAuthorsList(const std::string &authors) {
    std::vector<std::string> authorList;
    std::stringstream ss(authors);
    std::string author;
    while (std::getline(ss, author, ',')) {
        authorList.push_back(trim(author));
    }
    return authorList;
}

// Function to search for publications by author name(s)
void searchByAuthors(const std::vector<Publication>& publications, const std::vector<std::string>& searchAuthors) {
    bool foundAny = false;

    // Convert all authors to lowercase for case-insensitive comparison
    std::vector<std::string> lowerSearchAuthors;
    for (const auto& author : searchAuthors) {
        lowerSearchAuthors.push_back(toLower(author));
    }

    // Group the publications by author
    for (const auto& searchAuthor : lowerSearchAuthors) {
        bool foundForAuthor = false;
        int totalCoAuthors = 0;
        int papersCount = 0;
        
        std::cout << "\nPublications for author: " << searchAuthor << "\n";
        std::cout << "----------------------------\n";

        for (const auto& pub : publications) {
            std::string lowerAuthor = toLower(pub.author); // Convert the author field to lowercase
            if (lowerAuthor.find(searchAuthor) != std::string::npos) { // Case-insensitive search
                foundForAuthor = true;
                papersCount++;

                // Print publication details
                std::cout << "\nPublication: \n";
                std::cout << "Tag: " << pub.tag << "\n";
                std::cout << "PIN: " << pub.pin << "\n";
                std::cout << "Author(s): " << pub.author << "\n";
                std::cout << "DOI: " << pub.doi << "\n";
                std::cout << "Journal: " << pub.journal << "\n";
                std::cout << "Pages: " << pub.pages << "\n";
                std::cout << "Title: " << pub.title << "\n";
                std::cout << "Venue: " << pub.venue << "\n";
                std::cout << "Year: " << pub.year << "\n";
                std::cout << "----------------------------\n";

                // Calculate number of co-authors for the publication
                std::vector<std::string> authorsList = getAuthorsList(pub.author);
                int coAuthors = authorsList.size() - 1; // excluding the main author
                totalCoAuthors += coAuthors;
            }
        }

        if (foundForAuthor) {
            // Calculate and display the average number of co-authors
            if (papersCount > 0) {
                double avgCoAuthors = static_cast<double>(totalCoAuthors) / papersCount;
                std::cout << "\nAverage number of co-authors for the publications by " << searchAuthor << ": " << avgCoAuthors << "\n";
            }
        } else {
            std::cout << "No publications found for this author.\n";
        }
    }

}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <author1> [author2] [author3] ..." << std::endl;
        return 1;
    }

    // Parse the list of authors from command-line arguments
    std::vector<std::string> authors;
    for (int i = 1; i < argc; ++i) {
        authors.push_back(argv[i]);
    }

    // Load the publications from the CSV file
    std::string filename = "publications.csv"; // Path to your CSV file
    std::vector<Publication> publications = parseCSV(filename);
    
    if (publications.empty()) {
        std::cerr << "No publications data found!" << std::endl;
        return 1;
    }

    // Search for publications by the provided authors
    searchByAuthors(publications, authors);

    return 0;
}
