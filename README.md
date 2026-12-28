# Dragon's Lair

A turn-based RPG in C++17 with a 3D dungeon, made for an Object-Oriented Programming (OOP) school
project. You play an adventurer who fights through four rooms, buys better weapons with the gold
of defeated monsters, and finally faces the Adult Red Dragon.

![The Adult Red Dragon breathes fire](docs/screenshot_draak.png)

## Features

- 3D dungeon with animated monsters, drawn with OpenGL
- Turn-based combat with dice rolls and critical hits (natural 20)
- Kobolds, a Hobgoblin and an Adult Red Dragon that halves all damage
- Merchant, tavern, healing potions and an escape roll
- An oracle that simulates thousands of fights to predict your chances
- Save games in JSON
- The same game as a text version for the console

## How to Build

Everything except Qt is included in this repository.

### Windows, from a clean PC

1. Download the Qt Online Installer from <https://www.qt.io/download-qt-installer-oss> and log in
   with a free Qt account.
2. Choose **Custom Installation** and select:
   - under **Qt**, the newest Qt 6 version (6.2 or later): **MinGW 64-bit**
   - under **Build Tools** or **Developer and Designer Tools**: **MinGW 64-bit**, **CMake** and
     **Ninja**
   - **Qt Creator**, if it is not already selected
3. Download this project: click **Code > Download ZIP** on GitHub and extract it, or run
   `git clone https://github.com/Arne-palmans/Eindopgave-CPP.git`. Use a short path without
   special characters, such as `C:\dev\Eindopgave-CPP`.
4. Start Qt Creator, choose **File > Open File or Project** and open `CMakeLists.txt`.
5. Select the **Desktop Qt 6 MinGW 64-bit** kit and click **Configure Project**.
6. Pick a target with the monitor icon at the bottom left: `dragonlair` for the 3D game or
   `dragonlair_console` for the text version.
7. Press **Ctrl+R** to build and run.

For the console version, turn on **Projects > Run > Run in terminal**, so that you can type.

### Linux (Ubuntu 24.04)

```bash
sudo apt install build-essential cmake qt6-base-dev libgl1-mesa-dev
cmake -S . -B build
cmake --build build
./build/dragonlair
```

Without Qt 6, CMake shows a warning and only builds the console version and its tests.

### Running the tests

In Qt Creator, use **Tools > Tests > Run All Tests**, or in a terminal:

```bash
ctest --test-dir build --output-on-failure
```

The test plan is in [docs/TESTPLAN.md](docs/TESTPLAN.md).

## How to Play

| Action | Key |
|---|---|
| Enter the lair / Attack | 1 |
| Visit merchant | 2 |
| Rest at tavern / Try to escape | 3 |
| Drink potion | 4 |
| Save / Load | Ctrl+S / Ctrl+L |

The dragon halves your damage, so save your gold for a better weapon. A failed escape gives the
monster a free attack, and you can only save outside the lair.

## Project Structure

| Folder | Contents |
|---|---|
| `src/core` | Game rules, without any input or output |
| `src/console` | Text version |
| `src/gui` | Qt window and OpenGL view |
| `tests` | Unit tests and GUI tests |
| `docs` | Test plan, UML source and screenshots |
| `third_party` | [nlohmann/json](https://github.com/nlohmann/json) 3.11.3 and [doctest](https://github.com/doctest/doctest) 2.4.11, both MIT licensed |

## Vereisten

De meeste vereisten staan als commentaar in de code bij de plaats waar ze worden toegepast. Zoek
op `Vereiste X:`. Deze vereisten horen bij het hele project:

**Vereiste 1: 1. UML diagram of the entire planned project**
Het diagram toont alle klassen per onderdeel, met overerving, compositie en afhankelijkheden. De bron
staat in [docs/UML_dragonlair.puml](docs/UML_dragonlair.puml) en kan met PlantUML opnieuw getekend
worden.

![UML class diagram](UML_dragonlair.png)

**Vereiste 16: 16. one complete project that compiles and does not crash**
Eén `CMakeLists.txt` bouwt het 3D-spel, de consoleversie en de tests. Een ontbrekende of beschadigde
save game en foute invoer geven een melding in plaats van een crash; dat wordt automatisch getest.

**Vereiste 17: 17. fully working project**
Het spel is speelbaar van naam kiezen tot winst of verlies. De tests spelen beide eindes uit, in de
console en door op de knoppen van het venster te klikken.

**Vereiste 18: 18. sufficient git commits (+/- weekly)**
Elke commit bevat één onderdeel met een duidelijke omschrijving, zie de
[commits](https://github.com/Arne-palmans/Eindopgave-CPP/commits/main).

**Vereiste 19: 19. correct files on git**
Alleen broncode, tests, documentatie en de twee meegeleverde headers staan op git. `.gitignore` houdt
buildmappen, persoonlijke Qt Creator-instellingen (`CMakeLists.txt.user`) en save games weg.

**Vereiste 20: 20. working build manual as readme on GitHub (project must be possible to build from scratch on a clean PC)**
Zie [How to Build](#how-to-build).

**Vereiste 53: 53. test-driven development (= written test plan or unit tests)**
Zie [docs/TESTPLAN.md](docs/TESTPLAN.md) en de map `tests`.

**Vereiste 54: 54. solve bug ticket (with pull request or commit message issue link and issue branch)**
[Issue #1](https://github.com/Arne-palmans/Eindopgave-CPP/issues/1): wie in een gevecht `-1` typte,
ontsnapte altijd, omdat `-1` ook "einde van de invoer" betekende. Opgelost op de branch
`issue-1-min-een-ontsnapt` met `Fixes #1` in het commitbericht. De test "Issue #1" in
`tests/SaveAndConsoleTests.cpp` voorkomt dat de fout terugkomt.

## Author

Arne Palmans
