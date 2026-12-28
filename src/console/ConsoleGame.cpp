#include "ConsoleGame.h"

#include <algorithm>
#include <atomic>
#include <limits>
#include <string>
#include <vector>

#include "BattleOracle.h"

namespace dragonlair {

ConsoleGame::ConsoleGame(std::istream& inputStream, std::ostream& outputStream,
                         const std::filesystem::path& savePath)
    : input(inputStream), output(outputStream), saveService(savePath) {}

void ConsoleGame::run() {
    showTitle();
    createSession();

    while (running) {
        showNewMessages();

        switch (session->getPhase()) {
        case GamePhase::Town:
            showTownMenu();
            break;
        case GamePhase::Combat:
            showCombatMenu();
            break;
        case GamePhase::Victory:
        case GamePhase::Defeat:
            showEnding();
            running = false;
            break;
        }
    }
}

std::optional<int> ConsoleGame::readChoice() {
    output << "Choice: ";

    int choice = 0;
    while (!(input >> choice)) {
        if (input.eof())
            return std::nullopt;

        input.clear();
        input.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        output << "Enter a valid number: ";
    }

    input.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return choice;
}

void ConsoleGame::showTitle() {
    output << "============================\n"
           << "     DUNGEONS & DRAGONS\n"
           << "       DRAGON'S LAIR\n"
           << "============================\n";
}

void ConsoleGame::createSession() {
    if (saveService.hasSave()) {
        output << "\n1) New adventure\n2) Continue saved adventure\n";
        const std::optional<int> choice = readChoice();
        if (choice == 2 && loadGame())
            return;
    }

    output << "\nEnter your character's name: ";
    std::string name;
    std::getline(input, name);
    session = std::make_unique<GameSession>(name);
}

void ConsoleGame::showTownMenu() {
    output << "\n=== DUNGEON ENTRANCE ===\n"
           << "Next monster: " << session->getCurrentMonster()->getName() << "\n"
           << "1) Enter dungeon\n"
           << "2) Visit merchant\n"
           << "3) Rest at tavern (" << GameSession::restPrice << " GP)\n"
           << "4) Drink potion\n"
           << "5) Character sheet\n"
           << "6) Ask the oracle\n"
           << "7) Save game\n"
           << "8) Load game\n"
           << "0) Quit\n";

    const std::optional<int> choice = readChoice();
    if (!choice || *choice == 0) {
        output << "Adventure ended.\n";
        running = false;
        return;
    }

    switch (*choice) {
    case 1: session->enterDungeon(); break;
    case 2: visitMerchant(); break;
    case 3: session->rest(); break;
    case 4: session->drinkPotion(); break;
    case 5: showCharacterSheet(); break;
    case 6: showPrediction(); break;
    case 7: saveGame(); break;
    case 8: loadGame(); break;
    default: output << "Invalid choice.\n"; break;
    }
}

void ConsoleGame::showCombatMenu() {
    const Adventurer& hero = session->getAdventurer();
    const Monster& monster = *session->getCurrentMonster();

    output << "\nYour HP: " << hero.getHp() << "/" << hero.getMaxHp()
           << " | Monster HP: " << monster.getHp()
           << " | Potions: " << hero.getPouch().getPotions() << "\n"
           << "1) Attack\n"
           << "2) Drink potion\n"
           << "3) Try to escape\n";

    const std::optional<int> choice = readChoice();
    if (!choice) {
        running = false;
        return;
    }

    switch (*choice) {
    case 1: session->attack(); break;
    case 2: session->drinkPotion(); break;
    case 3: session->escape(); break;
    default: output << "Invalid choice.\n"; break;
    }
}

void ConsoleGame::visitMerchant() {
    const std::vector<Weapon>& stock = session->getMerchant().getStock();
    const int potionChoice = static_cast<int>(stock.size()) + 1;

    while (true) {
        showNewMessages();
        output << "\n=== TRAVELLING MERCHANT ===\n"
               << "Gold: " << session->getAdventurer().getPouch().getGold() << " GP\n"
               << "Weapon: " << session->getAdventurer().getWeapon().getName() << "\n";

        int number = 1;
        for (const Weapon& weapon : stock)
            output << number++ << ") " << weapon << "\n";

        output << potionChoice << ") Potion of Healing - " << Merchant::potionPrice << " GP\n"
               << "0) Leave\n";

        const std::optional<int> choice = readChoice();
        if (!choice || *choice == 0)
            return;

        if (*choice == potionChoice)
            session->buyPotion();
        else if (*choice > 0 && *choice < potionChoice)
            session->buyWeapon(stock.at(static_cast<std::size_t>(*choice - 1)).getName());
        else
            output << "Invalid item.\n";
    }
}

void ConsoleGame::showCharacterSheet() {
    const Adventurer& hero = session->getAdventurer();

    output << "\n=== CHARACTER SHEET ===\n"
           << "Name: " << hero.getName() << "\n"
           << "HP: " << hero.getHp() << "/" << hero.getMaxHp() << "\n"
           << "Weapon: " << hero.getWeapon().getName() << "\n"
           << "Gold: " << hero.getPouch().getGold() << " GP\n"
           << "Potions: " << hero.getPouch().getPotions() << "\n"
           << "Monsters defeated: " << session->getCurrentRoom() << "/"
           << session->getDungeon().size() << "\n";
}

void ConsoleGame::showPrediction() {
    const std::atomic<bool> cancelled{false};
    const Prediction prediction =
        BattleOracle().predict(session->getAdventurer(), session->getDungeon(),
                               session->getCurrentRoom(), cancelled);

    output << "\nThe oracle whispers: " << prediction.nextFight
           << "% to win the next fight, " << prediction.wholeLair
           << "% to clear the lair without shopping or resting.\n";
}

void ConsoleGame::showNewMessages() {
    const RingBuffer<std::string>& log = session->getLog();

    // Berichten die al uit het log verdwenen zijn, kunnen niet meer getoond worden.
    const std::size_t dropped = log.totalPushed() - log.size();
    shownMessages = std::max(shownMessages, dropped);

    for (; shownMessages < log.totalPushed(); ++shownMessages)
        output << log.at(shownMessages - dropped) << "\n";
}

void ConsoleGame::showEnding() {
    if (session->getPhase() == GamePhase::Victory)
        output << "\n=== DRAGON SLAYER ===\nYou defeated the Adult Red Dragon!\n";
    else
        output << "\n=== GAME OVER ===\nYour adventurer has fallen in battle.\n";
}

void ConsoleGame::saveGame() {
    try {
        saveService.saveGame(session->createSnapshot());
        output << "Game saved.\n";
    } catch (const SaveError& error) {
        output << error.what() << "\n";
    }
}

bool ConsoleGame::loadGame() {
    try {
        session = std::make_unique<GameSession>(saveService.loadGame());
        shownMessages = 0;
        return true;
    } catch (const SaveError& error) {
        output << error.what() << "\n";
        return false;
    }
}

} // namespace dragonlair
