#include "PlayState.h"
#include "game.h"
#include "Bow.h"

PlayState::PlayState(Game* game)
    : GameState(game)
{
    Bow* bow = new Bow(game->getTexture(Game::BOW), this);
    gameObjects.push_back(bow);
    eventHandlers.push_back(bow);
}

void PlayState::render() const
{
    SDL_Renderer* renderer = getGame()->getRenderer();

    SDL_SetRenderDrawColor(renderer, 0, 140, 0, 255);
    SDL_RenderClear(renderer);
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderDebugText(renderer, 300, 250, "ESC para volver");

    GameState::render();
}

void PlayState::handleEvent(const SDL_Event& event)
{
    if (event.type == SDL_EVENT_KEY_DOWN
        && event.key.key == SDLK_ESCAPE
        && !event.key.repeat)
    {
        getGame()->popState();
        return;
    }

    GameState::handleEvent(event);
}
