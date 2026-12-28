#include <iostream>
#include <string>
#include <memory>
#include <vector>
#include <algorithm>
#include <random>
#include <limits>
#include <optional>

using namespace std;

mt19937 dice(random_device{}());

// dice is een random number generator die gebruikt wordt voor dobbelsteenrollen.
int rollDice(int sides) {
    if (sides <= 0)
        return 0;

    uniform_int_distribution<int> roll(1, sides);
    return roll(dice);
}

// readChoice() leest een geheel getal van de gebruiker en retourneert het.
// Bij het einde van de invoer (EOF) is het resultaat leeg. Zo is -1 een gewone,
// ongeldige keuze en geen geheime manier om altijd te ontsnappen.
optional<int> readChoice() {
    int choice;

    // Blijf vragen totdat een geldig getal is ingevoerd.
    while (!(cin >> choice)) {
        if (cin.eof())
            return nullopt;

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter a valid number: ";
    }
    // Als er nog extra tekens in de invoerbuffer staan, negeer deze.
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return choice;
}

//klass Weapon, AdventurerPouch, Creature, Adventurer, Monster, Kobold, Hobgoblin, AdultRedDragon, Dungeon
class Weapon {
private:
    string name;
    int damage;
    int price;

public:
    Weapon(string n, int d, int p = 0)
        : name(n), damage(d), price(p) {}

    string getName() const {
        return name;
    }

    int getDamage() const {
        return damage;
    }

    int getPrice() const {
        return price;
    }
};

class AdventurerPouch {
private:
    int gold = 20;
    int potions = 1;

public:
    int getGold() const {
        return gold;
    }

    int getPotions() const {
        return potions;
    }

    void addGold(int amount) {
        if (amount > 0)
            gold += amount;
    }

    bool spendGold(int amount) {
        if (amount < 0 || amount > gold)
            return false;

        gold -= amount;
        return true;
    }

    void addPotion() {
        potions++;
    }

    bool usePotion() {
        if (potions <= 0)
            return false;

        potions--;
        return true;
    }
};

/*
Vereiste 7: Useful and correct base class
Creature is de basisklasse van Adventurer en Monster.
Naam, HP en de functies voor schade en genezing staan hier.
Zo moet ik dezelfde code niet meerdere keren schrijven.

Vereiste 8: Useful and correct abstract base class
Creature heeft een pure virtual functie rollAttackDamage().
Elke afgeleide klasse moet zelf bepalen hoeveel schade
ze doet. Daardoor kan ik geen gewone Creature aanmaken.
*/

//klasse Creature, Adventurer, Monster, Kobold, Hobgoblin, AdultRedDragon, Dungeon
class Creature {
private:
    string name;
    int hp;
    int maxHp;

public:
    Creature(string n, int health)
        : name(n), hp(health), maxHp(health) {}

    /*
    Vereiste 10: No mistake in object-oriented programming
    De destructor is virtual zodat afgeleide objecten
    correct verwijderd worden via een pointer naar
    hun basisklasse.
    */
    virtual ~Creature() = default;

    virtual int rollAttackDamage() const = 0;

    /*
    Vereiste 9: Useful and correct virtual function
    receiveDamage() is virtual omdat de draak schade
    anders verwerkt. Zijn schubben halveren de schade.
    */
    virtual void receiveDamage(int damage) {
        if (damage <= 0)
            return;

        hp = max(0, hp - damage);
    }

    void heal(int amount) {
        if (amount <= 0)
            return;

        hp = min(maxHp, hp + amount);
    }

    void longRest() {
        hp = maxHp;
    }

    bool isAlive() const {
        return hp > 0;
    }

    /*
    Vereiste 3: Useful and correct encapsulation
    hp en maxHp zijn private.
    Andere klassen kunnen deze waarden niet rechtstreeks
    veranderen. Via receiveDamage(), heal() en longRest()
    blijft de HP tussen 0 en het maximum.
    */
    int getHp() const {
        return hp;
    }

    int getMaxHp() const {
        return maxHp;
    }

    string getName() const {
        return name;
    }
};

