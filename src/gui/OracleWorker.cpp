#include "OracleWorker.h"

namespace dragonlair::gui {

OracleWorker::OracleWorker(QObject* parent) : QObject(parent) {}

OracleWorker::~OracleWorker() {
    cancel();
}

void OracleWorker::cancel() {
    cancelled = true;
    if (thread.joinable())
        thread.join();

    // Een antwoord dat al onderweg was, heeft vanaf nu een oud nummer.
    ++requestNumber;
}

void OracleWorker::request(const Adventurer& adventurer, const Dungeon& dungeon, int room) {
    cancel();
    cancelled = false;

    // De lambda krijgt kopieën (geen referenties), want het spel loopt intussen verder.
    thread = std::thread([this, adventurer, dungeon, room, number = requestNumber] {
        const Prediction prediction = oracle.predict(adventurer, dungeon, room, cancelled);
        if (!cancelled)
            emit predictionReady(number, prediction.nextFight, prediction.wholeLair);
    });
}

} // namespace dragonlair::gui
