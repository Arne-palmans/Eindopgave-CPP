#ifndef DRAGONLAIR_MONSTERMODEL_H
#define DRAGONLAIR_MONSTERMODEL_H

#include <cstdint>
#include <vector>

#include <QVector3D>

#include "Monster.h"

namespace dragonlair::gui {

enum class Shape : std::uint8_t { Box, Sphere, Cone };

// Bepaalt met welke beweging een onderdeel meedoet.
enum class Joint : std::uint8_t { Body, LeftWing, RightWing, LeftArm, RightArm, Tail };

// Eén gekleurde basisvorm van een 3D-model.
struct ModelPart {
    Shape shape = Shape::Box;
    QVector3D position;
    QVector3D size;
    QVector3D rotation; // graden rond x, y en z
    QVector3D color;
    Joint joint = Joint::Body;
    float glow = 0.0f;
};

// Een monster dat uit basisvormen is opgebouwd, met de voeten op y = 0 en de blik naar +z.
class MonsterModel {
public:
    explicit MonsterModel(MonsterKind kind);

    const std::vector<ModelPart>& getParts() const { return parts; }
    float getHeight() const { return height; }

    // Het punt waarrond een gewricht draait.
    QVector3D pivotOf(Joint joint) const;

private:
    std::vector<ModelPart> parts;
    float height = 1.0f;
    float shoulderWidth = 0.3f;

    void add(const ModelPart& part) { parts.push_back(part); }

    // Voegt een onderdeel en zijn spiegelbeeld toe (armen, benen, ogen, vleugels).
    void addPair(ModelPart rightPart);

    void buildKobold();
    void buildHobgoblin();
    void buildDragon();
};

} // namespace dragonlair::gui

#endif // DRAGONLAIR_MONSTERMODEL_H
