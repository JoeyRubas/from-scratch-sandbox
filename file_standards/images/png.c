#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <SDL2/SDL.h>

uint8_t* read_file(const char* filename, size_t* out_size) {
    FILE* f = fopen(filename, "rb");
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    size_t size = ftell(f);
    rewind(f);
    uint8_t* buffer = malloc(size);
    if (!buffer) { fclose(f); return NULL; }
    fread(buffer, 1, size, f);
    fclose(f);
    if (out_size) *out_size = size;
    return buffer;
}

void display_pixels(uint8_t* pixels, int width, int height) {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* win = SDL_CreateWindow("Image", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, 0);
    SDL_Renderer* ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED);
    SDL_Texture* tex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_RGB24, SDL_TEXTUREACCESS_STREAMING, width, height);

    SDL_UpdateTexture(tex, NULL, pixels, width * 3);
    SDL_RenderClear(ren);
    SDL_RenderCopy(ren, tex, NULL, NULL);
    SDL_RenderPresent(ren);

    SDL_Event e;
    int quit = 0;
    while (!quit) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) quit = 1;
        }
        SDL_Delay(10);
    }

    SDL_DestroyTexture(tex);
    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
}

int main() {
    size_t filesize;
    uint8_t* filedata = read_file("helloworld.png", &filesize);
    if (!filedata) {
        fprintf(stderr, "Failed to read file\n");
        return 1;
    }

    // TODO: Process filedata to extract pixels, width, height
    // uint8_t* pixels; int width; int height;

    // Free filedata after processing
    free(filedata);

    // display_pixels(pixels, width, height);
    // free(pixels);

    return 0;
}