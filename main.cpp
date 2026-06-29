#include <cmath>
#include <iostream>
#include <raylib.h>
#include <utility>
#include <vector>

// Constants
const int WIDTH = 1000;
const int HEIGHT = 1000;

struct ComplexPlane {
  double minReal, maxReal;
  double minImag, maxImag;
} ComplexView;

void colorPoints(Image &image, int x, int y, int iteration) {
  // Iteration always greater than 0
  if (iteration < 16) {
    ImageDrawPixel(&image, x, y, Color{0, 0, 131, 255});
  } else if (iteration < 64) {
    ImageDrawPixel(&image, x, y, Color{0, 60, 170, 255});
  } else if (iteration < 256) {
    ImageDrawPixel(&image, x, y, Color{5, 255, 255, 255});
  } else if (iteration < 1024) {
    ImageDrawPixel(&image, x, y, Color{130, 255, 128, 255});
  } else if (iteration < 4096) {
    ImageDrawPixel(&image, x, y, Color{255, 255, 0, 255});
  } else if (iteration < 16384) {
    ImageDrawPixel(&image, x, y, Color{250, 0, 0, 255});
  } else {
    ImageDrawPixel(&image, x, y, Color{128, 0, 0, 255});
  }
}

// void calculateAll() {}

void drawIterations(std::vector<std::vector<std::pair<double, double>>> z,
                    std::vector<std::vector<int>> diverges) {
  for (int re = -1000; re < 1000; ++re) {
    for (int im = -1000; im < 1000; ++im) {
      int x = re + 1000;
      int y = im + 1000;

      int divergence = diverges[x][y];

      if (divergence == 0) {
        DrawPixel(x, y, BLACK);
      } else {
        DrawPixel(x, y, DARKBLUE);
      }
    }
  }
}

double calculateAbsoluteValue(double a, double b) {
  return sqrt(a * a + b * b);
}

int main() {
  InitWindow(WIDTH, HEIGHT, "Fractal generator 2D");
  SetTargetFPS(60);

  Image image = GenImageColor(WIDTH, HEIGHT, BLACK);
  Texture2D texture = LoadTextureFromImage(image);

  std::vector<std::vector<std::pair<double, double>>> z(
      WIDTH, std::vector<std::pair<double, double>>(
                 HEIGHT)); // z is of form z = a + bi

  std::vector<std::vector<int>> diverges(WIDTH, std::vector<int>(HEIGHT, 0));

  const int iterations = 10000;
  long long iteration = 0;

  while (!WindowShouldClose()) {
    BeginDrawing();

    if (iteration < iterations) {
      iteration++;
    }

    for (int re = -(WIDTH + 400) / 2; re < (WIDTH - 400) / 2; ++re) {
      for (int im = -HEIGHT / 2; im < HEIGHT / 2; ++im) {
        int x = re + (WIDTH + 400) / 2;
        int y = im + HEIGHT / 2;

        if (diverges[x][y] != 0) {
          continue;
        }

        double c_re =
            static_cast<double>(re) / (static_cast<double>(WIDTH) / 3);
        double c_im =
            static_cast<double>(im) / (static_cast<double>(HEIGHT) / 3);

        double z_prev_real = z[x][y].first;
        double z_prev_imag = z[x][y].second;

        double z_curr_real =
            z_prev_real * z_prev_real - z_prev_imag * z_prev_imag + c_re;
        double z_curr_imag = 2 * z_prev_real * z_prev_imag + c_im;

        // Mandelbrot optimization - don't calculate sqrt
        if (z_curr_real * z_curr_real + z_curr_imag * z_curr_imag > 4.0) {
          diverges[x][y] = iteration;
          colorPoints(image, x, y, iteration);
        }

        z[x][y] = {z_curr_real, z_curr_imag};
      }
    }
    UpdateTexture(texture, image.data);
    DrawTexture(texture, 0, 0, WHITE);

    // DrawFPS(10, 10);
    EndDrawing();
  }
  CloseWindow();

  return 0;
}
