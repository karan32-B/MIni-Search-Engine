#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>

// Using namespace std allows us to omit the "std::" prefix
using namespace std;

// String ko lowercase mein convert karne ka simple loop
string toLowerCase(string str) {
    for (int i = 0; i < str.length(); i++) {
        str[i] = tolower(str[i]); // Har ek character ko ek-ek karke convert karega
    }
    return str;
}

int main() {
    // 1. Setup file and user input variables
    string filename = "sample.txt"; 
    string searchWord;
    
    // Try to open the file for reading
    ifstream file(filename);
    
    // 2. If the file does NOT exist, automatically create it!
    if (!file.is_open()) {
        cout << "[System] '" << filename << "' was not found." << endl;
        cout << "[System] Automatically generating a default sample file for you..." << endl << endl;
        
        // Open file in write mode to create it
        ofstream create_file(filename);
        
        if (create_file.is_open()) {
            // Default sample lines jisme C++ words bhi hain
            create_file << "Welcome to my c++ code style" << endl;
            create_file << "Today is Day 15, and we are building a Mini Search Engine." << endl;
            create_file << "This project help me learning a new skill and some new functions" << endl;
            create_file << "C++ is a highly efficient and popular programming language." << endl;
            create_file << "Now I am daily increase our skill in c++ and other coding fields" << endl;
            
            create_file.close(); // Close the write stream
            
            // Re-try opening the file for reading now that it exists
            file.open(filename);
        } else {
            cerr << "Error: Could not create the file automatically." << endl;
            return 1; 
        }
    }

    // 3. Take search word input from the user
    cout << "=== Mini Search Engine ===" << endl;
    cout << "Enter the word you want to search for: ";
    cin >> searchWord;

    // Convert search word to lowercase to ensure matching works smoothly
    string lowerSearchWord = toLowerCase(searchWord);

    // 4. Variables to track occurrences and line numbers
    int matchCount = 0;
    int currentLineNumber = 0;
    vector<int> lineNumbersWithMatches;

    string line;
    // Read the file line by line
    while (getline(file, line)) {
        currentLineNumber++; // Track the current line we are reading
        
        // Convert the entire line to lowercase for uniform comparison
        string lowerLine = toLowerCase(line);
        
        // Read word by word from the current line using a string stream
        stringstream lineStream(lowerLine);
        string word;
        bool foundInThisLine = false;

        while (lineStream >> word) {
            // Bilkul simple check: Agar word ke end mein dot (.) ya comma (,) ya exclamation (!) ho, toh use hata do.
            // Isse "C++" jaise words ke aakhir ke plus symbols (+) safe rahenge!
            if (!word.empty()) {
                char lastChar = word.back();
                if (lastChar == '.' || lastChar == ',' || lastChar == '!') {
                    word.pop_back(); // Aakhiri character ko hata dega
                }
            }

            // Check if the word matches the search term
            if (word == lowerSearchWord) {
                matchCount++;
                foundInThisLine = true;
            }
        }

        // If the word was found at least once in this line, record the line number
        if (foundInThisLine) {
            lineNumbersWithMatches.push_back(currentLineNumber);
        }
    }

    // Close the file after reading
    file.close();

    // 5. Output the search results
    cout << "\n--- Search Results ---" << endl;
    cout << "Total occurrences of '" << searchWord << "': " << matchCount << endl;

    if (matchCount > 0) {
        cout << "Appears on line(s): ";
        for (size_t i = 0; i < lineNumbersWithMatches.size(); ++i) {
            cout << lineNumbersWithMatches[i];
            if (i < lineNumbersWithMatches.size() - 1) {
                cout << ", "; // Print comma between numbers
            }
        }
        cout << endl;
    } else {
        cout << "The word was not found in the file." << endl;
    }

    return 0;
}