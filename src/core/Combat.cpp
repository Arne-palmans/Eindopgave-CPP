#include "Combat.h"

namespace dragonlair {

/*
Vereiste 5: 5. useful and correct polymorphism (explain why)
Deze ene functie regelt speler tegen monster én monster tegen speler. Via de Creature-
referenties kiest C++ tijdens het spelen de juiste rollAttackDamage() en receiveDamage().
Zonder polymorfisme was hier een if/else nodig voor elk soort monster.

Vereiste 27: 27. useful proven (dynamic) polymorphism
Bewijs: attacker en defender zijn altijd Creature&, maar het resultaat hangt af van het echte
object. De test "Dezelfde aanval doet de draak half zoveel schade" in tests/CombatTests.cpp
voert exact dezelfde aanval van 10 uit: de Kobold verliest 10 HP, de draak maar 5.
*/
AttackReport Combat::performAttack(const Creature& attacker, Creature& defender,
                                   DiceRoller& dice) {
    int damage = attacker.rollAttackDamage(dice);

    AttackReport report;
    report.critical = dice.roll() == criticalRoll;
    if (report.critical)
        damage *= 2;

    const int oldHp = defender.getHp();
    defender.receiveDamage(damage);
    report.damage = oldHp - defender.getHp();
    return report;
}

} // namespace dragonlair
