#pragma once
#include "raylib.h"
#include <cmath>
#include <string>
#include <vector>

inline Texture2D BuildSpriteFromAscii(
  const std::vector<std::string>& rows,
  const Color primary,
  const Color secondary,
  const Color core,
  const int pixelScale
  ) {
  const int h = static_cast<int>(rows.size());
  const int w = h > 0 ? static_cast<int>(rows[0].size() ) : 1;

  int imgW = (w + 2) * pixelScale;
  int imgH = (h + 2) * pixelScale;

  Image img = GenImageColor(imgW, imgH, BLANK);

  Color aura = ColorAlpha(primary, 0.28f);
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      char ch = rows[r][c];
      if (ch != '.') {
        ImageDrawRectangle(&img, c * pixelScale, (r + 1) * pixelScale,
          pixelScale * 3, pixelScale, aura);
        ImageDrawRectangle(&img, (c + 1) * pixelScale, r * pixelScale,
          pixelScale, pixelScale * 3, aura);
      }
    }
  }

  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      char ch = rows[r][c];
      if (ch == '.') continue;
      Color col = primary;
      if (ch == '2') col = secondary;
      else if (ch == 'C') col = core;
      else if (ch == 'W') col = WHITE;

      int px = (c + 1) * pixelScale;
      int py = (r + 1) * pixelScale;
      ImageDrawRectangle(&img, px, py, pixelScale, pixelScale, col);
    }
  }

  Texture2D tex = LoadTextureFromImage(img);
  UnloadImage(img);
  return tex;
}

inline Texture2D LoadValkyrie() {
  return BuildSpriteFromAscii({
    ".......W.......",
    "......1C1......",
    "......1C1......",
    "...2..1C1..2...",
    "..12.12C21.21..",
    "..1212CCC2121..",
    ".12222CWC22221.",
    "122122CCC221221",
    "121.1122211.121",
    "11...1...1...11",
    ".....2...2....."
  },
  Color{.r = 50, .g = 225, .b = 255, .a = 255},
  Color{.r = 35, .g = 115, .b = 255, .a = 255},
  Color{.r = 200, .g = 255, .b = 255, .a = 255}, 3);
}

inline void DrawValkyrie(Texture2D sprite, Rectangle ship, float tilt) {
  float x = ship.x + ship.width/2;
  float y = ship.y + ship.height/2;

  DrawCircleLines(static_cast<int>(x), static_cast<int>(y), 36,
    Color{.r = 0, .g = 230, .b = 255, .a = 45});
  float plume = 12 + 6 * std::sin((float) GetTime() * 45);
  BeginBlendMode(BLEND_ADDITIVE);
  DrawTriangle({.x = x - 7, .y = y + 14},
                {.x = x, .y = y + 14 + plume},
                {.x = x + 7, .y = y + 14},
                Color{.r = 0, .g = 220, .b = 255, .a = 220});
  EndBlendMode();
  float w = (float)sprite.width, h = (float)sprite.height;
  DrawTexturePro(sprite, {0,0,w,h}, {x,y,w,h}, {w/2,h/2}, tilt, WHITE);
}