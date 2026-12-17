#include <fstream>
#include <string>
#include <map>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <iostream>


class Dictionary {
private:
    std::map<std::string, std::string> entries;
    std::string currentFilename;

    // Helper to trim whitespace
    std::string trim(const std::string& str) {
        size_t first = str.find_first_not_of(' ');
        if (std::string::npos == first) return str;
        size_t last = str.find_last_not_of(' ');
        return str.substr(first, (last - first + 1));
    }

    // Helper to save data back to the file
    void saveToFile() {
        std::ofstream outFile(currentFilename);
        if (outFile.is_open()) {
            for (const auto& [word, meaning] : entries) {
                outFile << word << "|" << meaning << "\n";
            }
            outFile.close();
        }
    }

protected:
    // Protected member to allow potential derived classes to see the count
    size_t getEntryCount() const {
        return entries.size();
    }

public:
    Dictionary(std::string filename) : currentFilename(filename) {
        loadFromFile(filename);
    }

    bool loadFromFile(std::string filename) {
        std::ifstream inFile(filename);
        if (!inFile) {
            return false;
        }

        entries.clear();
        currentFilename = filename;
        std::string line;
        while (std::getline(inFile, line)) {
            size_t delimiterPos = line.find('|');
            if (delimiterPos != std::string::npos) {
                std::string word = trim(line.substr(0, delimiterPos));
                std::string meaning = trim(line.substr(delimiterPos + 1));
                entries[word] = meaning;
            }
        }
        inFile.close();
        return true;
    }

    void showAll() const {
        if (entries.empty()) {
            std::cout << "\n[!] Dictionary is empty.\n";
            return;
        }
        std::cout << "\n--- Current Dictionary Content (" << getEntryCount() << " entries) ---\n";
        for (const auto& [word, meaning] : entries) {
            std::cout << std::left << std::setw(15) << word << " : " << meaning << "\n";
        }
    }

    void searchWord(std::string word) const {
        auto it = entries.find(word);
        if (it != entries.end()) {
            std::cout << "\nFound: " << it->first << " -> " << it->second << "\n";
        } else {
            std::cout << "\nWord not found.\n";
            // Simple suggestion: look for words starting with the same first 2 letters
            std::cout << "Suggestions: ";
            bool found = false;
            for (const auto& [key, val] : entries) {
                if (key.substr(0, 2) == word.substr(0, 2)) {
                    std::cout << key << " ";
                    found = true;
                }
            }
            if (!found) std::cout << "None";
            std::cout << "\n";
        }
    }

    void addEntry(std::string word, std::string meaning) {
        entries[word] = meaning;
        saveToFile();
        std::cout << "\nEntry added/updated successfully.\n";
    }

    bool removeEntry(std::string word) {
        if (entries.erase(word)) {
            saveToFile();
            return true;
        }
        return false;
    }

    std::string getFilename() const { return currentFilename; }
};

/**
 * Function Prototypes for Menu
 */
void displayMenu();
void handleSearch(Dictionary& dict);
void handleAdd(Dictionary& dict);
void handleRemove(Dictionary& dict);
void handleLoad(Dictionary& dict);

int main() {
    Dictionary myDict("dictionary.txt");
    int choice = 0;

    std::cout << "Welcome to the GenZ-to-English Translator!\n";

    while (choice != 6) {
        displayMenu();
        if (!(std::cin >> choice)) {
            std::cout << "Invalid input. Please enter a number.\n";
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            continue;
        }
        std::cin.ignore(); // Clear newline

        switch (choice) {
            case 1: myDict.showAll(); break;
            case 2: handleSearch(myDict); break;
            case 3: handleAdd(myDict); break;
            case 4: handleRemove(myDict); break;
            case 5: handleLoad(myDict); break;
            case 6: std::cout << "No cap, goodbye!\n"; break;
            default: std::cout << "Invalid choice. Try again.\n";
        }
    }
    return 0;
}

void displayMenu() {
    std::cout << "\n--- Dictionary Menu ---\n"
              << "[1] Show all contents\n"
              << "[2] Search word\n"
              << "[3] Add new word\n"
              << "[4] Remove word\n"
              << "[5] Load another file\n"
              << "[6] Exit Program\n"
              << "Selection: ";
}

void handleSearch(Dictionary& dict) {
    std::string word;
    std::cout << "Enter word to search: ";
    std::getline(std::cin, word);
    dict.searchWord(word);
}

void handleAdd(Dictionary& dict) {
    std::string word, meaning;
    std::cout << "Enter new slang: ";
    std::getline(std::cin, word);
    std::cout << "Enter meaning: ";
    std::getline(std::cin, meaning);
    dict.addEntry(word, meaning);
}

void handleRemove(Dictionary& dict) {
    std::string word;
    std::cout << "Enter word to remove: ";
    std::getline(std::cin, word);
    if (dict.removeEntry(word)) {
        std::cout << "Word removed.\n";
    } else {
        std::cout << "Word not found.\n";
    }
}

void handleLoad(Dictionary& dict) {
    std::string filename;
    std::cout << "Enter filename to load (e.g., slang2.txt): ";
    std::getline(std::cin, filename);
    if (dict.loadFromFile(filename)) {
        std::cout << "File loaded successfully.\n";
    } else {
        std::cout << "Error: Could not open file.\n";
    }
}