#include <iostream>

#include "ConsoleGame.h"

/*
Vereiste 11: 11. clean main (i.e. nothing in the main that should be in a class)
main() maakt één ConsoleGame en start die. Menu's, invoer en spelregels zitten in klassen.
Daardoor kunnen de unit tests hetzelfde spel starten zonder main().
*/
int main() {
    dragonlair::ConsoleGame game(std::cin, std::cout, "dragonlair_save.json");
    game.run();
    return 0;
}
