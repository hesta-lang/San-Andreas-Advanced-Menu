#include "transition_manager.h"

#include <algorithm>
#include <cmath>

namespace SAAM {
namespace Animation {

void TransitionManager::StartFadeIn(float durationMs) {
    m_elapsedMs = 0.0f;
    m_durationMs = std::isfinite(durationMs) && durationMs > 0.0f ? durationMs : 190.0f;
    m_easing = Easing::Linear;
    m_active = true;
}

void TransitionManager::Update(float deltaMs) {
    if (!m_active)
        return;

    if (!std::isfinite(deltaMs) || deltaMs < 0.0f)
        deltaMs = 0.0f;

    // Avoid a single stalled frame skipping the complete visual transition.
    deltaMs = std::min(deltaMs, 100.0f);
    m_elapsedMs = std::min(m_elapsedMs + deltaMs, m_durationMs);

    if (m_elapsedMs >= m_durationMs)
        m_active = false;
}

float TransitionManager::Interpolate(Easing easing, float t) {
    t = std::max(0.0f, std::min(t, 1.0f));

    switch (easing) {
        case Easing::Linear:
            return t;
        case Easing::EaseIn:
            return t * t;
        case Easing::EaseOut: {
            const float inverse = 1.0f - t;
            return 1.0f - inverse * inverse;
        }
        case Easing::EaseInOut:
            return t * t * (3.0f - 2.0f * t);
    }

    return t;
}

float TransitionManager::OverlayAlpha() const {
    if (!m_active)
        return 0.0f;

    const float progress = m_durationMs > 0.0f ? m_elapsedMs / m_durationMs : 1.0f;
    return 1.0f - Interpolate(m_easing, progress);
}

} // namespace Animation
} // namespace SAAM
