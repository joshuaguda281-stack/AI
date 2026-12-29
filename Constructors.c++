#include <string>
using namespace std;

class Player {
public:
    string name;
    int health;

    Player(string playerName, int playerHealth) {
        name = playerName;
        health = playerHealth;
    }
};