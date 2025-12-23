#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm> // for transform
using namespace std;

// Base class for all game entities
class Entity {
protected:
    string name;
public:
    Entity(string n) : name(n) {}
    virtual string getName() const = 0;
    virtual void describe() const = 0; // Pure virtual
};

// Enemy class
class Enemy : public Entity {
    int health;
    int attackPower;
public:
    Enemy(string name, int hp, int atk) : Entity(name), health(hp), attackPower(atk) {}

    int getHealth() const { return health; }
    int getAttackPower() const { return attackPower; }

    void takeDamage(int damage) {
        health -= damage;
        if (health < 0) health = 0;
    }

    bool isAlive() const {
        return health > 0;
    }

    string getName() const override {
        return name;
    }

    void describe() const override {
        cout << "An enemy " << name << " is here. HP: " << health << ", Attack: " << attackPower << endl;
    }
};

// Room class
class Room : public Entity {
    map<string, Room*> exits;
    string description;
    Enemy* enemy;

public:
    Room(string name, string desc) : Entity(name), description(desc), enemy(NULL) {}

    void setExit(string direction, Room* neighbor) {
        exits[direction] = neighbor;
    }

    Room* getExit(string direction) {
        if (exits.count(direction)) return exits[direction];
        return NULL;
    }

    void setEnemy(Enemy* e) { enemy = e; }
    Enemy* getEnemy() const { return enemy; }
    void removeEnemy() { enemy = NULL; }

    string getName() const override {
        return name;
    }

    void describe() const override {
        cout << "You are in " << name << ". " << description << endl;
        if (enemy != NULL && enemy->isAlive()) {
            enemy->describe();
        }
        cout << "Exits: ";
        for (map<string, Room*>::const_iterator it = exits.begin(); it != exits.end(); ++it)
            cout << it->first << " ";
        cout << endl;
    }
};

// Item class
class Item : public Entity {
public:
    Item(string name) : Entity(name) {}

    string getName() const override {
        return name;
    }

    void describe() const override {
        cout << "There is a " << name << " here." << endl;
    }
};

// Player class
class Player {
    Room* currentRoom;
    vector<Item> inventory;

    int health = 100;
    int attackPower = 20;

    // Leveling system
    int level = 1;
    int xp = 0;
    int xpToNextLevel = 50;

public:
    Player(Room* startRoom) : currentRoom(startRoom) {}

    void move(string direction) {
        transform(direction.begin(), direction.end(), direction.begin(), ::tolower);
        Room* next = currentRoom->getExit(direction);
        if (next != NULL) {
            currentRoom = next;
            currentRoom->describe();
        } else {
            cout << "You can't go that way!" << endl;
        }
    }

    void pickUpItem(Item item) {
        inventory.push_back(item);
        cout << "You picked up a " << item.getName() << "." << endl;
    }

    void showInventory() const {
        cout << "Inventory: ";
        if (inventory.empty()) {
            cout << "empty." << endl;
        } else {
            for (const auto& item : inventory)
                cout << item.getName() << " ";
            cout << endl;
        }
    }

    void lookAround() const {
        currentRoom->describe();
    }

    void attack() {
        Enemy* enemy = currentRoom->getEnemy();
        if (enemy != NULL && enemy->isAlive()) {
            cout << "You attack the " << enemy->getName() << " for " << attackPower << " damage!" << endl;
            enemy->takeDamage(attackPower);

            if (!enemy->isAlive()) {
                cout << "You defeated the " << enemy->getName() << "!" << endl;
                currentRoom->removeEnemy();
                gainXP(30); // XP reward
            } else {
                cout << enemy->getName() << " attacks you for " << enemy->getAttackPower() << " damage!" << endl;
                takeDamage(enemy->getAttackPower());
            }
        } else {
            cout << "There is no enemy to attack here." << endl;
        }
    }

    void takeDamage(int damage) {
        health -= damage;
        if (health <= 0) {
            cout << "You have been defeated! Game Over." << endl;
            exit(0);
        } else {
            cout << "Your current health: " << health << endl;
        }
    }

    void gainXP(int amount) {
        xp += amount;
        cout << "You gained " << amount << " XP! (Total: " << xp << "/" << xpToNextLevel << ")" << endl;
        if (xp >= xpToNextLevel) {
            levelUp();
        }
    }

    void levelUp() {
        level++;
        xp -= xpToNextLevel;
        xpToNextLevel += 25;

        attackPower += 5;
        health += 20;

        cout << "? Level Up! You are now level " << level << "!" << endl;
        cout << "Your health is now " << health << " and attack is " << attackPower << "." << endl;
    }

    int getHealth() const { return health; }
    int getLevel() const { return level; }
    int getXP() const { return xp; }
    int getXPToNextLevel() const { return xpToNextLevel; }
};

// Main function
int main() {
    // Create rooms
    Room* forest = new Room("Forest", "Tall trees surround you.");
    Room* cave = new Room("Cave", "It's dark and cold.");
    Room* castle = new Room("Castle", "You see ancient walls and dusty tapestries.");

    // Connect rooms
    forest->setExit("north", cave);
    cave->setExit("south", forest);
    cave->setExit("east", castle);
    castle->setExit("west", cave);

    // Create and place item
    Item sword("sword");

    // Create and place enemy
    Enemy* goblin = new Enemy("Goblin", 30, 10);
    cave->setEnemy(goblin);

    // Start player
    Player player(forest);
    player.lookAround();

    // Game loop
    string command;
    while (true) {
        cout << "\n> ";
        getline(cin, command);

        // Normalize command to lowercase
        transform(command.begin(), command.end(), command.begin(), ::tolower);

        if (command == "quit") {
            cout << "Thanks for playing!" << endl;
            break;
        } else if (command == "look") {
            player.lookAround();
        } else if (command == "inventory") {
            player.showInventory();
        } else if (command == "pickup sword") {
            player.pickUpItem(sword);
        } else if (command == "attack") {
            player.attack();
        } else if (command == "stats") {
            cout << "Level: " << player.getLevel()
                 << ", XP: " << player.getXP() << "/" << player.getXPToNextLevel()
                 << ", Health: " << player.getHealth() << endl;
        } else if (command.find("go ") == 0) {
            string direction = command.substr(3);
            player.move(direction);
        } else if (command == "north" || command == "south" || command == "east" || command == "west") {
            player.move(command);
        } else {
            cout << "Unknown command." << endl;
        }
    }

    // Clean up
    delete forest;
    delete cave;
    delete castle;
    delete goblin;

    return 0;
}
