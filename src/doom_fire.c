#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define FIRE_WIDTH 80
#define FIRE_HEIGHT 40

int fire_pixel_color[FIRE_HEIGHT][FIRE_WIDTH];

void initialize_fire_pixel_color(void) {
    for (int y = 0; y < FIRE_HEIGHT; y++)
        for (int x = 0; x < FIRE_WIDTH; x++)
            fire_pixel_color[y][x] = 0;

    // The pixels in the bottom row act as the fire source.
    for (int x = 0; x < WIDTH; x++)
        fire_pixel_color[FIRE_HEIGHT - 1][x] = 36;
}

void update_fire_pixel_color(void) {
    for (int y = FIRE_HEIGHT; y >= 0; y--) {
        for (int x = 0; x < FIRE_WIDTH; x++) {
            int below_pixel_color = fire_pixel_color[y + 1][x];

            int decay = rand() % 3; // Cooling Amount
            int new_x = x - decay + 1;

            if (new_x < 0)
                new_x = 0;

            if (new_x >= WIDTH)
                new_x = WIDTH - 1;

            int heat = below - (rand() % 3);

            if (heat < 0)
                heat = 0;

            fire[y][new_x] = heat;
        }
    }
}

void render_fire(void)
{
    // ANSI terminal colors.
    const char *colors[] = {
        "\033[30m", // Black
        "\033[31m", // Red
        "\033[91m", // Bright red
        "\033[33m", // Yellow
        "\033[93m", // Bright yellow
        "\033[97m"  // White
    };

    printf("\033[H");

    for (int y = 0; y < HEIGHT; y++)
    {
        for (int x = 0; x < WIDTH; x++)
        {
            int heat = fire[y][x];

            int color = heat * 6 / FIRE_COLORS;

            if (color > 5)
                color = 5;

            printf("%s%c", colors[color],
                   heat > 0 ? '#' : ' ');
        }

        printf("\033[0m\n");
    }

    fflush(stdout);
}

int main(void)
{
    srand(time(NULL));

    printf("\033[2J");

    initialize_fire();

    while (1)
    {
        update_fire();
        render_fire();

        usleep(50000);
    }

    return 0;
}

