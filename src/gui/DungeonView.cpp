#include "DungeonView.h"

#include <algorithm>
#include <array>
#include <cmath>

#include <QResizeEvent>

#include "CombatOverlay.h"

namespace dragonlair::gui {

namespace {

constexpr float gateDepth = 5.5f;

const char* const vertexSource = R"(#version 330 core
layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;
uniform mat4 viewProjection;
uniform mat4 model;
uniform mat3 normalMatrix;
out vec3 worldPosition;
out vec3 worldNormal;
void main() {
    vec4 world = model * vec4(position, 1.0);
    worldPosition = world.xyz;
    worldNormal = normalMatrix * normal;
    gl_Position = viewProjection * world;
}
)";

const char* const fragmentSource = R"(#version 330 core
in vec3 worldPosition;
in vec3 worldNormal;
uniform vec3 color;
uniform float opacity;
uniform float glow;
uniform float stone;
uniform vec3 tint;
uniform vec3 eye;
uniform vec3 torches[4];
uniform float flicker;
uniform float fireLight;
out vec4 result;

float noise(vec2 p) { return fract(sin(dot(p, vec2(12.9898, 78.233))) * 43758.5453); }

// Rijen stenen met donkere voegen, berekend uit de positie in de wereld.
vec3 stoneColor(vec3 n) {
    vec2 p = abs(n.y) > 0.5 ? worldPosition.xz * 0.8
           : abs(n.x) > 0.5 ? worldPosition.zy : worldPosition.xy;
    p *= vec2(1.0, 1.7);
    float row = floor(p.y);
    p.x += 0.5 * mod(row, 2.0);
    vec2 cell = fract(p);
    float edge = min(min(cell.x, 1.0 - cell.x), min(cell.y, 1.0 - cell.y) * 0.7);
    float shade = 0.75 + 0.35 * noise(vec2(floor(p.x), row));
    return color * shade * mix(0.35, 1.0, smoothstep(0.01, 0.05, edge));
}

void main() {
    vec3 n = normalize(worldNormal);
    vec3 base = mix(color, stoneColor(n), stone);

    vec3 light = vec3(0.13, 0.13, 0.18) * (0.75 + 0.25 * n.y);
    for (int i = 0; i < 4; ++i) {
        vec3 toLight = torches[i] - worldPosition;
        float distanceSquared = dot(toLight, toLight);
        float facing = max(dot(n, normalize(toLight)), 0.0);
        light += vec3(1.0, 0.62, 0.32) * flicker * facing * 5.5 / (1.0 + distanceSquared * 0.55);
    }

    // Zacht licht vanaf de speler, zodat de voorkant van het monster zichtbaar blijft.
    vec3 toEye = eye - worldPosition;
    light += vec3(0.55, 0.52, 0.50) * max(dot(n, normalize(toEye)), 0.0)
             / (1.0 + dot(toEye, toEye) * 0.035);
    light += vec3(1.0, 0.35, 0.08) * fireLight;

    vec3 shaded = mix(base * light, color * 1.25, glow) + tint;
    float fog = exp(-max(length(toEye) - 5.0, 0.0) * 0.075);
    result = vec4(mix(vec3(0.025, 0.02, 0.025), shaded, max(fog, glow)), opacity);
}
)";

