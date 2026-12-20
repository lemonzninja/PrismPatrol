#pragma once
#include "raylib.h"
#include <cmath>
#include <string>
#include <vector>
// Generates a GPU Texture2D from an ASCII pixel-art grid.
// Legend: '.' = transparent, '1' = primary, '2' = secondary, 'C' = core, 'W' = white.
// Each character becomes a pixelScale x pixelScale block with a 1-cell glow border.
inline Texture2D BuildSpriteFromAscii(
    const std::vector<std::string>& rows,
                                      const Color primary,
                                      const Color secondary,
                                      const Color core,
                                      const int pixelScale
) {
  const int h = static_cast<int>(rows.size());
  const int w = h > 0 ? static_cast<int>(rows[0].size()) : 1;
    // Add 1-pixel padding border on each side for the outer glow halo.
  const int imgW = (w + 2) * pixelScale;
  const int imgH = (h + 2) * pixelScale;

    Image img = GenImageColor(imgW, imgH, BLANK);

    // Pass 1: Soft outer bioluminescent aura around solid pixels (cross shape).
    const Color aura = ColorAlpha(primary, 0.28f);
    for (int r = 0; r < h; ++r) {
        for (int c = 0; c < w; ++c) {
        if (const char ch = rows[r][c]; ch != '.') {
                // Horizontal bar spanning (c-1..c+1) in padded coordinates.
                ImageDrawRectangle(&img, c * pixelScale,
                                  (r + 1) * pixelScale,
                                  pixelScale * 3,
                                  pixelScale, aura);
                // Vertical bar spanning (r-1..r+1) in padded coordinates.
                ImageDrawRectangle(&img, (c + 1) * pixelScale,
                                  r * pixelScale,
                                  pixelScale,
                                  pixelScale * 3, aura);
            }
        }
    }

    // Pass 2: Crisp pixel art body drawn on top of the aura.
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

    // Upload the CPU-side image to a GPU texture, then free the temporary image.
    const Texture2D tex = LoadTextureFromImage(img);
    UnloadImage(img);
    return tex;
}

// Builds the player's Valkyrie-X Starfighter sprite (15x11 grid at 3x scale).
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
    Color{ .r = 50, .g = 225, .b = 255, .a = 255 },  // Primary: bright cyan
    Color{ .r = 35, .g = 115, .b = 255, .a = 255 },  // Secondary: deep blue
    Color{ .r = 200, .g = 255, .b = 255, .a = 255 }, // Core: ice cyan
    3);
}

// Renders the Valkyrie ship with a subtle shield ring, animated thruster plume,
// and the rotated sprite centered on the ship's hitbox.
inline void DrawValkyrie(const Texture2D &sprite, const Rectangle ship,
                         const float tilt) {
  // Center point of the ship hitbox.
  const float x = ship.x + ship.width / 2;
  const float y = ship.y + ship.height / 2;

  // Faint circular shield/aura outline around the ship.
  DrawCircleLines(static_cast<int>(x), static_cast<int>(y), 36.f,
                  Color{.r = 0, .g = 230, .b = 255, .a = 45});

  // Animated thruster flame below the ship using additive blending for glow.
  const float plume = 12 + 6 * std::sin(static_cast<float>(GetTime()) * 45);
  BeginBlendMode(BLEND_ADDITIVE);
  DrawTriangle({.x = x - 7, .y = y + 14}, {.x = x, .y = y + 14 + plume},
               {.x = x + 7, .y = y + 14},
               Color{.r = 0, .g = 220, .b = 255, .a = 220});
  EndBlendMode();

  // Draw the ship texture centered on (x, y) and rotated by `tilt` degrees.
  const auto w = static_cast<float>(sprite.width);
  const auto h = static_cast<float>(sprite.height);
  DrawTexturePro(sprite, {.x = 0, .y = 0, .width = w, .height = h},
                 {.x = x, .y = y, .width = w, .height = h},
                 {.x = w / 2, .y = h / 2}, tilt, WHITE);
}