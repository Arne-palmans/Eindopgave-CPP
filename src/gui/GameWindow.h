#ifndef DRAGONLAIR_GAMEWINDOW_H
#define DRAGONLAIR_GAMEWINDOW_H

#include <cstddef>
#include <filesystem>
#include <memory>

#include <QMainWindow>

#include "GameSession.h"
#include "SaveService.h"

class QLabel;
class QLineEdit;
class QPlainTextEdit;
class QProgressBar;
class QPushButton;
class QStackedWidget;

namespace dragonlair::gui {

class DungeonView;
class OracleWorker;
class ShopDialog;

/*
Vereiste 51: 51. useful Qt class (self made)
GameWindow erft van QMainWindow en is het volledige speelvenster. Het vertaalt klikken naar
GameSession-functies en toont daarna de nieuwe toestand. Er staan geen spelregels in: schade,
prijzen en kansen komen allemaal uit namespace dragonlair. Andere eigen Qt-klassen zijn
DungeonView (3D-beeld), ShopDialog (winkel) en OracleWorker (thread met signal).

Vereiste 56: 56. meaningful usage of a GUI (not just a screen that shows some text and a textfield)
De speler ziet het monster in 3D, twee levensbalken, zijn winstkans en een gevechtslog. De
knoppen wisselen mee met de situatie: in het dorp kan je winkelen, rusten en opslaan, in een
gevecht aanvallen, drinken of vluchten. Een actie die niet kan, is uitgeschakeld.
*/
class GameWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit GameWindow(const std::filesystem::path& savePath, QWidget* parent = nullptr);

private slots:
    void onNewGameClicked();
    void onLoadClicked();
    void onSaveClicked();
    void onEnterClicked();
    void onShopClicked();
    void onRestClicked();
    void onAttackClicked();
    void onPotionClicked();
    void onEscapeClicked();
    void onMonsterFaded();
    void onPredictionReady(int requestNumber, int nextFight, int wholeLair);

private:
    SaveService saveService;
    std::unique_ptr<GameSession> session;
    std::size_t shownMessages = 0;

    // true terwijl een monster sterft of de held valt: dan zijn de knoppen even uit.
    bool animating = false;

    // Qt verwijdert deze widgets samen met hun parent, dus hier geen delete of smart pointer.
    OracleWorker* oracle;
    QStackedWidget* pages;
    QLineEdit* nameEdit;
    QPushButton* continueButton;
    DungeonView* dungeonView;
    QLabel* heroLabel;
    QProgressBar* heroHealth;
    QLabel* monsterLabel;
    QProgressBar* monsterHealth;
    QLabel* statsLabel;
    QLabel* oracleLabel;
    QPlainTextEdit* logView;
    QPushButton* enterButton;
    QPushButton* shopButton;
    QPushButton* restButton;
    QPushButton* saveButton;
    QPushButton* loadButton;
    QPushButton* attackButton;
    QPushButton* potionButton;
    QPushButton* escapeButton;
    QLabel* endingLabel;
    QLabel* endingDetails;

    QWidget* createStartPage();
    QWidget* createGamePage();
    QWidget* createSidePanel(QWidget* parent);
    QWidget* createEndPage();
    QPushButton* createButton(const QString& text, const QString& objectName, const QString& shortcut,
                              QWidget* parent);
    void connectSignals();

    void startSession(std::unique_ptr<GameSession> newSession);
    void showStartPage();
    void showEnding();
    void handleRound(const CombatRound& round);
    void refresh();
    void refreshHero();
    void refreshMonster();
    void refreshButtons();
    void appendNewMessages();
    void askOracle();
    void showError(const QString& message);
};

} // namespace dragonlair::gui

#endif // DRAGONLAIR_GAMEWINDOW_H
