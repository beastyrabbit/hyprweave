#pragma once

// Hyprland API that differs between the supported Hyprland versions (0.57.x and Hyprland main).
// Include this after Internals.hpp.

#include <type_traits>

#include <hyprland/src/Compositor.hpp>
#include <hyprland/src/render/Renderer.hpp>

// Hyprland main moved the fullscreen controller out of managers/ (hyprwm/Hyprland@381d6da);
// the Fullscreen namespace and its API did not change.
#if __has_include(<hyprland/src/fullscreen/FullscreenController.hpp>)
#include <hyprland/src/fullscreen/FullscreenController.hpp>
#else
#include <hyprland/src/managers/fullscreen/FullscreenController.hpp>
#endif

// Hyprland main moved the damage API off the renderer into free functions in Monitor::Damage
// (hyprwm/Hyprland@e93f3d3, @faf5181, @36b4aa1).
#if __has_include(<hyprland/src/output/Damage.hpp>)
#include <hyprland/src/output/Damage.hpp>
#define HYPRWEAVE_MONITOR_DAMAGE 1
#endif

// Hyprland main replaced the globals g_pHyprRenderer and g_pCompositor with Render::renderer()
// and Core::compositor() (hyprwm/Hyprland@3113395, @b14fb45), and moved CCompositor into Core.
// The templates below are declared, never defined or called: where the real accessor exists,
// overload resolution prefers it over a template, so the return type tells which API is there.
namespace Weave::Compat {
    struct SMissing {};
}
namespace Render {
    template <typename = void>
    Weave::Compat::SMissing renderer();
}
namespace Core {
    template <typename = void>
    Weave::Compat::SMissing compositor();
}

// The old globals, declared again so the branch naming them still compiles where they are gone.
// Odr-uses in a discarded `if constexpr` branch need no definition, so nothing links against them.
// On Hyprland main, `class CCompositor` here is an unused incomplete type, not Core::CCompositor.
class CCompositor;
extern UP<CCompositor>           g_pCompositor;
extern UP<Render::IHyprRenderer> g_pHyprRenderer;

namespace Weave::Compat {
    inline auto& renderer() {
        if constexpr (std::is_same_v<decltype(Render::renderer()), SMissing>)
            return g_pHyprRenderer;
        else
            return Render::renderer();
    }

    inline auto& compositor() {
        if constexpr (std::is_same_v<decltype(Core::compositor()), SMissing>)
            return g_pCompositor;
        else
            return Core::compositor();
    }

    inline void damageBox(const CBox& box) {
#ifdef HYPRWEAVE_MONITOR_DAMAGE
        Monitor::Damage::box(box);
#else
        renderer()->damageBox(box);
#endif
    }

    inline void damageWindow(PHLWINDOW window) {
#ifdef HYPRWEAVE_MONITOR_DAMAGE
        Monitor::Damage::window(window);
#else
        renderer()->damageWindow(window);
#endif
    }
}
