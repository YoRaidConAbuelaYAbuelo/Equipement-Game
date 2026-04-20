#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <iomanip>
#include <chrono>
#include <thread>
using namespace std;

#ifdef _WIN32
#define CLEAR_COMMAND "cls"
#else
#define CLEAR_COMMAND "clear"
#endif
#ifdef _WIN32
#include <conio.h>
#else
#include <unistd.h>
#include <termios.h>
#endif

#define RESET   "\033[0m"
#define BLACK   "\033[30m"      /* Black */
#define RED     "\033[31m"      /* Red */
#define GREEN   "\033[32m"      /* Green */
#define YELLOW  "\033[33m"      /* Yellow */
#define BLUE    "\033[34m"      /* Blue */
#define MAGENTA "\033[35m"      /* Magenta */
#define CYAN    "\033[36m"      /* Cyan */
#define WHITE   "\033[37m"      /* White */
#define BOLDBLACK   "\033[1m\033[30m"      /* Bold Black */
#define BOLDRED     "\033[1m\033[31m"      /* Bold Red */
#define BOLDGREEN   "\033[1m\033[32m"      /* Bold Green */
#define BOLDYELLOW  "\033[1m\033[33m"      /* Bold Yellow */
#define BOLDBLUE    "\033[1m\033[34m"      /* Bold Blue */
#define BOLDMAGENTA "\033[1m\033[35m"      /* Bold Magenta */
#define BOLDCYAN    "\033[1m\033[36m"      /* Bold Cyan */
#define BOLDWHITE   "\033[1m\033[37m"      /* Bold White */
void enableRawMode(termios &origTermios) {
#ifndef _WIN32
    tcgetattr(STDIN_FILENO, &origTermios); // Get the current terminal attributes
    termios raw = origTermios;
    raw.c_lflag &= ~(ICANON | ECHO); // Disable canonical mode and echoing
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
#else
    system("cls");
#endif
}
void disableRawMode(termios &origTermios) {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &origTermios);
}
char getch() {
    char buf = 0;
    struct termios old = {0};
    fflush(stdout);
    if (tcgetattr(0, &old) < 0) perror("tcsetattr()");
    old.c_lflag &= ~ICANON;
    old.c_lflag &= ~ECHO;
    old.c_cc[VMIN] = 1;
    old.c_cc[VTIME] = 0;
    if (tcsetattr(0, TCSANOW, &old) < 0) perror("tcsetattr ICANON");
    if (read(0, &buf, 1) < 0) perror ("read()");
    old.c_lflag |= ICANON;
    old.c_lflag |= ECHO;
    if (tcsetattr(0, TCSADRAIN, &old) < 0) perror ("tcsetattr ~ICANON");
    return (buf);
}
class Item {
public:
    string name;
    string description;
    int damage;
    int durability;
    int protection; // Added protection variable to the Item class
    vector<string> enchants;
    int cost;
    enum Rarity {
        COMMON = 0,
        RARE,
        SUPER_RARE,
        EPIC,
        MYTHIC,
        LEGENDARY

    };
    Rarity rarity;

    Item(string name, string description, int damage, int durability, int protection, vector<string> enchants, int cost, Rarity rarity)
        : name{name}, description{description}, damage{damage}, durability{durability}, protection{protection}, enchants{enchants}, cost{cost}, rarity{rarity} {}

    virtual bool hasDamageStatistic() const {
        return false; // Default implementation for items without damage
    }
    virtual bool hasDefenseStatistic() const {
        return false; // Default implementation for items without damage
    }
    const char* getRarityColor(Rarity rarity) {
    switch (rarity) {
        case COMMON:
            return WHITE; // or another color for common
        case RARE:
            return CYAN; // or another color for rare
        case SUPER_RARE:
            return BLUE; // or another color for super rare
        case EPIC:
            return MAGENTA; // or another color for epic
        case MYTHIC:
            return RED; // or another color for mythic
        case LEGENDARY:
            return YELLOW; // or another color for legendary
        default:
            return RESET; // default color
    }
}
};

class Weapon : public Item {
public:
    int critChance; // Dodanie zmiennej `critChance` do klasy `Weapon`

    Weapon(string name, string description, int damage, int durability, vector<string> enchants, int cost, Rarity rarity, int critChance)
        : Item{name, description, damage, durability, 0, enchants, cost, rarity}, // `protection` domyślnie na 0
          critChance{critChance} // Inicjalizacja `critChance` w klasie `Weapon`
    {}

    bool hasDamageStatistic() const override {
        return true; // Wszystkie bronie mają obrażenia
    }
};


class Armor : public Item {
public:
    Armor(string name, string description, int protection, int durability, vector<string> enchants, int cost, Rarity rarity)
        : Item{name, description, 0, durability, protection, enchants, cost, rarity} {}
    bool hasDefenseStatistic() const override {
        return true; // All weapons have damage
    }
};

class Usage : public Item {
public:
    Usage(string name, string description, vector<string> enchants, int cost, Rarity rarity)
        : Item{name, description, 0, 0, 0, enchants, cost, rarity} {}
};

class Resource : public Item {
public:
    Resource(string name, string description, vector<string> enchants, int cost, Rarity rarity )
        : Item{name, description, 0, 0, 0, enchants, cost, rarity} {}
};

class Bat : public Weapon {
public:
    Bat(string name, string description, int damage, int durability, vector<string> enchants, int cost,Rarity rarity,int critChance)
        : Weapon{name, description, damage, durability, enchants, cost,rarity,critChance} {}
};

class Mace : public Weapon {
public:
    Mace(string name, string description, int damage, int durability, vector<string> enchants, int cost,Rarity rarity,int critChance)
        : Weapon{name, description, damage, durability, enchants, cost,rarity,critChance} {}
};

class Sword : public Weapon {
public:
    Sword(string name, string description, int damage, int durability, vector<string> enchants, int cost,Rarity rarity,int critChance)
        : Weapon{name, description, damage, durability, enchants, cost,rarity,critChance} {}
};

class Knife : public Weapon {
public:
    Knife(string name, string description, int damage, int durability, vector<string> enchants, int cost,Rarity rarity,int critChance)
        : Weapon{name, description, damage, durability, enchants, cost,rarity,critChance} {}
};

class GreatSword : public Weapon {
public:
    GreatSword(string name, string description, int damage, int durability, vector<string> enchants, int cost,Rarity rarity,int critChance)
        : Weapon{name, description, damage, durability, enchants, cost,rarity, critChance} {}
};

class Boots : public Armor {
public:
    Boots(string name, string description, int protection, int durability, vector<string> enchants, int cost, Item::Rarity rarity)
        : Armor{name, description, protection, durability, enchants, cost, rarity} {}
};

class Leggins : public Armor {
public:
    Leggins(string name, string description, int protection, int durability, vector<string> enchants, int cost, Item::Rarity rarity)
        : Armor{name, description, protection, durability, enchants, cost, rarity} {}
};

class Chestplate : public Armor {
public:
    Chestplate(string name, string description, int protection, int durability, vector<string> enchants, int cost, Item::Rarity rarity)
        : Armor{name, description, protection, durability, enchants, cost, rarity} {}
};

class Helmet : public Armor {
public:
    Helmet(string name, string description, int protection, int durability, vector<string> enchants, int cost, Item::Rarity rarity)
        : Armor{name, description, protection, durability, enchants, cost, rarity} {}
};

class Shield : public Armor {
public:
    Shield(string name, string description, int protection, int durability, vector<string> enchants, int cost, Item::Rarity rarity)
        : Armor{name, description, protection, durability, enchants, cost, rarity} {}
};

class Potion : public Usage {
public:
    Potion(string name, string description, vector<string> enchants, int cost,Rarity rarity)
        : Usage{name, description, enchants, cost,rarity} {}
};

class Food : public Usage {
public:
    Food(string name, string description, vector<string> enchants, int cost,Rarity rarity)
        : Usage{name, description, enchants, cost,rarity} {}
};

class SpellBook : public Usage {
public:
    SpellBook(string name, string description, vector<string> enchants, int cost,Rarity rarity)
        : Usage{name, description, enchants, cost,rarity} {}
};

class RainbowEssence : public Usage {
public:
    RainbowEssence(string name, string description, vector<string> enchants, int cost,Rarity rarity)
        : Usage{name, description, enchants, cost,rarity} {}
};

class GoldenMonkey : public Usage {
public:
    GoldenMonkey(string name, string description, vector<string> enchants, int cost,Rarity rarity)
        : Usage{name, description, enchants, cost,rarity} {}
};

class Wood : public Resource {
public:
    Wood(string name, string description, vector<string> enchants, int cost,Rarity rarity)
        : Resource{name, description, enchants, cost,rarity} {}
};

class Stone : public Resource {
public:
    Stone(string name, string description, vector<string> enchants, int cost,Rarity rarity)
        : Resource{name, description, enchants, cost,rarity} {}
};

