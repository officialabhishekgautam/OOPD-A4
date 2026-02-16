# COMMANDS TO RUN Script.sh ( cd bashfile: in WSL )

    chmod -x script.sh

    ./script.sh


# COMMAND TO RUN Makefile

    make

# COMMANDS TO CLEAR

    rm -f *.o debug optimized

    make clean ( BASH Terminal)

# QUESTION  1

## DIRECTORY STRUCTURE

/ROOT
    ├── Author.cpp
    ├── Author.h
    ├── main.cpp
    ├── Publication.cpp
    ├── Publication.h
    └── Makefile.mk

## COMMANDS TO RUN 

    g++ .\main.cpp .\Author.cpp .\Publication.cpp -o ques1

    .\ques1.exe 

## WORKING OF QUESTION 1

- Takes hardcoded publication input
- CHECK FOR affiliation Institute IIITD CASES
- Save valid publications to (valid_publications.csv)

## INVALID CASES OF QUESTION 1

    Affiliation are IIITD & Missing Affiliation. NOT VALID CASE

    // Create a publication pub2
    Publication pub2("Sample Name 2", "IEEE Conference", 2024, "10.1234/example2.doi");

    pub2.addAuthor(Author("Ayush", "IIITD"));
    pub2.addAuthor(Author("Prajwal", ""));  //missing affiliation
    pub2.validateInstituteAffiliation(institute);

    ----------------------------------------------------------------------

    nAffiliation are NSUT & DTU. NOT VALID CASE

    // Create a publication pub3
    Publication pub3("Sample Name 3", "IEEE Conference", 2024, "10.1234/example.doi");

    pub3.addAuthor(Author("Charlie Johnson", "NSUT")); //not from validation institute
    pub3.addAuthor(Author("Bob Brown", "DTU")); //not from validation institute
    pub3.validateInstituteAffiliation(institute);

-------------------------------------------------------------------------------------------------------------------

# QUESTION  2

## ADDED FILES

/ROOT
    ├── BibParser.h
    ├── main2.cpp
    ├── publist.bib ( having errors )
    ├── sample.bib ( correct form )
    └── faculty.csv
    
## COMMANDS TO RUN 

    g++ main2.cpp -o bibparser

    .\bibparser.exe

## WORKING OF QUESTION 2

- parse sample.bib file
- check for errors and invalid cases like }, commas
- check from faculty.csv that there should be atleast 1 faculty member from affiliated INstitute.
- If everything is valid, Save data structure in publications.csv

## INVALID CASES FOR QUESTION 2 ( make chnages in sample.bib )

    @InPROCEEDINGS{comsnets22,
    title={Fast Efficient Online Selection of Sensors for Transmitter Localization},
    venue={International Conference on Communication Systems \& Networks},
    author={Arani Bhattacharya, Abhishek Maji},
    year={2022},
    doi={10.1109/COMSNETS53615.2022.9668385}} //extra braces
    }} //extra braces

    Invalid BibTeX entry: Unmatched closing brace at position 298
    Assertion failed: false && "Invalid BibTeX entry", file main2.cpp, line 183

    ----------------------------------------------------------------------------

    @InPROCEEDINGS{comsnets22,
    title={Fast Efficient Online Selection of Sensors for Transmitter Localization},
    venue={International Conference on Communication Systems \& Networks},
    author={Arani Bhattacharya, Abhishek Maji},, //added commas
    year={2022},
    doi={10.1109/COMSNETS53615.2022.9668385}
    }
    
    Invalid BibTeX entry: Consecutive commas found at position 234
    Assertion failed: false && "Invalid BibTeX entry", file main2.cpp, line 183

    ---------------------------------------------------------------------------

    @InPROCEEDINGS{comsnets22,
    title={Fast Efficient Online Selection of Sensors for Transmitter Localization},
    venue={International Conference on Communication Systems \& Networks},
    author={Abhishek Maji}, //remove Arani Bhattacharya from here
    year={2022},
    doi={10.1109/COMSNETS53615.2022.9668385}
    }

    Invalid BibTeX entry: No author from the affiliated faculty found: Abhishek Maji
    Assertion failed: false, file main2.cpp, line 211

-------------------------------------------------------------------------------------------------------------------

# QUESTION  3

## ADDED FILES

/ROOT
    └── main3.cpp
    
## COMMANDS TO RUN 

    g++ main3.cpp -o search         

    ./search "Arani Bhattacharya" "Abhishek Maji"

## WORKING OF QUESTION 2

- reads (publications.csv) created in Question2
- akes input via command-line arguments (multiple authors)
- For each author, display their publication details.
- Calculate the average number of co-authors for each publication they are listed on.
- handle errors if author is not found.

# RESOURCES : OPEN SOURCE & Chat GPT