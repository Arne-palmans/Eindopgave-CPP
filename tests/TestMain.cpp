/*
Vereiste 53: 53. test-driven development (= written test plan or unit tests)
De unit tests controleren de spelregels zonder interface: schade, HP-grenzen, winkel, opslaan
en een volledig gespeeld spel. LoadedDice vervangt het toeval door vaste worpen, zodat een
kritieke treffer of mislukte ontsnapping op commando getest wordt. GuiTests.cpp klikt op de
echte knoppen van GameWindow. Het geschreven testplan staat in docs/TESTPLAN.md.
*/
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>
