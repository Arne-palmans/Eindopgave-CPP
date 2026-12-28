#include "Adventurer.h"

namespace dragonlair {

Adventurer::Adventurer(const std::string& heroName)
    : Adventurer(heroName, Weapon(), AdventurerPouch()) {}

Adventurer::Adventurer(const std::string& heroName, const Weapon& startWeapon,
                       const AdventurerPouch& startPouch)
    : Creature(heroName.empty() ? "Wanderer" : heroName, startHealth),
      weapon(startWeapon),
      pouch(startPouch) {}

int Adventurer::rollAttackDamage(DiceRoller& dice) const {
    constexpr int strengthBonus = 4;
    return strengthBonus + weapon.getDamage() + dice.roll(4);
}

} // namespace dragonlair
