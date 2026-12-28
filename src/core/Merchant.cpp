#include "Merchant.h"

#include <algorithm>

namespace dragonlair {

Merchant::Merchant() : stock{Weapon("Longsword", 12, 40), Weapon("Flame Tongue", 22, 90)} {}

const Weapon* Merchant::findWeapon(const std::string& weaponName) const {
    /*
    Vereiste 49: 49. useful usage of a lambda function
    std::find_if moet weten wanneer een wapen het juiste is. De lambda krijgt weaponName mee
    via [&weaponName] en vergelijkt die met elk wapen in de voorraad. Een aparte functie zou
    die naam niet kennen, want find_if geeft enkel het wapen zelf door.
    */
    const auto found = std::find_if(stock.begin(), stock.end(), [&weaponName](const Weapon& weapon) {
        return weapon.getName() == weaponName;
    });

    /*
    Vereiste 46: 46. useful usage of nullptr
    nullptr betekent "dit wapen bestaat niet". Een referentie kan niet leeg zijn. buyWeapon()
    en GameSession controleren hierop, zodat een verzonnen wapennaam in een save game een
    nette foutmelding geeft in plaats van een crash.
    */
    return found == stock.end() ? nullptr : &*found;
}

PurchaseResult Merchant::buyWeapon(Adventurer& adventurer, const std::string& weaponName) const {
    const Weapon* selected = findWeapon(weaponName);
    if (selected == nullptr)
        return PurchaseResult::UnknownItem;

    /*
    Vereiste 38: 38. at least 4 useful const references for variables (1/4)
    current verwijst naar het wapen in de hand van de held. Er wordt geen string gekopieerd en
    door const kan deze vergelijking het wapen niet per ongeluk wijzigen.
    */
    const Weapon& current = adventurer.getWeapon();
    if (selected->getDamage() <= current.getDamage())
        return PurchaseResult::NoUpgrade;

    if (!adventurer.getPouch().spendGold(selected->getPrice()))
        return PurchaseResult::NotEnoughGold;

    adventurer.equipWeapon(*selected);
    return PurchaseResult::Bought;
}

PurchaseResult Merchant::buyPotion(Adventurer& adventurer) const {
    AdventurerPouch& pouch = adventurer.getPouch();
    if (pouch.getPotions() >= AdventurerPouch::maxPotions)
        return PurchaseResult::PouchFull;

    if (!pouch.spendGold(potionPrice))
        return PurchaseResult::NotEnoughGold;

    pouch.addPotion();
    return PurchaseResult::Bought;
}

} // namespace dragonlair
