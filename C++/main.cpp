#include <iostream>
#include <string>
#include <stdexcept>
#include "DoublyLinkedList.h"

using namespace std;

// Based on the instructor's test case, plus tests for missing operations.
void test() {
    DoublyLinkedList dl1;

    dl1.push(1);
    dl1.push(2);
    dl1.push(3);

    DoublyLinkedList dl1Copy = dl1; // Copy constructor.

    dl1Copy.push(4);
    dl1Copy.remove(1);
    dl1Copy.remove(0);
    dl1Copy.insert(5, 1);

    cout << "Original list: ";
    dl1.print();                 // [1, 2, 3]
    cout << "Modified copy: ";
    dl1Copy.print();             // [3, 5, 4]

    dl1 = dl1Copy;               // Deep-copy assignment.
    cout << "After assignment: ";
    dl1.print();                 // [3, 5, 4]

    cout << "List size: " << dl1.size() << "\n";
    cout << "Element at index 1: " << dl1.at(1) << "\n";
    dl1.at(1) = 50;             // at() returns a reference.
    cout << "After changing index 1: ";
    dl1.print();                 // [3, 50, 4]

    dl1.pop();
    cout << "After pop: ";
    dl1.print();                 // [3, 50]

    dl1.insert(0, 0);           // Insert at head.
    dl1.insert(99, dl1.size()); // Insert at tail.
    cout << "After head/tail inserts: ";
    dl1.print();                 // [0, 3, 50, 99]

    dl1.remove(0);              // Remove head.
    dl1.remove(dl1.size() - 1); // Remove tail.
    cout << "After head/tail removals: ";
    dl1.print();                 // [3, 50]

    dl1 = dl1;                  // Self-assignment must be safe.
    dl1.clear();
    dl1.pop();                  // Popping an empty list is safe.
    cout << "After clearing: ";
    dl1.print();                 // []

    try {
        dl1.at(0);
    } catch (const out_of_range& error) {
        cout << "Expected error: " << error.what() << "\n";
    }
}

void testTemplateBonus() {
    DoublyLinkedList<string> words;
    words.push("apple");
    words.push("cherry");
    words.insert("banana", 1);
    cout << "String list: ";
    words.print();              // [apple, banana, cherry]

    DoublyLinkedList<double> decimals;
    decimals.push(1.5);
    decimals.push(2.75);
    cout << "Double list: ";
    decimals.print();           // [1.5, 2.75]
}

int main() {
    cout << "=== Doubly Linked List Tests ===\n";
    test();
    cout << "\n=== Template Bonus Tests ===\n";
    testTemplateBonus();
    return 0;
}
