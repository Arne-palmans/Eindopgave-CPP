#include "Creature.h"

#include <algorithm>

namespace dragonlair {

/*
Vereiste 25: 25. member initialization in constructors (the stuff behind a colon)
name, maxHp en hp krijgen hun waarde achter de dubbele punt, dus meteen bij het aanmaken.
Zo wordt name niet eerst leeg gemaakt en daarna nog eens overschreven. Bij Adventurer en
Monster is het zelfs verplicht: Creature heeft geen default constructor, dus de basisklasse
kan alleen achter de dubbele punt haar naam en HP krijgen.
*/
Creature::Creature(const std::string& creatureName, int health)
    : name(creatureName), maxHp(std::max(1, health)), hp(maxHp) {}

void Creature::receiveDamage(int amount) {
    if (amount > 0)
        setHp(hp - amount);
}

/*
Vereiste 29: 29. useful member function
heal() geneest het wezen waarop ze wordt opgeroepen en houdt HP onder het maximum. Een
drankje van 40 HP bij 85/100 geeft dus 100 en geen 125. Een negatieve waarde wordt genegeerd,
zodat genezen nooit per ongeluk schade doet.
*/
void Creature::heal(int amount) {
    if (amount > 0)
        setHp(hp + amount);
}

void Creature::longRest() {
    hp = maxHp;
}

void Creature::setHp(int newHp) {
    hp = std::clamp(newHp, 0, maxHp);
}

} // namespace dragonlair
