#include "MainMenuState.h"
#include "PlayState.h"

#include "game.h"

MainMenuState::MainMenuState(Game* game)
    : GameState(game) { }

void MainMenuState::render() const
{
    SDL_Renderer* renderer = getGame()->getRenderer();

    SDL_SetRenderDrawColor(renderer, 25, 45, 75, 255);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

    SDL_RenderDebugText(renderer, 300, 200, "MENU GUAY");
    SDL_RenderDebugText(renderer, 300, 250, "ENTER");

    GameState::render();
}

void MainMenuState::handleEvent(const SDL_Event& event) {
    if (event.type == SDL_EVENT_KEY_DOWN
        && event.key.key == SDLK_RETURN
        && !event.key.repeat)
    {
        getGame()->pushState(new PlayState(getGame()));
        return;
    }

    GameState::handleEvent(event);
}
