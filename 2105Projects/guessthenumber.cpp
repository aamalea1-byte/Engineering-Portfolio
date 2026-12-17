#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

int main()
{
    srand(time(0));

    int randomNumber = rand() % 10 + 1;

    int guess;
    bool won = false;

    
    for (int attempt = 1; attempt <= 3; attempt++)
    {
        cout << "Guess a number between 1 and 10: ";
        cin >> guess;

        if (guess == randomNumber)
        {
            cout << "You guessed correctly!" << endl;
            won = true;
            break;
        }
        else if (guess < randomNumber)
        {
            cout << "Higher!" << endl;
        }
        else
        {
            cout << "Lower!" << endl;
        }
    }

    if (!won)
    {
        cout << "You lose. How sad." << endl;
    }

    return 0;
}