#ifndef DRAGONLAIR_COMBATOVERLAY_H
#define DRAGONLAIR_COMBATOVERLAY_H

#include <vector>

#include <QColor>
#include <QString>
#include <QWidget>

#include "Animation.h"
#include "Combat.h"

namespace dragonlair::gui {

// Doorzichtige laag boven het 3D-beeld met opstijgende schadegetallen en een rode flits.
class CombatOverlay : public QWidget {
    Q_OBJECT

public:
    explicit CombatOverlay(QWidget* parent = nullptr);

    void showDamage(const AttackReport& report, bool onMonster, float delay);
    void setFlash(float strength) { flash = strength; }

    // Vaste tekst in het midden, bv. als OpenGL niet beschikbaar is.
    void setNotice(const QString& text) { notice = text; }

    void advance(float seconds);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    struct DamageText {
        QString text;
        QColor color;
        bool onMonster = true;
        Animation animation;
    };

    std::vector<DamageText> damageTexts;
    QString notice;
    float flash = 0.0f;
};

} // namespace dragonlair::gui

#endif // DRAGONLAIR_COMBATOVERLAY_H
