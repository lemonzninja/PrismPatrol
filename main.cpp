
#include "libs/raylib/src/raylib.h"

int main() {
  constexpr char title[20] = "Prism Patrol";
  constexpr int width = 800, height = 600;
  InitWindow(width, height, title);
  SetTargetFPS(60);

  while (!WindowShouldClose()) {
    BeginDrawing();
    ClearBackground(Color{.r = 10, .g = 15, .b = 36, .a = 255});
    DrawText("PRISM PATROL", 24, 20, 24, SKYBLUE);
    EndDrawing();
  }

  CloseWindow();
  return 0;
}