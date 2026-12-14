#include "GameState.h"
#include "game.h"

GameState::GameState(Game* game) {
	this->game = game;
}

GameState::~GameState() {
    for (GameObject* object : gameObjects) {
        delete object;
    }

    gameObjects.clear();
    eventHandlers.clear();
}

void GameState::render() const {
	for (GameObject* object : gameObjects)
		object->render();
}

void GameState::handleEvent(const SDL_Event& event) {
	for (EventHandler* handler : eventHandlers)
		handler->handleEvent(event);
}

void GameState::update() {
    float delta = 1.0f / Game::FRAME_RATE;

    auto it = gameObjects.begin();

    while (it != gameObjects.end()) {

        GameObject* object = *it;

        if (!object->update(delta)) {

            delete object;

            it = gameObjects.erase(it);
        }
        else {
            ++it;
        }
    }
}