class Gold : public Resource {
public:
    Gold(string name, string description, vector<string> enchants, int cost,Rarity rarity)
        : Resource{name, description, enchants, cost,rarity} {}
};

class Diamond : public Resource {
public:
    Diamond(string name, string description, vector<string> enchants, int cost,Rarity rarity)
        : Resource{name, description, enchants, cost,rarity} {}
};

class Sigma : public Resource {
public:
    Sigma(string name, string description, vector<string> enchants, int cost,Rarity rarity)
        : Resource{name, description, enchants, cost,rarity} {}
};



class Equipment {


public:
    int rows;
    int cols;
    Item*** grid;
    int currentIndexRow = 0;
    int currentIndexCol = 0;

    Equipment(int rows = 5, int cols = 5) : rows{rows}, cols{cols} {
        grid = new Item**[rows];
        for (int i = 0; i < rows; i++) {
            grid[i] = new Item*[cols];
            for (int j = 0; j < cols; j++) {
                // Randomly select an item from the list
                grid[i][j] = nullptr;
            }
        }
    }

    ~Equipment() {
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                delete grid[i][j];
            }
            delete[] grid[i];
        }
        delete[] grid;
    }

    void moveItem(int i, int j, int k, int l) {
        auto temp = grid[k][l];
        grid[k][l] = grid[i][j];
        grid[i][j] = temp;
    }

    void deleteItemUnderCoordinates(int i, int j) {
        if (i >= 0 && i < rows && j >= 0 && j < cols) {
            try {
                delete grid[i][j];
                grid[i][j] = nullptr;
            } catch (const std::exception &e) {
                cout << "try again: " << e.what() << endl;
            }
        } else {
            cout << "Invalid coordinates." << endl;
        }
    }



    void display() {
        int maxNameLength = 0;
        // Find the maximum length of item names
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (grid[i][j] != nullptr && grid[i][j]->name.length() > maxNameLength) {
                    maxNameLength = grid[i][j]->name.length();
                }
            }
        }

        // Display items with fixed width
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                string itemName = (grid[i][j] != nullptr ? grid[i][j]->name : "none");
                string rarityColor;
                if (grid[i][j] != nullptr) {
                    Item::Rarity rarity = grid[i][j]->rarity;
                    switch (rarity) {
                        case Item::COMMON:
                            rarityColor = WHITE;
                            break;
                        case Item::RARE:
                            rarityColor = CYAN;
                            break;
                        case Item::SUPER_RARE:
                            rarityColor = BLUE;
                            break;
                        case Item::EPIC:
                            rarityColor = MAGENTA;
                            break;
                        case Item::MYTHIC:
                            rarityColor = RED;
                            break;
                        case Item::LEGENDARY:
                            rarityColor = YELLOW;
                            break;
                        default:
                            rarityColor = RESET;
                            break;
                    }
                } else {
                    rarityColor = RESET; // Reset color for empty slots
                }
                if (i == currentIndexRow && j == currentIndexCol) {
                    cout << GREEN << "[" << setw(maxNameLength) << left << itemName << "]  " << RESET;
                }else{
                
                cout<<rarityColor << "[" << setw(maxNameLength) << left << itemName << "]  "<<RESET; // Adjusted spacing with setw
            }}
            cout << endl;
        }
    }

};
class Shop : public Equipment {

public:
    int rows = 5;
    int cols = 5;
    
    
void display() {
    int maxNameLength = 0;
    // Find the maximum length of item names
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (grid[i][j] != nullptr && grid[i][j]->name.length() > maxNameLength) {
                maxNameLength = grid[i][j]->name.length();
            }
        }
    }

    // Display items with fixed width and colors
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            string itemName = (grid[i][j] != nullptr ? grid[i][j]->name : "none");
            string rarityColor;
            if (grid[i][j] != nullptr) {
                Item::Rarity rarity = grid[i][j]->rarity;
                switch (rarity) {
                    case Item::COMMON:
                        rarityColor = WHITE;
                        break;
                    case Item::RARE:
                        rarityColor = CYAN;
                        break;
                    case Item::SUPER_RARE:
                        rarityColor = BLUE;
                        break;
                    case Item::EPIC:
                        rarityColor = MAGENTA;
                        break;
                    case Item::MYTHIC:
                        rarityColor = RED;
                        break;
                    case Item::LEGENDARY:
                        rarityColor = YELLOW;
                        break;
                    default:
                        rarityColor = RESET;
                        break;
                }
            } else {
                rarityColor = RESET; // Reset color for empty slots
            }

            if (i == currentIndexRow && j == currentIndexCol) {
                cout << GREEN << "[" << setw(maxNameLength) << left << itemName << "]" << RESET << "  ";
            } else {
                cout << rarityColor << "[" << setw(maxNameLength) << left << itemName << "]" << RESET << "  ";
            }
        }
        cout << endl;
    }
}

    Shop(int rows = 5, int cols = 5) : rows{rows}, cols{cols} {
        srand(time(NULL));
        grid = new Item**[rows];
        for (int i = 0; i < rows; i++) {
            grid[i] = new Item*[cols];
            for (int j = 0; j < cols; j++) {
                int randomItemizer = rand() % 4; // Randomly select item type
                int randomIndex = rand() % 5;    // Randomly select index within the type
                vector<vector<string>> types = {{"Armor", "Boots", "Leggins", "Chestplate", "Helmet", "Shield"},
                                                {"Weapon", "Bat", "Mace", "Sword", "Knife", "GreatSword"},
                                                {"Usage", "Potion", "Food", "SpellBook", "GoldenMonkey", "RainbowEssence"},
                                                {"Resource", "Wood", "Stone", "Gold", "Diamond", "Sigma"}};

                string selectedType = types[randomItemizer][0];
                string selectedItem = types[randomItemizer][randomIndex + 1];
                int rarityRandomizer = rand() % 100; // 6 is the number of rarities
                Item::Rarity rarity;
    
                if (rarityRandomizer <= 40) {
                    rarity = Item::Rarity::COMMON;
                } else if (rarityRandomizer <= 70) {
                    rarity = Item::Rarity::RARE;
                } else if (rarityRandomizer <= 85) {
                    rarity = Item::Rarity::SUPER_RARE;
                } else if (rarityRandomizer <= 91) {
                    rarity = Item::Rarity::EPIC;
                } else if (rarityRandomizer <= 97) {
                    rarity = Item::Rarity::MYTHIC;
                } else {
                    rarity = Item::Rarity::LEGENDARY;
                }
                int multiplier = 1; // Default multiplier for common items
                switch (rarity) {
                    case Item::Rarity::RARE:
                        multiplier = 1.5;
                        break;
                    case Item::Rarity::SUPER_RARE:
                        multiplier = 2;
                        break;
                    case Item::Rarity::EPIC:
                        multiplier = 2.5;
                        break;
                    case Item::Rarity::MYTHIC:
                        multiplier = 3;
                        break;
                    case Item::Rarity::LEGENDARY:
                        multiplier = 5;
                        break;
                    default:
                        break;
                }
                if (selectedType == "Armor") {
                    if (selectedItem == "Boots") {
                        grid[i][j] = new Boots(selectedItem, "Boots Stolen From A Bum", 25 * multiplier, 100 * multiplier, {"They Smell Like Old Eggs"}, 350 * multiplier, rarity);
                    } else if (selectedItem == "Leggins") {
                        grid[i][j] = new Leggins(selectedItem, "Leggins Found In A Forest", 50 * multiplier, 100 * multiplier, {"U Expected Enchant On Crap Like This???"}, 700 * multiplier, rarity);
                    } else if (selectedItem == "Chestplate") {
                        grid[i][j] = new Chestplate(selectedItem, "Chestplate Found On A Dead Body", 100 * multiplier, 100 * multiplier, {"Rust&Bugs"}, 1200 * multiplier, rarity);
                    } else if (selectedItem == "Helmet") {
                        grid[i][j] = new Helmet(selectedItem, "Helmet Made From Old Gear", 30 * multiplier, 100 * multiplier, {"Multiple Lices Inside"}, 500 * multiplier, rarity);
                    } else if (selectedItem == "Shield") {
                        grid[i][j] = new Shield(selectedItem, "Random Wheel From Abandoned Cart", 75 * multiplier, 100 * multiplier, {"No Enchant"}, 1000 * multiplier, rarity);}
                } else if (selectedType == "Weapon") {
                    if(selectedItem == "Bat"){
                        grid[i][j] = new Bat(selectedItem, "Random Stick From The Forest",5*multiplier, 100*multiplier, {"Mysterious Sigils Written On It"}, 50*multiplier,rarity,1*multiplier);
                    }else if(selectedItem == "Mace"){
                        grid[i][j] = new Mace(selectedItem, "Small Steel Ball Wtih Chain Attached Found Near Dead Body",30*multiplier, 100*multiplier, {"Rust&Rotten Flesh"}, 500*multiplier,rarity,7*multiplier);
                    }else if(selectedItem == "Sword"){
                        grid[i][j] = new Sword(selectedItem, "Sword Stolen From Amateur Knight",100*multiplier, 100*multiplier, {"Suprisely Its Not Damaged"}, 1500*multiplier,rarity,10*multiplier);
                    }else if(selectedItem == "Knife"){
                        grid[i][j] = new Knife(selectedItem, "Small Butter Knife (Someone Stabbed Old Bum With It)",15*multiplier, 100*multiplier, {"It Has Stats 1/0"}, 300*multiplier,rarity,20*multiplier);
                    }else if(selectedItem == "GreatSword"){
                        grid[i][j] = new GreatSword(selectedItem, "Legendary Sword From The Great Mountain",300*multiplier, 300*multiplier, {"A Hand Of God"}, 10000*multiplier,rarity,15*multiplier);
                    }
                } else if (selectedType == "Resource") {
                    if(selectedItem == "Wood"){
                        grid[i][j] = new Wood(selectedItem, "Wood From The Forest", {"A Bit Rotten Inside"}, 10*multiplier,rarity);
                    }else if(selectedItem == "Gold"){
                        grid[i][j] = new Gold(selectedItem, "Gold Stolen From Dwarfs",  {"Smell Of Beer"}, 100*multiplier,rarity);
                    }else if(selectedItem == "Stone"){
                        grid[i][j] = new Stone(selectedItem, "Random Stone Found On A Plains",  {"Heavy As F***"}, 25*multiplier,rarity);
                    }else if(selectedItem == "Diamond"){
                        grid[i][j] = new Diamond(selectedItem, "How Did You Get That? GUARDS!!!",  {"Shiny Piece Of Money"}, 1000*multiplier,rarity);
                    }else if(selectedItem == "Sigma"){
                        grid[i][j] = new Sigma(selectedItem, "The Legend Says Only Real Sigma Can Posses This",  {"Mewing God Gyatt Lvl 10"}, 10000*multiplier,rarity);
                    }
                } else if (selectedType == "Usage") {
                    if(selectedItem == "Potion"){
                        vector <string> effects = {"heal","strenght","desperacy","immune","cleanse"};
                        grid[i][j] = new Potion(selectedItem, "Random Liquid From Mystical River",vector<string>{effects[rand() % effects.size()]}, 200*multiplier,rarity);
                    }else if(selectedItem == "Food"){
                        grid[i][j] = new Food(selectedItem, "Rotten Apples Stolen From A Farmer", {"You Will Get Some Diseases idk"}, 15*multiplier,rarity);
                    }else if(selectedItem == "SpellBook"){
                        vector <string> spells = {"burn","freeze","poison","vulnerable","vampire"};
                        int spellRandomizer = rand() %5;
                        grid[i][j] = new SpellBook(selectedItem, "Mystical Book Dropped By A Great Blue Wizard", vector<string>{spells[rand() % spells.size()]}, 1000*multiplier,rarity);
                    }else if(selectedItem == "GoldenMonkey"){
                        grid[i][j] = new GoldenMonkey(selectedItem, "Gives You One Wish",  {"Free N-Word Pass"}, 5000*multiplier,rarity);
                    }else if(selectedItem == "RainbowEssence"){
                        grid[i][j] =new RainbowEssence(selectedItem, "Pure Pay-To-Win Item, You Are To Broke To Afford It", {"Selectioned Essence Of The Mystical River"}, 10000*multiplier,rarity);
                    }
                }





            }
        }
    }

    void randomShopItems() {

        for (int i = 0; i < rows-1; i++) {

            for (int j = 0; j < cols-1; j++) {
                int randomItemizer = rand() % 4; // Randomly select item type
                int randomIndex = rand() % 5;    // Randomly select index within the type
                vector<vector<string>> types = {{"Armor", "Boots", "Leggins", "Chestplate", "Helmet", "Shield"},
                                                {"Weapon", "Bat", "Mace", "Sword", "Knife", "GreatSword"},
                                                {"Usage", "Potion", "Food", "SpellBook", "GoldenMonkey", "RainbowEssence"},
                                                {"Resource", "Wood", "Stone", "Gold", "Diamond", "Sigma"}};

                string selectedType = types[randomItemizer][0];
                string selectedItem = types[randomItemizer][randomIndex + 1];
                
                int rarityRandomizer = rand() % 100; // 6 is the number of rarities
                Item::Rarity rarity;
    
                if (rarityRandomizer <= 40) {
                    rarity = Item::Rarity::COMMON;
                } else if (rarityRandomizer <= 70) {
                    rarity = Item::Rarity::RARE;
                } else if (rarityRandomizer <= 85) {
                    rarity = Item::Rarity::SUPER_RARE;
                } else if (rarityRandomizer <= 91) {
                    rarity = Item::Rarity::EPIC;
                } else if (rarityRandomizer <= 97) {
                    rarity = Item::Rarity::MYTHIC;
                } else {
                    rarity = Item::Rarity::LEGENDARY;
                }
                int multiplier = 1; // Default multiplier for common items
                switch (rarity) {
                    case Item::Rarity::RARE:
                        multiplier = 1.5;
                        break;
                    case Item::Rarity::SUPER_RARE:
                        multiplier = 2;
                        break;
                    case Item::Rarity::EPIC:
                        multiplier = 2.5;
                        break;
                    case Item::Rarity::MYTHIC:
                        multiplier = 3;
                        break;
                    case Item::Rarity::LEGENDARY:
                        multiplier = 5;
                        break;
                    default:
                        break;
                }
                if (selectedType == "Armor") {
                    if (selectedItem == "Boots") {
                        grid[i][j] = new Boots(selectedItem, "Boots Stolen From A Bum", 25 * multiplier, 100 * multiplier, {"They Smell Like Old Eggs"}, 350 * multiplier, rarity);
                    } else if (selectedItem == "Leggins") {
                        grid[i][j] = new Leggins(selectedItem, "Leggins Found In A Forest", 50 * multiplier, 100 * multiplier, {"U Expected Enchant On Crap Like This???"}, 700 * multiplier, rarity);
                    } else if (selectedItem == "Chestplate") {
                        grid[i][j] = new Chestplate(selectedItem, "Chestplate Found On A Dead Body", 100 * multiplier, 100 * multiplier, {"Rust&Bugs"}, 1200 * multiplier, rarity);
                    } else if (selectedItem == "Helmet") {
                        grid[i][j] = new Helmet(selectedItem, "Helmet Made From Old Gear", 30 * multiplier, 100 * multiplier, {"Multiple Lices Inside"}, 500 * multiplier, rarity);
                    } else if (selectedItem == "Shield") {
                        grid[i][j] = new Shield(selectedItem, "Random Wheel From Abandoned Cart", 75 * multiplier, 100 * multiplier, {"No Enchant"}, 1000 * multiplier, rarity);}
                } else if (selectedType == "Weapon") {
                    if(selectedItem == "Bat"){
                        grid[i][j] = new Bat(selectedItem, "Random Stick From The Forest",5*multiplier, 100*multiplier, {"Mysterious Sigils Written On It"}, 50*multiplier,rarity,1*multiplier);
                    }else if(selectedItem == "Mace"){
                        grid[i][j] = new Mace(selectedItem, "Small Steel Ball Wtih Chain Attached Found Near Dead Body",30*multiplier, 100*multiplier, {"Rust&Rotten Flesh"}, 500*multiplier,rarity,7*multiplier);
                    }else if(selectedItem == "Sword"){
                        grid[i][j] = new Sword(selectedItem, "Sword Stolen From Amateur Knight",100*multiplier, 100*multiplier, {"Suprisely Its Not Damaged"}, 1500*multiplier,rarity,10*multiplier);
                    }else if(selectedItem == "Knife"){
                        grid[i][j] = new Knife(selectedItem, "Small Butter Knife (Someone Stabbed Old Bum With It)",15*multiplier, 100*multiplier, {"It Has Stats 1/0"}, 300*multiplier,rarity,20*multiplier);
                    }else if(selectedItem == "GreatSword"){
                        grid[i][j] = new GreatSword(selectedItem, "Legendary Sword From The Great Mountain",300*multiplier, 300*multiplier, {"A Hand Of God"}, 10000*multiplier,rarity,15*multiplier);
                    }
                } else if (selectedType == "Resource") {
                    if(selectedItem == "Wood"){
                        grid[i][j] = new Wood(selectedItem, "Wood From The Forest", {"A Bit Rotten Inside"}, 10*multiplier,rarity);
                    }else if(selectedItem == "Gold"){
                        grid[i][j] = new Gold(selectedItem, "Gold Stolen From Dwarfs",  {"Smell Of Beer"}, 100*multiplier,rarity);
                    }else if(selectedItem == "Stone"){
                        grid[i][j] = new Stone(selectedItem, "Random Stone Found On A Plains",  {"Heavy As F***"}, 25*multiplier,rarity);
                    }else if(selectedItem == "Diamond"){
                        grid[i][j] = new Diamond(selectedItem, "How Did You Get That? GUARDS!!!",  {"Shiny Piece Of Money"}, 1000*multiplier,rarity);
                    }else if(selectedItem == "Sigma"){
                        grid[i][j] = new Sigma(selectedItem, "The Legend Says Only Real Sigma Can Posses This",  {"Mewing God Gyatt Lvl 10"}, 10000*multiplier,rarity);
                    }
                } else if (selectedType == "Usage") {
                    if(selectedItem == "Potion"){
                        vector <string> effects = {"heal","strenght","desperacy","immune","cleanse"};
                        grid[i][j] = new Potion(selectedItem, "Random Liquid From Mystical River",vector<string>{effects[rand() % effects.size()]}, 200*multiplier,rarity);
                    }else if(selectedItem == "Food"){
                        grid[i][j] = new Food(selectedItem, "Rotten Apples Stolen From A Farmer", {"You Will Get Some Diseases idk"}, 15*multiplier,rarity);
                    }else if(selectedItem == "SpellBook"){
                        vector <string> spells = {"burn","freeze","poison","vulnerable","vampire"};
                       
                        grid[i][j] = new SpellBook(selectedItem, "Mystical Book Dropped By A Great Blue Wizard", vector<string>{spells[rand() % spells.size()]}, 1000*multiplier,rarity);
                    }else if(selectedItem == "GoldenMonkey"){
                        grid[i][j] = new GoldenMonkey(selectedItem, "Gives You One Wish",  {"Free N-Word Pass"}, 5000*multiplier,rarity);
                    }else if(selectedItem == "RainbowEssence"){
                        grid[i][j] =new RainbowEssence(selectedItem, "Pure Pay-To-Win Item, You Are To Broke To Afford It", {"Selectioned Essence Of The Mystical River"}, 10000*multiplier,rarity);
                    }
                }





            }
        }
        for(int aligator = 4;aligator>=0;aligator--){
            grid[aligator][0] = nullptr;
        }
    }





};
class Player {


public:
    int level ;
    int critChance;
    int HP;
    int XP;
    int Gold;
    int Attack;
    int Defense;
    Item *mainHand;
    Item *secondHand;
    Item *armor1;
    Item *armor2;
    Item *armor3;
    Item *armor4;
    Item *armor5;
    Equipment *eq;
    Item *spellSlot1;
    Item *spellSlot2;
    Item *spellSlot3;

