#include "PauseState.h"
#include "PlayState.h"

#include "game.h"

PauseState::PauseState(Game* game)
    : GameState(game) {
}

void PauseState::render() const
{
    SDL_Renderer* renderer = getGame()->getRenderer();

    SDL_SetRenderDrawColor(renderer, 67, 45, 180, 255);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

    SDL_RenderDebugText(renderer, 300, 200, "PAUSADO");
    SDL_RenderDebugText(renderer, 300, 250, "P");

    GameState::render();
}

void PauseState::handleEvent(const SDL_Event& event) {
    if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_P) {
        getGame()->popState();
        return;
    }

    GameState::handleEvent(event);
}
