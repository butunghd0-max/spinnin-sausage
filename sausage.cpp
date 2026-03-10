#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <string>
#include <thread>


int main() {
  float A = 0, B = 0;
  float i, j;
  int k;
  float z[1760];
  char b[1760];
  // Per-pixel color channels
  int cr[1760], cg[1760], cb[1760];

  std::cout << "\x1b[2J";   // Clear terminal
  std::cout << "\x1b[?25l"; // Hide cursor for cleaner animation

  while (true) {
    memset(b, 32, 1760);
    memset(z, 0, 7040);
    memset(cr, 0, sizeof(cr));
    memset(cg, 0, sizeof(cg));
    memset(cb, 0, sizeof(cb));

    // j = theta (pole to pole), i = phi (around the equator)
    for (j = -1.57f; j < 1.57f; j += 0.07f) {
      for (i = 0; i < 6.28f; i += 0.02f) {

        // Sausage: stretched along X
        float L = 3.0f;
        float R = 1.5f;

        // Parametric ellipsoid surface
        float cosJ = cos(j), sinJ = sin(j);
        float cosI = cos(i), sinI = sin(i);

        float baseX = L * cosJ * cosI;
        float baseY = R * cosJ * sinI;
        float baseZ = R * sinJ;

        // Rotation matrices
        float sinA = sin(A), cosA = cos(A);
        float sinB = sin(B), cosB = cos(B);

        // Rotate around Z axis
        float rotX = baseX * cosB - baseY * sinB;
        float rotY = baseX * sinB + baseY * cosB;
        float rotZ = baseZ;

        // Rotate around X axis
        float finalX = rotX;
        float finalY = rotY * cosA - rotZ * sinA;
        float finalZ = rotY * sinA + rotZ * cosA;

        // Perspective projection
        float K2 = 6.0f;
        float zDepth = finalZ + K2;
        float D = 1.0f / zDepth;
        int x = (int)(40 + 30 * D * finalX);
        int y = (int)(12 + 15 * D * finalY);
        int o = x + 80 * y;

        // Ellipsoid surface normal (gradient of x²/L² + y²/R² + z²/R² = 1)
        float nx = cosJ * cosI / (L * L);
        float ny = cosJ * sinI / (R * R);
        float nz = sinJ / (R * R);

        // Normalize
        float nLen = sqrt(nx * nx + ny * ny + nz * nz);
        nx /= nLen;
        ny /= nLen;
        nz /= nLen;

        // Rotate normal to match geometry rotation
        float nRotX = nx * cosB - ny * sinB;
        float nRotY = nx * sinB + ny * cosB;
        float nRotZ = nz;

        float nFinalX = nRotX;
        float nFinalY = nRotY * cosA - nRotZ * sinA;
        float nFinalZ = nRotY * sinA + nRotZ * cosA;

        // --- Lighting ---
        // Key light: upper-left-front, normalized (-1, 1, -1)/sqrt(3)
        float keyLight =
            -0.577f * nFinalX + 0.577f * nFinalY - 0.577f * nFinalZ;

        // Rim/back light: behind and below, gives a subtle warm edge glow
        float rimLight = 0.4f * nFinalX - 0.3f * nFinalY + 0.5f * nFinalZ;
        if (rimLight < 0)
          rimLight = 0;

        // Combined luminance for ASCII character selection
        float totalLum = keyLight + 0.3f * rimLight;
        int N = (int)(8.0f * totalLum);
        if (N > 11)
          N = 11;

        // Bounds check
        if (y > 0 && y < 22 && x > 0 && x < 80 && D > z[o]) {
          z[o] = D;
          b[o] = ".,-~:;=!*#$@"[N > 0 ? N : 0];

          // --- Sausage color mapping ---
          // Normalize key light to 0..1 range for color gradient
          float t = (keyLight + 1.0f) * 0.5f;
          if (t < 0)
            t = 0;
          if (t > 1)
            t = 1;

          // Base sausage color: dark brown → reddish brown → golden highlight
          float baseR, baseG, baseB;
          if (t < 0.25f) {
            // Deep shadow: very dark brown
            float s = t / 0.25f;
            baseR = 35 + s * 60;
            baseG = 10 + s * 18;
            baseB = 5 + s * 8;
          } else if (t < 0.5f) {
            // Shadow to mid: dark reddish-brown
            float s = (t - 0.25f) / 0.25f;
            baseR = 95 + s * 75;
            baseG = 28 + s * 40;
            baseB = 13 + s * 15;
          } else if (t < 0.75f) {
            // Mid to bright: warm brown-orange
            float s = (t - 0.5f) / 0.25f;
            baseR = 170 + s * 55;
            baseG = 68 + s * 60;
            baseB = 28 + s * 25;
          } else {
            // Highlight: golden/light sausage skin
            float s = (t - 0.75f) / 0.25f;
            baseR = 225 + s * 30;
            baseG = 128 + s * 80;
            baseB = 53 + s * 90;
          }

          // Add warm rim light contribution (subtle orange edge glow)
          baseR += rimLight * 40;
          baseG += rimLight * 15;
          baseB += rimLight * 5;

          // Clamp to 0-255
          cr[o] = (int)fmin(255, fmax(0, baseR));
          cg[o] = (int)fmin(255, fmax(0, baseG));
          cb[o] = (int)fmin(255, fmax(0, baseB));
        }
      }
    }

    // Build the entire frame as a single string for flicker-free output
    std::string frame;
    frame.reserve(16000);
    frame += "\x1b[H"; // cursor home

    for (k = 0; k < 1760; k++) {
      if (k > 0 && k % 80 == 0) {
        frame += "\x1b[0m\n"; // reset color at end of line
      }

      if (b[k] != 32) {
        // Emit colored character
        char buf[30];
        snprintf(buf, sizeof(buf), "\x1b[38;2;%d;%d;%dm%c", cr[k], cg[k], cb[k],
                 b[k]);
        frame += buf;
      } else {
        frame += ' ';
      }
    }
    frame += "\x1b[0m\n";

    std::cout << frame;
    std::cout.flush();

    // Spin speeds
    A += 0.04f;
    B += 0.02f;

    std::this_thread::sleep_for(std::chrono::milliseconds(30));
  }

  // Unreachable, but good practice
  std::cout << "\x1b[?25h"; // restore cursor
  return 0;
}
