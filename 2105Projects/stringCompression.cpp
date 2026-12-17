#include <iostream>
#include <string>

int main() {
    std::string input;
    std::cout << "Enter a string: ";
    std::cin >> input;

    std::string result;
    int n = input.size();
    int i = 0;

    while (i < n) 
    {
        char currentChar = input[i];
        int count = 0;


        while (i < n && input[i] == currentChar) 
        {
            count++;    
            i++;        
        }

        result += currentChar;             
        result += std::to_string(count);   
    }


    if (result.size() < input.size()) 
    {
        std::cout << "Compressed string: " << result << std::endl;  
    } 
    else 
    {
        std::cout << "Compressed string: " << input << std::endl;   \
    }

    return 0;
}