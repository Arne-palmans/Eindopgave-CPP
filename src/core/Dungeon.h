#ifndef DRAGONLAIR_DUNGEON_H
#define DRAGONLAIR_DUNGEON_H

#include <memory>
#include <vector>

#include "Monster.h"

namespace dragonlair {

// Bewaart de monsters in de volgorde waarin de speler ze tegenkomt.
class Dungeon {
public:
    Dungeon();

    /*
    Vereiste 23: 23. at least 2 copy constructors (2/2)
    Een unique_ptr kan niet gekopieerd worden, dus zonder deze copy constructor compileert
    "Dungeon copy(dungeon)" niet. Ze maakt van elk monster een eigen kopie met clone().
    BattleOracle geeft zo elke gesimuleerde tocht een eigen kerker: de monsters verliezen
    daar HP zonder dat het echte spel verandert.
    */
    Dungeon(const Dungeon& other);
    Dungeon& operator=(const Dungeon& other);
    Dungeon(Dungeon&&) = default;
    Dungeon& operator=(Dungeon&&) = default;
    ~Dungeon() = default;

    int size() const { return static_cast<int>(monsters.size()); }

    // Gooit std::out_of_range als de kamer niet bestaat.
    Monster& getMonster(int room);
    const Monster& getMonster(int room) const;

private:
    /*
    Vereiste 45: 45. useful container class
    Een std::vector bewaart de monsters in volgorde. De kamer waar de speler is, is meteen
    de index, size() zegt wanneer het spel gewonnen is, en een extra monster toevoegen is
    één push_back in de constructor.

    Vereiste 40: 40. 2 useful and correct smart pointers (1/2)
    std::unique_ptr<Monster>: in de vector zitten verschillende afgeleide types, dus moeten
    het pointers zijn (een vector<Monster> kan niet, Monster is abstract). Dungeon is de
    enige eigenaar en de monsters worden vanzelf verwijderd als de kerker verdwijnt.
    */
    std::vector<std::unique_ptr<Monster>> monsters;
};

} // namespace dragonlair

#endif // DRAGONLAIR_DUNGEON_H
