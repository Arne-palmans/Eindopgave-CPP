#ifndef DRAGONLAIR_MONSTER_H
#define DRAGONLAIR_MONSTER_H

#include <cstdint>
#include <memory>
#include <string>

#include "Creature.h"

namespace dragonlair {

// Zegt de interface welk 3D-model of welke tekst bij het monster hoort.
enum class MonsterKind : std::uint8_t { Kobold, Hobgoblin, AdultRedDragon };

// Abstracte tussenklasse: alles wat monsters gemeen hebben en de speler niet.
class Monster : public Creature {
public:
    int getGoldReward() const { return goldReward; }
    MonsterKind getKind() const { return kind; }

    // Maakt een kopie van het echte type, ook als je enkel een Monster& hebt.
    virtual std::unique_ptr<Monster> clone() const = 0;

protected:
    Monster(const std::string& monsterName, int health, int reward, MonsterKind monsterKind);

    Monster(const Monster&) = default;
    Monster& operator=(const Monster&) = default;

private:
    int goldReward;
    MonsterKind kind;
};

class Kobold : public Monster {
public:
    Kobold();
    int rollAttackDamage(DiceRoller& dice) const override;
    std::unique_ptr<Monster> clone() const override;
};

class Hobgoblin : public Monster {
public:
    Hobgoblin();
    int rollAttackDamage(DiceRoller& dice) const override;
    std::unique_ptr<Monster> clone() const override;
};

class AdultRedDragon : public Monster {
public:
    AdultRedDragon();
    int rollAttackDamage(DiceRoller& dice) const override;

    // Drakenschubben halveren elke treffer.
    void receiveDamage(int amount) override;
    std::unique_ptr<Monster> clone() const override;
};

} // namespace dragonlair

#endif // DRAGONLAIR_MONSTER_H
