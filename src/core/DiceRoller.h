#ifndef DRAGONLAIR_DICEROLLER_H
#define DRAGONLAIR_DICEROLLER_H

#include <random>

namespace dragonlair {

/*
Vereiste 12: 12. no globals, but statics if needed
Vroeger was "mt19937 dice" een globale variabele. Nu zit de generator als private member in
DiceRoller en krijgt elke functie die moet dobbelen een DiceRoller& mee. Daardoor heeft elke
thread van BattleOracle zijn eigen dobbelstenen. Vaste spelregels zijn static constexpr
members van hun klasse, bv. GameSession::restPrice.
*/
class DiceRoller {
public:
    // Willekeurige start: elk spel verloopt anders.
    DiceRoller();

    // Vaste start: dezelfde seed geeft altijd dezelfde worpen.
    explicit DiceRoller(unsigned int seed);

    virtual ~DiceRoller() = default;

    /*
    Vereiste 30: 30. default values in function definition
    De d20 is de meest gebruikte dobbelsteen (kritieke treffer en ontsnappen). Door
    sides = 20 volstaat dice.roll() daar, en geven alleen schadeworpen zelf een aantal
    zijden mee, bv. dice.roll(4).
    */
    // Virtual zodat de unit tests een dobbelsteen met vaste worpen kunnen gebruiken.
    virtual int roll(int sides = 20);

private:
    std::mt19937 generator;
};

} // namespace dragonlair

#endif // DRAGONLAIR_DICEROLLER_H