    Player() {
        level = 1;
        critChance = 0;
        HP = 100;
        XP = 0;
        Gold = 100;
        mainHand = nullptr;
        secondHand = nullptr;
        armor1 = nullptr;
        armor2 = nullptr;
        armor3 = nullptr;
        armor4 = nullptr;
        armor5 = nullptr;
        Attack = 10;
        Defense = 0;
        eq = new Equipment();
    }

    void setMainWeapon(int i, int j) {
        Item *temp = mainHand;
        mainHand = eq->grid[i][j];
        eq->grid[i][j] = temp;
    }
    void setSecondaryWeapon(int i, int j) {
        Item *temp = secondHand;
        secondHand = eq->grid[i][j];
        eq->grid[i][j] = temp;
    }

    void setMainArmor(int i, int j) {
        Item *temp = armor1;
        armor1 = eq->grid[i][j];
        eq->grid[i][j] = temp;
    }
    void setMainArmor1(int i, int j) {
        Item *temp = armor2;
        armor2 = eq->grid[i][j];
        eq->grid[i][j] = temp;
    }
    void setMainArmor2(int i, int j) {
        Item *temp = armor3;
        armor3 = eq->grid[i][j];
        eq->grid[i][j] = temp;
    }
    void setMainArmor3(int i, int j) {
        Item *temp = armor4;
        armor4 = eq->grid[i][j];
        eq->grid[i][j] = temp;
    }
    void setMainArmor4(int i, int j) {
        Item *temp = armor5;
        armor5 = eq->grid[i][j];
        eq->grid[i][j] = temp;
    }
    void setSpell1(int i, int j) {
        Item *temp = spellSlot1;
        spellSlot1 = eq->grid[i][j];
        eq->grid[i][j] = temp;
    }
    void setSpell2(int i, int j) {
        Item *temp = spellSlot2;
        spellSlot2 = eq->grid[i][j];
        eq->grid[i][j] = temp;
    }
    void setSpell3(int i, int j) {
        Item *temp = spellSlot3;
        spellSlot3 = eq->grid[i][j];
        eq->grid[i][j] = temp;
    }
    

