#include "Dungeon.h"

#include <utility>

namespace dragonlair {

Dungeon::Dungeon() {
    monsters.push_back(std::make_unique<Kobold>());
    monsters.push_back(std::make_unique<Kobold>());
    monsters.push_back(std::make_unique<Hobgoblin>());
    monsters.push_back(std::make_unique<AdultRedDragon>());
}

Dungeon::Dungeon(const Dungeon& other) {
    monsters.reserve(other.monsters.size());

    for (const std::unique_ptr<Monster>& monster : other.monsters)
        monsters.push_back(monster->clone());
}

Dungeon& Dungeon::operator=(const Dungeon& other) {
    if (this != &other) {
        Dungeon copy(other);
        monsters = std::move(copy.monsters);
    }
    return *this;
}

Monster& Dungeon::getMonster(int room) {
    return *monsters.at(static_cast<std::size_t>(room));
}

const Monster& Dungeon::getMonster(int room) const {
    return *monsters.at(static_cast<std::size_t>(room));
}

} // namespace dragonlair
