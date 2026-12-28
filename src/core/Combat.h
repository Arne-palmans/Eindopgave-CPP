#ifndef DRAGONLAIR_COMBAT_H
#define DRAGONLAIR_COMBAT_H

#include "Creature.h"

namespace dragonlair {

// Wat er tijdens één aanval gebeurde, zodat elke interface het zelf kan tonen.
struct AttackReport {
    int damage = 0;
    bool critical = false;
};

/*
Vereiste 2: 2. useful and correct abstraction (explain why)
Combat kent enkel de abstracte klasse Creature: "iets dat kan aanvallen en schade krijgt".
Hoe een Kobold dobbelt of waarom een draak minder schade krijgt, is hier verborgen. Een nieuw
monster toevoegen vraagt daardoor geen enkele wijziging in de gevechtscode.
*/
class Combat {
public:
    static constexpr int criticalRoll = 20;

    /*
    Vereiste 43: 43. 2 useful (modern) call-by-references
    defender is een Creature& omdat de aanval de HP van het echte monster moet verlagen; bij
    een kopie zou niemand ooit sterven. dice is een DiceRoller& omdat elke worp de generator
    verder zet; met een kopie zou elke aanval dezelfde worp opleveren.
    */
    static AttackReport performAttack(const Creature& attacker, Creature& defender,
                                      DiceRoller& dice);
};

} // namespace dragonlair

#endif // DRAGONLAIR_COMBAT_H
