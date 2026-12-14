#include "MainMenuState.h"
#include "PlayState.h"
#include "game.h"

MainMenuState::MainMenuState(Game* game)
    : GameState(game) {
}


void MainMenuState::render() const
{
    SDL_Renderer* renderer = getGame()->getRenderer();

    SDL_SetRenderDrawColor(renderer, 25, 45, 75, 255);
    SDL_RenderClear(renderer);

    SDL_RenderDebugText(renderer, 350, 180, "MENU PRINCIPAL");

    SDL_FRect jugar = { 300, 250, 200, 60 };

    if (hoverJugar)
        SDL_SetRenderDrawColor(renderer, 80, 180, 100, 255);
    else
        SDL_SetRenderDrawColor(renderer, 40, 120, 70, 255);

    SDL_RenderFillRect(renderer, &jugar);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderDebugText(renderer, 375, 275, "JUGAR");

    GameState::render();
}

void MainMenuState::handleEvent(const SDL_Event& event)
{
    if (event.type == SDL_EVENT_MOUSE_MOTION) {

        float x = event.motion.x;
        float y = event.motion.y;

        hoverJugar =
            x >= 300 && x <= 500 &&
            y >= 250 && y <= 310;
    }

    if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN &&
        event.button.button == SDL_BUTTON_LEFT) {

        float x = event.button.x;
        float y = event.button.y;

        if (x >= 300 && x <= 500 &&
            y >= 250 && y <= 310) {

            getGame()->pushState(new PlayState(getGame()));
            return;
        }
    }
}
