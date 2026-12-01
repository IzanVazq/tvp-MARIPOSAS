#include "GameState.h"
#include "game.h"

GameState::GameState(Game* game) {
	this->game = game;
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

	for (GameObject* object : gameObjects)
		object->update(delta);
}