/*
Vereiste 4: Useful and correct inheritance
Adventurer erft van Creature omdat een avonturier
ook een wezen is. Hij krijgt de functies voor HP,
schade en genezing en voegt zijn eigen spullen toe.
*/
class Adventurer : public Creature {
private:

    /*
    Vereiste 6: Useful and correct object composition
    Een Adventurer bezit een Weapon en AdventurerPouch.
    Deze objecten maken deel uit van de avonturier.
    Een avonturier is zelf geen wapen of inventaris.
    */
    Weapon weapon;
    AdventurerPouch pouch;

public:
    Adventurer(string name)
        : Creature(name, 100),
        weapon("Rusty Shortsword", 5) {}

    int rollAttackDamage() const override {
        int weaponDamage = weapon.getDamage();
        return 5 + weaponDamage + rollDice(4) - 1;
    }

    void equipWeapon(const Weapon& newWeapon) {
        weapon = newWeapon;
    }

    const Weapon& getWeapon() const {
        return weapon;
    }

    AdventurerPouch& getPouch() {
        return pouch;
    }
};

class Monster : public Creature {
private:
    int goldReward;

public:
    Monster(string name, int health, int reward)
        : Creature(name, health), goldReward(reward) {}

    int getGoldReward() const {
        return goldReward;
    }
};

class Kobold : public Monster {
public:
    Kobold() : Monster("Kobold", 30, 15) {}

    int rollAttackDamage() const override {
        return 5 + rollDice(4);
    }
};

class Hobgoblin : public Monster {
public:
    Hobgoblin() : Monster("Hobgoblin", 50, 30) {}

    int rollAttackDamage() const override {
        return 9 + rollDice(5);
    }
};

class AdultRedDragon : public Monster {
public:
    AdultRedDragon()
        : Monster("Adult Red Dragon", 80, 100) {}

    int rollAttackDamage() const override {
        return 13 + rollDice(7);
    }

    void receiveDamage(int damage) override {
        Creature::receiveDamage(damage / 2);
    }
};

/*
Vereiste 10: Correct object-oriented programming
Dungeon bewaart verschillende monsters via unique_ptr.
De monsters worden automatisch opgeruimd wanneer
Dungeon vernietigd wordt. Kopiëren is uitgeschakeld.
*/
class Dungeon {
private:
    vector<unique_ptr<Monster>> monsters;

public:
    Dungeon() {
        monsters.push_back(make_unique<Kobold>());
        monsters.push_back(make_unique<Kobold>());
        monsters.push_back(make_unique<Hobgoblin>());
        monsters.push_back(make_unique<AdultRedDragon>());
    }

    Dungeon(const Dungeon&) = delete;
    Dungeon& operator=(const Dungeon&) = delete;

    int size() const {
        return static_cast<int>(monsters.size());
    }

    Monster& getMonster(int room) {
        return *monsters.at(room);
    }
};

/*
Vereiste 2: Useful and correct abstraction
performAttack() gebruikt alleen de functies van Creature.
De functie moet niet weten welk soort wezen aanvalt.

Vereiste 5: Useful and correct polymorphism
Door Creature-referenties te gebruiken, wordt automatisch
de juiste rollAttackDamage() en receiveDamage() uitgevoerd.
Een Kobold doet andere schade dan een Hobgoblin.
De draak gebruikt zijn eigen versie van receiveDamage().
*/

//functie performAttack() voert een aanval uit van de aanvaller op de verdediger.
void performAttack(Creature& attacker, Creature& defender) {
    int damage = attacker.rollAttackDamage();

    if (rollDice(20) == 20) {
        damage *= 2;
        cout << "Natural 20! Critical hit!\n";
    }

    int oldHp = defender.getHp();

    defender.receiveDamage(damage);

    int actualDamage = oldHp - defender.getHp();

    cout << attacker.getName() << " attacks "
         << defender.getName() << " for "
         << actualDamage << " damage.\n";

    cout << defender.getName() << " has "
         << defender.getHp() << " HP left.\n";
}

