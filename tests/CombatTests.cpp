#include <doctest/doctest.h>

#include <atomic>
#include <memory>

#include "BattleOracle.h"
#include "Combat.h"
#include "Dungeon.h"
#include "LoadedDice.h"

using namespace dragonlair;
using dragonlair::tests::LoadedDice;

TEST_CASE("HP blijft altijd tussen 0 en het maximum") {
    Adventurer hero("Arne");

    hero.heal(50);
    CHECK(hero.getHp() == 100);
    hero.receiveDamage(30);
    CHECK(hero.getHp() == 70);
    hero.receiveDamage(-10);
    hero.heal(-10);
    CHECK(hero.getHp() == 70);
    hero.receiveDamage(500);
    CHECK(hero.getHp() == 0);
    CHECK_FALSE(hero.isAlive());
}

TEST_CASE("Dezelfde aanval doet de draak half zoveel schade") {
    // Worpen: d4 = 1 (schade 4 + 5 + 1 = 10), d20 = 5 (geen kritieke treffer).
    LoadedDice dice({1, 5});
    const Adventurer hero("Arne");
    Kobold kobold;
    AdultRedDragon dragon;

    Creature& first = kobold;
    Creature& second = dragon;
    CHECK(Combat::performAttack(hero, first, dice).damage == 10);
    CHECK(Combat::performAttack(hero, second, dice).damage == 5);
}

TEST_CASE("Een natuurlijke 20 verdubbelt de schade") {
    LoadedDice dice({1, 20});
    const Adventurer hero("Arne");
    Hobgoblin hobgoblin;

    const AttackReport report = Combat::performAttack(hero, hobgoblin, dice);
    CHECK(report.critical);
    CHECK(report.damage == 20);
}

TEST_CASE("Een kopie van de kerker heeft eigen monsters van het juiste type") {
    Dungeon original;
    Dungeon copy(original);

    copy.getMonster(3).receiveDamage(20);
    CHECK(copy.getMonster(3).getHp() == 70);
    CHECK(original.getMonster(3).getHp() == 80);
    CHECK(copy.getMonster(3).getKind() == MonsterKind::AdultRedDragon);
    CHECK_THROWS_AS(original.getMonster(4), std::out_of_range);
}

TEST_CASE("De dobbelsteen blijft binnen zijn zijden") {
    DiceRoller dice(42);
    for (int i = 0; i < 1000; ++i) {
        const int value = dice.roll(4);
        CHECK(value >= 1);
        CHECK(value <= 4);
    }
    CHECK(dice.roll(0) == 0);
}

TEST_CASE("Het orakel geeft een sterkere held betere kansen en wijzigt het spel niet") {
    const std::atomic<bool> cancelled{false};
    const Dungeon dungeon;
    const BattleOracle oracle(2000);
    const Adventurer beginner("Arne");
    const Adventurer veteran("Arne", Weapon("Flame Tongue", 22, 90), AdventurerPouch(0, 9));

    const Prediction weak = oracle.predict(beginner, dungeon, 0, cancelled);
    const Prediction strong = oracle.predict(veteran, dungeon, 0, cancelled);

    CHECK(weak.nextFight >= 99);
    CHECK(strong.wholeLair > weak.wholeLair);
    CHECK(dungeon.getMonster(0).getHp() == 30);
    CHECK(beginner.getHp() == 100);
}
