
#include <iostream>
#include <string>
#include <random>
#include <sstream>

using namespace std;

// Random damage generator
int randomDamage(int minimum, int maximum) {
    static random_device rd;
    static mt19937 gen(rd());

    uniform_int_distribution<> dist(minimum, maximum);

    return dist(gen);
}

// CHARACTER CLASS
class Character {

private:
    string name;
    int health;
    int maxHealth;
    int minDamage;
    int maxDamage;

public:

    // Constructor
    Character(string characterName,
              int startingHealth,
              int minimumDamage,
              int maximumDamage) {

        name = characterName;
        health = startingHealth;
        maxHealth = startingHealth;
        minDamage = minimumDamage;
        maxDamage = maximumDamage;
    }

    // Display character information
    void displayStatus() const {

        cout << name << " | Health: "
             << health << "/" << maxHealth << "\n";
    }

    // Check whether character is alive
    bool isAlive() const {
        return health > 0;
    }

    // Get character name
    string getName() const {
        return name;
    }

    // Receive damage
    void takeDamage(int damage) {

        health -= damage;

        if (health < 0) {
            health = 0;
        }

        cout << name << " received "
             << damage << " damage!\n";
    }

    // Attack another character
    void attack(Character& target) {

        int damage = randomDamage(minDamage, maxDamage);

        cout << "\n" << name << " attacks "
             << target.getName() << "!\n";

        target.takeDamage(damage);
    }

    // Restore health
    void heal(int amount) {

        health += amount;

        if (health > maxHealth) {
            health = maxHealth;
        }

        cout << name << " restored "
             << amount << " health!\n";
    }
};

// Read validated menu input
int getChoice() {

    string input;
    int choice;
    char extra;

    while (true) {

        cout << "\nChoose an action: ";

        if (!getline(cin, input)) {
            return -1;
        }

        stringstream ss(input);

        if (!(ss >> choice) || (ss >> extra)) {
            cout << "Invalid input. Enter a number.\n";
            continue;
        }

        return choice;
    }
}

// MAIN GAME
int main() {

    Character player("Hero", 100, 15, 25);
    Character monster("Goblin", 80, 5, 15);

    int choice;

    cout << "============================\n";
    cout << "       OOP COMBAT GAME\n";
    cout << "============================\n";

    while (player.isAlive() && monster.isAlive()) {

        cout << "\n--- BATTLE STATUS ---\n";

        player.displayStatus();
        monster.displayStatus();

        cout << "\n1. Attack\n";
        cout << "2. Heal\n";
        cout << "3. Inspect status\n";
        cout << "4. Exit game\n";

        choice = getChoice();

        if (choice == -1) {
            cout << "\nInput ended. Goodbye!\n";
            return 0;
        }

        if (choice == 1) {

            player.attack(monster);

            if (monster.isAlive()) {
                monster.attack(player);
            }

        }
        else if (choice == 2) {

            player.heal(20);

            if (monster.isAlive()) {
                monster.attack(player);
            }

        }
        else if (choice == 3) {

            player.displayStatus();
            monster.displayStatus();

        }
        else if (choice == 4) {

            cout << "You left the battle!\n";
            return 0;

        }
        else {

            cout << "Invalid choice!\n";

        }
    }

    cout << "\n============================\n";

    if (player.isAlive()) {
        cout << "VICTORY! You defeated the Goblin!\n";
    }
    else {
        cout << "DEFEAT! The Goblin won!\n";
    }

    cout << "============================\n";

    return 0;
}
