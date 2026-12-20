#include "Valkyrie.hpp"
#include "libs/raylib/src/raylib.h"
#include "algorithm"

int main() {
  constexpr char title[20] = "Prism Patrol";
  constexpr int width = 800, height = 600;
  InitWindow(width, height, title);
  SetTargetFPS(60);

  // Retangle stores the top-left x and y, width, and height.
  Rectangle ship{377.5f, 522, 45, 33};
  Texture2D sprite = LoadValkyrie();
  float tilt = 0;

  while (!WindowShouldClose()) {
    // Cap long frames to avoid jumping through a target after a pause.
    float dt = std::min(GetFrameTime(), 3.f/30);

    int direction = IsKeyDown(KEY_RIGHT) - IsKeyDown(KEY_LEFT);
    ship.x += direction * 360 * dt;
    tilt += (direction * 11.52f - tilt) * 12 * dt;
    ship.x = std::clamp(ship.x, 0.f, width - ship.width);

    BeginDrawing();
    ClearBackground(Color{.r = 10, .g = 15, .b = 36, .a = 255});
    DrawText("PRISM PATROL", 24, 20, 24, SKYBLUE);
    DrawLine(0, (int)ship.y, width, (int)ship.y, DARKBLUE);
    DrawValkyrie(sprite, ship, tilt);
    EndDrawing();
  }
  UnloadTexture(sprite);
  CloseWindow();
  return 0;
}