#ifndef DRAGONLAIR_ANIMATION_H
#define DRAGONLAIR_ANIMATION_H

namespace dragonlair::gui {

// Een aflopende animatie. Zolang de tijd negatief is, wacht ze nog op haar start.
class Animation {
public:
    void start(float seconds, float delay = 0.0f);
    void stop() { active = false; }

    // Geeft true terug op het moment dat de animatie eindigt.
    bool advance(float seconds);

    bool isActive() const { return active; }
    bool isVisible() const { return active && time >= 0.0f; }

    // 0 aan het begin, 1 aan het einde.
    float progress() const;
    // 0 aan begin en einde, 1 in het midden.
    float wave() const;

private:
    float time = 0.0f;
    float duration = 1.0f;
    bool active = false;
};

} // namespace dragonlair::gui

#endif // DRAGONLAIR_ANIMATION_H
