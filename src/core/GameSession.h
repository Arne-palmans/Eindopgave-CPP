#ifndef DRAGONLAIR_GAMESESSION_H
#define DRAGONLAIR_GAMESESSION_H

/*
Vereiste 15: 15. separate header files
Elke klasse heeft een eigen .h met de declaratie en een .cpp met de uitwerking. GameWindow en
ConsoleGame gebruiken enkel deze header en zien zo wat een spel kan, niet hoe het werkt. Wijzigt
GameSession.cpp, dan moet alleen dat ene bestand opnieuw gecompileerd worden. Uitzonderingen:
RingBuffer en saturate() zijn templates en moeten volledig in een header staan.

Vereiste 14: 14. maintainability by clean uniform code style and good function naming and/or comments everywhere
Klassen beginnen met een hoofdletter (GameSession), functies zijn werkwoorden (enterDungeon,
drinkPotion) en spelregels hebben een naam (escapeThreshold in plaats van het getal 8). Mappen
scheiden spelregels (core), console en gui: een regel aanpassen gebeurt op één plaats en werkt
meteen in beide versies.
*/

#include <cstdint>
#include <memory>
#include <optional>
#include <string>

#include "Adventurer.h"
#include "Combat.h"
#include "DiceRoller.h"
#include "Dungeon.h"
#include "GameSnapshot.h"
#include "Merchant.h"
#include "RingBuffer.h"

/*
Vereiste 36: 36. everything in one or more self-made useful namespace(s)
Alle spelcode zit in namespace dragonlair en de Qt-klassen in dragonlair::gui. Zo botsen onze
namen niet met andere bibliotheken en zie je meteen of een klasse spelregels of interface is.
Enkel main() staat erbuiten, omdat C++ dat verplicht.
*/
namespace dragonlair {

enum class GamePhase : std::uint8_t { Town, Combat, Victory, Defeat };

// Wat er in één beurt gebeurde. Leeg betekent dat die partij niet heeft aangevallen.
struct CombatRound {
    std::optional<AttackReport> heroAttack;
    std::optional<AttackReport> monsterAttack;
};

// Eén spel van begin tot einde. Bevat de spelregels en geen enkele vorm van in- of uitvoer.
class GameSession {
public:
    static constexpr int restPrice = 10;
    static constexpr int potionHealing = 40;
    static constexpr int escapeThreshold = 8;

    explicit GameSession(const std::string& heroName,
                         std::unique_ptr<DiceRoller> diceRoller = std::make_unique<DiceRoller>());

    // Gooit SaveError als de snapshot niet volgens de spelregels kan.
    explicit GameSession(const GameSnapshot& snapshot,
                         std::unique_ptr<DiceRoller> diceRoller = std::make_unique<DiceRoller>());

    // Acties in het dorp.
    void enterDungeon();
    void rest();
    PurchaseResult buyWeapon(const std::string& weaponName);
    PurchaseResult buyPotion();

    // Acties in een gevecht. Een drankje mag ook in het dorp.
    CombatRound attack();
    CombatRound drinkPotion();
    CombatRound escape();

    // Opslaan kan enkel in het dorp, anders volgt een SaveError.
    GameSnapshot createSnapshot() const;

    GamePhase getPhase() const { return phase; }
    int getCurrentRoom() const { return currentRoom; }
    const Adventurer& getAdventurer() const { return adventurer; }
    const Dungeon& getDungeon() const { return dungeon; }
    const Merchant& getMerchant() const { return merchant; }
    const RingBuffer<std::string>& getLog() const { return log; }

    // Het monster van de huidige kamer, of nullptr als alle monsters verslagen zijn.
    const Monster* getCurrentMonster() const;

private:
    // merchant staat eerst: bij het laden zoekt restoreAdventurer() er het wapen in op, en
    // members worden gemaakt in de volgorde waarin ze hier staan.
    Merchant merchant;
    Adventurer adventurer;
    Dungeon dungeon;

    /*
    Vereiste 40: 40. 2 useful and correct smart pointers (2/2)
    std::unique_ptr<DiceRoller>: het echte spel geeft een gewone DiceRoller mee, de unit tests
    een LoadedDice met vaste worpen. Dat kan enkel via een pointer naar de basisklasse. De
    sessie is de enige eigenaar en ruimt de dobbelsteen automatisch op.
    */
    std::unique_ptr<DiceRoller> dice;
    RingBuffer<std::string> log;
    std::uint8_t currentRoom = 0;
    GamePhase phase = GamePhase::Town;

    static Adventurer restoreAdventurer(const GameSnapshot& snapshot, const Merchant& merchant);

    Monster& currentMonster() { return dungeon.getMonster(currentRoom); }
    void letMonsterStrike(CombatRound& round);
    void finishFight();
    void logAttack(const Creature& attacker, const Creature& defender, const AttackReport& report);
    void logPurchase(PurchaseResult result, const std::string& item);
};

} // namespace dragonlair

#endif // DRAGONLAIR_GAMESESSION_H
