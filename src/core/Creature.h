/*
Vereiste 13: 13. correct protections (for header files)
Combat.h gebruikt Creature.h, en GameSession.h gebruikt Combat.h, Adventurer.h én Dungeon.h.
Creature.h komt dus meermaals binnen in één .cpp-bestand. Door #ifndef/#define/#endif telt
enkel de eerste keer, anders krijg je "redefinition of class Creature". Elke eigen header
heeft een guard met een unieke naam: DRAGONLAIR_<BESTAND>_H.
*/
#ifndef DRAGONLAIR_CREATURE_H
#define DRAGONLAIR_CREATURE_H

#include <string>

#include "DiceRoller.h"

namespace dragonlair {

/*
Vereiste 7: 7. useful and correct base class
Creature is de basisklasse van Adventurer en Monster. Naam, HP, schade en genezing staan
alleen hier. De speler en de monsters gebruiken dus exact dezelfde HP-regels en die code
moet niet in elke klasse herhaald worden.

Vereiste 8: 8. useful and correct abstract base class
Creature heeft een pure virtual functie rollAttackDamage(). "Een wezen" zonder soort bestaat
niet in het spel, dus "Creature c;" geeft terecht een compileerfout. Elke concrete klasse is
verplicht om zelf te bepalen hoeveel schade ze doet.
*/
class Creature {
public:
    /*
    Vereiste 10: 10. no mistake in object-oriented programming
    De destructor is virtual: Dungeon verwijdert een Kobold via een Monster-pointer, en dan
    moet ook het Kobold-deel opgeruimd worden. De copy-functies zijn protected, zodat niemand
    per ongeluk enkel het Creature-deel van een monster kopieert (slicing). Data is private
    en functies die niets wijzigen zijn const.
    */
    virtual ~Creature() = default;

    virtual int rollAttackDamage(DiceRoller& dice) const = 0;

    /*
    Vereiste 9: 9. useful and correct virtual function
    receiveDamage() is virtual omdat de draak schade anders verwerkt: AdultRedDragon
    overschrijft ze en halveert de schade door zijn schubben. Alle andere wezens gebruiken
    deze standaardversie. Combat roept gewoon defender.receiveDamage() op en krijgt de
    juiste versie.
    */
    virtual void receiveDamage(int amount);

    void heal(int amount);
    void longRest();

    bool isAlive() const { return hp > 0; }

    /*
    Vereiste 3: 3. useful and correct encapsulation (explain why)
    hp en maxHp zijn private. Code buiten Creature kan ze enkel wijzigen via receiveDamage(),
    heal(), longRest() en setHp(), die HP altijd tussen 0 en maxHp houden. Een fout zoals
    "hp = -12" of 140/100 HP na een drankje kan daardoor nergens in het spel ontstaan.

    Vereiste 32: 32. useful getters and setters for member variables
    getHp() laat de levensbalk HP lezen zonder ze te kunnen wijzigen. setHp() wordt gebruikt
    bij het laden van een save game en door heal(), en begrenst de waarde tot 0..maxHp.
    maxHp heeft bewust geen setter, want die verandert nooit tijdens het spel.
    */
    int getHp() const { return hp; }
    void setHp(int newHp);
    int getMaxHp() const { return maxHp; }
    const std::string& getName() const { return name; }

protected:
    Creature(const std::string& creatureName, int health);

    // Kopiëren kan enkel via de concrete klassen (Adventurer of Monster::clone()).
    Creature(const Creature&) = default;
    Creature& operator=(const Creature&) = default;

private:
    std::string name;
    int maxHp;

    /*
    Vereiste 31: 31. useful member variabel
    hp onthoudt per wezen de levenspunten tussen twee beurten. Wie wegvlucht van een
    beschadigde Hobgoblin en later terugkomt, vindt hem met dezelfde hp terug, omdat de
    waarde in het monster zelf zit en niet in een lokale variabele van het gevecht.
    */
    int hp;
};

} // namespace dragonlair

#endif // DRAGONLAIR_CREATURE_H
