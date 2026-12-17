#include <iostream>
#include <string>
using namespace std;

int main() {
    string mainString;
    string subString;
    string newString;
    char singleChar;

    cout << "Enter a string (no spaces): ";
    cin >> mainString;

    cout << "Length of the string: " << mainString.length() << endl;

    cout << "Enter a substring to find: ";
    cin >> subString;

    cout << "Enter a character to find: ";
    cin >> singleChar;

    int subIndex = mainString.find(subString);
    if (subIndex != -1) 
    {
        cout << "Substring found at position: " << subIndex << endl;
    } 
    else 
    {
        cout << "Substring not found." << endl;
    }

    int charIndex = mainString.find_first_of(singleChar);
    if (charIndex != -1) 
    {
        cout << "Character found at position: " << charIndex << endl;
    } 
    else 
    {
        cout << "Character not found." << endl;
    }

    cout << "Enter a replacement word: ";
    cin >> newString;

    if (subIndex != -1) 
    {
        mainString.replace(subIndex, subString.length(), newString);
        cout << "Updated string: " << mainString << endl;
    }

    return 0;
}