#pragma once
#include "SpriteBuilder.hpp"
#include <cmath>
#include <string>
#include <vector>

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