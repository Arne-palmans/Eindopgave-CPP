#include <doctest/doctest.h>

#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>

#include "ConsoleGame.h"
#include "SaveService.h"

using namespace dragonlair;

namespace {

// Geeft elke test een leeg save-bestand en ruimt het achteraf op.
class TemporarySave {
public:
    TemporarySave() { std::filesystem::remove(path); }
    ~TemporarySave() {
        std::error_code ignored;
        std::filesystem::remove(path, ignored);
    }
    TemporarySave(const TemporarySave&) = delete;
    TemporarySave& operator=(const TemporarySave&) = delete;

    const std::filesystem::path& getPath() const { return path; }

    void write(const std::string& text) const { std::ofstream(path) << text; }

private:
    std::filesystem::path path =
        std::filesystem::temp_directory_path() / "dragonlair_unit_test.json";
};

std::string play(const std::string& typed, const std::filesystem::path& savePath) {
    std::istringstream input(typed);
    std::ostringstream output;
    ConsoleGame(input, output, savePath).run();
    return output.str();
}

bool contains(const std::string& text, const std::string& part) {
    return text.find(part) != std::string::npos;
}

} // namespace

TEST_CASE("Opslaan en laden geeft exact hetzelfde spel terug") {
    const TemporarySave save;
    const SaveService service(save.getPath());

    GameSnapshot before;
    before.heroName = "Arne \"de Sterke\"";
    before.weaponName = "Longsword";
    before.currentRoom = 1;
    before.playerHp = 42;
    before.monsterHp = 7;
    before.gold = 65;
    before.potions = 2;

    CHECK_FALSE(service.hasSave());
    service.saveGame(before);
    service.saveGame(before); // een bestaande save overschrijven moet ook lukken

    const GameSnapshot after = service.loadGame();
    CHECK(after.heroName == before.heroName);
    CHECK(after.weaponName == before.weaponName);
    CHECK(after.currentRoom == before.currentRoom);
    CHECK(after.playerHp == before.playerHp);
    CHECK(after.monsterHp == before.monsterHp);
    CHECK(after.gold == before.gold);
    CHECK(after.potions == before.potions);
}

TEST_CASE("Een ontbrekende of beschadigde save geeft een SaveError") {
    const TemporarySave save;
    const SaveService service(save.getPath());

    SUBCASE("geen bestand") {}
    SUBCASE("leeg bestand") { save.write(""); }
    SUBCASE("half bestand") { save.write("{\"heroName\": \"Ar"); }
    SUBCASE("geen object") { save.write("[1, 2]"); }
    SUBCASE("ontbrekend veld") { save.write("{\"heroName\": \"Arne\"}"); }
    SUBCASE("te groot getal") {
        save.write(R"({"heroName":"A","weaponName":"Longsword","currentRoom":18446744073709551615,
                       "playerHp":1,"monsterHp":1,"gold":1,"potions":1})");
    }
    SUBCASE("kommagetal") {
        save.write(R"({"heroName":"A","weaponName":"Longsword","currentRoom":0.5,
                       "playerHp":1,"monsterHp":1,"gold":1,"potions":1})");
    }

    CHECK_THROWS_AS(service.loadGame(), SaveError);
}

TEST_CASE("Issue #1: -1 typen in een gevecht is geen ontsnapping") {
    const TemporarySave save;
    const std::string output = play("Arne\n1\n-1\n", save.getPath());

    CHECK(contains(output, "Invalid choice."));
    // De ingang wordt maar één keer getoond: de speler zit nog in het gevecht.
    CHECK(output.find("DUNGEON ENTRANCE") == output.rfind("DUNGEON ENTRANCE"));
}

TEST_CASE("Tekst in plaats van een getal doet het spel niet crashen") {
    const TemporarySave save;
    const std::string output = play("\nabc\n99\n5\n0\n", save.getPath());

    CHECK(contains(output, "Enter a valid number"));
    CHECK(contains(output, "Name: Wanderer"));
    CHECK(contains(output, "Adventure ended."));
}

TEST_CASE("Een spel kan in de console opgeslagen en verder gespeeld worden") {
    const TemporarySave save;
    play("Arne\n2\n3\n0\n7\n0\n", save.getPath());
    const std::string output = play("2\n5\n0\n", save.getPath());

    CHECK(contains(output, "Welcome back, Arne!"));
    CHECK(contains(output, "Gold: 5 GP"));
    CHECK(contains(output, "Potions: 2"));
}

TEST_CASE("De console speelt tot het einde") {
    const TemporarySave save;
    // Blijf "1" kiezen: de ingang binnengaan en aanvallen, tot winst of verlies.
    std::string typed = "Arne\n";
    for (int i = 0; i < 200; ++i)
        typed += "1\n";

    const std::string output = play(typed, save.getPath());
    const bool finished = contains(output, "DRAGON SLAYER") || contains(output, "GAME OVER");
    CHECK(finished);
}