    void showEq() {
        eq->display();
    }

    void displayPlayerStats() {
        
        eq->display();
        cout<<endl;
        cout<<BLUE<< "Level: "<<RESET<<level<<endl;
        cout <<GREEN<< "HP: " <<RESET<< HP;
        cout<<RED<<"    "<<"Damage: "<<RESET<<Attack<<endl;
        cout <<CYAN<< "XP: " <<RESET<<XP;
        cout<<MAGENTA<<"      "<<"Defense: "<<RESET<<Defense<<endl;
        cout << YELLOW<<"Gold: " <<RESET<< Gold <<endl;
        cout<< RED<<"Critical Hit: "<<RESET<<critChance<<"%"<<endl;
        cout<<endl;
        cout << "Main Hand: " <<string(3,' ')<< (mainHand ? mainHand->getRarityColor(mainHand->rarity) + mainHand->name + RESET : "none") << "  ";        
        cout << "Second Hand: " <<string(1,' ')<< (secondHand ? secondHand->getRarityColor(secondHand->rarity) + secondHand->name + RESET : "none") << std::endl;
        cout << "Helmet: " <<string(6,' ')<< (armor1 ? armor1->getRarityColor(armor1->rarity) + armor1->name + RESET : "none") << std::endl;
        cout << "Chestplate: " <<string(2,' ')<< (armor2 ? armor2->getRarityColor(armor2->rarity) + armor2->name + RESET : "none") <<"  ";
        cout << "Spell 1: " << (spellSlot1 && !spellSlot1->enchants.empty() ? spellSlot1->getRarityColor(spellSlot1->rarity) + spellSlot1->enchants[0] + RESET : "none") << endl;
        cout << "Leggings: " <<string(4,' ')<< (armor3 ? armor3->getRarityColor(armor3->rarity) + armor3->name + RESET : "none") << "  ";
        cout << "Spell 2: " << (spellSlot2 && !spellSlot2->enchants.empty() ? spellSlot2->getRarityColor(spellSlot2->rarity) + spellSlot2->enchants[0] + RESET : "none") << endl;
        cout << "Boots: " <<string(7,' ')<< (armor4 ? armor4->getRarityColor(armor4->rarity) + armor4->name + RESET : "none") << "  ";
        cout << "Spell 3: " << (spellSlot3 && !spellSlot3->enchants.empty() ? spellSlot3->getRarityColor(spellSlot3->rarity) + spellSlot3->enchants[0] + RESET : "none") << endl;
        cout << "Shield: " <<string(6,' ')<< (armor5 ? armor5->getRarityColor(armor5->rarity) + armor5->name + RESET : "none") << std::endl;
    }
    void updateStats() {
        Attack = 5 + level * 5; // Base attack + additional attack from leveling up
        Defense = 0 + level * 10; // Base defense + additional defense from leveling up
        critChance = 0;
        
    
        // Adding damage and protection from equipped items
        if (mainHand != nullptr) {
            Attack += mainHand->damage;
            // Sprawdź, czy mainHand jest typu Weapon
            if (Weapon* weapon = dynamic_cast<Weapon*>(mainHand)) {
                critChance += weapon->critChance;
            }
        }
        
        if (secondHand != nullptr) {
            Attack += secondHand->damage;
            // Sprawdź, czy secondHand jest typu Weapon
            if (Weapon* weapon = dynamic_cast<Weapon*>(secondHand)) {
                critChance += weapon->critChance;
            }
        }
        if (armor1 != nullptr) {
            Defense += armor1->protection;
        }
        if (armor2 != nullptr) {
            Defense += armor2->protection;
        }
        if (armor3 != nullptr) {
            Defense += armor3->protection;
        }
        if (armor4 != nullptr) {
            Defense += armor4->protection;
        }
        if (armor5 != nullptr) {
            Defense += armor5->protection;
        }
    }


    // Pozostałe metody klasy Player

    void levelUpHandler(){
        if(XP >= level*100){
            XP -= level*100;
            level += 1;
            Attack += level*5;
            Defense += level *10;
        }
    }
    ~Player() {
        delete eq;
    }
};
class Enemy {
public:
    string name;
    int HP;
    int critChance;
    int Damage;
    int Gold;
    int XP;
    int Defense;
    bool Elite;

    Enemy(string name, int HP, int Damage, int Gold, int XP, int Defense, bool Elite,int critChance)
        : name{name}, HP{HP}, Damage{Damage}, Gold{Gold}, XP{XP}, Defense{Defense}, Elite{Elite},critChance{critChance} {}

    static vector<Enemy> EnemiesList; // Declaration of static member
};

