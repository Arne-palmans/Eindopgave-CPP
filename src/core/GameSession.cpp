#include "GameSession.h"

#include <utility>

#include "MathUtils.h"
#include "SaveService.h"

namespace dragonlair {

GameSession::GameSession(const std::string& heroName, std::unique_ptr<DiceRoller> diceRoller)
    : adventurer(heroName), dice(std::move(diceRoller)) {
    log.push("Welcome, " + adventurer.getName() + "! Defeat the monsters and slay the dragon.");
}

GameSession::GameSession(const GameSnapshot& snapshot, std::unique_ptr<DiceRoller> diceRoller)
    : adventurer(restoreAdventurer(snapshot, merchant)), dice(std::move(diceRoller)) {
    if (snapshot.currentRoom < 0 || snapshot.currentRoom >= dungeon.size())
        throw SaveError("Save file: this room does not exist.");

    currentRoom = saturate<std::uint8_t>(snapshot.currentRoom);

    Monster& monster = currentMonster();
    if (snapshot.monsterHp < 1 || snapshot.monsterHp > monster.getMaxHp())
        throw SaveError("Save file: the monster's HP is not possible.");

    monster.setHp(snapshot.monsterHp);
    log.push("Welcome back, " + adventurer.getName() + "!");
}

Adventurer GameSession::restoreAdventurer(const GameSnapshot& snapshot, const Merchant& merchant) {
    if (snapshot.playerHp < 1 || snapshot.playerHp > Adventurer::startHealth)
        throw SaveError("Save file: the hero's HP is not possible.");
    if (snapshot.gold < 0 || snapshot.gold > AdventurerPouch::maxGold)
        throw SaveError("Save file: the amount of gold is not possible.");
    if (snapshot.potions < 0 || snapshot.potions > AdventurerPouch::maxPotions)
        throw SaveError("Save file: the number of potions is not possible.");

    Weapon weapon;
    if (snapshot.weaponName != weapon.getName()) {
        const Weapon* bought = merchant.findWeapon(snapshot.weaponName);
        if (bought == nullptr)
            throw SaveError("Save file: unknown weapon '" + snapshot.weaponName + "'.");
        weapon = *bought;
    }

    Adventurer hero(snapshot.heroName, weapon, AdventurerPouch(snapshot.gold, snapshot.potions));
    hero.setHp(snapshot.playerHp);
    return hero;
}

void GameSession::enterDungeon() {
    if (phase != GamePhase::Town)
        return;

    phase = GamePhase::Combat;
    log.push("You enter the lair. " + currentMonster().getName() + " blocks your path!");
}

void GameSession::rest() {
    if (phase != GamePhase::Town)
        return;

    if (adventurer.getHp() == adventurer.getMaxHp()) {
        log.push("You are already fully rested.");
    } else if (!adventurer.getPouch().spendGold(restPrice)) {
        log.push("Not enough gold to rest at the tavern.");
    } else {
        adventurer.longRest();
        log.push("You rest at the tavern and fully recover.");
    }
}

PurchaseResult GameSession::buyWeapon(const std::string& weaponName) {
    if (phase != GamePhase::Town)
        return PurchaseResult::UnknownItem;

    const PurchaseResult result = merchant.buyWeapon(adventurer, weaponName);
    logPurchase(result, weaponName);
    return result;
}

PurchaseResult GameSession::buyPotion() {
    if (phase != GamePhase::Town)
        return PurchaseResult::UnknownItem;

    const PurchaseResult result = merchant.buyPotion(adventurer);
    logPurchase(result, "Potion of Healing");
    return result;
}

CombatRound GameSession::attack() {
    CombatRound round;
    if (phase != GamePhase::Combat)
        return round;

    Monster& monster = currentMonster();
    round.heroAttack = Combat::performAttack(adventurer, monster, *dice);
    logAttack(adventurer, monster, *round.heroAttack);

    if (monster.isAlive())
        letMonsterStrike(round);
    else
        finishFight();

    return round;
}

CombatRound GameSession::drinkPotion() {
    CombatRound round;
    if (phase != GamePhase::Town && phase != GamePhase::Combat)
        return round;

    if (adventurer.getHp() == adventurer.getMaxHp()) {
        log.push("Your HP is already full.");
        return round;
    }

    if (!adventurer.getPouch().usePotion()) {
        log.push("You have no healing potions.");
        return round;
    }

    const int oldHp = adventurer.getHp();
    adventurer.heal(potionHealing);
    log.push("You drink a Potion of Healing and recover " +
             std::to_string(adventurer.getHp() - oldHp) + " HP.");

    // In een gevecht kost drinken je beurt.
    if (phase == GamePhase::Combat)
        letMonsterStrike(round);

    return round;
}

CombatRound GameSession::escape() {
    CombatRound round;
    if (phase != GamePhase::Combat)
        return round;

    if (dice->roll() >= escapeThreshold) {
        phase = GamePhase::Town;
        log.push("You escaped!");
    } else {
        log.push("Escape failed!");
        letMonsterStrike(round);
    }

    return round;
}

GameSnapshot GameSession::createSnapshot() const {
    if (phase != GamePhase::Town)
        throw SaveError("You can only save outside the lair.");

    /*
    Vereiste 38: 38. at least 4 useful const references for variables (2/4)
    pouch verwijst naar de echte buidel, zodat goud en drankjes hieronder zonder kopie gelezen
    worden. const past bij deze functie: opslaan mag nooit goud uitgeven.
    */
    const AdventurerPouch& pouch = adventurer.getPouch();

    /*
    Vereiste 38: 38. at least 4 useful const references for variables (3/4)
    monster kan hier geen kopie zijn, want Monster is abstract. De const referentie leest de
    resterende HP van een monster waarvan je eerder bent weggevlucht.
    */
    const Monster& monster = dungeon.getMonster(currentRoom);

    GameSnapshot snapshot;
    snapshot.heroName = adventurer.getName();
    snapshot.weaponName = adventurer.getWeapon().getName();
    snapshot.currentRoom = currentRoom;
    snapshot.playerHp = adventurer.getHp();
    snapshot.monsterHp = monster.getHp();
    snapshot.gold = pouch.getGold();
    snapshot.potions = pouch.getPotions();
    return snapshot;
}

const Monster* GameSession::getCurrentMonster() const {
    return currentRoom < dungeon.size() ? &dungeon.getMonster(currentRoom) : nullptr;
}

void GameSession::letMonsterStrike(CombatRound& round) {
    const Monster& monster = currentMonster();
    round.monsterAttack = Combat::performAttack(monster, adventurer, *dice);
    logAttack(monster, adventurer, *round.monsterAttack);

    if (!adventurer.isAlive()) {
        phase = GamePhase::Defeat;
        log.push("You have fallen in battle.");
    }
}

void GameSession::finishFight() {
    const Monster& monster = currentMonster();
    adventurer.getPouch().addGold(monster.getGoldReward());
    log.push("You defeated the " + monster.getName() + " and found " +
             std::to_string(monster.getGoldReward()) + " GP.");

    ++currentRoom;
    phase = currentRoom < dungeon.size() ? GamePhase::Town : GamePhase::Victory;

    if (phase == GamePhase::Victory)
        log.push("The Forgotten Realms are safe again.");
}

/*
Vereiste 44: 44. useful string class usage (c++ functionality)
std::string bouwt hier een zin van wisselende lengte met +, += en std::to_string(). Het
geheugen groeit vanzelf mee, ook als de speler een heel lange naam koos. Met een char-array
zou je zelf de lengte moeten berekenen en kan je buiten de array schrijven.
*/
void GameSession::logAttack(const Creature& attacker, const Creature& defender,
                            const AttackReport& report) {
    std::string message = report.critical ? "Natural 20! " : "";
    message += attacker.getName() + " hits " + defender.getName() + " for " +
               std::to_string(report.damage) + " damage (" + std::to_string(defender.getHp()) +
               " HP left).";
    log.push(message);
}

void GameSession::logPurchase(PurchaseResult result, const std::string& item) {
    switch (result) {
    case PurchaseResult::Bought:
        log.push("You bought: " + item + ".");
        break;
    case PurchaseResult::NotEnoughGold:
        log.push("Not enough gold for " + item + ".");
        break;
    case PurchaseResult::NoUpgrade:
        log.push("Your current weapon is already as good or better.");
        break;
    case PurchaseResult::PouchFull:
        log.push("Your pouch is full of potions.");
        break;
    case PurchaseResult::UnknownItem:
        log.push("The merchant does not sell that.");
        break;
    }
}

} // namespace dragonlair
