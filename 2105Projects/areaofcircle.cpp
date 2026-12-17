#include <iostream>
using namespace std;

int main()
{
    double pi = 3.14, r, area;
    cout << "Enter a value for 'r': ";
    cin >> r;
    area = pi * r * r;
    cout << "The area = " << area << endl;
    return 0;
}