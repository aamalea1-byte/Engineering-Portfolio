#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

// Function prototypes
int rollDice();
void playCraps();
void displayRules();
bool askToPlayAgain();

int main()
{
    srand(time(0));   // random number generator

    displayRules();

    do {
        playCraps();
    } while (askToPlayAgain());

    cout << "Thanks for playing Craps!" << endl;
    return 0;
}

// display game rules
void displayRules()
{
    cout << "===== Welcome to Craps =====" << endl;
    cout << "Rules:" << endl;
    cout << "1. Roll two dice." << endl;
    cout << "2. If the sum is 7 or 11 on the first roll, you win." << endl;
    cout << "3. If the sum is 2, 3, or 12 on the first roll, you lose." << endl;
    cout << "4. Otherwise, the sum becomes your 'point'." << endl;
    cout << "5. Keep rolling until you make your point (win)" << endl;
    cout << "   or roll a 7 (lose)." << endl;
    cout << "============================" << endl << endl;
}

// Rolling two dice
int rollDice()
{
    int die1 = 1 + rand() % 6;
    int die2 = 1 + rand() % 6;
    int sum = die1 + die2;

    cout << "Player rolled " << die1 << " + " << die2 << " = " << sum << endl;

    return sum;
}

// play one round of Craps
void playCraps()
{
    enum Status { CONTINUE, WON, LOST };

    int sum = rollDice();
    int point = 0;
    Status gameStatus;

    // First roll
    switch (sum)
    {
        case 7:
        case 11:
            gameStatus = WON;
            break;

        case 2:
        case 3:
        case 12:
            gameStatus = LOST;
            break;

        default:
            gameStatus = CONTINUE;
            point = sum;
            cout << "Point is " << point << endl;
            break;
    }

    // Keep rolling if game continues
    while (gameStatus == CONTINUE)
    {
        sum = rollDice();

        if (sum == point)
            gameStatus = WON;
        else if (sum == 7)
            gameStatus = LOST;
    }

    // Display result
    if (gameStatus == WON)
        cout << "Player wins!" << endl;
    else
        cout << "Player loses!" << endl;
}

// ask player if they want to play again
bool askToPlayAgain()
{
    char choice;
    cout << "\nDo you want to play again? (y/n): ";
    cin >> choice;

    return (choice == 'y' || choice == 'Y');
}
