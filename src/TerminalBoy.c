#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <unistd.h>
#include <time.h>

uint8_t framebuffer[144][160];

const uint8_t palette[4][3] = {
    {155, 188, 15},
    {139, 172, 15},
    {48,   98, 48},
    {15,   56, 15}
};

const char* getPixelString(uint8_t color, bool foreground) {
    static char buffers[2][32]; // two 32 byte buffers

    sprintf(
        buffers[foreground],
        "\033[%d;2;%d;%d;%dm",
        foreground ? 38 : 48,
        palette[color][0],
        palette[color][1],
        palette[color][2]
    );

    return buffers[foreground];
}

void drawFramebuffer(void) {
    printf("\033[2J\033[H");

    for(int y = 0; y < 144; y += 4) {
        for(int x = 0; x < 160; x += 2) {
            printf("%s%s▀",
                getPixelString(framebuffer[y][x], true),
                getPixelString(framebuffer[y + 2][x], false)
            );
        }

        printf("\033[0m\n");
    }
}

int main(void) {
    struct timespec req = {
        .tv_sec = 0,
        .tv_nsec = 16000000L // 16 milliseconds
    };

    // while(true) {
    //     drawFramebuffer();
    //     nanosleep(&req, NULL);
    // }
    return 0;
}