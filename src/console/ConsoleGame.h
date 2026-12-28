#ifndef DRAGONLAIR_CONSOLEGAME_H
#define DRAGONLAIR_CONSOLEGAME_H

#include <cstddef>
#include <filesystem>
#include <iostream>
#include <memory>
#include <optional>

#include "GameSession.h"
#include "SaveService.h"

namespace dragonlair {

// Tekstversie van het spel. Leest keuzes van input en schrijft menu's naar output.
class ConsoleGame {
public:
    // De streams zijn parameters, zodat een unit test een heel spel kan "typen".
    ConsoleGame(std::istream& inputStream, std::ostream& outputStream,
                const std::filesystem::path& savePath);

    void run();

private:
    std::istream& input;
    std::ostream& output;
    SaveService saveService;
    std::unique_ptr<GameSession> session;
    std::size_t shownMessages = 0;
    bool running = true;

    // Leeg betekent dat de invoer gedaan is. Zie issue #1: -1 is een gewone foute keuze.
    std::optional<int> readChoice();

    void showTitle();
    void createSession();
    void showTownMenu();
    void showCombatMenu();
    void visitMerchant();
    void showCharacterSheet();
    void showPrediction();
    void showNewMessages();
    void showEnding();
    void saveGame();
    bool loadGame();
};

} // namespace dragonlair

#endif // DRAGONLAIR_CONSOLEGAME_H
