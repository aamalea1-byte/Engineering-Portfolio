#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <algorithm>

using namespace std;

const int SIZE = 10;
const int MAX_STAT = 10;

// Player class
class Player {
private:
    int health, hunger, thirst, score;

public:
    int x, y;

    Player(int startX, int startY) {
        x = startX;
        y = startY;
        health = MAX_STAT;
        hunger = MAX_STAT;
        thirst = MAX_STAT;
        score = 0;
    }

    int getScore() {
        return score;
    }

    bool isAlive() {
        return health > 0;
    }

    void takeDamage(int amount) {
        health = max(0, health - amount);
    }

    void increaseHealth(int amount) {
        health = min(MAX_STAT, health + amount);
    }

    void increaseHunger(int amount) {
        hunger = max(0, min(MAX_STAT, hunger + amount));
    }

    void increaseThirst(int amount) {
        thirst = max(0, min(MAX_STAT, thirst + amount));
    }

    void takeTurn() {
        increaseHunger(-1);
        increaseThirst(-1);

        if (hunger == 0) {
            takeDamage(1);
        }

        if (thirst == 0) {
            takeDamage(1);
        }

        if (isAlive()) {
            score++;
        }
    }

    string getStats() {
        return "Health: " + to_string(health) +
               " | Hunger: " + to_string(hunger) +
               " | Thirst: " + to_string(thirst);
    }
};

// Abstract base class
class Land {
public:
    virtual string getDescription() = 0;
    virtual void visit(Player& player) = 0;
    virtual ~Land() = default;
};

// Forest class
class Forest : public Land {
public:
    string getDescription() override {
        return "Forest";
    }

    void visit(Player& player) override {
        if (rand() % 4 == 0) {
            cout << "A bear attacked you!\n";
            player.takeDamage(2);
        }
        else {
            cout << "You found berries.\n";
            player.increaseHunger(3);
        }
    }
};

// Lake class
class Lake : public Land {
public:
    string getDescription() override {
        return "Lake";
    }

    void visit(Player& player) override {
        cout << "You drank fresh water.\n";
        player.increaseThirst(2);
    }
};

// New land class 1: Desert
class Desert : public Land {
public:
    string getDescription() override {
        return "Desert";
    }

    void visit(Player& player) override {
        if (rand() % 3 == 0) {
            cout << "You discovered an oasis!\n";
            player.increaseThirst(4);
        }
        else {
            cout << "The desert heat dehydrated you.\n";
            player.increaseThirst(-2);
        }
    }
};

// New land class 2: Mountain
class Mountain : public Land {
public:
    string getDescription() override {
        return "Mountain";
    }

    void visit(Player& player) override {
        if (rand() % 2 == 0) {
            cout << "You found abandoned food supplies.\n";
            player.increaseHunger(4);
        }
        else {
            cout << "You were hit by falling rocks!\n";
            player.takeDamage(3);
        }
    }
};

// New land class 3: Village
class Village : public Land {
public:
    string getDescription() override {
        return "Village";
    }

    void visit(Player& player) override {
        if (rand() % 3 == 0) {
            cout << "A doctor treated your injuries!\n";
            player.increaseHealth(4);
        }
        else {
            cout << "The village is abandoned.\n";
        }
    }
};

// Randomly populate the map
void populateMap(Land* world[SIZE][SIZE]) {
    for (int y = 0; y < SIZE; y++) {
        for (int x = 0; x < SIZE; x++) {

            int landType = rand() % 5;

            switch (landType) {
                case 0:
                    world[y][x] = new Forest();
                    break;

                case 1:
                    world[y][x] = new Lake();
                    break;

                case 2:
                    world[y][x] = new Desert();
                    break;

                case 3:
                    world[y][x] = new Mountain();
                    break;

                case 4:
                    world[y][x] = new Village();
                    break;
            }
        }
    }
}

// Handle map boundaries
int wrap(int index) {
    return (index + SIZE) % SIZE;
}

int main() {

    srand(time(nullptr));

    Land* world[SIZE][SIZE];

    populateMap(world);

    Player player(5, 5);

    cout << "Welcome to the Survival Game!\n";
    cout << "Survive as many days as possible.\n";

    while (player.isAlive()) {

        int x = player.x;
        int y = player.y;

        cout << "\nDay " << player.getScore() + 1 << endl;
        cout << player.getStats() << endl;

        cout << "Location: (" << x << ", " << y << ")\n";

        cout << "Current land: "
             << world[y][x]->getDescription() << endl;

        // Preview surrounding lands
        cout << "North: "
             << world[wrap(y - 1)][x]->getDescription()
             << endl;

        cout << "East: "
             << world[y][wrap(x + 1)]->getDescription()
             << endl;

        cout << "South: "
             << world[wrap(y + 1)][x]->getDescription()
             << endl;

        cout << "West: "
             << world[y][wrap(x - 1)]->getDescription()
             << endl;

        string direction;

        cout << "Enter direction (N/E/S/W): ";

        if (!getline(cin, direction)) {
            break;
        }

        // Move the player
        if (direction == "N" || direction == "n") {
            player.y = wrap(y - 1);
        }
        else if (direction == "E" || direction == "e") {
            player.x = wrap(x + 1);
        }
        else if (direction == "S" || direction == "s") {
            player.y = wrap(y + 1);
        }
        else if (direction == "W" || direction == "w") {
            player.x = wrap(x - 1);
        }
        else {
            cout << "Invalid input. Enter N, E, S, or W.\n";
            continue;
        }

        // Visit the new location
        world[player.y][player.x]->visit(player);

        // Update player stats
        if (player.isAlive()) {
            player.takeTurn();
        }
    }

    if (!player.isAlive()) {
        cout << "\nGame Over!\n";
    }
    else {
        cout << "\nGame ended.\n";
    }

    cout << "Final score: "
         << player.getScore()
         << " days survived.\n";

    // Delete dynamically allocated memory
    for (int y = 0; y < SIZE; y++) {
        for (int x = 0; x < SIZE; x++) {
            delete world[y][x];
        }
    }

    return 0;
}
