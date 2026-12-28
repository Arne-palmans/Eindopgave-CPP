#ifndef DRAGONLAIR_GAMESNAPSHOT_H
#define DRAGONLAIR_GAMESNAPSHOT_H

#include <string>

namespace dragonlair {

// Alles wat nodig is om een spel later verder te spelen. Enkel gegevens, geen gedrag.
struct GameSnapshot {
    std::string heroName;
    std::string weaponName;
    int currentRoom = 0;
    int playerHp = 0;
    int monsterHp = 0;
    int gold = 0;
    int potions = 0;
};

} // namespace dragonlair

#endif // DRAGONLAIR_GAMESNAPSHOT_H
