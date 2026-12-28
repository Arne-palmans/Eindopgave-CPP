#include "SaveService.h"

#include <cstdint>
#include <fstream>
#include <limits>
#include <system_error>

#include <nlohmann/json.hpp>

namespace dragonlair {

namespace {

// Leest één geheel getal en weigert tekst, kommagetallen en waarden die niet in een int passen.
int readInteger(const nlohmann::json& document, const std::string& key) {
    const nlohmann::json& value = document.at(key);
    if (!value.is_number_integer())
        throw SaveError("Save file: '" + key + "' is not a whole number.");

    const std::int64_t number = value.get<std::int64_t>();
    if (number < 0 || number > std::numeric_limits<int>::max())
        throw SaveError("Save file: '" + key + "' is out of range.");

    return static_cast<int>(number);
}

} // namespace

SaveService::SaveService(const std::filesystem::path& filePath) : path(filePath) {}

/*
Vereiste 39: 39. at least 4 useful const references for functions
saveGame(const GameSnapshot&) leest twee strings en vijf getallen zonder ze te kopiëren, en
const garandeert dat opslaan het spel niet verandert. Ook gebruikt in:
Weapon(const std::string&, ...), Adventurer::equipWeapon(const Weapon&),
Combat::performAttack(const Creature&, ...) en BattleOracle::predict(const Adventurer&,
const Dungeon&, ...). Bij Creature is een referentie zelfs verplicht, want een abstracte
klasse kan niet als kopie doorgegeven worden.
*/
void SaveService::saveGame(const GameSnapshot& snapshot) const {
    /*
    Vereiste 58: 58. useful (non trivial) usage of an external library (not Qt)
    De bibliotheek nlohmann/json zet het spel om naar leesbare JSON en terug. Ze zorgt voor de
    aanhalingstekens en speciale tekens in de naam van de held (bv. Arne "de Sterke") en
    meldt met een exception waar een beschadigd bestand fout is. Zelf een parser schrijven
    zou veel meer code en fouten geven.
    */
    const nlohmann::json document = {
        {"heroName", snapshot.heroName},       {"weaponName", snapshot.weaponName},
        {"currentRoom", snapshot.currentRoom}, {"playerHp", snapshot.playerHp},
        {"monsterHp", snapshot.monsterHp},     {"gold", snapshot.gold},
        {"potions", snapshot.potions}};

    /*
    Vereiste 47: 47. useful usage of (modern) file-I/O
    std::ofstream en std::filesystem bewaren de voortgang, zodat je het spel kan sluiten en later
    verder spelen. Eerst wordt een tijdelijk bestand geschreven en pas als dat gelukt is,
    vervangt rename() de oude save. Een volle schijf vernielt zo nooit je vorige save. De
    streams sluiten zichzelf (RAII), ook bij een fout.
    */
    std::error_code error;
    if (path.has_parent_path())
        std::filesystem::create_directories(path.parent_path(), error);

    std::filesystem::path temporaryPath = path;
    temporaryPath += ".tmp";

    {
        std::ofstream file(temporaryPath, std::ios::trunc);
        // "replace": een vreemd teken in de naam mag het opslaan niet laten mislukken.
        file << document.dump(4, ' ', false, nlohmann::json::error_handler_t::replace) << '\n';
        file.close();
        if (!file)
            throw SaveError("Could not write the save file: " + path.string());
    }

    std::filesystem::rename(temporaryPath, path, error);
    if (error)
        throw SaveError("Could not replace the save file: " + error.message());
}

GameSnapshot SaveService::loadGame() const {
    std::ifstream file(path);
    if (!file)
        throw SaveError("No save file found.");

    try {
        const nlohmann::json document = nlohmann::json::parse(file);

        GameSnapshot snapshot;
        snapshot.heroName = document.at("heroName").get<std::string>();
        snapshot.weaponName = document.at("weaponName").get<std::string>();
        snapshot.currentRoom = readInteger(document, "currentRoom");
        snapshot.playerHp = readInteger(document, "playerHp");
        snapshot.monsterHp = readInteger(document, "monsterHp");
        snapshot.gold = readInteger(document, "gold");
        snapshot.potions = readInteger(document, "potions");
        return snapshot;
    } catch (const nlohmann::json::exception& error) {
        // De rest van het spel moet de JSON-bibliotheek niet kennen, dus vertalen we de fout.
        throw SaveError(std::string("The save file is damaged: ") + error.what());
    }
}

bool SaveService::hasSave() const {
    std::error_code error;
    return std::filesystem::exists(path, error);
}

} // namespace dragonlair
