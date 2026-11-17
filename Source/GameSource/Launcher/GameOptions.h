// The graphics settings of the game in neuz.ini (the keys and values of
// Common/HwOption.cpp COption::Load/Save).
#pragma once

#include <string>

struct GraphicsOptions {
  // defaults of COption (HwOption.cpp)
  int width = 1024;
  int height = 768;
  bool fullscreen = false;
  int texture = 0; // texture: 0 high, 1 medium, 2 low
  int view = 1;    // view (terrain level of detail): 0 far, 1 medium, 2 near
  int detail = 1;  // detail (object level of detail): 0 high, 1 medium, 2 low
  int distant = 1; // distant (object view distance): 0 far, 1 medium, 2 near
  int shadow = 2;  // shadow: 0 high, 1 medium, 2 low
};

// The resolutions COption::CheckResolution accepts (others fall back to 800x600
// in full screen).
struct Resolution {
  int width;
  int height;
};
extern const Resolution kResolutions[];
extern const int kResolutionCount;

// Reads neuz.ini in the game's working folder, or ClientOptionsDefault.ini when
// the game has not saved one yet.
void LoadGraphicsOptions(const std::wstring &folder, GraphicsOptions &options);

// Writes the graphics keys into neuz.ini, keeping every other line (account,
// chat, sound ...) as it is.
bool SaveGraphicsOptions(const std::wstring &folder,
                         const GraphicsOptions &options, std::wstring &error);
