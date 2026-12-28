#include "MonsterModel.h"

#include <cmath>

namespace dragonlair::gui {

MonsterModel::MonsterModel(MonsterKind kind) {
    switch (kind) {
    case MonsterKind::Kobold: buildKobold(); break;
    case MonsterKind::Hobgoblin: buildHobgoblin(); break;
    case MonsterKind::AdultRedDragon: buildDragon(); break;
    }
}

QVector3D MonsterModel::pivotOf(Joint joint) const {
    switch (joint) {
    case Joint::LeftWing:
    case Joint::LeftArm: return {-shoulderWidth, height * 0.62f, 0.0f};
    case Joint::RightWing:
    case Joint::RightArm: return {shoulderWidth, height * 0.62f, 0.0f};
    case Joint::Tail: return {0.0f, height * 0.35f, -0.2f};
    case Joint::Body: break;
    }
    return {};
}

void MonsterModel::addPair(ModelPart rightPart) {
    add(rightPart);

    rightPart.position.setX(-rightPart.position.x());
    rightPart.rotation.setY(-rightPart.rotation.y());
    rightPart.rotation.setZ(-rightPart.rotation.z());
    if (rightPart.joint == Joint::RightArm)
        rightPart.joint = Joint::LeftArm;
    if (rightPart.joint == Joint::RightWing)
        rightPart.joint = Joint::LeftWing;
    add(rightPart);
}

void MonsterModel::buildKobold() {
    const QVector3D scales(0.55f, 0.27f, 0.16f);
    const QVector3D belly(0.74f, 0.50f, 0.30f);
    const QVector3D cloth(0.24f, 0.27f, 0.20f);
    const QVector3D horn(0.80f, 0.74f, 0.60f);
    const QVector3D wood(0.36f, 0.24f, 0.13f);
    const QVector3D eye(1.0f, 0.80f, 0.15f);
    height = 1.35f;
    shoulderWidth = 0.27f;

    addPair({Shape::Box, {0.15f, 0.22f, 0.0f}, {0.13f, 0.44f, 0.15f}, {}, scales});
    addPair({Shape::Box, {0.16f, 0.04f, 0.09f}, {0.16f, 0.08f, 0.32f}, {}, scales});
    add({Shape::Sphere, {0.0f, 0.66f, 0.0f}, {0.50f, 0.66f, 0.42f}, {}, scales});
    add({Shape::Sphere, {0.0f, 0.65f, 0.08f}, {0.36f, 0.54f, 0.34f}, {}, belly});
    add({Shape::Box, {0.0f, 0.43f, 0.02f}, {0.46f, 0.18f, 0.40f}, {}, cloth});

    add({Shape::Sphere, {0.0f, 1.12f, 0.06f}, {0.40f, 0.36f, 0.42f}, {}, scales});
    add({Shape::Cone, {0.0f, 1.07f, 0.33f}, {0.26f, 0.36f, 0.20f}, {90.0f, 0.0f, 0.0f}, scales});
    addPair({Shape::Sphere, {0.11f, 1.18f, 0.22f}, {0.09f, 0.09f, 0.07f}, {}, eye, Joint::Body, 1.0f});
    addPair({Shape::Cone, {0.13f, 1.36f, -0.05f}, {0.08f, 0.28f, 0.08f}, {-25.0f, 0.0f, -18.0f}, horn});

    addPair({Shape::Box, {0.32f, 0.70f, 0.07f}, {0.10f, 0.36f, 0.11f}, {-25.0f, 0.0f, 14.0f}, scales,
             Joint::RightArm});
    add({Shape::Box, {0.38f, 0.76f, 0.20f}, {0.04f, 1.35f, 0.04f}, {8.0f, 0.0f, 0.0f}, wood,
         Joint::RightArm});
    add({Shape::Cone, {0.38f, 1.52f, 0.31f}, {0.11f, 0.26f, 0.06f}, {8.0f, 0.0f, 0.0f},
         {0.62f, 0.65f, 0.68f}, Joint::RightArm});

    for (int i = 0; i < 5; ++i) {
        const float width = 0.20f - 0.033f * static_cast<float>(i);
        add({Shape::Sphere, {0.0f, 0.42f - 0.07f * i, -0.22f - 0.15f * i}, {width, width, 0.24f}, {},
             scales, Joint::Tail});
    }
}

void MonsterModel::buildHobgoblin() {
    const QVector3D skin(0.72f, 0.36f, 0.17f);
    const QVector3D armor(0.27f, 0.28f, 0.33f);
    const QVector3D trim(0.55f, 0.13f, 0.12f);
    const QVector3D leather(0.25f, 0.16f, 0.10f);
    const QVector3D steel(0.70f, 0.73f, 0.77f);
    const QVector3D eye(1.0f, 0.35f, 0.10f);
    height = 1.95f;
    shoulderWidth = 0.42f;

    addPair({Shape::Box, {0.19f, 0.42f, 0.0f}, {0.22f, 0.84f, 0.25f}, {}, leather});
    addPair({Shape::Box, {0.19f, 0.08f, 0.07f}, {0.25f, 0.16f, 0.42f}, {}, armor});
    add({Shape::Box, {0.0f, 1.13f, 0.0f}, {0.68f, 0.68f, 0.38f}, {}, armor});
    add({Shape::Box, {0.0f, 1.12f, 0.20f}, {0.22f, 0.70f, 0.04f}, {}, trim});
    add({Shape::Box, {0.0f, 0.78f, 0.0f}, {0.70f, 0.12f, 0.42f}, {}, leather});
    addPair({Shape::Sphere, {0.44f, 1.43f, 0.0f}, {0.34f, 0.28f, 0.38f}, {}, armor});
    addPair({Shape::Cone, {0.50f, 1.62f, 0.0f}, {0.09f, 0.22f, 0.09f}, {0.0f, 0.0f, -20.0f}, steel});

    add({Shape::Sphere, {0.0f, 1.72f, 0.03f}, {0.38f, 0.44f, 0.38f}, {}, skin});
    add({Shape::Sphere, {0.0f, 1.83f, -0.01f}, {0.44f, 0.34f, 0.44f}, {}, armor});
    add({Shape::Cone, {0.0f, 2.08f, -0.02f}, {0.09f, 0.26f, 0.22f}, {}, trim});
    addPair({Shape::Cone, {0.27f, 1.74f, 0.0f}, {0.12f, 0.30f, 0.05f}, {0.0f, 0.0f, -70.0f}, skin});
    addPair({Shape::Sphere, {0.09f, 1.70f, 0.20f}, {0.08f, 0.05f, 0.05f}, {}, eye, Joint::Body, 1.0f});
    addPair({Shape::Cone, {0.07f, 1.59f, 0.20f}, {0.04f, 0.10f, 0.04f}, {}, {0.9f, 0.86f, 0.74f}});

    addPair({Shape::Box, {0.49f, 1.08f, 0.10f}, {0.17f, 0.62f, 0.19f}, {-24.0f, 0.0f, 6.0f}, skin,
             Joint::RightArm});
    add({Shape::Box, {0.53f, 0.86f, 0.30f}, {0.26f, 0.05f, 0.08f}, {}, leather, Joint::RightArm});
    add({Shape::Box, {0.53f, 1.38f, 0.36f}, {0.10f, 1.02f, 0.03f}, {6.0f, 0.0f, 0.0f}, steel,
         Joint::RightArm});
    add({Shape::Sphere, {-0.55f, 0.95f, 0.32f}, {0.68f, 0.68f, 0.12f}, {}, trim, Joint::LeftArm});
    add({Shape::Sphere, {-0.55f, 0.95f, 0.37f}, {0.20f, 0.20f, 0.12f}, {}, steel, Joint::LeftArm});
}

void MonsterModel::buildDragon() {
    const QVector3D scales(0.60f, 0.08f, 0.06f);
    const QVector3D dark(0.33f, 0.05f, 0.05f);
    const QVector3D belly(0.86f, 0.55f, 0.24f);
    const QVector3D horn(0.24f, 0.20f, 0.18f);
    const QVector3D membrane(0.72f, 0.20f, 0.08f);
    const QVector3D eye(1.0f, 0.85f, 0.20f);
    height = 2.9f;
    shoulderWidth = 0.45f;

    addPair({Shape::Sphere, {0.58f, 0.62f, -0.15f}, {0.62f, 0.95f, 0.85f}, {}, scales});
    addPair({Shape::Box, {0.62f, 0.10f, 0.25f}, {0.40f, 0.20f, 0.65f}, {}, dark});
    addPair({Shape::Cone, {0.75f, 0.08f, 0.66f}, {0.10f, 0.22f, 0.10f}, {90.0f, 0.0f, 0.0f}, horn});
    addPair({Shape::Cone, {0.52f, 0.08f, 0.66f}, {0.10f, 0.22f, 0.10f}, {90.0f, 0.0f, 0.0f}, horn});

    add({Shape::Sphere, {0.0f, 1.10f, 0.0f}, {1.15f, 1.50f, 1.15f}, {-12.0f, 0.0f, 0.0f}, scales});
    add({Shape::Sphere, {0.0f, 1.10f, 0.17f}, {0.80f, 1.30f, 0.95f}, {-12.0f, 0.0f, 0.0f}, belly});

    // Nek: een boog van bollen van de borst naar de kop.
    for (int i = 0; i < 6; ++i) {
        const float step = static_cast<float>(i) / 5.0f;
        const float width = 0.62f - 0.22f * step;
        const float forward = 0.18f + 0.42f * std::sin(step * 1.6f);
        add({Shape::Sphere, {0.0f, 1.65f + 0.85f * step, forward}, {width, 0.46f, width}, {}, scales});
        add({Shape::Cone, {0.0f, 1.80f + 0.88f * step, forward - width * 0.48f}, {0.09f, 0.26f, 0.16f},
             {-50.0f, 0.0f, 0.0f}, dark});
    }

    add({Shape::Sphere, {0.0f, 2.62f, 0.72f}, {0.56f, 0.46f, 0.66f}, {}, scales});
    add({Shape::Box, {0.0f, 2.58f, 1.10f}, {0.34f, 0.18f, 0.56f}, {4.0f, 0.0f, 0.0f}, scales});
    add({Shape::Box, {0.0f, 2.39f, 1.02f}, {0.28f, 0.10f, 0.54f}, {14.0f, 0.0f, 0.0f}, dark});
    add({Shape::Sphere, {0.0f, 2.46f, 0.98f}, {0.22f, 0.12f, 0.40f}, {}, {1.0f, 0.45f, 0.08f},
         Joint::Body, 0.9f});
    addPair({Shape::Cone, {0.12f, 2.46f, 1.32f}, {0.05f, 0.13f, 0.05f}, {180.0f, 0.0f, 0.0f},
             {0.95f, 0.92f, 0.82f}});
    addPair({Shape::Sphere, {0.20f, 2.72f, 0.94f}, {0.11f, 0.09f, 0.12f}, {}, eye, Joint::Body, 1.0f});
    addPair({Shape::Cone, {0.20f, 2.94f, 0.48f}, {0.13f, 0.62f, 0.13f}, {-52.0f, 0.0f, -14.0f}, horn});
    addPair({Shape::Cone, {0.29f, 2.66f, 0.52f}, {0.09f, 0.32f, 0.09f}, {-65.0f, 0.0f, -35.0f}, horn});

    addPair({Shape::Box, {0.52f, 1.42f, 0.48f}, {0.17f, 0.56f, 0.18f}, {-40.0f, 0.0f, 12.0f}, scales,
             Joint::RightArm});
    addPair({Shape::Cone, {0.57f, 1.18f, 0.74f}, {0.14f, 0.24f, 0.14f}, {115.0f, 0.0f, 0.0f}, horn,
             Joint::RightArm});

    // Vleugels: een arm, drie vingers en het vlies ertussen.
    addPair({Shape::Box, {0.95f, 2.12f, -0.35f}, {1.25f, 0.13f, 0.13f}, {0.0f, 0.0f, 32.0f}, dark,
             Joint::RightWing});
    for (int i = 0; i < 3; ++i) {
        const float angle = 8.0f - 27.0f * static_cast<float>(i);
        const float radians = angle * 3.14159f / 180.0f;
        const float length = 1.75f - 0.18f * static_cast<float>(i);
        const QVector3D wrist(1.45f, 2.44f, -0.35f);
        const QVector3D middle =
            wrist + QVector3D(std::cos(radians), std::sin(radians), 0.0f) * (length / 2.0f);
        addPair({Shape::Box, middle, {length, 0.07f, 0.07f}, {0.0f, 0.0f, angle}, dark,
                 Joint::RightWing});
        addPair({Shape::Box, middle - QVector3D(0.18f, 0.28f, 0.02f), {length * 0.92f, 0.62f, 0.025f},
                 {0.0f, 0.0f, angle - 11.0f}, membrane, Joint::RightWing});
    }
    addPair({Shape::Box, {1.02f, 1.80f, -0.38f}, {1.10f, 0.75f, 0.025f}, {0.0f, 0.0f, 22.0f}, membrane,
             Joint::RightWing});

    for (int i = 0; i < 9; ++i) {
        const float index = static_cast<float>(i);
        const float width = 0.62f - 0.06f * index;
        add({Shape::Sphere,
             {0.35f * std::sin(index * 0.55f), 0.62f - 0.055f * index, -0.55f - 0.27f * index},
             {width, width, 0.48f}, {}, scales, Joint::Tail});
    }
}

} // namespace dragonlair::gui