float smooth(float from, float to, float value) {
    const float t = std::clamp((value - from) / (to - from), 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

const std::array<QVector3D, 4> torchPositions = {
    QVector3D(-2.45f, 2.5f, gateDepth + 0.75f), QVector3D(2.45f, 2.5f, gateDepth + 0.75f),
    QVector3D(-3.0f, 2.7f, -1.2f), QVector3D(3.0f, 2.7f, -1.2f)};

} // namespace

DungeonView::DungeonView(QWidget* parent) : QOpenGLWidget(parent), model(MonsterKind::Kobold), overlay(new CombatOverlay(this)) {
    setMinimumSize(480, 360);
    setWeapon(Weapon());

    connect(&frameTimer, &QTimer::timeout, this, &DungeonView::advanceFrame);
    clock.start();
    frameTimer.start(16);
}

DungeonView::~DungeonView() {
    if (context() == nullptr)
        return;

    // Buffers op de videokaart mogen enkel verwijderd worden als hun context actief is.
    makeCurrent();
    mesh.destroy();
    shader.removeAllShaders();
    doneCurrent();
}

void DungeonView::showMonster(MonsterKind kind) {
    if (kind != shownKind) {
        model = MonsterModel(kind);
        shownKind = kind;
    }
    monsterDeath.stop();
}

void DungeonView::setInCombat(bool combat) {
    inCombat = combat;
}

void DungeonView::setWeapon(const Weapon& weapon) {
    const bool burning = weapon.getName() == "Flame Tongue";
    const bool rusty = weapon.getName() == Weapon().getName();

    bladeGlow = burning ? 0.75f : 0.0f;
    bladeLength = rusty ? 0.55f : 0.75f;
    if (burning)
        bladeColor = {1.0f, 0.42f, 0.08f};
    else
        bladeColor = rusty ? QVector3D(0.45f, 0.30f, 0.21f) : QVector3D(0.72f, 0.75f, 0.80f);
}

void DungeonView::playHeroAttack(const AttackReport& report) {
    heroSwing.start(0.4f);
    overlay->showDamage(report, true, 0.15f);
}

void DungeonView::playMonsterAttack(const AttackReport& report) {
    // Het monster slaat terug net nadat de held gezwaaid heeft.
    const float delay = heroSwing.isActive() ? 0.45f : 0.0f;
    monsterStrike.start(0.6f, delay);
    overlay->showDamage(report, false, delay + 0.25f);
}

void DungeonView::playMonsterDeath() {
    monsterDeath.start(1.0f, 0.25f);
}

void DungeonView::advanceFrame() {
    // Na een pauze (bv. venster geminimaliseerd) mag de animatie niet verspringen.
    const float elapsed = std::min(static_cast<float>(clock.restart()) / 1000.0f, 0.1f);
    seconds += elapsed;

    const float target = inCombat || monsterDeath.isActive() ? 1.0f : 0.0f;
    const float step = elapsed / 1.1f;
    combatBlend += std::clamp(target - combatBlend, -step, step);

    heroSwing.advance(elapsed);
    monsterStrike.advance(elapsed);
    overlay->setFlash(monsterStrike.wave());
    overlay->advance(elapsed);

    if (monsterDeath.advance(elapsed))
        emit monsterFaded();

    update();
}

void DungeonView::initializeGL() {
    initializeOpenGLFunctions();

    ready = shader.addShaderFromSourceCode(QOpenGLShader::Vertex, vertexSource) &&
            shader.addShaderFromSourceCode(QOpenGLShader::Fragment, fragmentSource) && shader.link();
    if (ready)
        mesh.upload(*this);
    else
        overlay->setNotice("The 3D view needs OpenGL 3.3.\nYou can still play with the buttons.");
}

void DungeonView::resizeEvent(QResizeEvent* event) {
    QOpenGLWidget::resizeEvent(event);
    overlay->setGeometry(rect());
}

void DungeonView::updateCamera() {
    const float fightDistance = shownKind == MonsterKind::AdultRedDragon ? 5.0f : 3.5f;
    const float walk = smooth(0.25f, 1.0f, combatBlend);
    const float shake = monsterStrike.wave() * 0.05f * std::sin(seconds * 70.0f);

    const QVector3D eye(0.12f * std::sin(seconds * 0.5f) + shake,
                        1.75f + 0.03f * std::sin(seconds * 1.3f) + shake,
                        10.8f + (fightDistance - 10.8f) * walk);
    const QVector3D target(0.0f, 1.7f + (model.getHeight() * 0.58f - 1.7f) * walk, 0.0f);

    projection.setToIdentity();
    projection.perspective(50.0f, static_cast<float>(width()) / static_cast<float>(std::max(1, height())),
                           0.05f, 60.0f);
    view.setToIdentity();
    view.lookAt(eye, target, {0.0f, 1.0f, 0.0f});

    shader.setUniformValue("viewProjection", projection * view);
    shader.setUniformValue("eye", eye);
}

void DungeonView::paintGL() {
    glClearColor(0.025f, 0.02f, 0.025f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (ready) {
        // Qt kan deze instellingen tussen twee beelden wijzigen, dus ze worden telkens gezet.
        glEnable(GL_DEPTH_TEST);
        glDepthMask(GL_TRUE);
        glDepthFunc(GL_LESS);
        glDisable(GL_CULL_FACE);
        glEnable(GL_BLEND);
        // Het beeld zelf blijft ondoorzichtig (alpha 1), anders schemert het venster erdoor.
        glBlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ZERO, GL_ONE);

        shader.bind();
        mesh.bind();

        const bool breathing = shownKind == MonsterKind::AdultRedDragon;
        shader.setUniformValueArray("torches", torchPositions.data(),
                                    static_cast<int>(torchPositions.size()));
        shader.setUniformValue("flicker", 0.92f + 0.08f * std::sin(seconds * 11.0f) *
                                                      std::sin(seconds * 7.3f));
        shader.setUniformValue("fireLight", breathing ? 0.5f * monsterStrike.wave() : 0.0f);
        shader.setUniformValue("tint", QVector3D());
        shader.setUniformValue("opacity", 1.0f);
        shader.setUniformValue("stone", 0.0f);

        updateCamera();
        drawRoom();
        drawMonster();
        drawHeroWeapon();

        mesh.release();
        shader.release();
    }
}

void DungeonView::drawPart(const ModelPart& part, const QMatrix4x4& parent) {
    QMatrix4x4 matrix = parent;
    matrix.translate(part.position);
    matrix.rotate(part.rotation.z(), 0.0f, 0.0f, 1.0f);
    matrix.rotate(part.rotation.y(), 0.0f, 1.0f, 0.0f);
    matrix.rotate(part.rotation.x(), 1.0f, 0.0f, 0.0f);
    matrix.scale(part.size);

    shader.setUniformValue("model", matrix);
    shader.setUniformValue("normalMatrix", matrix.normalMatrix());
    shader.setUniformValue("color", part.color);
    shader.setUniformValue("glow", part.glow);
    mesh.draw(*this, part.shape);
}

void DungeonView::drawTorch(const QVector3D& position) {
    const QMatrix4x4 world;
    const float dance = 0.03f * std::sin(seconds * 9.0f + position.x());

    drawPart({Shape::Box, position - QVector3D(0.0f, 0.42f, 0.0f), {0.09f, 0.55f, 0.09f}, {},
              {0.25f, 0.16f, 0.09f}}, world);
    drawPart({Shape::Cone, position + QVector3D(dance, 0.06f, 0.0f), {0.24f, 0.46f + dance, 0.24f}, {},
              {1.0f, 0.42f, 0.08f}, Joint::Body, 1.0f}, world);
    drawPart({Shape::Cone, position + QVector3D(-dance, 0.0f, 0.03f), {0.13f, 0.27f, 0.13f}, {},
              {1.0f, 0.85f, 0.35f}, Joint::Body, 1.0f}, world);
}

void DungeonView::drawRoom() {
    const QMatrix4x4 world;
    const QVector3D wall(0.44f, 0.41f, 0.40f);
    const QVector3D floor(0.36f, 0.33f, 0.31f);
    const QVector3D iron(0.20f, 0.20f, 0.23f);

    shader.setUniformValue("stone", 1.0f);
    drawPart({Shape::Box, {0.0f, -0.1f, 3.0f}, {18.0f, 0.2f, 22.0f}, {}, floor}, world);
    drawPart({Shape::Box, {0.0f, 2.6f, -4.6f}, {9.0f, 5.4f, 0.4f}, {}, wall}, world);
    drawPart({Shape::Box, {0.0f, 5.2f, 0.4f}, {9.0f, 0.3f, 10.2f}, {}, wall}, world);
    for (const float side : {-1.0f, 1.0f}) {
        drawPart({Shape::Box, {4.4f * side, 2.6f, 0.4f}, {0.4f, 5.4f, 10.2f}, {}, wall}, world);
        drawPart({Shape::Box, {3.5f * side, 2.6f, -2.0f}, {0.7f, 5.4f, 0.7f}, {}, wall}, world);
        // Muur met de poort: links, rechts en boven de opening.
        drawPart({Shape::Box, {5.2f * side, 2.7f, gateDepth}, {7.0f, 5.6f, 0.7f}, {}, wall}, world);
    }
    drawPart({Shape::Box, {0.0f, 4.45f, gateDepth}, {3.6f, 2.1f, 0.72f}, {}, wall}, world);
    shader.setUniformValue("stone", 0.0f);

    // Het valhek gaat omhoog als het gevecht begint.
    const float lift = 3.6f * smooth(0.0f, 0.45f, combatBlend);
    if (lift < 3.5f) {
        for (int i = -4; i <= 4; ++i)
            drawPart({Shape::Box, {0.38f * static_cast<float>(i), 1.75f + lift, gateDepth},
                      {0.07f, 3.5f, 0.07f}, {}, iron}, world);
        for (int i = 0; i < 4; ++i)
            drawPart({Shape::Box, {0.0f, 0.5f + 0.8f * static_cast<float>(i) + lift, gateDepth},
                      {3.4f, 0.07f, 0.09f}, {}, iron}, world);
    }

    for (const QVector3D& position : torchPositions)
        drawTorch(position);

    if (shownKind == MonsterKind::AdultRedDragon) {
        // De goudschat van de draak.
        const QVector3D gold(0.95f, 0.70f, 0.20f);
        for (const float side : {-1.0f, 1.0f})
            drawPart({Shape::Sphere, {2.3f * side, 0.0f, -2.8f}, {2.6f, 1.5f, 1.8f}, {}, gold}, world);
        for (int i = 0; i < 26; ++i) {
            const float index = static_cast<float>(i);
            const float x = 3.2f * std::sin(index * 2.4f);
            drawPart({Shape::Sphere, {x, 0.03f, -1.9f + 0.9f * std::cos(index * 1.7f)},
                      {0.20f, 0.06f, 0.20f}, {}, gold}, world);
        }
    }
}

QMatrix4x4 DungeonView::jointMatrix(Joint joint) const {
    const float strike = monsterStrike.wave();
    const float flap = std::sin(seconds * 2.2f);
    const QVector3D pivot = model.pivotOf(joint);

    QMatrix4x4 matrix;
    matrix.translate(pivot);
    switch (joint) {
    case Joint::RightArm: matrix.rotate(4.0f * flap + 38.0f * strike, 1.0f, 0.0f, 0.0f); break;
    case Joint::LeftArm: matrix.rotate(-4.0f * flap - 12.0f * strike, 1.0f, 0.0f, 0.0f); break;
    case Joint::RightWing: matrix.rotate(8.0f * flap + 16.0f * strike, 0.0f, 0.0f, 1.0f); break;
    case Joint::LeftWing: matrix.rotate(-8.0f * flap - 16.0f * strike, 0.0f, 0.0f, 1.0f); break;
    case Joint::Tail: matrix.rotate(14.0f * std::sin(seconds * 1.6f), 0.0f, 1.0f, 0.0f); break;
    case Joint::Body: break;
    }
    matrix.translate(-pivot);
    return matrix;
}

void DungeonView::drawMonster() {
    const float death = monsterDeath.progress();
    const float hit = heroSwing.wave();
    const bool flying = shownKind == MonsterKind::AdultRedDragon;

    // Schaduw op de grond.
    shader.setUniformValue("opacity", 0.55f * (1.0f - death));
    const float shadow = model.getHeight() * 0.75f;
    drawPart({Shape::Sphere, {0.0f, 0.012f, 0.0f}, {shadow, 0.01f, shadow}, {}, {}}, QMatrix4x4());

    QMatrix4x4 body;
    body.translate(0.0f, 0.0f, (flying ? 0.35f : 0.9f) * monsterStrike.wave() - 0.18f * hit);
    body.rotate(-84.0f * death * death, 1.0f, 0.0f, 0.0f);
    body.rotate(4.0f * std::sin(seconds * 0.9f), 0.0f, 1.0f, 0.0f);
    body.scale(1.0f, 1.0f + 0.014f * std::sin(seconds * 2.2f), 1.0f);

    // Rood oplichten bij een treffer en vervagen na de dood.
    shader.setUniformValue("tint", QVector3D(0.45f, 0.08f, 0.04f) * hit);
    shader.setUniformValue("opacity", 1.0f - smooth(0.55f, 1.0f, death));
    for (const ModelPart& part : model.getParts())
        drawPart(part, body * jointMatrix(part.joint));
    shader.setUniformValue("tint", QVector3D());

    if (flying && monsterStrike.isVisible())
        drawFireBreath();
    shader.setUniformValue("opacity", 1.0f);
}

void DungeonView::drawFireBreath() {
    const float reach = monsterStrike.progress();
    const QVector3D mouth(0.0f, 2.42f, 1.65f);
    const QVector3D direction(0.0f, -0.28f, 1.0f);

    // Vlammen verbergen elkaar niet, dus ze schrijven geen diepte.
    glDepthMask(GL_FALSE);
    for (int i = 0; i < 22; ++i) {
        const float index = static_cast<float>(i);
        const float distance = reach * 2.1f * index / 21.0f;
        const float size = 0.10f + 0.16f * distance;
        const QVector3D swirl(std::sin(index * 2.1f + seconds * 20.0f) * size * 0.5f,
                              std::cos(index * 1.7f + seconds * 17.0f) * size * 0.4f, 0.0f);
        shader.setUniformValue("opacity", 0.55f * monsterStrike.wave());
        drawPart({Shape::Sphere, mouth + direction * distance + swirl, {size, size, size}, {},
                  {1.0f, 0.75f - 0.025f * index, 0.12f}, Joint::Body, 1.0f}, QMatrix4x4());
    }
    glDepthMask(GL_TRUE);
}

void DungeonView::drawHeroWeapon() {
    const float raise = smooth(0.7f, 1.0f, combatBlend);
    if (raise <= 0.0f)
        return;

    // Het zwaard hangt vast aan de camera en mag niet in de muur verdwijnen.
    glClear(GL_DEPTH_BUFFER_BIT);

    const float swing = heroSwing.wave();
    QMatrix4x4 hand = view.inverted();
    hand.translate(0.46f - 0.42f * swing, -0.52f - 0.6f * (1.0f - raise) + 0.16f * swing, -1.1f);
    hand.rotate(12.0f + 62.0f * swing, 0.0f, 0.0f, 1.0f);
    hand.rotate(-28.0f - 38.0f * swing, 1.0f, 0.0f, 0.0f);

    const QVector3D leather(0.30f, 0.19f, 0.11f);
    const QVector3D brass(0.72f, 0.54f, 0.22f);
    drawPart({Shape::Box, {0.0f, 0.0f, 0.0f}, {0.045f, 0.20f, 0.045f}, {}, leather}, hand);
    drawPart({Shape::Sphere, {0.0f, -0.12f, 0.0f}, {0.07f, 0.07f, 0.07f}, {}, brass}, hand);
    drawPart({Shape::Box, {0.0f, 0.11f, 0.0f}, {0.24f, 0.035f, 0.055f}, {}, brass}, hand);
    drawPart({Shape::Box, {0.0f, 0.12f + bladeLength / 2.0f, 0.0f}, {0.065f, bladeLength, 0.016f}, {},
              bladeColor, Joint::Body, bladeGlow}, hand);
    drawPart({Shape::Cone, {0.0f, 0.17f + bladeLength, 0.0f}, {0.065f, 0.10f, 0.016f}, {}, bladeColor,
              Joint::Body, bladeGlow}, hand);
}

} // namespace dragonlair::gui
