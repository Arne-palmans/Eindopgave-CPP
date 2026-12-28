#include "BattleOracle.h"

#include <algorithm>
#include <functional>
#include <future>
#include <thread>
#include <vector>

#include "Combat.h"
#include "GameSession.h"
#include "MathUtils.h"

namespace dragonlair {

BattleOracle::BattleOracle(int simulationCount) : simulations(std::max(1, simulationCount)) {}

Prediction BattleOracle::predict(const Adventurer& adventurer, const Dungeon& dungeon, int room,
                                 const std::atomic<bool>& cancelled) const {
    /*
    Vereiste 50: 50. useful usage of threads
    De simulaties worden verdeeld over alle processorkernen met std::async. Elke thread heeft
    een eigen DiceRoller en eigen kopieën van held en kerker, dus er is geen gedeelde data die
    verandert en geen mutex nodig. In de Qt-versie start OracleWorker dit bovendien in een
    aparte std::thread, zodat de 3D-animatie en de knoppen blijven reageren.
    */
    const int workerCount = std::min(
        simulations, static_cast<int>(std::max(1u, std::thread::hardware_concurrency())));

    std::vector<std::future<Tally>> workers;
    for (int i = 0; i < workerCount; ++i) {
        // De eerste threads nemen de rest van de deling op zich.
        const int runs = simulations / workerCount + (i < simulations % workerCount ? 1 : 0);
        workers.push_back(std::async(std::launch::async, &BattleOracle::simulate,
                                     std::cref(adventurer), std::cref(dungeon), room, runs,
                                     std::cref(cancelled)));
    }

    Tally total;
    for (std::future<Tally>& worker : workers) {
        const Tally tally = worker.get();
        total.fightsWon += tally.fightsWon;
        total.lairsCleared += tally.lairsCleared;
    }

    return {percentage(total.fightsWon, simulations), percentage(total.lairsCleared, simulations)};
}

BattleOracle::Tally BattleOracle::simulate(const Adventurer& adventurer, const Dungeon& dungeon,
                                           int room, int runs,
                                           const std::atomic<bool>& cancelled) {
    DiceRoller dice;
    Tally tally;

    for (int run = 0; run < runs && !cancelled; ++run) {
        Adventurer hero(adventurer);
        Dungeon lair(dungeon);

        int current = room;
        while (current < lair.size() && winsFight(hero, lair.getMonster(current), dice))
            ++current;

        if (current > room)
            ++tally.fightsWon;
        if (current == lair.size())
            ++tally.lairsCleared;
    }

    return tally;
}

// Eenvoudige tactiek: aanvallen, en een drankje nemen als de held er slecht aan toe is.
bool BattleOracle::winsFight(Adventurer& adventurer, Monster& monster, DiceRoller& dice) {
    constexpr int lowHealth = 35;

    while (adventurer.isAlive() && monster.isAlive()) {
        if (adventurer.getHp() <= lowHealth && adventurer.getPouch().usePotion())
            adventurer.heal(GameSession::potionHealing);
        else
            Combat::performAttack(adventurer, monster, dice);

        if (monster.isAlive())
            Combat::performAttack(monster, adventurer, dice);
    }

    return adventurer.isAlive();
}

} // namespace dragonlair
