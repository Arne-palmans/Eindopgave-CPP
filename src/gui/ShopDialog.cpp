#include "ShopDialog.h"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

namespace dragonlair::gui {

ShopDialog::ShopDialog(QWidget* parent)
    : QDialog(parent),
      goldLabel(new QLabel(this)),
      offers(new QWidget(this)),
      offersLayout(new QVBoxLayout(offers)) {
    setWindowTitle("Travelling merchant");
    setMinimumWidth(380);

    goldLabel->setObjectName("heading");
    offersLayout->setContentsMargins(0, 0, 0, 0);

    auto* leaveButton = new QPushButton("Leave", this);
    leaveButton->setObjectName("leaveShop");
    connect(leaveButton, &QPushButton::clicked, this, &QDialog::accept);

    auto* layout = new QVBoxLayout(this);
    layout->setSpacing(12);
    layout->addWidget(goldLabel);
    layout->addWidget(offers);
    layout->addWidget(leaveButton);
}

void ShopDialog::refresh(const Merchant& merchant, const Adventurer& adventurer) {
    goldLabel->setText(QString("Your gold: %1 GP").arg(adventurer.getPouch().getGold()));
    rebuildOffers(merchant, adventurer);
}

void ShopDialog::rebuildOffers(const Merchant& merchant, const Adventurer& adventurer) {
    // "Kill children": de oude knoppen verdwijnen voor de nieuwe getoond worden. deleteLater()
    // wacht tot de klik op zo'n knop volledig is afgehandeld; meteen delete zou crashen.
    const QList<QPushButton*> oldButtons = offers->findChildren<QPushButton*>();
    for (QPushButton* button : oldButtons) {
        offersLayout->removeWidget(button);
        button->hide();
        button->setParent(nullptr);
        button->deleteLater();
    }

    const int gold = adventurer.getPouch().getGold();
    const int currentDamage = adventurer.getWeapon().getDamage();

    /*
    Vereiste 38: 38. at least 4 useful const references for variables (4/4)
    In deze lus is weapon een const referentie naar elk wapen in de voorraad. Zonder & zou elke
    stap een Weapon met zijn string kopiëren, enkel om de tekst van een knop te maken.
    */
    for (const Weapon& weapon : merchant.getStock()) {
        const QString name = QString::fromStdString(weapon.getName());
        auto* button = new QPushButton(
            QString("%1 (%2 damage) - %3 GP").arg(name).arg(weapon.getDamage()).arg(weapon.getPrice()),
            offers);
        button->setObjectName("buy" + QString(name).remove(' '));
        button->setEnabled(gold >= weapon.getPrice() && weapon.getDamage() > currentDamage);
        if (weapon.getDamage() <= currentDamage)
            button->setText(name + " - you already have this or better");

        connect(button, &QPushButton::clicked, this, [this, name] { emit weaponRequested(name); });
        offersLayout->addWidget(button);
    }

    auto* potionButton = new QPushButton(
        QString("Potion of Healing (+40 HP) - %1 GP").arg(Merchant::potionPrice), offers);
    potionButton->setObjectName("buyPotion");
    potionButton->setEnabled(gold >= Merchant::potionPrice &&
                             adventurer.getPouch().getPotions() < AdventurerPouch::maxPotions);
    connect(potionButton, &QPushButton::clicked, this, &ShopDialog::potionRequested);
    offersLayout->addWidget(potionButton);
}

} // namespace dragonlair::gui
