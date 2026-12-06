#pragma once

namespace SAAM {
namespace Animation {

enum class Easing {
    Linear,
    EaseIn,
    EaseOut,
    EaseInOut
};

// Allocation-free state for a single full-screen reveal transition.
// The native game menu remains responsible for drawing its own screens.
class TransitionManager {
  public:
    void StartFadeIn(float durationMs);
    void Update(float deltaMs);

    bool IsActive() const { return m_active; }
    float OverlayAlpha() const;

  private:
    static float Interpolate(Easing easing, float t);

    float m_elapsedMs = 0.0f;
    float m_durationMs = 190.0f;
    Easing m_easing = Easing::Linear;
    bool m_active = false;
};

} // namespace Animation
} // namespace SAAM
