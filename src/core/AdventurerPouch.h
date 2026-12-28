#ifndef DRAGONLAIR_ADVENTURERPOUCH_H
#define DRAGONLAIR_ADVENTURERPOUCH_H

#include <cstdint>

namespace dragonlair {

// De buidel van de avonturier: goud en genezende drankjes.
class AdventurerPouch {
public:
    static constexpr int maxPotions = 9;
    static constexpr int maxGold = 9999;

    AdventurerPouch() = default;
    AdventurerPouch(int startGold, int startPotions);

    int getGold() const { return gold; }
    int getPotions() const { return potions; }

    void addGold(int amount);
    bool spendGold(int amount);

    // Geeft false terug als de buidel vol is.
    bool addPotion();
    bool usePotion();

private:
    int gold = 20;
    std::uint8_t potions = 1;
};

} // namespace dragonlair

#endif // DRAGONLAIR_ADVENTURERPOUCH_H
