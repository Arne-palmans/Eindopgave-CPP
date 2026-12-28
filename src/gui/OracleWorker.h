#ifndef DRAGONLAIR_ORACLEWORKER_H
#define DRAGONLAIR_ORACLEWORKER_H

#include <atomic>
#include <thread>

#include <QObject>

#include "BattleOracle.h"

namespace dragonlair::gui {

// Laat het orakel in een eigen thread rekenen, zodat het venster nooit hapert.
class OracleWorker : public QObject {
    Q_OBJECT

public:
    explicit OracleWorker(QObject* parent = nullptr);

    /*
    Vereiste 24: 24. at least 2 destructors (2/2)
    Als het venster sluit terwijl het orakel nog rekent, moet die thread eerst stoppen. Een
    std::thread die nog joinable is bij zijn destructor, roept std::terminate() op en laat het
    programma crashen. Deze destructor zet daarom cancelled op true en wacht met join().
    */
    ~OracleWorker() override;

    // Stopt een lopende berekening en begint een nieuwe met kopieën van held en kerker.
    void request(const Adventurer& adventurer, const Dungeon& dungeon, int room);

    // Stopt de lopende berekening zonder een nieuwe te starten.
    void cancel();

    // Een antwoord met een ander nummer hoort bij een oudere toestand van het spel.
    int currentRequest() const { return requestNumber; }

signals:
    // Komt aan in de thread van het venster, want Qt gebruikt hier een queued connection.
    void predictionReady(int requestNumber, int nextFight, int wholeLair);

private:
    BattleOracle oracle;
    std::thread thread;
    std::atomic<bool> cancelled{false};
    int requestNumber = 0;
};

} // namespace dragonlair::gui

#endif // DRAGONLAIR_ORACLEWORKER_H
