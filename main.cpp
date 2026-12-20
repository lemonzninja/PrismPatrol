#include "Valkyrie.hpp"
#include "libs/raylib/src/raylib.h"
#include "algorithm"

int main() {
  constexpr char title[20] = "Prism Patrol";
  constexpr int width = 800, height = 600;
  InitWindow(width, height, title);
  SetTargetFPS(60);

  // Retangle stores the top-left x and y, width, and height.
  Rectangle ship{.x = 377.5f, .y = 522, .width = 45, .height = 33};
  const Texture2D sprite = LoadValkyrie();
  float tilt = 0;
  Rectangle bolt{.x = 0, .y = 0, .width = 6, .height = 16};
  bool firing = false;

  // Enemy
  constexpr float enemyWidth = 40;
  Rectangle enemy{
    .x = (width - enemyWidth) / 2,
    .y = 100,
    .width = enemyWidth,
    .height = 30
  };

  bool enemyAlive = true;

  while (!WindowShouldClose()) {
    // Cap long frames to avoid jumping through a target after a pause.
    const float dt = std::min(GetFrameTime(), 1.f/30);

    int direction = (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D))
    - (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A));

    ship.x += direction * 360 * dt;
    tilt += (direction * 11.52f - tilt) * 12 * dt;
    ship.x = std::clamp(ship.x, 0.f, width - ship.width);

    if (!firing && IsKeyPressed(KEY_SPACE)) {
      bolt.x = ship.x + (ship.width - bolt.width)/2;
      bolt.y = ship.y - bolt.height;
      firing = true;
    }
    if (firing) {
      bolt.y -= 600 * dt;
      if (bolt.y + bolt.height < 0) firing = false;
    }


    BeginDrawing();
    ClearBackground(Color{.r = 10, .g = 15, .b = 36, .a = 255});
    DrawText("PRISM PATROL", 24, 20, 24, SKYBLUE);
    DrawLine(0, static_cast<int>(ship.y), width,
            static_cast<int>(ship.y), DARKBLUE);
    DrawValkyrie(sprite, ship, tilt);
    if (enemyAlive) {
      DrawRectangleRec(enemy, GREEN);
    }
    if (firing) DrawRectangleRec(bolt, YELLOW);
    EndDrawing();
  }
  UnloadTexture(sprite);
  CloseWindow();
  return 0;
}