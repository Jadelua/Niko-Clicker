#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_mixer.h>
#include <stdio.h>

int main(int argc, char** argv) {
    SDL_Init(SDL_INIT_EVERYTHING);
    IMG_Init(IMG_INIT_PNG);
    Mix_Init(0);
    TTF_Init();

    SDL_Window *window = SDL_CreateWindow(
        "Niko",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        800, 600,
        SDL_WINDOW_SHOWN
    );

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    int running = 1;
    SDL_Event event;

    int count = 0;
    int w = 100, h = 100;
    int winW, winH;

    SDL_GetWindowSize(window, &winW, &winH);

    int centerX = (winW - w) / 2, centerY = (winH - h) / 2;

    SDL_Rect destNiko = {centerX - 125, centerY - 125, 400, 400};
    SDL_Surface* surface = IMG_Load("niko.png");

    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);

    SDL_FreeSurface(surface);

    TTF_Font* font = TTF_OpenFont("font.ttf", 124);

    SDL_Texture* textTexture = NULL;

    Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2024);
    Mix_Chunk* click = Mix_LoadWAV("click.wav");
    Mix_Music* background = Mix_LoadMUS("background.mp3");
    Mix_PlayMusic(background, -1);

    int musicPlaying = 1;

    while (running) {
        SDL_SetRenderDrawColor(renderer, 50, 50, 50, 255);
        SDL_RenderClear(renderer);

        SDL_Rect destClickBG = {0, winH - 200, winW, 200};
        SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
        SDL_RenderFillRect(renderer, &destClickBG);

        SDL_RenderCopy(renderer, texture, NULL, &destNiko);

        char countStr[32];

        sprintf(countStr, "%d", count);

        SDL_Color white = {255, 255, 255, 255};
        SDL_Surface* textSurface = TTF_RenderText_Solid(font, countStr, white);

        if (textTexture != NULL) {
            SDL_DestroyTexture(textTexture);
        }
        textTexture = SDL_CreateTextureFromSurface(renderer, textSurface);
        SDL_Rect textDest = {winW - 100, 200, 50, 80};
        SDL_FreeSurface(textSurface);

        SDL_RenderCopy(renderer, textTexture, NULL, &textDest);

        SDL_RenderPresent(renderer);

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0;
            }

            if (event.type == SDL_MOUSEBUTTONDOWN) {
                if (event.button.button == SDL_BUTTON_LEFT) {
                    count += 1;
                    Mix_PlayChannel(-1, click, 0);
                }
                if (event.button.button == SDL_BUTTON_RIGHT) {
                    if (musicPlaying) {
                        Mix_PauseMusic();
                        musicPlaying = 0;
                    } else {
                        Mix_ResumeMusic();
                        musicPlaying = 1;
                    }
                }
            }
        }

        SDL_Delay(16);
    }

    Mix_FreeChunk(click);
    Mix_FreeMusic(background);
    TTF_CloseFont(font);
    SDL_DestroyTexture(texture);
    SDL_DestroyTexture(textTexture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    Mix_CloseAudio();
    Mix_Quit();
    IMG_Quit();
    SDL_Quit();
}
