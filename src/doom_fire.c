#include "raylib.h"

#include <stdlib.h>
#include <time.h>

#define FIRE_WIDTH  320
#define FIRE_HEIGHT 180
#define SCALE       4

#define WINDOW_WIDTH  (FIRE_WIDTH * SCALE)
#define WINDOW_HEIGHT (FIRE_HEIGHT * SCALE)

int fire[FIRE_HEIGHT][FIRE_WIDTH];

const unsigned char fire_palette[][3] = {
    {7,7,7},       {31,7,7},     {47,15,7},    {71,15,7},     {87,23,7},
    {103,31,7},    {119,31,7},   {143,39,7},   {159,47,7},    {175,63,7},
    {191,71,7},    {199,71,7},   {223,79,7},   {223,87,7},    {223,87,7},
    {215,95,7},    {215,95,7},   {215,103,15}, {207,111,15},  {207,119,15},
    {207,127,15},  {207,135,23}, {199,135,23}, {199,143,23},  {199,151,31},
    {191,159,31},  {191,159,31}, {191,167,39}, {191,167,39},  {191,175,47},
    {183,175,47},  {183,183,47}, {183,183,55}, {207,207,111}, {223,223,159},
    {239,239,199}, {255,255,255}
};

#define PALETTE_SIZE (sizeof(fire_palette) / sizeof(fire_palette[0]))

void initialize_fire(void) {
    for (int y = 0; y < FIRE_HEIGHT; y++) {
        for (int x = 0; x < FIRE_WIDTH; x++) {
            fire[y][x] = 0;
        }
    }

    // Bottom row acts as the fire source.
    for (int x = 0; x < FIRE_WIDTH; x++) {
        fire[FIRE_HEIGHT - 1][x] = PALETTE_SIZE - 1;
    }
}

void update_fire(void) {
        // Propagate fire from bottom to top.
        // Start from the second-last row since the bottom row is the heat source.    for (int y = FIRE_HEIGHT - 2; y >= 0; y--) {
        for (int x = 0; x < FIRE_WIDTH; x++) {

            // Get heat intensity from the cell below.
            int below_intensity = fire[y + 1][x];

            // Calculate the destination column with a random horizontal shift.
            int drift = rand() % 3;
            int new_x = x - drift + 1; // Shifts either to x + 1, x, or x - 1.
            
            // Clamp the destination column to the fire grid boundaries.
            if (new_x < 0)
                new_x = 0;
            if (new_x >= FIRE_WIDTH)
                new_x = FIRE_WIDTH - 1;

            // Randomly reduce heat intensity by 0 or 1.
            int decay = rand() % 2;

            // Transfer heat from the cell below to a randomly shifted cell in the current row,
            // with its intensity reduced by the decay value.
            if (below_intensity - decay >= 0) {
                fire[y][new_x] = below_intensity - decay;
            }
        }
    }
}

void render_fire(void) {
    for (int y = 0; y < FIRE_HEIGHT; y++) {
        for (int x = 0; x < FIRE_WIDTH; x++) {

            int intensity = fire[y][x];

            const unsigned char *rgb = fire_palette[intensity];

            Color color = {
                rgb[0],
                rgb[1],
                rgb[2],
                255
            };

            DrawRectangle(
                x * SCALE,
                y * SCALE,
                SCALE,
                SCALE,
                color
            );
        }
    }
}

int main(void)
{
    srand((unsigned int)time(NULL));

    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Doom Fire Effect");

    SetTargetFPS(20);

    initialize_fire();

    while (!WindowShouldClose()) {

        update_fire();

        BeginDrawing();

        ClearBackground(BLACK);

        render_fire();

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
