#include <iostream>
#include <cmath>
#include <numbers>
using namespace std;

int main()
{
    //Vector A<A_x, A_y>, B<B_x, B_y>
    float A_x=3, A_y=0, B_x=0, B_y=4;
    float distance_pow2 = pow((A_x-B_x),2) + pow((A_y-B_y),2);
    float distance = sqrt(distance_pow2);
    cout << "Distance between A and B = " << distance << endl;
    return 0;
}