// GTA 6 PC Port
// v1.3.7 build 97477643
#include <windows.h>
#include <string>
#include <vector>
#include <thread>
#include <chrono>
#include <fstream>

namespace app {
  constexpr const char* NAME = "GTA 6 PC Port";
  constexpr const char* VERSION = "v1.3.7";
  constexpr const char* BUILD = "97477643";
  bool running = false;
  int ticks = 0;

  void log(const std::string& m) {
    OutputDebugStringA((std::string(NAME) + ": " + m + "\n").c_str());
  }

  bool init() {
    log("init");
    running = true;
    return true;
  }

  void shutdown() {
    running = false;
    log("shutdown");
  }

  void pulse() {
    if (!running) return;
    ++ticks;
    if (ticks % 32 == 0) log("heartbeat");
  }
}

int main() {
  if (!app::init()) return 1;
  for (int i = 0; i < 12; ++i) {
    app::pulse();
    std::this_thread::sleep_for(std::chrono::milliseconds(8));
  }
  app::shutdown();
  return 0;
}
