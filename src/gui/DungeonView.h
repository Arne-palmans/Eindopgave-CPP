#ifndef DRAGONLAIR_DUNGEONVIEW_H
#define DRAGONLAIR_DUNGEONVIEW_H

#include <QElapsedTimer>
#include <QMatrix4x4>
#include <QOpenGLFunctions>
#include <QOpenGLShaderProgram>
#include <QOpenGLWidget>
#include <QTimer>

#include "Animation.h"
#include "Combat.h"
#include "MonsterModel.h"
#include "PrimitiveMesh.h"
#include "Weapon.h"

namespace dragonlair::gui {

class CombatOverlay;

/*
Vereiste 57: 57. usage of OpenGL or other 3D engine
DungeonView tekent de kerker in 3D met OpenGL 3.3 en eigen shaders. Elk monster is opgebouwd
uit kubussen, bollen en kegels met een eigen matrix. De vertex shader zet die op hun plaats, de
fragment shader berekent het flakkerende fakkellicht en het steenpatroon. De speler ziet zo welk
monster wacht, wie aanvalt en hoeveel schade een treffer deed.
*/
class DungeonView : public QOpenGLWidget, protected QOpenGLFunctions {
    Q_OBJECT

public:
    explicit DungeonView(QWidget* parent = nullptr);
    ~DungeonView() override;

    void showMonster(MonsterKind kind);
    void setInCombat(bool combat);
    void setWeapon(const Weapon& weapon);

    void playHeroAttack(const AttackReport& report);
    void playMonsterAttack(const AttackReport& report);
    void playMonsterDeath();

signals:
    // Het verslagen monster is verdwenen: het volgende mag getoond worden.
    void monsterFaded();

protected:
    void initializeGL() override;
    void paintGL() override;
    void resizeEvent(QResizeEvent* event) override;

private:
    MonsterModel model;
    MonsterKind shownKind = MonsterKind::Kobold;
    PrimitiveMesh mesh;
    CombatOverlay* overlay;
    QOpenGLShaderProgram shader;
    bool ready = false;

    QTimer frameTimer;
    QElapsedTimer clock;
    float seconds = 0.0f;

    bool inCombat = false;
    float combatBlend = 0.0f;
    Animation heroSwing;
    Animation monsterStrike;
    Animation monsterDeath;
    QVector3D bladeColor;
    float bladeGlow = 0.0f;
    float bladeLength = 0.6f;

    QMatrix4x4 projection;
    QMatrix4x4 view;

    void advanceFrame();
    void updateCamera();
    void drawPart(const ModelPart& part, const QMatrix4x4& parent);
    void drawRoom();
    void drawTorch(const QVector3D& position);
    void drawMonster();
    void drawFireBreath();
    void drawHeroWeapon();
    QMatrix4x4 jointMatrix(Joint joint) const;
};

} // namespace dragonlair::gui

#endif // DRAGONLAIR_DUNGEONVIEW_H