//drinkPotion() laat de avonturier een genezend drankje drinken.
bool drinkPotion(Adventurer& adventurer) {
    if (adventurer.getHp() == adventurer.getMaxHp()) {
        cout << "Your HP is already full.\n";
        return false;
    }

    if (!adventurer.getPouch().usePotion()) {
        cout << "You have no healing potions.\n";
        return false;
    }

    adventurer.heal(40);

    cout << "You drink a Potion of Healing.\n";
    cout << "Current HP: " << adventurer.getHp() << "\n";

    return true;
}

enum class EncounterResult {
    Victory,
    Defeat,
    Escaped
};

//fight() voert een gevecht uit tussen de avonturier en het monster.
EncounterResult fight(Adventurer& adventurer, Monster& monster) {
    cout << "\n=== " << adventurer.getName()
    << " VS " << monster.getName() << " ===\n";

    while (adventurer.isAlive() && monster.isAlive()) {
        cout << "\nYour HP: " << adventurer.getHp()
        << "/" << adventurer.getMaxHp();

        cout << " | Monster HP: " << monster.getHp();
        cout << " | Potions: " << adventurer.getPouch().getPotions();

        cout << "\n1) Attack\n";
        cout << "2) Drink potion\n";
        cout << "3) Try to escape\n";
        cout << "Choice: ";

        optional<int> choice = readChoice();

        if (!choice)
            return EncounterResult::Escaped;

        if (*choice == 1) {
            performAttack(adventurer, monster);
        }
        else if (*choice == 2) {
            if (!drinkPotion(adventurer))
                continue;
        }
        else if (*choice == 3) {
            int escapeRoll = rollDice(20);

            if (escapeRoll >= 8) {
                cout << "You escaped!\n";
                return EncounterResult::Escaped;
            }

            cout << "Escape failed!\n";
        }
        else {
            cout << "Invalid choice.\n";
            continue;
        }

        if (monster.isAlive())
            performAttack(monster, adventurer);
    }

    if (adventurer.isAlive())
        return EncounterResult::Victory;

    return EncounterResult::Defeat;
}

//buyWeapon() laat de avonturier een wapen kopen en uitrusten.
void buyWeapon(Adventurer& adventurer, const Weapon& selected) {
    int currentDamage = adventurer.getWeapon().getDamage();

    if (selected.getDamage() <= currentDamage) {
        cout << "Your current weapon is already as good or better.\n";
        return;
    }

    if (!adventurer.getPouch().spendGold(selected.getPrice())) {
        cout << "Not enough gold.\n";
        return;
    }

    adventurer.equipWeapon(selected);

    cout << "You equipped the " << selected.getName() << "!\n";
}

//visitMerchant() laat de avonturier een reizende handelaar bezoeken.
void visitMerchant(Adventurer& adventurer) {
    Weapon longsword("Longsword", 12, 40);
    Weapon flameTongue("Flame Tongue", 22, 90);

    while (true) {
        cout << "\n=== TRAVELLING MERCHANT ===\n";
        cout << "Gold: " << adventurer.getPouch().getGold() << " GP\n";
        cout << "Weapon: " << adventurer.getWeapon().getName() << "\n";

        cout << "1) Longsword (12 damage) - 40 GP\n";
        cout << "2) Flame Tongue (22 damage) - 90 GP\n";
        cout << "3) Potion of Healing - 15 GP\n";
        cout << "0) Leave\n";
        cout << "Choice: ";

        optional<int> choice = readChoice();

        if (!choice || *choice == 0)
            return;

        switch (*choice) {
        case 1:
            buyWeapon(adventurer, longsword);
            break;

        case 2:
            buyWeapon(adventurer, flameTongue);
            break;

        case 3:
            if (adventurer.getPouch().spendGold(15)) {
                adventurer.getPouch().addPotion();
                cout << "Potion purchased.\n";
            }
            else {
                cout << "Not enough gold.\n";
            }
            break;

        default:
            cout << "Invalid item.\n";
            break;
        }
    }
}

