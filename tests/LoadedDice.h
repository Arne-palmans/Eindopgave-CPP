#ifndef DRAGONLAIR_LOADEDDICE_H
#define DRAGONLAIR_LOADEDDICE_H

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

#include "DiceRoller.h"

namespace dragonlair::tests {

// Dobbelsteen met vooraf gekozen worpen, zodat elke test altijd hetzelfde verloopt.
class LoadedDice : public DiceRoller {
public:
    explicit LoadedDice(std::vector<int> plannedRolls)
        : DiceRoller(0), rolls(std::move(plannedRolls)) {}

    int roll(int) override {
        if (rolls.empty())
            throw std::logic_error("LoadedDice heeft geen worpen gekregen");

        // Na de laatste worp begint de reeks opnieuw.
        return rolls[next++ % rolls.size()];
    }

private:
    std::vector<int> rolls;
    std::size_t next = 0;
};

} // namespace dragonlair::tests

#endif // DRAGONLAIR_LOADEDDICE_H
