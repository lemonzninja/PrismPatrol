#include "Valkyrie.hpp"
#include "libs/raylib/src/raylib.h"
#include "algorithm"

int main() {
  // Initialize the game window and lock the simulation to 60 FPS.
  constexpr char title[20] = "Prism Patrol";
  constexpr int width = 800, height = 600;
  InitWindow(width, height, title);
  SetTargetFPS(60);

  // Player ship state. Rectangle stores top-left (x, y), width, and height.
  Rectangle ship{.x = 377.5f, .y = 522, .width = 45, .height = 33};
  const Texture2D sprite = LoadValkyrie();
  float tilt = 0; // Visual bank angle (in degrees) when strafing left/right.

  // Single active player projectile (laser bolt).
  Rectangle bolt{.x = 0, .y = 0, .width = 6, .height = 16};
  bool firing = false;

  // Target enemy, centered horizontally near the top of the screen.
  constexpr float enemyWidth = 40;
  Rectangle enemy{
    .x = (width - enemyWidth) / 2,
    .y = 100,
    .width = enemyWidth,
    .height = 30
  };
  bool enemyAlive = true;

  // Main game loop: runs once per frame until the window is closed.
  while (!WindowShouldClose()) {
    // Cap long frames to avoid jumping through a target after a pause.
    const float dt = std::min(GetFrameTime(), 1.f/30);

    // Compute horizontal input: -1 (left), 0 (none/both), or +1 (right).
    int direction = (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D))
    - (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A));

    // Move ship horizontally, smoothly ease tilt toward the target bank angle,
    // and keep the ship inside the window bounds.
    ship.x += direction * 360 * dt;
    tilt += (direction * 11.52f - tilt) * 12 * dt;
    ship.x = std::clamp(ship.x, 0.f, width - ship.width);

    // Fire a new bolt from the nose of the ship if no bolt is currently active.
    if (!firing && IsKeyPressed(KEY_SPACE)) {
      bolt.x = ship.x + (ship.width - bolt.width)/2;
      bolt.y = ship.y - bolt.height;
      firing = true;
    }

    // Advance the active bolt upward and deactivate it once it leaves the screen.
    if (firing) {
      bolt.y -= 600 * dt;
      if (bolt.y + bolt.height < 0) firing = false;
    }

    // Check for a hit between the active bolt and a living enemy.
    if (firing && enemyAlive && CheckCollisionRecs(bolt, enemy)) {
      enemyAlive = false;
      firing = false;
    }

    // Allow respawning the enemy for testing/replay.
    if (IsKeyPressed(KEY_R)) {
      enemyAlive = true;
    }

    // Render the current frame.
    BeginDrawing();
    ClearBackground(Color{.r = 10, .g = 15, .b = 36, .a = 255});
    DrawText("PRISM PATROL", 24, 20, 24, SKYBLUE);
    // Reference line along the top edge of the player's patrol lane.
    DrawLine(0, static_cast<int>(ship.y), width,
            static_cast<int>(ship.y), DARKBLUE);
    DrawValkyrie(sprite, ship, tilt);
    if (enemyAlive) {
      DrawRectangleRec(enemy, GREEN);
    }
    if (firing) DrawRectangleRec(bolt, YELLOW);
    EndDrawing();
  }

  // Release GPU texture and close the window cleanly.
  UnloadTexture(sprite);
  CloseWindow();
  return 0;
}