//
// Created by Squid on 12/31/2026.
//

#pragma once

#include "SpriteBuilder.hpp"

enum class EnemyType {
    Wraith,
    Spector,
    Crawler
};

inline Color GetEnemyColor(EnemyType type) {
  switch (type) {
  case EnemyType::Crawler:
    return Color{0, 240, 255, 255};

  case EnemyType::Spector:
    return Color{255, 45, 165, 255};

  case EnemyType::Wraith:
    return Color{255, 190, 30, 255};
  }

  return WHITE;
}

inline int GetEnemyParticleCount(EnemyType type) {
  switch (type) {
  case EnemyType::Crawler:
    return 18;

  case EnemyType::Spector:
    return 28;

  case EnemyType::Wraith:
    return 40;
  }

  return 24;
}

// Each of our enemy designs will use a 12x 10 and 14 x 10 pixel
// grid with a scale of 3.
// Crawler - bottom row
inline Texture2D LoadCrawler(bool alternate = false) {
  return BuildSpriteFromAscii({
    "....1111....",
    "..11222211..",
    ".122CCCC221.",
    "12CW1221WC21",
    "12222CC22221",
    ".1121111211.",
    "..1.1221.1..",
    alternate ? "..1.1..1.1.." : ".1..1..1..1.",
    alternate ? "...21..12..." : "1..2....2..1",
    alternate ? "....2..2...." : "..2......2..",
     },
     Color{0, 240, 255, 255},
     Color{0, 150, 215, 255},
     Color{195, 255, 255, 255},
     3);
}
// Spector - middle row
inline Texture2D LoadSpector(bool alternate = false) {
  return BuildSpriteFromAscii({
    alternate ? ".....1111....." : "1....1111....1",
    alternate ? "1...122221...1" : "11..122221..11",
    alternate ? "112122CC221211" : ".12122CC22121.",
    ".122CW22WC221.",
    "112222CC222211",
    "1.1222222221.1",
    "1..12111121..1",
    "...12....21...",
    alternate ? "....21..12...." : "..21......12..",
    alternate ? ".....2..2....." : ".2..........2."
  },
  Color{ 255, 45, 165, 255 },
  Color{ 165, 25, 240, 255 },
  Color{ 255, 215, 90, 255 },
  3);
}
// Wraith - top row
inline Texture2D LoadWraith(bool alternate = false) {
  return  BuildSpriteFromAscii({
    "...11222211...",
    ".11222CC22211.",
    "1222CCCCCC2221",
    "12CW22WW22WC21",
    "122222CC222221",
    "11221111112211",
    ".121.1221.121.",
    alternate ? ".121.1221.121." : "121..1221..121",
    alternate ? "..11.2..2.11.." : "11...2..2...11",
    alternate ? "...22....22..." : ".....2..2....."
    },
    Color{ 255, 190, 30, 255 },
    Color{ 225, 95, 15, 255 },
    Color{ 90, 255, 220, 255 }, 3);
}