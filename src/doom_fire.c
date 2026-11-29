#include "raylib.h"

#include <stdlib.h>
#include <time.h>

#define FIRE_WIDTH 80
#define FIRE_HEIGHT 40

const unsigned char color_pallete[][3] = {
  {7,7,7},
  {31,7,7},
  {47,15,7},
  {71,15,7},
  {87,23,7},
  {103,31,7},
  {119,31,7},
  {143,39,7},
  {159,47,7},
  {175,63,7},
  {191,71,7},
  {199,71,7},
  {223,79,7},
  {223,87,7},
  {223,87,7},
  {215,95,7},
  {215,95,7},
  {215,103,15},
  {207,111,15},
  {207,119,15},
  {207,127,15},
  {207,135,23},
  {199,135,23},
  {199,143,23},
  {199,151,31},
  {191,159,31},
  {191,159,31},
  {191,167,39},
  {191,167,39},
  {191,175,47},
  {183,175,47},
  {183,183,47},
  {183,183,55},
  {207,207,111},
  {223,223,159},
  {239,239,199},
  {255,255,255}
};

int fire_pixel_color[FIRE_HEIGHT][FIRE_WIDTH];

void initialize_fire_pixel_color(void) {
    for (int y = 0; y < FIRE_HEIGHT; y++)
        for (int x = 0; x < FIRE_WIDTH; x++)
            fire_pixel_color[y][x] = 0;

    // The pixels in the bottom row act as the fire source.
    for (int x = 0; x < FIRE_WIDTH; x++)
        fire_pixel_color[FIRE_HEIGHT - 1][x] = 36;
}

void update_fire_pixel_color(void) {
    for (int y = FIRE_HEIGHT - 2; y >= 0; y--) {
        for (int x = 0; x < FIRE_WIDTH; x++) {
            int below_pixel_color = fire_pixel_color[y + 1][x];

            int decay = rand() % 3; // Cooling Amount
            int new_x = x - decay + 1;

            if (new_x < 0)
                new_x = 0;

            if (new_x >= FIRE_WIDTH)
                new_x = FIRE_WIDTH - 1;

            int color = below_pixel_color - (rand() % 3);

            if (color < 0)
                color = 0;

            fire[y][new_x] = color_pallete[color];
        }
    }
}

void render_fire_pixel_color(void) {
  for (int y = FIRE_HEIGHT - 1; y >= 0; y--) {
    for (int x = 0; x < FIRE_WIDTH; x++) {
      DrawRectangle(x, y, 1, 1, color_pallete[fire_pixel_color[y][x]];
    }
  }
}

int main(void) {
    InitWindow(FIRE_WIDTH, FIRE_HEIGHT, "Doom Fire Effect");

    SetTargetFPS(60);

    initialize_fire_pixel_color();

    while (!WindowShouldClose())
    {
        BeginDrawing();

        ClearBackground(RAYWHITE);

        update_fire_pixel_color();
        render_fire_pixel_color();

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
