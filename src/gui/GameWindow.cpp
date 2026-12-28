#include "GameWindow.h"

#include <algorithm>

#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QProgressBar>
#include <QPushButton>
#include <QStackedWidget>
#include <QTimer>
#include <QVBoxLayout>

#include "DungeonView.h"
#include "MathUtils.h"
#include "OracleWorker.h"
#include "ShopDialog.h"

namespace dragonlair::gui {

GameWindow::GameWindow(const std::filesystem::path& savePath, QWidget* parent)
    : QMainWindow(parent),
      saveService(savePath),
      oracle(new OracleWorker(this)),
      pages(new QStackedWidget(this)) {
    setWindowTitle("Dragon's Lair");
    resize(1120, 700);

    pages->addWidget(createStartPage());
    pages->addWidget(createGamePage());
    pages->addWidget(createEndPage());
    setCentralWidget(pages);

    connectSignals();
    showStartPage();
}

QPushButton* GameWindow::createButton(const QString& text, const QString& objectName,
                                      const QString& shortcut, QWidget* parent) {
    auto* button = new QPushButton(text, parent);
    button->setObjectName(objectName);
    if (!shortcut.isEmpty()) {
        button->setShortcut(QKeySequence(shortcut));
        button->setToolTip("Shortcut: " + shortcut);
    }
    return button;
}

QWidget* GameWindow::createStartPage() {
    auto* page = new QWidget(pages);
    auto* title = new QLabel("Dragon's Lair", page);
    title->setObjectName("title");
    title->setAlignment(Qt::AlignCenter);
    auto* subtitle = new QLabel("Fight through the lair, upgrade your sword and slay the dragon.", page);
    subtitle->setObjectName("subtitle");
    subtitle->setAlignment(Qt::AlignCenter);

    nameEdit = new QLineEdit(page);
    nameEdit->setPlaceholderText("Name of your adventurer");
    nameEdit->setMaxLength(24);
    nameEdit->setFixedWidth(340);

    auto* newGameButton = createButton("New adventure", "primary", "", page);
    newGameButton->setFixedWidth(340);
    continueButton = createButton("Continue saved adventure", "continueGame", "", page);
    continueButton->setFixedWidth(340);

    connect(newGameButton, &QPushButton::clicked, this, &GameWindow::onNewGameClicked);
    connect(nameEdit, &QLineEdit::returnPressed, this, &GameWindow::onNewGameClicked);
    connect(continueButton, &QPushButton::clicked, this, &GameWindow::onLoadClicked);

    auto* layout = new QVBoxLayout(page);
    layout->setSpacing(14);
    layout->addStretch(2);
    layout->addWidget(title);
    layout->addWidget(subtitle);
    layout->addSpacing(24);
    layout->addWidget(nameEdit, 0, Qt::AlignHCenter);
    layout->addWidget(newGameButton, 0, Qt::AlignHCenter);
    layout->addWidget(continueButton, 0, Qt::AlignHCenter);
    layout->addStretch(3);
    return page;
}

QWidget* GameWindow::createGamePage() {
    auto* page = new QWidget(pages);
    dungeonView = new DungeonView(page);

    enterButton = createButton("Enter the lair", "enterLair", "1", page);
    shopButton = createButton("Visit merchant", "visitShop", "2", page);
    restButton = createButton(QString("Rest at tavern (%1 GP)").arg(GameSession::restPrice), "rest",
                              "3", page);
    attackButton = createButton("Attack", "attack", "1", page);
    escapeButton = createButton("Try to escape", "escape", "3", page);
    potionButton = createButton("Drink potion", "drinkPotion", "4", page);

    auto* actions = new QHBoxLayout();
    for (QPushButton* button :
         {enterButton, attackButton, shopButton, restButton, escapeButton, potionButton})
        actions->addWidget(button);

    auto* left = new QVBoxLayout();
    left->addWidget(dungeonView, 1);
    left->addLayout(actions);

    auto* layout = new QHBoxLayout(page);
    layout->setSpacing(14);
    layout->addLayout(left, 1);
    layout->addWidget(createSidePanel(page));
    return page;
}

QWidget* GameWindow::createSidePanel(QWidget* parent) {
    auto* panel = new QWidget(parent);
    panel->setFixedWidth(330);

    heroLabel = new QLabel(panel);
    heroLabel->setObjectName("heading");
    heroLabel->setTextFormat(Qt::PlainText);
    heroHealth = new QProgressBar(panel);
    heroHealth->setObjectName("heroHealth");
    statsLabel = new QLabel(panel);
    monsterLabel = new QLabel(panel);
    monsterLabel->setObjectName("heading");
    monsterHealth = new QProgressBar(panel);
    monsterHealth->setObjectName("monsterHealth");
    oracleLabel = new QLabel(panel);
    oracleLabel->setObjectName("oracle");
    oracleLabel->setToolTip("Based on thousands of simulated fights with your current HP, weapon and "
                            "potions, without shopping or resting in between.");
    logView = new QPlainTextEdit(panel);
    logView->setReadOnly(true);
    logView->setMaximumBlockCount(static_cast<int>(RingBuffer<std::string>::defaultCapacity));
    logView->setFocusPolicy(Qt::NoFocus);

    saveButton = createButton("Save", "saveGame", "Ctrl+S", panel);
    loadButton = createButton("Load", "loadGame", "Ctrl+L", panel);
    auto* saveRow = new QHBoxLayout();
    saveRow->addWidget(saveButton);
    saveRow->addWidget(loadButton);

    auto* layout = new QVBoxLayout(panel);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(8);
    layout->addWidget(heroLabel);
    layout->addWidget(heroHealth);
    layout->addWidget(statsLabel);
    layout->addSpacing(10);
    layout->addWidget(monsterLabel);
    layout->addWidget(monsterHealth);
    layout->addSpacing(10);
    layout->addWidget(oracleLabel);
    layout->addWidget(logView, 1);
    layout->addLayout(saveRow);
    return panel;
}

QWidget* GameWindow::createEndPage() {
    auto* page = new QWidget(pages);
    endingLabel = new QLabel(page);
    endingLabel->setObjectName("ending");
    endingLabel->setAlignment(Qt::AlignCenter);
    endingDetails = new QLabel(page);
    endingDetails->setObjectName("subtitle");
    endingDetails->setTextFormat(Qt::PlainText);
    endingDetails->setAlignment(Qt::AlignCenter);

    auto* againButton = createButton("Back to the title screen", "playAgain", "", page);
    againButton->setFixedWidth(340);
    connect(againButton, &QPushButton::clicked, this, &GameWindow::showStartPage);

    auto* layout = new QVBoxLayout(page);
    layout->setSpacing(18);
    layout->addStretch();
    layout->addWidget(endingLabel);
    layout->addWidget(endingDetails);
    layout->addWidget(againButton, 0, Qt::AlignHCenter);
    layout->addStretch();
    return page;
}

/*
Vereiste 52: 52. useful usage of signals/slots
Een klik op Attack stuurt het signal clicked() naar onze slot onAttackClicked(). We gebruiken ook
eigen signals: DungeonView::monsterFaded() meldt dat de doodsanimatie klaar is, zodat pas dan het
volgende monster verschijnt. OracleWorker::predictionReady() brengt het resultaat veilig van de
rekenthread naar het venster. De zenders kennen GameWindow niet en zijn dus los herbruikbaar.
*/
void GameWindow::connectSignals() {
    connect(enterButton, &QPushButton::clicked, this, &GameWindow::onEnterClicked);
    connect(shopButton, &QPushButton::clicked, this, &GameWindow::onShopClicked);
    connect(restButton, &QPushButton::clicked, this, &GameWindow::onRestClicked);
    connect(attackButton, &QPushButton::clicked, this, &GameWindow::onAttackClicked);
    connect(potionButton, &QPushButton::clicked, this, &GameWindow::onPotionClicked);
    connect(escapeButton, &QPushButton::clicked, this, &GameWindow::onEscapeClicked);
    connect(saveButton, &QPushButton::clicked, this, &GameWindow::onSaveClicked);
    connect(loadButton, &QPushButton::clicked, this, &GameWindow::onLoadClicked);
    connect(dungeonView, &DungeonView::monsterFaded, this, &GameWindow::onMonsterFaded);
    connect(oracle, &OracleWorker::predictionReady, this, &GameWindow::onPredictionReady);
}

void GameWindow::showStartPage() {
    continueButton->setEnabled(saveService.hasSave());
    pages->setCurrentIndex(0);
    nameEdit->setFocus();
}

void GameWindow::onNewGameClicked() {
    startSession(std::make_unique<GameSession>(nameEdit->text().trimmed().toStdString()));
}

void GameWindow::onLoadClicked() {
    try {
        startSession(std::make_unique<GameSession>(saveService.loadGame()));
    } catch (const SaveError& error) {
        showError(error.what());
    }
}

void GameWindow::onSaveClicked() {
    try {
        saveService.saveGame(session->createSnapshot());
        logView->appendPlainText("Game saved.");
        refreshButtons();
    } catch (const SaveError& error) {
        showError(error.what());
    }
}

void GameWindow::startSession(std::unique_ptr<GameSession> newSession) {
    session = std::move(newSession);
    shownMessages = 0;
    animating = false;
    logView->clear();
    pages->setCurrentIndex(1);
    refresh();
    enterButton->setFocus();
}

void GameWindow::onEnterClicked() {
    session->enterDungeon();
    refresh();
    attackButton->setFocus();
}

void GameWindow::onRestClicked() {
    session->rest();
    refresh();
}

void GameWindow::onShopClicked() {
    auto* shop = new ShopDialog(this);
    shop->setAttribute(Qt::WA_DeleteOnClose);
    shop->refresh(session->getMerchant(), session->getAdventurer());

    const auto update = [this, shop] {
        shop->refresh(session->getMerchant(), session->getAdventurer());
        refresh();
    };
    connect(shop, &ShopDialog::weaponRequested, this, [this, update](const QString& weaponName) {
        session->buyWeapon(weaponName.toStdString());
        update();
    });
    connect(shop, &ShopDialog::potionRequested, this, [this, update] {
        session->buyPotion();
        update();
    });

    shop->open();
}

void GameWindow::onAttackClicked() {
    handleRound(session->attack());
}

void GameWindow::onPotionClicked() {
    handleRound(session->drinkPotion());
}

void GameWindow::onEscapeClicked() {
    handleRound(session->escape());
    if (session->getPhase() == GamePhase::Town)
        enterButton->setFocus();
}

void GameWindow::handleRound(const CombatRound& round) {
    if (round.heroAttack)
        dungeonView->playHeroAttack(*round.heroAttack);
    if (round.monsterAttack)
        dungeonView->playMonsterAttack(*round.monsterAttack);

    const bool monsterDied = round.heroAttack && session->getPhase() != GamePhase::Combat &&
                             session->getPhase() != GamePhase::Defeat;
    if (monsterDied) {
        // onMonsterFaded() gaat verder als de animatie klaar is.
        animating = true;
        monsterHealth->setValue(0);
        dungeonView->playMonsterDeath();
    } else if (session->getPhase() == GamePhase::Defeat) {
        animating = true;
        QTimer::singleShot(1300, this, &GameWindow::showEnding);
    }

    refresh();
}

void GameWindow::onMonsterFaded() {
    animating = false;
    if (session->getPhase() == GamePhase::Victory) {
        showEnding();
        return;
    }

    refresh();
    enterButton->setFocus();
}

void GameWindow::showEnding() {
    const bool won = session->getPhase() == GamePhase::Victory;
    const QString name = QString::fromStdString(session->getAdventurer().getName());

    animating = false;
    endingLabel->setText(won ? "Dragon slayer" : "Game over");
    endingDetails->setText(
        won ? QString("%1 defeated the Adult Red Dragon with %2 HP left.\n"
                      "The Forgotten Realms are safe again.")
                  .arg(name)
                  .arg(session->getAdventurer().getHp())
            : QString("%1 fell in battle after defeating %2 of %3 monsters.")
                  .arg(name)
                  .arg(session->getCurrentRoom())
                  .arg(session->getDungeon().size()));
    pages->setCurrentIndex(2);
}

void GameWindow::refresh() {
    dungeonView->setInCombat(session->getPhase() == GamePhase::Combat ||
                             session->getPhase() == GamePhase::Defeat);
    refreshHero();
    if (!animating)
        refreshMonster();
    refreshButtons();
    appendNewMessages();
    askOracle();
}

void GameWindow::refreshHero() {
    const Adventurer& hero = session->getAdventurer();
    heroLabel->setText(QString::fromStdString(hero.getName()));
    heroHealth->setRange(0, hero.getMaxHp());
    heroHealth->setValue(hero.getHp());
    heroHealth->setFormat("%v / %m HP");
    statsLabel->setText(QString("%1 (%2 damage)\n%3 GP    %4 potions")
                            .arg(QString::fromStdString(hero.getWeapon().getName()))
                            .arg(hero.getWeapon().getDamage())
                            .arg(hero.getPouch().getGold())
                            .arg(hero.getPouch().getPotions()));
    dungeonView->setWeapon(hero.getWeapon());
}

void GameWindow::refreshMonster() {
    const Monster* monster = session->getCurrentMonster();
    if (monster == nullptr)
        return;

    monsterLabel->setText(QString("%1 (room %2 of %3)")
                              .arg(QString::fromStdString(monster->getName()))
                              .arg(session->getCurrentRoom() + 1)
                              .arg(session->getDungeon().size()));
    monsterHealth->setRange(0, monster->getMaxHp());
    monsterHealth->setValue(monster->getHp());
    monsterHealth->setFormat(
        QString("%v HP (%1%)").arg(percentage(monster->getHp(), monster->getMaxHp())));
    dungeonView->showMonster(monster->getKind());
}

void GameWindow::refreshButtons() {
    const Adventurer& hero = session->getAdventurer();
    // Tijdens een animatie blijven de gevechtsknoppen staan, maar uitgeschakeld.
    const bool town = session->getPhase() == GamePhase::Town && !animating;
    const bool combat = session->getPhase() == GamePhase::Combat;
    const bool hurt = hero.getHp() < hero.getMaxHp();

    for (QPushButton* button : {enterButton, shopButton, restButton})
        button->setVisible(town);
    for (QPushButton* button : {attackButton, escapeButton})
        button->setVisible(!town);

    restButton->setEnabled(hurt && hero.getPouch().getGold() >= GameSession::restPrice);
    attackButton->setEnabled(combat);
    escapeButton->setEnabled(combat);
    potionButton->setEnabled((town || combat) && hurt && hero.getPouch().getPotions() > 0);
    saveButton->setEnabled(town);
    loadButton->setEnabled(!animating && saveService.hasSave());
}

void GameWindow::appendNewMessages() {
    const RingBuffer<std::string>& log = session->getLog();
    const std::size_t dropped = log.totalPushed() - log.size();
    shownMessages = std::max(shownMessages, dropped);

    for (; shownMessages < log.totalPushed(); ++shownMessages)
        logView->appendPlainText(QString::fromStdString(log.at(shownMessages - dropped)));
}

void GameWindow::askOracle() {
    if (session->getPhase() == GamePhase::Victory || session->getPhase() == GamePhase::Defeat) {
        oracle->cancel();
        oracleLabel->clear();
        return;
    }

    oracle->request(session->getAdventurer(), session->getDungeon(), session->getCurrentRoom());
}

void GameWindow::onPredictionReady(int requestNumber, int nextFight, int wholeLair) {
    if (requestNumber != oracle->currentRequest())
        return;

    oracleLabel->setText(QString("Oracle: %1% to win this fight,\n%2% to clear the whole lair")
                             .arg(nextFight)
                             .arg(wholeLair));
}

void GameWindow::showError(const QString& message) {
    auto* box = new QMessageBox(QMessageBox::Warning, "Dragon's Lair", message, QMessageBox::Ok, this);
    box->setAttribute(Qt::WA_DeleteOnClose);
    box->setTextFormat(Qt::PlainText);
    box->open();
}

} // namespace dragonlair::gui
