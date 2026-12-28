#ifndef DRAGONLAIR_WEAPON_H
#define DRAGONLAIR_WEAPON_H

#include <cstdint>
#include <ostream>
#include <string>

namespace dragonlair {

class Weapon {
public:
    /*
    Vereiste 21: 21. at least 2 default constructors
    Weapon() maakt het startwapen (Rusty Shortsword, 5 schade), zodat een nieuwe Adventurer
    meteen gewapend is. DiceRoller() start met een willekeurige seed en Dungeon() vult de
    vier kamers. Alle drie worden gebruikt bij het begin van een nieuw spel.
    */
    Weapon();

    /*
    Vereiste 22: 22. at least 2 parameterized constructors
    Merchant maakt hiermee zijn voorraad, bv. Weapon("Longsword", 12, 40). Ook
    Monster(name, health, reward, kind) en SaveService(filePath) hebben parameters, omdat
    die objecten zonder deze gegevens geen betekenis hebben.
    */
    Weapon(const std::string& weaponName, int weaponDamage, int weaponPrice = 0);

    const std::string& getName() const { return name; }
    int getDamage() const { return damage; }
    int getPrice() const { return price; }

    /*
    Vereiste 35: 35. useful friend function or class
    Bij "output << weapon" staat de ostream links, dus operator<< kan geen memberfunctie van
    Weapon zijn. Als friend mag deze losse functie toch de private name, damage en price
    lezen. ConsoleGame toont hiermee elk wapen in de winkel met één regel code.
    */
    friend std::ostream& operator<<(std::ostream& output, const Weapon& weapon);

private:
    std::string name;

    /*
    Vereiste 37: 37. 2 useful unsigned chars or other better usage of memory efficient type
    Wapenschade gaat van 0 tot 255 en is nooit negatief: een std::uint8_t (unsigned char,
    1 byte) volstaat in plaats van een int van 4 bytes. Hetzelfde geldt voor "potions" in
    AdventurerPouch (maximaal 9). Ook GamePhase, MonsterKind en PurchaseResult zijn enums
    van 1 byte.
    */
    std::uint8_t damage;
    int price;
};

} // namespace dragonlair

#endif // DRAGONLAIR_WEAPON_H
