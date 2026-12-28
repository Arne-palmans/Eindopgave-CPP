#ifndef DRAGONLAIR_ADVENTURER_H
#define DRAGONLAIR_ADVENTURER_H

#include <string>

#include "AdventurerPouch.h"
#include "Creature.h"
#include "Weapon.h"

namespace dragonlair {

/*
Vereiste 4: 4. useful and correct inheritance (explain why)
Een avonturier IS een wezen, daarom erft Adventurer van Creature. Hij krijgt zo naam, HP,
schade en genezing cadeau en voegt enkel toe wat uniek is voor de speler: een wapen en een
buidel. Doordat Monster ook van Creature erft, kan Combat beide op dezelfde manier laten
vechten.
*/
class Adventurer : public Creature {
public:
    static constexpr int startHealth = 100;

    explicit Adventurer(const std::string& heroName);

    // Wordt gebruikt om een held uit een save game terug op te bouwen.
    Adventurer(const std::string& heroName, const Weapon& startWeapon,
               const AdventurerPouch& startPouch);

    int rollAttackDamage(DiceRoller& dice) const override;

    void equipWeapon(const Weapon& newWeapon) { weapon = newWeapon; }
    const Weapon& getWeapon() const { return weapon; }

    AdventurerPouch& getPouch() { return pouch; }
    const AdventurerPouch& getPouch() const { return pouch; }

private:
    /*
    Vereiste 6: 6. useful and correct object composition (explain why)
    Een avonturier HEEFT een wapen en HEEFT een buidel; hij is er zelf geen. Weapon en
    AdventurerPouch zijn daarom members en geen basisklassen. Ze worden samen met de held
    gemaakt, gekopieerd en opgeruimd. Een wapen wisselen is gewoon deze member vervangen.
    */
    Weapon weapon;
    AdventurerPouch pouch;
};

} // namespace dragonlair

#endif // DRAGONLAIR_ADVENTURER_H
