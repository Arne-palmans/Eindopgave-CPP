#include "CombatOverlay.h"

#include <algorithm>

#include <QPainter>

namespace dragonlair::gui {

CombatOverlay::CombatOverlay(QWidget* parent) : QWidget(parent) {
    setAttribute(Qt::WA_TransparentForMouseEvents);
    setStyleSheet("background: transparent;");
}

void CombatOverlay::showDamage(const AttackReport& report, bool onMonster, float delay) {
    DamageText text;
    text.text = QString(report.critical ? "CRITICAL -%1" : "-%1").arg(report.damage);
    text.onMonster = onMonster;
    if (onMonster)
        text.color = report.critical ? QColor(255, 210, 70) : QColor(255, 240, 220);
    else
        text.color = QColor(255, 90, 80);

    text.animation.start(1.1f, delay);
    damageTexts.push_back(text);
}

void CombatOverlay::advance(float seconds) {
    for (DamageText& text : damageTexts)
        text.animation.advance(seconds);

    damageTexts.erase(std::remove_if(damageTexts.begin(), damageTexts.end(),
                                     [](const DamageText& text) { return !text.animation.isActive(); }),
                      damageTexts.end());
    update();
}

void CombatOverlay::paintEvent(QPaintEvent*) {
    QPainter painter(this);
    painter.setPen(QColor(233, 220, 195));
    painter.drawText(rect(), Qt::AlignCenter, notice);

    if (flash > 0.0f)
        painter.fillRect(rect(), QColor(170, 20, 10, static_cast<int>(70.0f * flash)));

    QFont font = painter.font();
    font.setBold(true);
    font.setPixelSize(std::max(20, height() / 14));
    painter.setFont(font);

    for (const DamageText& text : damageTexts) {
        if (!text.animation.isVisible())
            continue;

        const float progress = text.animation.progress();
        const float start = text.onMonster ? 0.42f : 0.85f;
        const QRectF area(0.0, height() * (start - 0.16f * progress) - 40.0, width(), 80.0);

        QColor color = text.color;
        color.setAlphaF(1.0f - progress * progress);
        painter.setPen(QColor(0, 0, 0, color.alpha()));
        painter.drawText(area.translated(2.0, 2.0), Qt::AlignCenter, text.text);
        painter.setPen(color);
        painter.drawText(area, Qt::AlignCenter, text.text);
    }
}

} // namespace dragonlair::gui