// Initialize EnemiesList outside the class definition
vector<Enemy> Enemy::EnemiesList = {
    Enemy("Training Dummy", 100, 0, 10, 10, 0, false,0),
    Enemy("Dead Goblin", 150, 10, 20, 20, 10, false,1),
    Enemy("Dog",200,15,30,30,15,false,3),
    Enemy("Bum",250,20,50,50,20,false,5),
    Enemy("Angry Bum",500,50,100,100,50,true,10),
    Enemy("Old Lady",750,75,120,120,75,false,15),
    Enemy("Goblin",1000,100,150,150,100,false,20),
    Enemy("Bounty Hunter",1300,150,300,175,150,false,25),
    Enemy("Clever Old Man",1500,100,200,400,100,false,30), // Defense value added
    Enemy("Hobgoblin",3000,300,500,500,300,true,35)
};

class Game {
    Item *mainHand;
    Item *secondHand;
    Item *armor1;
    Item *armor2;
    Item *armor3;
    Item *armor4;
    Item *armor5;
    Player *player;
    Shop *shop;
    vector<Enemy> enemy;

public:
    vector<string> chatlogs = {"Console", "Chat", "Logs", "Press h for help", "Move with AWSD"};
    

    Game(Player *player) {
        this->player = player;
        player->eq = new Equipment();
        shop = new Shop();
        mainHand = nullptr;
        secondHand = nullptr;
        armor1 = nullptr;
        armor2 = nullptr;
        armor3 = nullptr;
        armor4 = nullptr;
        armor5 = nullptr;
        enemy = Enemy::EnemiesList;

    }

    void chatLogsAppend(vector<string> &chatlogs, string chatLogToAppend) {
        chatlogs[0] = chatlogs[1];
        chatlogs[1] = chatlogs[2];
        chatlogs[2] = chatlogs[3];
        chatlogs[3] = chatlogs[4];
        chatlogs[4] = chatLogToAppend;
    }

    void chatLogsHandler(const vector<string> &chatlogs) {
        string log1 = chatlogs[0];
        string log2 = chatlogs[1];
        string log3 = chatlogs[2];
        string log4 = chatlogs[3];
        string log5 = chatlogs[4];
        cout << "+======================================================================+" << endl;
        cout << "|" << log1 << string(70 - log1.length(), ' ') << "|" << endl;
        cout << "|" << log2 << string(70 - log2.length(), ' ') << "|" << endl;
        cout << "|" << log3 << string(70 - log3.length(), ' ') << "|" << endl;
        cout << "|" << log4 << string(70 - log4.length(), ' ') << "|" << endl;
        cout << "|" << log5 << string(70 - log5.length(), ' ') << "|" << endl;
        cout << "+======================================================================+" << endl;
    }
    void statsDisplay() {
    if (player->eq->grid[player->eq->currentIndexRow][player->eq->currentIndexCol] != nullptr) {
        string name = player->eq->grid[player->eq->currentIndexRow][player->eq->currentIndexCol]->name;
        int stat = 0;
        if (player->eq->grid[player->eq->currentIndexRow][player->eq->currentIndexCol]->hasDamageStatistic()) {
            stat = player->eq->grid[player->eq->currentIndexRow][player->eq->currentIndexCol]->damage;
        }else if(player->eq->grid[player->eq->currentIndexRow][player->eq->currentIndexCol]->hasDefenseStatistic()){
            stat = player->eq->grid[player->eq->currentIndexRow][player->eq->currentIndexCol]->protection;
        }
        int durability = player->eq->grid[player->eq->currentIndexRow][player->eq->currentIndexCol]->durability;
        int worthness = player->eq->grid[player->eq->currentIndexRow][player->eq->currentIndexCol]->cost;
        string enchants = player->eq->grid[player->eq->currentIndexRow][player->eq->currentIndexCol]->enchants[0];
        string description = player->eq->grid[player->eq->currentIndexRow][player->eq->currentIndexCol]->description;
        auto rarity = player->eq->grid[player->eq->currentIndexRow][player->eq->currentIndexCol]->rarity;
        string rarityDisplay;
        if(rarity == 0){
            rarityDisplay = "Common";
        }else if(rarity ==1){
            rarityDisplay = "Rare";
        }else if(rarity ==2){
            rarityDisplay = "Super Rare";
        }
        else if(rarity ==3){
            rarityDisplay   = "Epic";
        }
        else if(rarity ==4){
            rarityDisplay = "Mythic";
        }
        else if(rarity ==5){
            rarityDisplay = "Legendary";
        }
        cout << "+======================================================================+" << endl;
        cout << "|" <<"Name: "<< name << string(64 - name.length(), ' ') << "|" << endl;
        cout << "|" <<"Damage/defense: "<<stat << string(54 - to_string(stat).length(), ' ') << "|" << endl;
        cout << "|" <<"Durability: "<< durability << string(58 - to_string(durability).length(), ' ') << "|" << endl;
        cout << "|" <<"Worth: "<< worthness*0.2 << string(64 - to_string(worthness).length(), ' ') << "|" << endl;
        cout << "|" << "Enchants: "<<enchants << string(60 - enchants.length(), ' ') << "|" << endl;
        cout << "|" << "Description: "<<description << string(57 - description.length(), ' ') << "|" << endl;
        cout << "|" << "Rarity: "<<rarityDisplay << string(62 - rarityDisplay.length(), ' ') << "|" << endl;
        cout << "+======================================================================+" << endl;
    }
}

    pair<int,int> IsSpaceInInventory(){
        int EmptyX = -1;
        int EmptyY = -1;
        for ( int i = 0;i<player->eq->cols-1;i++){
            for(int j = 0;j < player->eq->rows;j++){
                if (player->eq->grid[i][j] ==nullptr){
                    EmptyX = i;
                    EmptyY = j;
                    return {EmptyX,EmptyY};
                }
            }
        }
        chatLogsAppend(chatlogs,"You Inventory Is Full!!!");
        return {-1,-1};
    }
    pair<int,int> IsSpaceInShop() {
        int EmptyShopX = -1;
        int EmptyShopY = -1;
        for (int i = 0; i < shop->cols; i++) {
            for (int j = 0; j < shop->rows; j++) {
                if (shop->grid[i][j] == nullptr) {
                    EmptyShopX = i;
                    EmptyShopY = j;
                    return {EmptyShopX, EmptyShopY}; // Return the first empty space found
                }
            }
        }
        chatLogsAppend(chatlogs, "No Space In Shop. Refresh The Shop");
        return {-1,-1}; // No empty space found
    }

