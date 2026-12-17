#include <iostream>
#include <string>
using namespace std;

float convertLength(float inputValue, string inputUnit, string outputUnit) 
{
    if (inputUnit == "km") 
    inputValue *= 1000;
    else if (inputUnit == "m") 
    inputValue *= 1;
    else if (inputUnit == "ft") 
    inputValue *= 0.3048;
    else if (inputUnit == "yd") 
    inputValue *= 0.9144;   
    else if (inputUnit == "mi") 
    inputValue *= 1609.34;
    else 
    {
        cout << "Invalid length unit entered.\n";
        return -1;
    }

    if (outputUnit == "km") 
    return inputValue / 1000;
    else if (outputUnit == "m") 
    return inputValue;
    else if (outputUnit == "ft") 
    return inputValue / 0.3048;
    else if (outputUnit == "yd") 
    return inputValue / 0.9144;
    else if (outputUnit == "mi") 
    return inputValue / 1609.34;
    else 
    {
        cout << "Invalid length unit.\n";
        return -1;
    }
}

float convertWeight(float inputValue, string inputUnit, string outputUnit) 
{
    if (inputUnit == "kg") 
    inputValue *= 1;
    else if (inputUnit == "g") 
    inputValue /= 1000;
    else if (inputUnit == "lb") 
    inputValue *= 0.453592;
    else if (inputUnit == "oz") 
    inputValue *= 0.0283495;
    else 
    {
        cout << " Invalid weight unit entered.\n";
        return -1;
    }

    if (outputUnit == "kg") 
    return inputValue;
    else if (outputUnit == "g") 
    return inputValue * 1000;
    else if (outputUnit == "lb") 
    return inputValue / 0.453592;
    else if (outputUnit == "oz") 
    return inputValue / 0.0283495;
    else 
    {
        cout << "Invalid weight unit.\n";
        return -1;
    }
}

float convertTemperature(float inputValue, string inputUnit, string outputUnit) 
{
    if (inputUnit == outputUnit) 
    return inputValue;
    if (inputUnit == "C" && outputUnit == "F") 
    return inputValue * 9.0/5.0 + 32;
    if (inputUnit == "F" && outputUnit == "C") 
    return (inputValue - 32) * 5.0/9.0;
    if (inputUnit == "C" && outputUnit == "K") 
    return inputValue + 273.15;
    if (inputUnit == "K" && outputUnit == "C") 
    return inputValue - 273.15;
    if (inputUnit == "F" && outputUnit == "K") 
    return (inputValue - 32) * 5.0/9.0 + 273.15;
    if (inputUnit == "K" && outputUnit == "F") 
    return (inputValue - 273.15) * 9.0/5.0 + 32;

    cout << "Invalid temperature unit entered.\n";
    return -1;
}

int main() 
{
    int categoryChoice;
    float userValue, convertedValue;
    string unitFrom, unitTo;

    cout << "Welcome to My Unit Converter\n";
    cout << "Choose the type of conversion:\n";
    cout << "1. Length (km, m, ft, yd, mi)\n";
    cout << "2. Weight (kg, g, lb, oz)\n";
    cout << "3. Temperature (C, F, K)\n";
    cout << "Enter your option: ";
    cin >> categoryChoice;

    cout << "Enter the value to convert: ";
    cin >> userValue;
    cout << "Convert from (unit): ";
    cin >> unitFrom;
    cout << "Convert to (unit): ";
    cin >> unitTo;

    if (categoryChoice == 1) 
    {
        convertedValue = convertLength(userValue, unitFrom, unitTo);
    }
    else if (categoryChoice == 2) 
    {
        convertedValue = convertWeight(userValue, unitFrom, unitTo);
    }
    else if (categoryChoice == 3) 
    {
        convertedValue = convertTemperature(userValue, unitFrom, unitTo);
    }
    else 
    {
        cout << "Invalid menu choice. Please restart the program.\n";
        return -1;
    }

    if (convertedValue != -1) 
    {
        cout << "\nConversion Result: " << userValue << " " << unitFrom << " = " << convertedValue << " " << unitTo << endl;
        
    }

    return 0;
}