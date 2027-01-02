#include "EnemySprites.hpp"
#include "Particles.hpp"
#include "Valkyrie.hpp"
#include "libs/raylib/src/raylib.h"
#include <algorithm>
#include <array>
#include <fstream>
#include <random>
#include <vector>

struct Enemy {
  Rectangle bounds;
  bool alive = true;
  int points = 10;
  EnemyType type = EnemyType::Crawler;
};

enum class GameState { Playing, GameOver, Victory };

constexpr const char *highScoreFile = "highscore.dat";

int LoadHighScore() {
  std::ifstream file(highScoreFile);

  int highScore = 0;

  if (!(file >> highScore) || highScore < 0) {
    return 0;
  }

  return highScore;
}

bool SaveHighScore(int highScore) {
  std::ofstream file(highScoreFile);

  if (!file) {
    return false;
  }

  file << highScore << '\n';
  file.close();

  return static_cast<bool>(file);
}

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

  // Enemy animation frames.
  const std::array<Texture2D, 2> crawlerSprites = {LoadCrawler(false),
                                                   LoadCrawler(true)};

  const std::array<Texture2D, 2> spectorSprites = {LoadSpector(false),
                                                   LoadSpector(true)};

  const std::array<Texture2D, 2> wraithSprites = {LoadWraith(false),
                                                  LoadWraith(true)};

  // Player health
  constexpr int startingLives = 3;
  constexpr float invulnerabilityDuration = 2.0f;

  int lives = startingLives;
  float invulnerabilityTimer = 0.0f;

  // Current game state.
  GameState gameState = GameState::Playing;

  // Debug options.
  bool showHitboxes = false;

  // Scoring system.
  int score = 0;
  int highScore = LoadHighScore();
  bool newHighScore = false;

  // Single active player projectile (laser bolt).
  Rectangle bolt{.x = 0, .y = 0, .width = 6, .height = 16};
  bool firing = false;

  // Enemy formation
  constexpr int rows = 3;
  constexpr int columns = 10;

  constexpr float enemyWidth = 40;
  constexpr float enemyHeight = 30;
  constexpr float spacingX = 20;
  constexpr float spacingY = 20;

  constexpr float formationWidth =
      columns * enemyWidth + (columns - 1) * spacingX;
  constexpr float startX = (width - formationWidth) / 2;

  std::vector<Enemy> enemies;
  enemies.reserve(rows * columns);

  for (int row = 0; row < rows; row++) {
    for (int col = 0; col < columns; col++) {
      Enemy enemy;
      enemy.bounds = {.x = startX + col * (enemyWidth + spacingX),
                      .y = 80 + row * (enemyHeight + spacingY),
                      .width = enemyWidth,
                      .height = enemyHeight};
      enemy.points = (rows - row) * 10;
      if (row == 0) {
        enemy.type = EnemyType::Wraith;
      } else if (row == 1) {
        enemy.type = EnemyType::Spector;
      } else {
        enemy.type = EnemyType::Crawler;
      }
      enemies.push_back(enemy);
    }
  }

  // Save the original enemy formation
  const std::vector<Enemy> initialFormation = enemies;

  // Enemy movement
  constexpr float initialSpeed = 60.0f;
  constexpr float dropDistance = 20.0f;
  constexpr float speedIncrease = 5.0f;
  constexpr float maxEnemySpeed = 180.0f;

  // Enemy animation.
  constexpr float animationInterval = 0.35f;

  float animationTimer = 0.0f;
  int animationFrame = 0;

  float enemySpeed = initialSpeed;
  int enemyDirection = 1;

  // Enemy shooting.
  constexpr float enemyBoltSpeed = 250.0f;
  constexpr float minEnemyFireInterval = 0.5f;
  constexpr float maxEnemyFireInterval = 2.5f;

  std::mt19937 rng{std::random_device{}()};
  std::uniform_real_distribution<float> enemyFireIntervalDist(
      minEnemyFireInterval, maxEnemyFireInterval);

  float enemyFireTimer = enemyFireIntervalDist(rng);

  std::vector<Rectangle> enemyBolts;

  std::vector<Particle> particles;
  particles.reserve(500);

  // Main game loop
  while (!WindowShouldClose()) {
    // Cap long frames to avoid jumping through a target after a pause.
    const float dt = std::min(GetFrameTime(), 1.f / 30);

    // Update Visual effects.
    UpdateParticles(particles, dt);

    // Playing Game State.
    if (gameState == GameState::Playing) {
      // Update player invulnerability.
      if (invulnerabilityTimer > 0.0f) {
        invulnerabilityTimer -= dt;
      }

      // Update enemy animation (accelerates proportionally with enemy speed).
      animationTimer += dt * (enemySpeed / initialSpeed);

      if (animationTimer >= animationInterval) {
        animationTimer -= animationInterval;

        animationFrame = (animationFrame + 1) % 2;
      }

      // Compute horizontal input: -1 (left), 0 (none/both), or +1 (right).
      const int direction = (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) -
                            (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A));

      // Move ship horizontally, smoothly ease tilt toward the target bank
      // angle, and keep the ship inside the window bounds.
      ship.x += direction * 360 * dt;
      tilt += (direction * 11.52f - tilt) * 12 * dt;
      ship.x = std::clamp(ship.x, 0.f, width - ship.width);

      // Calculate enemy movement for this frame
      const float movement = enemyDirection * enemySpeed * dt;

      bool hitEdge = false;

      // Check whether any living enemy will reach an edge.
      for (const Enemy &enemy : enemies) {
        if (!enemy.alive)
          continue;

        // Prevents enemies from moving beyond the screen.
        float nextX = enemy.bounds.x + movement;

        if (nextX <= 0 || nextX + enemy.bounds.width >= width) {
          hitEdge = true;
          break;
        }
      }

      // Revers direction when reaching an edge.
      if (hitEdge) {
        enemyDirection *= -1;
      }

      // Move the entire formation
      for (Enemy &enemy : enemies) {
        if (!enemy.alive)
          continue;

        if (hitEdge) {
          enemy.bounds.y += dropDistance;
        } else {
          enemy.bounds.x += movement;
        }
      }

      // Fire a new bolt from the nose of the ship if no bolt is currently
      // active.
      if (!firing && IsKeyPressed(KEY_SPACE) ||
          !firing && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        bolt.x = ship.x + (ship.width - bolt.width) / 2;
        bolt.y = ship.y - bolt.height;
        firing = true;
      }

      // Advance the active bolt upward and deactivate it once it leaves the
      // screen.
      if (firing) {
        bolt.y -= 600 * dt;
        if (bolt.y + bolt.height < 0)
          firing = false;
      }

      // Check for a hit between the active bolt and a living enemy.
      if (firing) {
        for (Enemy &enemy : enemies) {
          // If player bolt hits an enemy
          if (enemy.alive && CheckCollisionRecs(bolt, enemy.bounds)) {

            enemy.alive = false;
            firing = false;

            // Calculate the enemy's center.
            Vector2 explosionPosition{enemy.bounds.x + enemy.bounds.width / 2,
                                      enemy.bounds.y + enemy.bounds.height / 2};

            // Create explosion.
            SpawnExplosion(particles, explosionPosition,
                           GetEnemyColor(enemy.type),
                           GetEnemyParticleCount(enemy.type));

            // Award points
            score += enemy.points;

            // Update the high score
            if (score > highScore) {
              highScore = score;
              newHighScore = true;

              if (!SaveHighScore(highScore)) {
                TraceLog(LOG_WARNING, "Failed to save high score");
              }
            }

            // Increase the speed whin an enemy is destroyed.
            enemySpeed = std::min(enemySpeed + speedIncrease, maxEnemySpeed);

            // Check if all enemies have been destroyed.
            if (std::none_of(enemies.begin(), enemies.end(),
                             [](const Enemy &e) { return e.alive; })) {
              gameState = GameState::Victory;
            }

            break;
          }
        }
      }

      // Enemy shooting timer
      enemyFireTimer -= dt;

      if (enemyFireTimer <= 0.0f) {
        enemyFireTimer = enemyFireIntervalDist(rng);

        // Collect the bottommost living enemy in each column.
        std::vector<Rectangle> shooters;

        for (int col = 0; col < columns; col++) {
          for (int row = rows - 1; row >= 0; row--) {
            const Enemy &enemy = enemies[row * columns + col];
            if (enemy.alive) {
              shooters.push_back(enemy.bounds);
              break;
            }
          }
        }

        // Choose a random shooter
        if (!shooters.empty()) {
          int index = GetRandomValue(0, static_cast<int>(shooters.size()) - 1);

          const Rectangle &shooter = shooters[index];

          // Create Enemy projectile.
          Rectangle enemyBolt{.x = shooter.x + (shooter.width - 6.0f) / 2,
                              .y = shooter.y + shooter.height,
                              .width = 6.0f,
                              .height = 16.0f};

          enemyBolts.push_back(enemyBolt);
        }
      }

      // Move enemy projectiles downward
      for (Rectangle &enemyBolt : enemyBolts) {
        enemyBolt.y += enemyBoltSpeed * dt;
      }

      // Remove projectiles that leave the screen
      std::erase_if(enemyBolts, [](const Rectangle &enemyBolt) {
        return enemyBolt.y >= height;
      });

      // Check Enemy projectiles against the player
      auto hits = std::erase_if(
          // Damage the player AKA lose a life
          enemyBolts, [&ship](const Rectangle &enemyBolt) {
            return CheckCollisionRecs(enemyBolt, ship);
          });

      // Game over if enemies reach the player's lane.
      for (const Enemy &enemy : enemies) {
        if (!enemy.alive)
          continue;

        if (enemy.bounds.y + enemy.bounds.height >= ship.y) {
          gameState = GameState::GameOver;
          break;
        }
      }

      if (gameState == GameState::Playing && hits > 0 &&
          invulnerabilityTimer <= 0.0f) {
        lives--;

        // Calculate the player center.
        Vector2 playerCenter{ship.x + ship.width / 2.0f,
                             ship.y + ship.height / 2.0f};

        SpawnExplosion(particles, playerCenter, lives <= 0 ? RED : SKYBLUE,
                       lives <= 0 ? 80 : 30);

        invulnerabilityTimer = invulnerabilityDuration;

        if (lives <= 0) {
          gameState = GameState::GameOver;
        }
      }
    }

    // Toggle hitbox display.
    if (IsKeyPressed(KEY_F1)) {
      showHitboxes = !showHitboxes;
    }

    // Reset game.
    if (IsKeyPressed(KEY_R)) {
      score = 0;
      newHighScore = false;

      enemies = initialFormation;

      enemySpeed = initialSpeed;
      enemyDirection = 1;

      enemyBolts.clear();
      enemyFireTimer = enemyFireIntervalDist(rng);

      animationTimer = 0.0f;
      animationFrame = 0;

      firing = false;

      ship.x = (width - ship.width) / 2;
      tilt = 0.0f;

      lives = startingLives;
      invulnerabilityTimer = 0.0f;

      gameState = GameState::Playing;

      particles.clear();
    }

    // Render the current frame.
    BeginDrawing();
    // BackGround Color
    ClearBackground(Color{.r = 10, .g = 15, .b = 36, .a = 255});

    // HUD.
    DrawText("PRISM PATROL", 24, 20, 24, SKYBLUE);

    DrawText(TextFormat("SCORE: %06d", score), 240, 22, 20, WHITE);

    DrawText(TextFormat("BEST: %06d", highScore), 440, 22, 20, GOLD);

    // Player lives
    auto livesColor = RED;
    if (lives >= 3) {
      livesColor = GREEN;
    } else if (lives == 2) {
      livesColor = YELLOW;
    }

    DrawText(TextFormat("LIVES: %d", lives), width - 150, 20, 24, livesColor);

    // Reference line along the top edge of the player's patrol lane.
    DrawLine(0, static_cast<int>(ship.y), width, static_cast<int>(ship.y),
             DARKBLUE);

    // Draw all living enemies
    for (const Enemy &enemy : enemies) {
      if (!enemy.alive)
        continue;

      Texture2D texture = crawlerSprites[animationFrame];

      switch (enemy.type) {
      case EnemyType::Wraith:
        texture = wraithSprites[animationFrame];
        break;
      case EnemyType::Spector:
        texture = spectorSprites[animationFrame];
        break;
      case EnemyType::Crawler:
        texture = crawlerSprites[animationFrame];
        break;
      }

      float x = enemy.bounds.x + (enemy.bounds.width - texture.width) / 2.0f;
      float y = enemy.bounds.y + (enemy.bounds.height - texture.height) / 2.0f;

      DrawTextureV(texture, Vector2{x, y}, WHITE);

      if (showHitboxes) {
        DrawRectangleLinesEx(enemy.bounds, 1.0f, RED);
      }
    }

    // Flash the ship Sprite during invulnerability.
    if (invulnerabilityTimer <= 0.0f ||
        static_cast<int>(invulnerabilityTimer * 10) % 2 == 0) {
      // Draw The Player ship
      DrawValkyrie(sprite, ship, tilt);
    }

    if (showHitboxes) {
      DrawRectangleLinesEx(ship, 1.0f, GREEN);
    }

    // Draw the bolt.
    if (firing) {
      DrawRectangleRec(bolt, YELLOW);
      if (showHitboxes) {
        DrawRectangleLinesEx(bolt, 1.0f, SKYBLUE);
      }
    }

    // Draw enemy projectiles
    for (const Rectangle &enemyBolt : enemyBolts) {
      DrawRectangleRec(enemyBolt, RED);
      if (showHitboxes) {
        DrawRectangleLinesEx(enemyBolt, 1.0f, MAGENTA);
      }
    }

    // Draw explosion effects.
    DrawParticles(particles);

    // Ending screen overlay (Game Over / Victory)
    if (gameState == GameState::GameOver || gameState == GameState::Victory) {
      DrawRectangle(0, 0, width, height, Fade(BLACK, 0.75f));

      const bool isVictory = (gameState == GameState::Victory);
      const char *message = isVictory ? "SECTOR CLEARED" : "GAME OVER";
      const Color messageColor = isVictory ? GREEN : RED;
      const char *finalScore = TextFormat("FINAL SCORE: %06d", score);
      const char *restart = "PRESS R TO RESTART";

      DrawText(message, (width - MeasureText(message, 60)) / 2, height / 2 - 90,
               60, messageColor);

      DrawText(finalScore, (width - MeasureText(finalScore, 30)) / 2,
               height / 2 - 10, 30, WHITE);

      if (newHighScore) {
        const char *highScoreMessage = "NEW HIGH SCORE!";
        DrawText(highScoreMessage,
                 (width - MeasureText(highScoreMessage, 28)) / 2,
                 height / 2 + 35, 28, GOLD);
      }

      DrawText(restart, (width - MeasureText(restart, 24)) / 2,
               newHighScore ? height / 2 + 85 : height / 2 + 55, 24, WHITE);
    }

    EndDrawing();
  }

  // Release GPU texture and close the window cleanly.
  // Release player texture
  UnloadTexture(sprite);

  // Release enemy animation frames
  for (const auto &texture : crawlerSprites) {
    UnloadTexture(texture);
  }

  for (const auto &texture : spectorSprites) {
    UnloadTexture(texture);
  }

  for (const auto &texture : wraithSprites) {
    UnloadTexture(texture);
  }

  CloseWindow();
  return 0;
}