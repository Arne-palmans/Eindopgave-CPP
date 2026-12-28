#ifndef DRAGONLAIR_SHOPDIALOG_H
#define DRAGONLAIR_SHOPDIALOG_H

#include <QDialog>

#include "Adventurer.h"
#include "Merchant.h"

class QLabel;
class QVBoxLayout;

namespace dragonlair::gui {

// Venster van de handelaar. Beslist zelf niets: het vraagt een aankoop aan via een signal.
class ShopDialog : public QDialog {
    Q_OBJECT

public:
    explicit ShopDialog(QWidget* parent = nullptr);

    // Toont de voorraad opnieuw en schakelt uit wat de held niet kan kopen.
    void refresh(const Merchant& merchant, const Adventurer& adventurer);

signals:
    void weaponRequested(const QString& weaponName);
    void potionRequested();

private:
    QLabel* goldLabel;
    QWidget* offers;
    QVBoxLayout* offersLayout;

    void rebuildOffers(const Merchant& merchant, const Adventurer& adventurer);
};

} // namespace dragonlair::gui

#endif // DRAGONLAIR_SHOPDIALOG_H
