//
// Created by Squid on 12/31/2026.
//

#ifndef PRISMPATROL_SPRITEBUILDER_H
#define PRISMPATROL_SPRITEBUILDER_H

#pragma once
#include "raylib.h"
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

#endif // PRISMPATROL_SPRITEBUILDER_H