    void Arena(){
        
        bool IsAlive = true;
        char ArenaDecision ;
        while (IsAlive == true){
            system(CLEAR_COMMAND);
            cout<<"Welcome to arena!!!"<<endl;
            cout<<"Rules (R)"<<endl;
            cout<<"Enter Arena(E)"<<endl;
            cout<<"Exit Arena(X)"<<endl;
            cin>>ArenaDecision;
            switch(ArenaDecision){
            case 'R':{
                string skip;
                cout<<"Welcome The Mysterious.This is Mighty Arena, a place where you can test your skills and items!!!"<<endl;
                cout<<"Rules are simple: Thou enters The Arena, Thou is facing random enemy, Thou chooses one of three options:"<<endl;
                cout<<"Attack: Wins vs Channeling"<<endl;
                cout<<"Defend: Wins vs Attack"<<endl;
                cout<<"Channeling: Wins vs Defend"<<endl;
                cout<<"If Thou wins, Thou deals damage to enemy. If Thou loses, Thou gets damaged. If Thou Draws, Thou and enemy heal themselves."<<endl;
                cout<<"Every enemy that Thou defeats, grants Thou gold, experience and special enemies have a chance to drop special Arena Relics."<<endl;
                cout<<"Every 5 enemy gets double Hp, and every 10 enemy gets Doubled stats.In return, Thou Gets Healed by 30% for free and gets more resources from this enemy"<<endl;
                cout<<"If Thou Colects 10 Arena Relics, Thou might fight The Dark Emperior"<<endl;
                cout<<"Input anything to continue...";
                cin>>skip;
                break;
            }
            case 'X':{
                IsAlive = false;
                break;
            }
            case 'E':{
                
                cout<<"Welcome Summoner. Now Thou will be facing enemies till dies."<<endl;
                string enemyStatus = "none";
                
                int PlayerHp = player->HP;
                int enemyHP;
                int enemyXP;
                int enemyDamage;
                int enemyDefense;
                string enemyName;
                int enemyGold;
                int FightDecision;
                int enemyDecision;
                bool isElite;
                int takenDamage;
                int dealtDamage;
                int enemyCritchance;
                int CritModyfier;
                int EnemyCritModyfier;
                
                for(int i  = 0;i<enemy.size();i++){
                    enemyStatus = "none";
                    enemyName = enemy[i].name;
                    CritModyfier =0;
                    EnemyCritModyfier =0;
                    enemyCritchance = enemy[i].critChance;
                    enemyHP = enemy[i].HP;
                    enemyXP = enemy[i].XP;
                    enemyDamage = enemy[i].Damage;
                    enemyGold = enemy[i].Gold;
                    enemyDefense = enemy[i].Defense;
                    isElite = enemy[i].Elite;
                    while (enemyHP > 0 && PlayerHp > 0){
                        system(CLEAR_COMMAND);
                        cout<<"==================================================================================="<<endl;
                        cout<<BLUE<<"              PLAYER"<<RED <<"                                     "<<enemyName<<RESET<<endl;
cout << "|\\             //" << "                                           +------+" << endl;
    cout << " \\\\           _!_" << "                                           |      |" << endl;
    cout << "  \\\\         /___\\" << "                                          |      |" << endl;
    cout << "   \\\\        [+++]" << "                                          +------+" << endl;
    cout << "    \\\\    _ _\\^^^/_ _" << "                             ----------------------------" << endl;
    cout << "     \\\\ (    '-'  ( )" << "                                    +------------+" << endl;
    cout << "     /( \\/ | {&}   /\\ \\" << "                                  |            |" << endl;
    cout << "       \\  / \\     / _> )" << "                                 |    /===\\   |" << endl;
    cout << "        \"`   >:::;-'\"\"'-." << "                                |    | O |   |" << endl;
    cout << "            /:::/         \\" << "                              |    \\===/   |" << endl;
    cout << "           /  /||   {&}   |" << "                              |            |" << endl;
    cout << "          (  / (\\         /" << "                              +------------+" << endl;
    cout << "          / /   \\'-.___.-'" << "                                      |" << endl;
    cout << "        _/ /     \\ \\" << "                                            |" << endl;
    cout << "       /___|    /___|" << "                                           |" << endl;           
                        

                        int critRandom = rand() % 100;
                        if (player->critChance <=critRandom){
                            CritModyfier = 2;
                        }else{
                            CritModyfier = 1;
                        }
                        if (enemyCritchance <= critRandom){
                            EnemyCritModyfier = 2;
                        }else{
                            EnemyCritModyfier = 1;
                        }
                        dealtDamage =(player->Attack - (0.2*enemyDefense))*CritModyfier;
                        takenDamage = (enemyDamage - (0.2*player->Defense))*EnemyCritModyfier;
                        
                        
                        
                        cout<<"         Hp: "<<PlayerHp<<"                                             "<<"HP: "<<enemyHP<<endl;
                        cout<<"==================================================================================="<<endl;
                        cout<<"Attack:(1) Heal (2) Cast Spell(3) Use Potion(4)"<<endl;
                         // Przyjmujemy, że to jest wartość do sprawdzenia

                        if (enemyStatus == "freeze") {
                            break;
                        } else if (enemyStatus == "burn") {
                            enemyHP -= 100;
                        } else if (enemyStatus == "poison") {
                            enemyHP -=enemyHP/100;
                        } else if (enemyStatus == "vampire") {
                            enemyHP-=dealtDamage;
                            PlayerHp += dealtDamage;
                        } else if (enemyStatus == "vulnerable") {
                            enemyHP -= dealtDamage*4;
                        } else {
                            // Kod dla innych przypadków lub domyślnego zachowania
                        }


                        cin>>FightDecision;
                        
                        enemyDecision = rand() % 2;
                        if(FightDecision == 1){
                            enemyHP -= dealtDamage;
                        }else if(FightDecision ==2){
                            PlayerHp += 10*player->level;
                        }else if(FightDecision ==3){
                            int spellDecision =0;
                            cout << "1."<< (player->spellSlot1 && !player->spellSlot1->enchants.empty() ?   player->spellSlot1->enchants[0]  : "None")<<endl;
                            
                            cout << "2."<< (player->spellSlot2 && !player->spellSlot2->enchants.empty() ?   player->spellSlot2->enchants[0]  : "None")<<endl;
                            cout << "3."<< (player->spellSlot3 && !player->spellSlot3->enchants.empty() ?   player->spellSlot3->enchants[0]  : "None")<<endl;
                            cout<<"Cast Nothing"<<endl;
                            cout<<"Choose your spell: ";
                            cin>>spellDecision;
                            switch (spellDecision){
                                case 0:{
                                    break;
                                }
                                case 1:{
                                    if (player->spellSlot1->enchants[0] == "freeze") {
                                        enemyStatus = "freeze";
                                    } else if (player->spellSlot1->enchants[0] == "burn") {
                                        enemyStatus = "burn";                                    
                                    } else if (player->spellSlot1->enchants[0] == "poison") {
                                        enemyStatus = "poison";
                                    } else if (player->spellSlot1->enchants[0] == "vampire") {
                                        enemyStatus = "vampire";
                                    } else if (player->spellSlot1->enchants[0] == "vulnerable") {
                                        enemyStatus = "vulnerable";
                                    } else {
                                        // Kod dla innych przypadków lub domyślnego zachowania
                                    }
                                }
                                case 2:{
                                    if (player->spellSlot2->enchants[0] == "freeze") {
                                        enemyStatus = "freeze";
                                    } else if (player->spellSlot2->enchants[0] == "burn") {
                                        enemyStatus = "burn";                                    
                                    } else if (player->spellSlot2->enchants[0] == "poison") {
                                        enemyStatus = "poison";
                                    } else if (player->spellSlot2->enchants[0] == "vampire") {
                                        enemyStatus = "vampire";
                                    } else if (player->spellSlot2->enchants[0] == "vulnerable") {
                                        enemyStatus = "vulnerable";
                                    } else {
                                        // Kod dla innych przypadków lub domyślnego zachowania
                                    }
                                }
                                case 3:{
                                    if (player->spellSlot3->enchants[0] == "freeze") {
                                        enemyStatus = "freeze";
                                    } else if (player->spellSlot3->enchants[0] == "burn") {
                                        enemyStatus = "burn";                                    
                                    } else if (player->spellSlot3->enchants[0] == "poison") {
                                        enemyStatus = "poison";
                                    } else if (player->spellSlot3->enchants[0] == "vampire") {
                                        enemyStatus = "vampire";
                                    } else if (player->spellSlot3->enchants[0] == "vulnerable") {
                                        enemyStatus = "vulnerable";
                                    } else {
                                        // Kod dla innych przypadków lub domyślnego zachowania
                                    }
                                }
                            }
                        }else if(FightDecision ==4){
                            cout<<"nigger"<<endl;
                        }else {
                            string hghgghgh;
                            cout << "Wrong number" << endl;
                            cout << "Input Anything To Continue...";
                            cin.clear(); // clear error flags
                            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // ignore invalid input
                            cin >> hghgghgh;
                        }
                        if (enemyStatus != "frozen"){
                            if(enemyDecision ==0){
                                PlayerHp-=takenDamage;
                            }else if(enemyDecision ==1){
                                enemyHP+= 10;
                            }
                            
                        }
                        


                    }
                    if(PlayerHp <= 0){
                        cout<<"YOU DIED"<<endl;
                    }else{
                        player->Gold += enemyGold;
                        player->XP += enemyXP;
                    }


                }
                if(PlayerHp>0){chatLogsAppend(chatlogs,"You Are The Arena Champion!!!");}else{chatLogsAppend(chatlogs,"You Have Been Slain!!!");}
                break;

            }
            }
        }
    }
    pair<int, int> randomizeAndPlaceItem() {
        srand(time(NULL));
        int EmptyX = -1;
        int EmptyY = -1;
        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {
                if (player->eq->grid[i][j] == nullptr) {
                    EmptyX = i;
                    EmptyY = j;
                    break;
                }
            }
            if (EmptyX != -1 && EmptyY != -1) {
                break;
            }
        }
        if (EmptyX == -1 || EmptyY == -1) {
            chatLogsAppend(chatlogs,"Your Inventory Is Full!!!");
            return {-1, -1}; // No empty space found
        }
        usleep(500000);
        int randomItemizer = rand() % 4; // Randomly select item type
        int randomIndex = rand() % 5;    // Randomly select index within the type
        vector<vector<string>> types = {{"Armor", "Boots", "Leggins", "Chestplate", "Helmet", "Shield"},
                                        {"Weapon", "Bat", "Mace", "Sword", "Knife", "GreatSword"},
                                        {"Usage", "Potion", "Food", "SpellBook", "GoldenMonkey", "RainbowEssence"},
                                        {"Resource", "Wood", "Stone", "Gold", "Diamond", "Sigma"}};

        string selectedType = types[randomItemizer][0];
        string selectedItem = types[randomItemizer][randomIndex + 1];
        int rarityRandomizer = rand() % 100; // 6 is the number of rarities
                Item::Rarity rarity;
    
