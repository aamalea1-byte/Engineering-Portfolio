#include <iostream>
#include <cmath>  
using namespace std;

int main() 
{
    double a, b, c;
    double discriminant, root1, root2;

    cout << "Enter coefficients a, b, and c: ";
    cin >> a >> b >> c;

    
    discriminant = b * b - 4 * a * c;
     if (discriminant < 0) 
    {
        
        cout << "The roots are complex and not real." << endl;
    } 
    else 
    {
        
        double sqrtDisc = sqrt(discriminant);           
        double root1 = (-b + sqrtDisc) / (2 * a);        
        double root2 = (-b - sqrtDisc) / (2 * a);        
        
        cout << "Root 1 = " << root1 << endl;
        cout << "Root 2 = " << root2 << endl;
    }
    
    return 0;
}