//showCharacterSheet() toont de karaktergegevens van de avonturier.
void showCharacterSheet(Adventurer& adventurer, int defeated, int total) {
    cout << "\n=== CHARACTER SHEET ===\n";
    cout << "Name: " << adventurer.getName() << "\n";
    cout << "HP: " << adventurer.getHp()
         << "/" << adventurer.getMaxHp() << "\n";
    cout << "Weapon: " << adventurer.getWeapon().getName() << "\n";
    cout << "Gold: " << adventurer.getPouch().getGold() << " GP\n";
    cout << "Potions: " << adventurer.getPouch().getPotions() << "\n";
    cout << "Monsters defeated: " << defeated << "/" << total << "\n";
}

//restAtTavern() laat de avonturier uitrusten in de herberg.
void restAtTavern(Adventurer& adventurer) {
    if (adventurer.getHp() == adventurer.getMaxHp()) {
        cout << "You are already fully rested.\n";
        return;
    }

    if (!adventurer.getPouch().spendGold(10)) {
        cout << "Not enough gold.\n";
        return;
    }

    adventurer.longRest();
    cout << "You have fully recovered.\n";
}

//main
int main() {

    /*
    Vereiste 1: UML diagram of the entire planned project
    Het UML-diagram toont Creature, Adventurer, Monster,
    Kobold, Hobgoblin, AdultRedDragon, Weapon,
    AdventurerPouch en Dungeon.
    Ook de overerving en compositie staan in het diagram.
    */

    cout << "============================\n";
    cout << "     DUNGEONS & DRAGONS\n";
    cout << "       DRAGON'S LAIR\n";
    cout << "============================\n";

    cout << "\nEnter your character's name: ";

    string characterName;
    getline(cin, characterName);

    //default naam
    if (characterName.empty())
        characterName = "Wanderer";

    Adventurer adventurer(characterName);
    Dungeon dungeon;

    int room = 0;

    cout << "\nWelcome, " << adventurer.getName() << "!\n";
    cout << "Defeat the monsters and slay the dragon.\n";

    //terwijl er nog monsters zijn en de avonturier leeft, ga door met het spel.
    while (room < dungeon.size() && adventurer.isAlive()) {
        Monster& monster = dungeon.getMonster(room);

        cout << "\n=== DUNGEON ENTRANCE ===\n";
        cout << "Next monster: " << monster.getName() << "\n";

        cout << "1) Enter dungeon\n";
        cout << "2) Visit merchant\n";
        cout << "3) Rest at tavern (10 GP)\n";
        cout << "4) Drink potion\n";
        cout << "5) Character sheet\n";
        cout << "0) Quit\n";
        cout << "Choice: ";

        optional<int> choice = readChoice();

        if (!choice || *choice == 0) {
            cout << "Adventure ended.\n";
            return 0;
        }

        //switch statement voor de keuzes van de speler in het dorp.
        switch (*choice) {
        case 1: {
            EncounterResult result = fight(adventurer, monster);

            if (result == EncounterResult::Victory) {
                int reward = monster.getGoldReward();

                adventurer.getPouch().addGold(reward);

                cout << "\nYou defeated the "
                     << monster.getName() << "!\n";

                cout << "You found " << reward << " GP.\n";

                room++;
            }
            else if (result == EncounterResult::Defeat) {
                cout << "You have fallen in battle.\n";
            }

            break;
        }

        case 2:
            visitMerchant(adventurer);
            break;

        case 3:
            restAtTavern(adventurer);
            break;

        case 4:
            drinkPotion(adventurer);
            break;

        case 5:
            showCharacterSheet(adventurer, room, dungeon.size());
            break;

        default:
            cout << "Invalid choice.\n";
            break;
        }
    }

    //einde van het spel, afhankelijk van of de avonturier leeft of niet.
    if (adventurer.isAlive()) {
        cout << "\n=== DRAGON SLAYER ===\n";
        cout << "You defeated the Adult Red Dragon!\n";
        cout << "The Forgotten Realms are safe again.\n";
    }
    else {
        cout << "\n=== GAME OVER ===\n";
        cout << "Your adventurer has fallen in battle.\n";
    }

    return 0;
}