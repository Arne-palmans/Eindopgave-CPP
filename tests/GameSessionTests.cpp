#include <doctest/doctest.h>

#include <memory>
#include <vector>

#include "GameSession.h"
#include "LoadedDice.h"
#include "SaveService.h"

using namespace dragonlair;
using dragonlair::tests::LoadedDice;

namespace {

std::unique_ptr<DiceRoller> loaded(const std::vector<int>& rolls) {
    return std::make_unique<LoadedDice>(rolls);
}

GameSnapshot validSnapshot() {
    GameSnapshot snapshot;
    snapshot.heroName = "Arne";
    snapshot.weaponName = "Longsword";
    snapshot.currentRoom = 2;
    snapshot.playerHp = 55;
    snapshot.monsterHp = 20;
    snapshot.gold = 100;
    snapshot.potions = 3;
    return snapshot;
}

} // namespace

TEST_CASE("Een gewonnen gevecht geeft goud en opent de volgende kamer") {
    GameSession session("Arne", loaded({1, 5}));
    session.enterDungeon();
    session.attack();
    session.attack();
    const CombatRound last = session.attack();

    CHECK_FALSE(last.monsterAttack.has_value());
    CHECK(session.getPhase() == GamePhase::Town);
    CHECK(session.getCurrentRoom() == 1);
    CHECK(session.getAdventurer().getPouch().getGold() == 35);
    CHECK(session.getAdventurer().getHp() == 88);
}

TEST_CASE("Ontsnappen lukt vanaf 8 en een beschadigd monster blijft beschadigd") {
    // Aanval held (1, 5), aanval monster (1, 5), ontsnappen (7) mislukt, monster (1, 5), 8 lukt.
    GameSession session("Arne", loaded({1, 5, 1, 5, 7, 1, 5, 8}));
    session.enterDungeon();
    session.attack();

    CHECK(session.escape().monsterAttack.has_value());
    CHECK(session.getPhase() == GamePhase::Combat);
    CHECK_FALSE(session.escape().monsterAttack.has_value());
    CHECK(session.getPhase() == GamePhase::Town);
    CHECK(session.getCurrentMonster()->getHp() == 20);
}

TEST_CASE("De held kan sterven en daarna gebeurt er niets meer") {
    // Ontsnappen mislukt telkens; de Kobold doet 6 schade per beurt.
    GameSession session("Arne", loaded({1}));
    session.enterDungeon();
    for (int i = 0; i < 17; ++i)
        session.escape();

    CHECK(session.getPhase() == GamePhase::Defeat);
    CHECK_FALSE(session.attack().heroAttack.has_value());
    CHECK_THROWS_AS(session.createSnapshot(), SaveError);
}

TEST_CASE("Een drankje bij volle HP wordt niet verspild") {
    GameSession session("Arne", loaded({1}));
    session.drinkPotion();
    CHECK(session.getAdventurer().getPouch().getPotions() == 1);
}

TEST_CASE("De handelaar controleert goud, verbetering en voorraad") {
    GameSession session(validSnapshot(), loaded({1}));

    CHECK(session.buyWeapon("Longsword") == PurchaseResult::NoUpgrade);
    CHECK(session.buyWeapon("Lightsaber") == PurchaseResult::UnknownItem);
    CHECK(session.buyWeapon("Flame Tongue") == PurchaseResult::Bought);
    CHECK(session.getAdventurer().getWeapon().getDamage() == 22);
    CHECK(session.buyPotion() == PurchaseResult::NotEnoughGold);
    CHECK(session.getAdventurer().getPouch().getGold() == 10);

    session.rest();
    CHECK(session.getAdventurer().getHp() == 100);
    CHECK(session.getAdventurer().getPouch().getGold() == 0);
}

TEST_CASE("Een volle buidel kost geen goud") {
    GameSnapshot snapshot = validSnapshot();
    snapshot.potions = AdventurerPouch::maxPotions;
    GameSession session(snapshot, loaded({1}));

    CHECK(session.buyPotion() == PurchaseResult::PouchFull);
    CHECK(session.getAdventurer().getPouch().getGold() == 100);
}

TEST_CASE("Winkelen en opslaan kan niet tijdens een gevecht") {
    GameSession session(validSnapshot(), loaded({1}));
    session.enterDungeon();

    CHECK(session.buyWeapon("Flame Tongue") != PurchaseResult::Bought);
    CHECK_THROWS_AS(session.createSnapshot(), SaveError);
}

TEST_CASE("Een spel uit een onmogelijke snapshot wordt geweigerd") {
    GameSnapshot snapshot = validSnapshot();

    SUBCASE("kamer") { snapshot.currentRoom = 4; }
    SUBCASE("dode held") { snapshot.playerHp = 0; }
    SUBCASE("te veel HP") { snapshot.playerHp = 101; }
    SUBCASE("monster") { snapshot.monsterHp = 51; }
    SUBCASE("goud") { snapshot.gold = -1; }
    SUBCASE("drankjes") { snapshot.potions = 10; }
    SUBCASE("wapen") { snapshot.weaponName = "Lightsaber"; }

    CHECK_THROWS_AS(GameSession{snapshot}, SaveError);
}
