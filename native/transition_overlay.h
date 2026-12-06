#pragma once

#include <cstdint>

namespace SAAM {
namespace TransitionOverlay {

// Initializes the shared ImGui/RenderWare backend used only for transition drawing.
bool Init();
void Shutdown();

// Safe to request from a native menu callback. The render callback consumes the request.
void StartFadeIn(uint32_t durationMs = 190);

// Called by the ImGui/RenderWare backend on its render thread.
void Draw();

} // namespace TransitionOverlay
} // namespace SAAM
