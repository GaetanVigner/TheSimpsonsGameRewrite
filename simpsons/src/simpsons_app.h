// simpsons - ReXGlue Recompiled Project
//
// Customize your app by overriding virtual hooks from rex::ReXApp.

#pragma once

#include <rex/rex_app.h>
#include <rex/runtime.h>
#ifdef SIMPSONS_ANY360
#include "any360/host/settings.h"
#include "any360_graphics.h"
#endif

namespace rex::memory {
class Memory;
}

// ink_outlines.cpp: patches the ink outline constants into the loaded image.
void ApplyInkOutlineOptions(rex::memory::Memory* memory);

namespace rex::ui {
class Window;
}

// freecam.cpp: the free camera's key binds and keyboard listener.
void InitFreecam(rex::ui::Window* window);
void ShutdownFreecam(rex::ui::Window* window);

// eye_shading.cpp: patches the characters' eye shading into the loaded image.
void ApplyEyeShadingOptions(rex::memory::Memory* memory);

// physics_step.cpp: sets the Havok step threshold in the loaded image.
void ApplyPhysicsStepOptions(rex::memory::Memory* memory);

// frame_pacing.cpp: the gameplay frame rate declared to Any360 (any360_frame_rate over frame_rate).
void DeclareFrameRate();

class SimpsonsApp : public rex::ReXApp {
 public:
  using rex::ReXApp::ReXApp;

  static std::unique_ptr<rex::ui::WindowedApp> Create(
      rex::ui::WindowedAppContext& ctx) {
    return std::unique_ptr<SimpsonsApp>(new SimpsonsApp(ctx, "simpsons",
        PPCImageConfig));
  }

  void OnPostLoadXexImage() override {
    ApplyInkOutlineOptions(runtime()->memory());
    ApplyEyeShadingOptions(runtime()->memory());
    ApplyPhysicsStepOptions(runtime()->memory());
  }
  void OnPostSetup() override {
    InitFreecam(window());
#ifdef SIMPSONS_ANY360
    simpsons::StartAny360GraphicsIfAsked();
    // The system calls on any360::sys, every group unless any360_sys_groups names others or none (before the
    // title's first instruction).
    any360::host::rexglue::SetDefaultSystemGroups("all");
    DeclareFrameRate();
    any360::host::rexglue::StartSystemFromSettings(game_data_root(), user_data_root());
#endif
  }
  void OnShutdown() override {
#ifdef SIMPSONS_ANY360
    any360::host::rexglue::StopSystemFromSettings();
    simpsons::StopAny360Graphics();
#endif
    ShutdownFreecam(window());
  }

  // Override virtual hooks for customization:
  // void OnPostInitLogging() override {}
  // void OnPreSetup(rex::RuntimeConfig& config) override {}
  // void OnLoadXexImage(std::string& xex_image) override {}
  // void OnPostSetup() override {}
  // void OnCreateDialogs(rex::ui::ImGuiDrawer* drawer) override {}
  // void OnShutdown() override {}
  // void OnConfigurePaths(rex::PathConfig& paths) override {}
};
