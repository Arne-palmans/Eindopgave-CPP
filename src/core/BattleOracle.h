#ifndef DRAGONLAIR_BATTLEORACLE_H
#define DRAGONLAIR_BATTLEORACLE_H

#include <atomic>

#include "Adventurer.h"
#include "Dungeon.h"

namespace dragonlair {

// Winstkansen in procent.
struct Prediction {
    int nextFight = 0;
    int wholeLair = 0;
};

/*
Vereiste 60: 60. a nice extra that you think that should deserve grading (stuff you put time in and is not rewarded by an item above)
Het orakel voorspelt je winstkans door duizenden volledige gevechten te simuleren met jouw
huidige HP, wapen en drankjes. Je ziet zo meteen of het slim is om eerst een zwaard te kopen
of te rusten. De simulatie gebruikt dezelfde Combat-klasse als het echte spel, dus de
voorspelling klopt altijd met de spelregels.
*/
class BattleOracle {
public:
    explicit BattleOracle(int simulationCount = 4000);

    // cancelled kan vanuit een andere thread op true gezet worden om vroeger te stoppen.
    Prediction predict(const Adventurer& adventurer, const Dungeon& dungeon, int room,
                       const std::atomic<bool>& cancelled) const;

private:
    struct Tally {
        int fightsWon = 0;
        int lairsCleared = 0;
    };

    int simulations;

    static Tally simulate(const Adventurer& adventurer, const Dungeon& dungeon, int room,
                          int runs, const std::atomic<bool>& cancelled);
    static bool winsFight(Adventurer& adventurer, Monster& monster, DiceRoller& dice);
};

} // namespace dragonlair

#endif // DRAGONLAIR_BATTLEORACLE_H
