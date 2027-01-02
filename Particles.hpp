//
// Created by Squid on 1/1/2027.
//

#pragma once

#include "raylib.h"
#include <algorithm>
#include <cmath>
#include <vector>

struct Particle {
  Vector2 position;
  Vector2 velocity;
  Color color;
  float lifetime;
  float maxLifetime;
  float size;
};

Vector2 velocity{100.0f, -15.0f};

inline void SpawnExplosion(std::vector<Particle> &particles, Vector2 position,
                           Color color, int particleCount = 24) {
  for (int i = 0; i < particleCount; i++) {
    float angle = GetRandomValue(0, 359) * DEG2RAD;
    float speed = static_cast<float>(GetRandomValue(60, 220));

    float lifetime = GetRandomValue(25, 65) / 100.0f;

    Particle particle{
        .position = position,

        .velocity = {std::cos(angle) * speed, std::sin(angle) * speed},
        .color = color,
        .lifetime = lifetime,
        .maxLifetime = lifetime,
        .size = static_cast<float>(GetRandomValue(2, 5))};

    particles.push_back(particle);
  }
}

inline void UpdateParticles(std::vector<Particle> &particles, float dt) {
  for (Particle &particle : particles) {
    // Move each fragment.
    particle.position.x += particle.velocity.x * dt;
    particle.position.y += particle.velocity.y * dt;

    // Gradually slow the fragments.
    float drag = std::exp(-3.0f * dt);

    particle.velocity.x *= drag;
    particle.velocity.y *= drag;

    // Reduce remaining lifetime.
    particle.lifetime -= dt;
  }

  // Remove expired particles.
  std::erase_if(particles, [](const Particle &particle) {
    return particle.lifetime <= 0.0f;
  });
}

inline void DrawParticles(const std::vector<Particle> &particles) {
  BeginBlendMode(BLEND_ADDITIVE);

  for (const Particle &particle : particles) {
    float alpha = particle.lifetime / particle.maxLifetime;

    float size = particle.size * alpha;

    // Outer glow.
    DrawCircleV(particle.position, size * 2.5f,
                 Fade(particle.color, alpha * 0.25f));

    // Bright pixel fragment.
    DrawRectangleV(
        Vector2{particle.position.x - size / 2, particle.position.y - size / 2},
        Vector2{size, size}, Fade(particle.color, alpha));
  }

  EndBlendMode();
}