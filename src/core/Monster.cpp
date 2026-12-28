#include "Monster.h"

namespace dragonlair {

Monster::Monster(const std::string& monsterName, int health, int reward, MonsterKind monsterKind)
    : Creature(monsterName, health), goldReward(reward), kind(monsterKind) {}

Kobold::Kobold() : Monster("Kobold", 30, 15, MonsterKind::Kobold) {}

int Kobold::rollAttackDamage(DiceRoller& dice) const {
    return 5 + dice.roll(4);
}

std::unique_ptr<Monster> Kobold::clone() const {
    return std::make_unique<Kobold>(*this);
}

Hobgoblin::Hobgoblin() : Monster("Hobgoblin", 50, 30, MonsterKind::Hobgoblin) {}

int Hobgoblin::rollAttackDamage(DiceRoller& dice) const {
    return 9 + dice.roll(5);
}

std::unique_ptr<Monster> Hobgoblin::clone() const {
    return std::make_unique<Hobgoblin>(*this);
}

AdultRedDragon::AdultRedDragon()
    : Monster("Adult Red Dragon", 80, 100, MonsterKind::AdultRedDragon) {}

int AdultRedDragon::rollAttackDamage(DiceRoller& dice) const {
    return 13 + dice.roll(7);
}

void AdultRedDragon::receiveDamage(int amount) {
    Creature::receiveDamage(amount / 2);
}

std::unique_ptr<Monster> AdultRedDragon::clone() const {
    return std::make_unique<AdultRedDragon>(*this);
}

} // namespace dragonlair
