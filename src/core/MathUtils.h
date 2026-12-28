#ifndef DRAGONLAIR_MATHUTILS_H
#define DRAGONLAIR_MATHUTILS_H

#include <algorithm>
#include <limits>

namespace dragonlair {

/*
Vereiste 33: 33. correct usage of inline function
percentage() staat volledig in deze header en wordt gebruikt door BattleOracle.cpp
(winstkans) en GameWindow.cpp (levensbalken). Zonder "inline" zou elk van die
.cpp-bestanden een eigen definitie maken en geeft de linker een "multiple definition"
fout. Met inline mag dezelfde definitie in meerdere .cpp-bestanden voorkomen.
*/
inline int percentage(int value, int maximum) {
    if (maximum <= 0)
        return 0;

    return std::clamp(value * 100 / maximum, 0, 100);
}

// Zet een int om naar een kleiner type zonder overflow. saturate<std::uint8_t>(300)
// geeft 255, terwijl een gewone cast stilletjes 44 zou opleveren.
template <typename Small>
Small saturate(int value) {
    const int lowest = static_cast<int>(std::numeric_limits<Small>::min());
    const int highest = static_cast<int>(std::numeric_limits<Small>::max());
    return static_cast<Small>(std::clamp(value, lowest, highest));
}

} // namespace dragonlair

#endif // DRAGONLAIR_MATHUTILS_H
