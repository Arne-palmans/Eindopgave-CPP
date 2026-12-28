#include "Weapon.h"

#include <algorithm>

#include "MathUtils.h"

namespace dragonlair {

Weapon::Weapon() : Weapon("Rusty Shortsword", 5) {}

Weapon::Weapon(const std::string& weaponName, int weaponDamage, int weaponPrice)
    : name(weaponName),
      damage(saturate<std::uint8_t>(weaponDamage)),
      price(std::max(0, weaponPrice)) {}

std::ostream& operator<<(std::ostream& output, const Weapon& weapon) {
    // Een uint8_t wordt anders als letter afgedrukt, vandaar de cast naar int.
    return output << weapon.name << " (" << static_cast<int>(weapon.damage) << " damage) - "
                  << weapon.price << " GP";
}

} // namespace dragonlair
