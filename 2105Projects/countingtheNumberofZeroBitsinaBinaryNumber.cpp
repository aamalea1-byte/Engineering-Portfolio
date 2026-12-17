#include <iostream>
using namespace std;

int main() {
    unsigned int num;
    int zeroCount = 0;

    // Read an integer input from the user
    cout << "Enter a non-negative integer: ";
    cin >> num;

    // Count the number of zero bits in the binary representation
    for (int i = 0; i < sizeof(num) * 8; ++i) {
        // Check if the least significant bit is 0
        if ((num & 1) == 0) 
        {
            zeroCount++;
        }
        // Right shift the number by 1 to check the next bit
        num >>= 1;
    }

    // Display the number of zero bits
    cout << "Number of zero bits: " << zeroCount << endl;

    return 0;
}