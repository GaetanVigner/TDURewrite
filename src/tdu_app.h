// Test Drive Unlimited - ReXGlue recompiled project.

#pragma once

#include <filesystem>
#include <string>

#include <rex/rex_app.h>

#include "any360/host/settings.h"
#include "any360_graphics.h"
#include "ultrawide.h"

#ifdef _WIN32
#include <windows.h>
#endif

class TduApp : public rex::ReXApp {
 public:
  using rex::ReXApp::ReXApp;

  static std::unique_ptr<rex::ui::WindowedApp> Create(rex::ui::WindowedAppContext& ctx) {
    return std::unique_ptr<TduApp>(new TduApp(ctx, "tdu", PPCImageConfig));
  }

  // The runtime's GPU unless --gpu_plugin names another.
  void OnPreSetup(rex::RuntimeConfig& config) override {
    if (config.gpu_plugin.empty()) config.gpu_plugin = "xenos";
  }

  // Any360's GPU (unless --any360_gpu=false) before the title's first Vd* call; then the system calls on any360::sys,
  // every group unless any360_sys_groups names others or none (before the title's first instruction).
  void OnPostSetup() override {
    draws_in_window_ = tdu::StartAny360GraphicsIfAsked();
    any360::host::rexglue::SetDefaultSystemGroups("all");
    any360::host::rexglue::StartSystemFromSettings(game_data_root(), user_data_root());
  }

  // The title's image is in memory and its window open, its first instruction still to come.
  void OnPreLaunchModule() override {
    if (!draws_in_window_ || !window()) return;
    tdu::SetWindowSize(window()->GetActualPhysicalWidth(), window()->GetActualPhysicalHeight());
    tdu::StartUltrawide();
  }

  void OnWindowPixelSizeChanged(uint32_t width, uint32_t height) override { tdu::SetWindowSize(width, height); }

  // The system binding's own threads (the audio pump, the XMA decoder) stop before the runtime shuts down.
  void OnShutdown() override {
    tdu::StopUltrawide();
    any360::host::rexglue::StopSystemFromSettings();
  }

  // Without --game_data_root: a game folder next to the executable, else the repository's (out/build/tdu.exe).
  void OnConfigurePaths(rex::PathConfig& paths) override {
    if (!paths.game_data_root.empty()) return;
    const std::filesystem::path exe_dir = ExecutableDirectory();
    for (const std::filesystem::path& dir : {exe_dir / "game", exe_dir / ".." / ".." / "game"}) {
      std::error_code error;
      if (std::filesystem::exists(dir / "default.xex", error)) {
        paths.game_data_root = std::filesystem::weakly_canonical(dir, error);
        return;
      }
    }
  }

 private:
  bool draws_in_window_ = false;  // Any360's GPU draws in the game's window

  static std::filesystem::path ExecutableDirectory() {
#ifdef _WIN32
    wchar_t buffer[32768];
    const unsigned long n = GetModuleFileNameW(nullptr, buffer, 32768);
    return std::filesystem::path(std::wstring(buffer, n)).parent_path();
#else
    std::error_code error;
    return std::filesystem::read_symlink("/proc/self/exe", error).parent_path();
#endif
  }
};