                if (rarityRandomizer <= 40) {
                    rarity = Item::Rarity::COMMON;
                } else if (rarityRandomizer <= 70) {
                    rarity = Item::Rarity::RARE;
                } else if (rarityRandomizer <= 85) {
                    rarity = Item::Rarity::SUPER_RARE;
                } else if (rarityRandomizer <= 91) {
                    rarity = Item::Rarity::EPIC;
                } else if (rarityRandomizer <= 97) {
                    rarity = Item::Rarity::MYTHIC;
                } else {
                    rarity = Item::Rarity::LEGENDARY;
                }
        float multiplier = 1; // Default multiplier for common items
        switch (rarity) {
            case Item::Rarity::RARE:
                multiplier = 1.5;
                break;
            case Item::Rarity::SUPER_RARE:
                multiplier = 2;
                break;
            case Item::Rarity::EPIC:
                multiplier = 2.5;
                break;
            case Item::Rarity::MYTHIC:
                multiplier = 3;
                break;
            case Item::Rarity::LEGENDARY:
                multiplier = 5;
                break;
            default:
                break;
        }
        if (selectedType == "Armor") {
            if (selectedItem == "Boots") {
                player->eq->grid[EmptyX][EmptyY] = new Boots(selectedItem, "Boots Stolen From A Bum", 25 * multiplier, 100 * multiplier, {"They Smell Like Old Eggs"}, 350 * multiplier, rarity);
            } else if (selectedItem == "Leggins") {
                player->eq->grid[EmptyX][EmptyY] = new Leggins(selectedItem, "Leggins Found In A Forest", 50 * multiplier, 100 * multiplier, {"U Expected Enchant On Crap Like This???"}, 700 * multiplier, rarity);
            } else if (selectedItem == "Chestplate") {
                player->eq->grid[EmptyX][EmptyY] = new Chestplate(selectedItem, "Chestplate Found On A Dead Body", 100 * multiplier, 100 * multiplier, {"Rust&Bugs"}, 1200 * multiplier, rarity);
            } else if (selectedItem == "Helmet") {
                player->eq->grid[EmptyX][EmptyY] = new Helmet(selectedItem, "Helmet Made From Old Gear", 30 * multiplier, 100 * multiplier, {"Multiple Lices Inside"}, 500 * multiplier, rarity);
            } else if (selectedItem == "Shield") {
                player->eq->grid[EmptyX][EmptyY] = new Shield(selectedItem, "Random Wheel From Abandoned Cart", 75 * multiplier, 100 * multiplier, {"No Enchant"}, 1000 * multiplier, rarity);
            }} else if (selectedType == "Weapon") {
            if(selectedItem == "Bat"){
                player->eq->grid[EmptyX][EmptyY] = new Bat(selectedItem, "Random Stick From The Forest",5*multiplier, 100*multiplier, {"Mysterious Sigils Written On It"}, 50*multiplier,rarity,1*multiplier);
            }else if(selectedItem == "Mace"){
                player->eq->grid[EmptyX][EmptyY] = new Mace(selectedItem, "Small Steel Ball Wtih Chain Attached Found Near Dead Body",30*multiplier, 100*multiplier, {"Rust&Rotten Flesh"}, 500*multiplier,rarity,7*multiplier);
            }else if(selectedItem == "Sword"){
                player->eq->grid[EmptyX][EmptyY] = new Sword(selectedItem, "Sword Stolen From Amateur Knight",100*multiplier, 100*multiplier, {"Suprisely Its Not Damaged"}, 1500*multiplier,rarity,10*multiplier);
            }else if(selectedItem == "Knife"){
                player->eq->grid[EmptyX][EmptyY] = new Knife(selectedItem, "Small Butter Knife (Someone Stabbed Old Bum With It)",15*multiplier, 100*multiplier, {"It Has Stats 1/0"}, 300*multiplier,rarity,20*multiplier);
            }else if(selectedItem == "GreatSword"){
                player->eq->grid[EmptyX][EmptyY] = new GreatSword(selectedItem, "Legendary Sword From The Great Mountain",300*multiplier, 300*multiplier, {"A Hand Of God"}, 10000*multiplier,rarity,15*multiplier);
            }
        } else if (selectedType == "Resource") {
            if(selectedItem == "Wood"){
                player->eq->grid[EmptyX][EmptyY] = new Wood(selectedItem, "Wood From The Forest", {"A Bit Rotten Inside"}, 10*multiplier,rarity);
            }else if(selectedItem == "Gold"){
                player->eq->grid[EmptyX][EmptyY] = new Gold(selectedItem, "Gold Stolen From Dwarfs",  {"Smell Of Beer"}, 100*multiplier,rarity);
            }else if(selectedItem == "Stone"){
                player->eq->grid[EmptyX][EmptyY] = new Stone(selectedItem, "Random Stone Found On A Plains",  {"Heavy As F***"}, 25*multiplier,rarity);
            }else if(selectedItem == "Diamond"){
                player->eq->grid[EmptyX][EmptyY] = new Diamond(selectedItem, "How Did You Get That? GUARDS!!!",  {"Shiny Piece Of Money"}, 1000*multiplier,rarity);
            }else if(selectedItem == "Sigma"){
                player->eq->grid[EmptyX][EmptyY] = new Sigma(selectedItem, "The Legend Says Only Real Sigma Can Posses This",  {"Mewing God Gyatt Lvl 10"}, 10000*multiplier,rarity);
            }
        } else if (selectedType == "Usage") {
            if(selectedItem == "Potion"){
                vector <string> effects = {"heal","strenght","desperacy","immune","cleanse"};
                player->eq->grid[EmptyX][EmptyY] = new Potion(selectedItem, "Random Liquid From Mystical River",vector<string>{effects[rand() % effects.size()]}, 200*multiplier,rarity);
            }else if(selectedItem == "Food"){
                player->eq->grid[EmptyX][EmptyY] = new Food(selectedItem, "Rotten Apples Stolen From A Farmer", {"You Will Get Some Diseases idk"}, 15*multiplier,rarity);
            }else if(selectedItem == "SpellBook"){
                vector <string> spells = {"burn","freeze","poison","vulnerable","vampire"};
                int spellRandomizer = rand() %5;
                player->eq->grid[EmptyX][EmptyY] = new SpellBook(selectedItem, "Mystical Book Dropped By A Great Blue Wizard", vector<string>{spells[rand() % spells.size()]}, 1000*multiplier,rarity);
            }else if(selectedItem == "GoldenMonkey"){
                player->eq->grid[EmptyX][EmptyY] = new GoldenMonkey(selectedItem, "Gives You One Wish",  {"Free N-Word Pass"}, 5000*multiplier,rarity);
            }else if(selectedItem == "RainbowEssence"){
                player->eq->grid[EmptyX][EmptyY] = new RainbowEssence(selectedItem, "Pure Pay-To-Win Item, You Are To Broke To Afford It", {"Selectioned Essence Of The Mystical River"}, 10000*multiplier,rarity);
            }
        }






