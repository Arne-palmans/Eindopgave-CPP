#ifndef DRAGONLAIR_SAVESERVICE_H
#define DRAGONLAIR_SAVESERVICE_H

#include <filesystem>
#include <stdexcept>
#include <string>

#include "GameSnapshot.h"

namespace dragonlair {

/*
Vereiste 48: 48. useful exception handling
Een save game kan ontbreken, beschadigd zijn of met de hand aangepast zijn. SaveService en
GameSession gooien dan een SaveError met de reden. GameWindow en ConsoleGame vangen die op met
catch (const SaveError&), tonen de boodschap en laten het huidige spel ongewijzigd doorlopen.
*/
class SaveError : public std::runtime_error {
public:
    explicit SaveError(const std::string& message) : std::runtime_error(message) {}
};

// Leest en schrijft een GameSnapshot als JSON-bestand.
class SaveService {
public:
    explicit SaveService(const std::filesystem::path& filePath);

    void saveGame(const GameSnapshot& snapshot) const;
    GameSnapshot loadGame() const;
    bool hasSave() const;

private:
    std::filesystem::path path;
};

} // namespace dragonlair

#endif // DRAGONLAIR_SAVESERVICE_H
