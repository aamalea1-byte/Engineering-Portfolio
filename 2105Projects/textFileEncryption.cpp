#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>

using namespace std;

char shiftCharacter(char ch, int shift) {
    if (ch >= 'A' && ch <= 'Z') {
        return static_cast<char>('A' + (ch - 'A' + shift) % 26);
    }
    if (ch >= 'a' && ch <= 'z') {
        return static_cast<char>('a' + (ch - 'a' + shift) % 26);
    }
    return ch;
}

int main(int argc, char* argv[]) {
    bool encrypt = false;
    bool decrypt = false;
    bool hasKey = false;
    string inputFileName;
    string outputFileName;
    int key = 0;

    for (int i = 1; i < argc; ++i) {
        string arg = argv[i];

        if (arg == "-e") {
            encrypt = true;
        } else if (arg == "-d") {
            decrypt = true;
        } else if (arg == "-k" || arg == "-i" || arg == "-o") {
            if (i + 1 >= argc) {
                cerr << "Error: Missing value after " << arg << ".\n";
                return 1;
            }
            string value = argv[++i];
            if (arg == "-i") {
                inputFileName = value;
            } else if (arg == "-o") {
                outputFileName = value;
            } else {
                try {
                    size_t processed = 0;
                    key = stoi(value, &processed);
                    if (processed != value.size()) {
                        throw invalid_argument("Not a whole integer");
                    }
                    hasKey = true;
                } catch (const exception&) {
                    cerr << "Error: Key must be a valid integer.\n";
                    return 1;
                }
            }
        } else {
            cerr << "Error: Unknown argument: " << arg << "\n";
            return 1;
        }
    }

    if (encrypt == decrypt || !hasKey || inputFileName.empty() || outputFileName.empty()) {
        cerr << "Error: Specify exactly one of -e or -d, plus -k, -i, and -o.\n";
        cerr << "Usage: ./test -e|-d -k <integer> -i <input.txt> -o <output.txt>\n";
        return 1;
    }
    if (inputFileName == outputFileName) {
        cerr << "Error: Input and output filenames must be different.\n";
        return 1;
    }

    ifstream inputFile(inputFileName, ios::binary);
    if (!inputFile) {
        cerr << "Error: Could not open input file: " << inputFileName << "\n";
        return 1;
    }

    ofstream outputFile(outputFileName, ios::binary);
    if (!outputFile) {
        cerr << "Error: Could not open output file: " << outputFileName << "\n";
        return 1;
    }

    int shift = key % 26;
    if (shift < 0) shift += 26;
    if (decrypt) shift = (26 - shift) % 26;

    char ch;
    while (inputFile.get(ch)) {
        outputFile.put(shiftCharacter(ch, shift));
        if (!outputFile) {
            cerr << "Error: Failed to write output.\n";
            return 1;
        }
    }
    if (!inputFile.eof()) {
        cerr << "Error: Failed while reading input.\n";
        return 1;
    }
    outputFile.close();
    if (!outputFile) {
        cerr << "Error: Failed to finish writing output.\n";
        return 1;
    }

    cout << (encrypt ? "Encrypted" : "Decrypted") << " successfully to " << outputFileName << ".\n";
    return 0;
}
