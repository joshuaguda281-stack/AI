class Player {
private:
    int health;

public:
    Player() {
        health = 100;
    }

    int getHealth() {
        return health;
    }

    void takeDamage(int damage) {
        health -= damage;

        if (health < 0) {
            health = 0;
        }
    }
};