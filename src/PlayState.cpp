#include "PlayState.h"
#include "PauseState.h"
#include "game.h"
#include "Bow.h"
#include "Balloon.h"

PlayState::PlayState(Game* game)
    : GameState(game),
    randomGenerator(std::random_device{}()), xSpawn(200, 700),
    colorBalloon(0, 6), velocityBalloon(75.0f, 250.0f) {
    Bow* bow = new Bow(game->getTexture(Game::BOW), this);
    gameObjects.push_back(bow);
    eventHandlers.push_back(bow);
}

void PlayState::render() const {
    SDL_Renderer* renderer = getGame()->getRenderer();

    SDL_SetRenderDrawColor(renderer, 0, 140, 0, 255);
    SDL_RenderClear(renderer);
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderDebugText(renderer, 300, 250, "Jugaar");

    GameState::render();
}

void PlayState::update() {
    timer += delta;

    if (timer > balloonInverval) {
        timer = 0.0f;
        Balloon* balloonAux = new Balloon(this, getGame()->getTexture(Game::BALLOONS), xSpawn(randomGenerator), velocityBalloon(randomGenerator), colorBalloon(randomGenerator));
        balloons.push_back(balloonAux);
        gameObjects.push_back(balloonAux);
    }

    GameState::update();
}

void PlayState::handleEvent(const SDL_Event& event) {
    if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE) {
        getGame()->popState();
        return;
    } 
    else if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_P) {
        getGame()->pushState(new PauseState(getGame()));
        return;
    }

    GameState::handleEvent(event);
}
