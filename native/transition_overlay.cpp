#include "transition_overlay.h"

#include "transition_manager.h"

#include <mod/logger.h>
#include <plugin-sdk/renderware/imgui/imgui_impl_renderware.h>

#include <algorithm>
#include <atomic>
#include <cmath>

namespace {
SAAM::Animation::TransitionManager g_transition;
std::atomic<bool> g_startRequested{false};
std::atomic<uint32_t> g_requestedDurationMs{190};
bool g_backendInitialized = false;
}

namespace SAAM {
namespace TransitionOverlay {

bool Init() {
    if (g_backendInitialized)
        return true;

    g_backendInitialized = ImGui_ImplRenderWare_Init(Draw);
    if (!g_backendInitialized)
        logger->Error("SAAM: transition renderer unavailable; native menus remain usable");
    else
        logger->Info("SAAM: transition renderer initialized");
    return g_backendInitialized;
}

void Shutdown() {
    if (!g_backendInitialized)
        return;

    ImGui_ImplRenderWare_Shutdown();
    g_backendInitialized = false;
    g_transition = Animation::TransitionManager{};
    g_startRequested.store(false, std::memory_order_release);
}

void StartFadeIn(uint32_t durationMs) {
    g_requestedDurationMs.store(durationMs, std::memory_order_relaxed);
    g_startRequested.store(true, std::memory_order_release);
}

void Draw() {
    ImGuiIO &io = ImGui::GetIO();
    const bool requested = g_startRequested.exchange(false, std::memory_order_acq_rel);
    if (requested) {
        g_transition.StartFadeIn(static_cast<float>(g_requestedDurationMs.load(std::memory_order_relaxed)));
    } else if (g_transition.IsActive()) {
        const float deltaMs = std::isfinite(io.DeltaTime) && io.DeltaTime > 0.0f ? io.DeltaTime * 1000.0f : 0.0f;
        g_transition.Update(deltaMs);
    }

    if (!g_transition.IsActive())
        return;

    const float alpha = std::clamp(g_transition.OverlayAlpha(), 0.0f, 1.0f);
    const int alphaByte = static_cast<int>(alpha * 255.0f + 0.5f);
    if (alphaByte <= 0)
        return;

    // A black foreground scrim reveals the already-switched native screen with a linear fade-in.
    ImGui::GetForegroundDrawList()->AddRectFilled(
        ImVec2(0.0f, 0.0f), io.DisplaySize, IM_COL32(0, 0, 0, alphaByte));
}

} // namespace TransitionOverlay
} // namespace SAAM
