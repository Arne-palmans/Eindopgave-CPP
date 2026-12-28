#include "DiceRoller.h"

namespace dragonlair {

DiceRoller::DiceRoller() : DiceRoller(std::random_device{}()) {}

DiceRoller::DiceRoller(unsigned int seed) : generator(seed) {}

int DiceRoller::roll(int sides) {
    if (sides <= 0)
        return 0;

    std::uniform_int_distribution<int> distribution(1, sides);
    return distribution(generator);
}

} // namespace dragonlair