        return {EmptyX, EmptyY};
    }



    ~Game() {
        delete player->eq;
    }

    void menuLoop() {
        shop->randomShopItems();
        termios origTermios;
        
        
        char x;
        bool IsGameRunning = true;
        while (IsGameRunning) {
            player->updateStats();
            player->levelUpHandler();
            system(CLEAR_COMMAND);
            
            cout << endl;
            chatLogsHandler(chatlogs);
            cout << endl;
            cout<<"Your Equipment:"<<endl;
            player->displayPlayerStats();
            
            cout << endl;
            statsDisplay();
            enableRawMode(origTermios);
            cin >> x;
            
            switch (x) {
            case 'E': {
                int z;
                cout << "Where Do you wanna Put this item: Helmet(1) Chestplate(2) Leggins(3) Boots(4) Shield(5) or Weapon(6)/ SecondaryWeapon(7)" << endl;
                cout<< "Spell 1 (8) Spell 2 (9) Spell 3 (0)"<<endl;
                cin >> z;
                if (z == 1) {
                    player->setMainArmor(player->eq->currentIndexRow, player->eq->currentIndexCol);
                } else if (z == 2) {
                    player->setMainArmor1(player->eq->currentIndexRow, player->eq->currentIndexCol);
                } else if (z == 3) {
                    player->setMainArmor2(player->eq->currentIndexRow, player->eq->currentIndexCol);
                } else if (z == 4) {
                    player->setMainArmor3(player->eq->currentIndexRow, player->eq->currentIndexCol);
                } else if (z == 5) {
                    player->setMainArmor4(player->eq->currentIndexRow, player->eq->currentIndexCol);
                } else if (z == 6) {
                    player->setMainWeapon(player->eq->currentIndexRow, player->eq->currentIndexCol);
                } else if (z == 7) {
                    player->setSecondaryWeapon(player->eq->currentIndexRow, player->eq->currentIndexCol);
                }else if (z == 8) {
                    player->setSpell1(player->eq->currentIndexRow, player->eq->currentIndexCol);
                }else if (z == 9) {
                    player->setSpell2(player->eq->currentIndexRow, player->eq->currentIndexCol);
                }else if (z == 0) {
                    player->setSpell3(player->eq->currentIndexRow, player->eq->currentIndexCol);
                } else {
                    chatLogsAppend(chatlogs,"Wrong option");
                }

                player->displayPlayerStats();
                break;
            }
            case 'C':{
                if(player->Gold >= 100){
                    player->Gold -=100;
                    randomizeAndPlaceItem();
                    
                }else{
                    chatLogsAppend(chatlogs,"Not Enough Gold");
                }
                break;
            }
            case 'R':{
                if(player->Gold >= 25){
                   player->Gold -= 25;
                   shop->randomShopItems(); 
                   chatLogsAppend(chatlogs,"Shop Done Been Refreshed!!!");
                   break;
                }else{
                    chatLogsAppend(chatlogs,"Not Enough Gold");
                    break;
                }
                
                
                break;
            }
            case 'A':{
                Arena();
                break;
            }
            
            case 'O': {
                int deleteX = player->eq->currentIndexRow;
                int deleteY = player->eq->currentIndexCol;
                
                if (player->eq->grid[deleteX][deleteY] != nullptr) {
                    try {
                        player->eq->deleteItemUnderCoordinates(deleteX, deleteY);
                        chatLogsAppend(chatlogs, "Item " + to_string(deleteX) + " " + to_string(deleteY) + " Has Been Deleted");
                    } catch (const std::exception &e) {
                        cout << "try again: " << e.what() << endl;
                    }
                } else {
                    chatLogsAppend(chatlogs, "You Choosed Empty Space/Unexisting Index");
                }
                break;
            }
            case 'h':{
                string ohioskibidisigma;
                cout << "Choose Your Action: " << endl;
                cout << "Move (WSAD)" << endl;
                cout << "Move Your Item (M)" << endl;
                cout << "Delete Item (O)" << endl;
                //cout << "Use Item (U)" << endl;
                cout << "Enter Arena (A)" << endl;
                cout << "Equip Item (E)" << endl;
                cout << "Sell Item (S)" << endl;
                cout << "Open The Mystical Gift {100 gold} (C)" << endl;
                cout<< "Enter the Shop (G)" <<endl;
                cout<< "Refresh Shop {25 gold} (R)"<<endl;
                cout << "Exit (X)" << endl;
                cout << "Click anything to continue: ";
                cin>>ohioskibidisigma;
                break;
            }
            case 'G': {
                bool inShop = true;
                while (inShop) {
                    system(CLEAR_COMMAND);
                    cout << "Buy Item (B)" << endl;
                    cout << "Return to main menu (U)" << endl;
                    shop->display();
                    char caseGShopDecision;
                    cin >> caseGShopDecision;
                    switch (caseGShopDecision) {
                        case 'B': {
                            pair<int, int> spaceCoordinates = IsSpaceInInventory();
                            int xSpace = spaceCoordinates.first;
                            int ySpace = spaceCoordinates.second;
                            if (xSpace != -1 && ySpace != -1) {
                                if (shop->grid[shop->currentIndexRow][shop->currentIndexCol] != nullptr) {
                                    auto temp = shop->grid[shop->currentIndexRow][shop->currentIndexCol];
                                    cout << "This Item Costs: " << temp->cost << endl;
                                    string BuyDecide;
                                    cout << "Do You Want To Buy this Item? Yes/No " << endl;
                                    cin >> BuyDecide;
                                    if (BuyDecide == "Yes") {
                                        if (player->Gold >= temp->cost) {
                                            player->Gold -= temp->cost;
                                            player->eq->grid[xSpace][ySpace] = temp;
                                            shop->grid[shop->currentIndexRow][shop->currentIndexCol] = nullptr;
                                        } else {
                                            chatLogsAppend(chatlogs, "Not Enough Gold");
                                        }
                                    } else if (BuyDecide == "No") {
                                        break;
                                    }
                                } else {
                                    chatLogsAppend(chatlogs, "No Item at Current Position");
                                }
                            } else {
                                chatLogsAppend(chatlogs, "Inventory Full!!!");
                            }
                            break;
                        }
                        case 'U': {
                            inShop = false;
                            break;
                        case 'w': {
                            if (shop->currentIndexRow > 0) {
                                --shop->currentIndexRow;
                            }
                            break;
                        }
                        case 'a': {
                            if (shop->currentIndexCol > 0) {
                                --shop->currentIndexCol;
                            }
                            break;
                        }
                        case 's': {
                            if (shop->currentIndexRow < shop->rows - 1) {
                                ++shop->currentIndexRow;
                            }
                            break;
                        }
                        case 'd': {
                            if (shop->currentIndexCol < shop->cols - 1) {
                                ++shop->currentIndexCol;
                            }
                            break;
                        }
                    }
                    break;
                }
            }
            break;
            }
            case 'M': {
                int Imove, Jmove, Kmove, Lmove;
                cout << "What item do you want to move? " << endl;
                cin >> Imove >> Jmove;
                cout << "Where do you want to move this item? " << endl;
                cin >> Kmove >> Lmove;
                player->eq->moveItem(Imove, Jmove, Kmove, Lmove);
                break;
            }
            

            case 'S':{
                pair<int, int> spaceShopCoordinates = IsSpaceInShop();
                int xShopSpace = spaceShopCoordinates.first;
                int yShopSpace = spaceShopCoordinates.second;
                if(xShopSpace != -1 && yShopSpace !=-1){
                    int soldItemX = player->eq->currentIndexRow;
                    int soldItemY = player->eq->currentIndexCol;

                    
                    if( soldItemX <player->eq->cols && soldItemY <player->eq->rows){
                        if(player->eq->grid[soldItemX][soldItemY] == nullptr){
                            chatLogsAppend(chatlogs,"You Choosen An Empty Space");
                            break;
                        }
                        auto temp = player->eq->grid[soldItemX][soldItemY];
                        
                        
                        player->Gold += temp->cost* 0.2;
                        shop->grid[xShopSpace][yShopSpace] = temp;
                        player->eq->grid[soldItemX][soldItemY] = nullptr;

                        
                    }
                    else{
                        chatLogsAppend(chatlogs,"Invalid Index");
                    }

                }
                else{
                    break;
                }

                break;
            }
            case 'X':
                IsGameRunning = false;
                break;
            
            
            case 'a': 
                if (player->eq->currentIndexCol > 0) {
                    --player->eq->currentIndexCol;
                }
                break;
            case 'd':
                if (player->eq->currentIndexCol < player->eq->cols - 1) {
                    ++player->eq->currentIndexCol;
                }
                break;
            case 'w':
                if (player->eq->currentIndexRow > 0) {
                    --player->eq->currentIndexRow;
                }
                break;
            case 's':
                if (player->eq->currentIndexRow < player->eq->rows - 1) {
                    ++player->eq->currentIndexRow;
                }
                break;
            }
            disableRawMode(origTermios);
        }
    }
};
int main() {
    /*
    string introduction;
    introduction = "Hhh... Hello? Are you alive?... Oh its you, drunk once again...great. Anyways, get up, we have kingdom to save!";
    
    for(char c : introduction){
        cout<<c<<flush;
        usleep(100000);
            
    }
    char Userinput = getch();
    system(CLEAR_COMMAND);
    introduction = "Why we have to do this every time... Nevermind. do you remember who you are? What is your name?";
    for(char c : introduction){
        cout<<c<<flush;
        usleep(100000);
            
    }
    Userinput = getch();
    system(CLEAR_COMMAND);
    introduction = "Ugh.. I can't remember anything... Oh my name? Yea i think i am ...{input your name}";
    for(char c : introduction){
        cout<<c<<flush;
        usleep(100000);
            
    }
    string name;
    cin>>name;
    system(CLEAR_COMMAND);
    
    
    introduction = "Ofcourse its you "+ name +", I can't believe this ****** choosed you as The Chosen One.*flushes bucket of rainwater on you*";
    for(char c : introduction){
        cout<<c<<flush;
        usleep(100000);
            
    }
    introduction = "Get up, we have no time to waste.The Dark Emperior just invaded Mighty Kingdom and tok the throne. ";
    Userinput = getch();
    system(CLEAR_COMMAND);
    for(char c : introduction){
        cout<<c<<flush;
        usleep(100000);
    }
    introduction = "And why should it bother me? Im not fighting ever again after i got embarassed at Legendary Arena. Go find another idiot to fight for... Who do we even fight for ?";
    Userinput = getch();
    system(CLEAR_COMMAND);
    for(char c : introduction){
        cout<<c<<flush;
        usleep(100000);
            
    }
    introduction = "Thats an weird thing. You see, The Great Wizard Of Zo pointed you as The Chosen One.";
    Userinput = getch();
    system(CLEAR_COMMAND);
    for(char c : introduction){
        cout<<c<<flush;
        usleep(100000);
            
    }
    introduction = "Enough lying like a p****.you see this bum over there? Rob him and take his equipment, there is a long way till we will have an opportunity to kill The Dark Emperior";
    Userinput = getch();
    system(CLEAR_COMMAND);
    for(char c : introduction){
        cout<<c<<flush;
        usleep(100000);
            
    }*/
    Player P;
    Game G(&P);
    G.menuLoop();
    return 0;
}