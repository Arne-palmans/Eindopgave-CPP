#include "Animation.h"

#include <algorithm>
#include <cmath>

namespace dragonlair::gui {

void Animation::start(float seconds, float delay) {
    duration = seconds;
    time = -delay;
    active = true;
}

bool Animation::advance(float seconds) {
    if (!active)
        return false;

    time += seconds;
    if (time < duration)
        return false;

    active = false;
    return true;
}

float Animation::progress() const {
    return active ? std::clamp(time / duration, 0.0f, 1.0f) : 0.0f;
}

float Animation::wave() const {
    return std::sin(progress() * 3.14159265f);
}

} // namespace dragonlair::gui
