#include <filesystem>

#include <QLabel>
#include <QPlainTextEdit>
#include <QProgressBar>
#include <QPushButton>
#include <QSignalSpy>
#include <QStackedWidget>
#include <QTemporaryDir>
#include <QTest>

#include "Application.h"
#include "DungeonView.h"
#include "GameWindow.h"
#include "OracleWorker.h"
#include "SaveService.h"
#include "ShopDialog.h"

namespace dragonlair::tests {

// Speelt het spel door op de echte knoppen van het venster te klikken.
class GuiTests : public QObject {
    Q_OBJECT

private:
    QTemporaryDir folder;

    std::filesystem::path savePath() const {
        return std::filesystem::path(folder.filePath("save.json").toStdWString());
    }

    void writeSave(int room, int heroHp, int monsterHp, int gold = 200) const {
        GameSnapshot snapshot;
        snapshot.heroName = "Arne";
        snapshot.weaponName = "Longsword";
        snapshot.currentRoom = room;
        snapshot.playerHp = heroHp;
        snapshot.monsterHp = monsterHp;
        snapshot.gold = gold;
        snapshot.potions = 1;
        SaveService(savePath()).saveGame(snapshot);
    }

    static void click(QWidget& window, const char* name) {
        auto* button = window.findChild<QPushButton*>(name);
        QVERIFY2(button != nullptr, name);
        QVERIFY2(button->isEnabled(), name);
        QTest::mouseClick(button, Qt::LeftButton);
    }

    static int page(const QWidget& window) {
        return window.findChild<QStackedWidget*>()->currentIndex();
    }

private slots:
    void cleanup() { std::filesystem::remove(savePath()); }

    void nieuwSpelBegintInHetDorp() {
        gui::GameWindow window(savePath());
        window.show();
        QVERIFY(!window.findChild<QPushButton*>("continueGame")->isEnabled());

        click(window, "primary");
        QCOMPARE(page(window), 1);
        QVERIFY(window.findChild<QPushButton*>("enterLair")->isVisible());
        QVERIFY(!window.findChild<QPushButton*>("attack")->isVisible());
        QVERIFY(!window.findChild<QPushButton*>("rest")->isEnabled());
    }

    void laatsteMonsterVerslaanToontWinst() {
        writeSave(3, 100, 1);
        gui::GameWindow window(savePath());
        window.show();
        click(window, "continueGame");
        click(window, "enterLair");
        click(window, "attack");
        QVERIFY(!window.findChild<QPushButton*>("attack")->isEnabled());
        QTRY_COMPARE_WITH_TIMEOUT(page(window), 2, 5000);
        QCOMPARE(window.findChild<QLabel*>("ending")->text(), QString("Dragon slayer"));
    }

    void stervenToontGameOver() {
        writeSave(3, 1, 80);
        gui::GameWindow window(savePath());
        window.show();
        click(window, "continueGame");
        click(window, "enterLair");
        click(window, "attack");
        QTRY_COMPARE_WITH_TIMEOUT(page(window), 2, 5000);
        QCOMPARE(window.findChild<QLabel*>("ending")->text(), QString("Game over"));
    }

    void volgendMonsterKomtNaDeAnimatie() {
        writeSave(1, 100, 1);
        gui::GameWindow window(savePath());
        window.show();
        click(window, "continueGame");
        click(window, "enterLair");
        click(window, "attack");
        auto* health = window.findChild<QProgressBar*>("monsterHealth");
        QCOMPARE(health->value(), 0);
        QTRY_COMPARE_WITH_TIMEOUT(health->value(), 50, 5000);
        QVERIFY(window.findChild<QPushButton*>("enterLair")->isVisible());
    }

    void winkelVerkooptEenWapen() {
        writeSave(0, 100, 30, 100);
        gui::GameWindow window(savePath());
        window.show();
        click(window, "continueGame");
        click(window, "visitShop");
        auto* shop = window.findChild<gui::ShopDialog*>();
        QVERIFY(shop != nullptr);
        click(*shop, "buyFlameTongue");
        QVERIFY(!shop->findChild<QPushButton*>("buyFlameTongue")->isEnabled());
        QVERIFY(!shop->findChild<QPushButton*>("buyPotion")->isEnabled());
        click(*shop, "leaveShop");
        QVERIFY(window.findChild<QPlainTextEdit*>()->toPlainText().contains("You bought: Flame Tongue"));
    }

    void orakelAntwoordtEnStoptNetjes() {
        gui::OracleWorker worker;
        QSignalSpy spy(&worker, &gui::OracleWorker::predictionReady);
        // Snel na elkaar: alleen het antwoord op de laatste vraag telt.
        for (int i = 0; i < 20; ++i)
            worker.request(Adventurer("Arne"), Dungeon(), 0);
        QTRY_VERIFY_WITH_TIMEOUT(
            !spy.isEmpty() && spy.last().at(0).toInt() == worker.currentRequest(), 10000);
        QVERIFY(spy.last().at(1).toInt() >= 99);

        // De destructor moet een lopende berekening kunnen afbreken.
        gui::OracleWorker abandoned;
        abandoned.request(Adventurer("Arne"), Dungeon(), 0);
    }
};

} // namespace dragonlair::tests

int main(int argc, char* argv[]) {
    dragonlair::gui::Application application(argc, argv);
    dragonlair::tests::GuiTests tests;
    return QTest::qExec(&tests, argc, argv);
}

#include "GuiTests.moc"
