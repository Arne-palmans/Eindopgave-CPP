#ifndef DRAGONLAIR_MERCHANT_H
#define DRAGONLAIR_MERCHANT_H

#include <cstdint>
#include <string>
#include <vector>

#include "Adventurer.h"
#include "Weapon.h"

namespace dragonlair {

enum class PurchaseResult : std::uint8_t {
    Bought,
    NotEnoughGold,
    NoUpgrade,
    PouchFull,
    UnknownItem
};

// De reizende handelaar: bewaart de voorraad en controleert of een aankoop mag.
class Merchant {
public:
    static constexpr int potionPrice = 15;

    Merchant();

    const std::vector<Weapon>& getStock() const { return stock; }

    // nullptr betekent: dit wapen verkoopt de handelaar niet.
    const Weapon* findWeapon(const std::string& weaponName) const;

    PurchaseResult buyWeapon(Adventurer& adventurer, const std::string& weaponName) const;
    PurchaseResult buyPotion(Adventurer& adventurer) const;

private:
    std::vector<Weapon> stock;
};

} // namespace dragonlair

#endif // DRAGONLAIR_MERCHANT_H
