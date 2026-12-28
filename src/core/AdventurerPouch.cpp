#include "AdventurerPouch.h"

#include <algorithm>

namespace dragonlair {

AdventurerPouch::AdventurerPouch(int startGold, int startPotions)
    : gold(std::clamp(startGold, 0, maxGold)),
      potions(static_cast<std::uint8_t>(std::clamp(startPotions, 0, maxPotions))) {}

void AdventurerPouch::addGold(int amount) {
    if (amount > 0)
        gold += std::min(amount, maxGold - gold);
}

bool AdventurerPouch::spendGold(int amount) {
    if (amount < 0 || amount > gold)
        return false;

    gold -= amount;
    return true;
}

bool AdventurerPouch::addPotion() {
    if (potions >= maxPotions)
        return false;

    ++potions;
    return true;
}

bool AdventurerPouch::usePotion() {
    if (potions == 0)
        return false;

    --potions;
    return true;
}

} // namespace dragonlair
