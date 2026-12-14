#include "GameStateMachine.h"

void GameStateMachine::pushState(GameState* state) {
	gameStates.push_back(state);
	gameStates.back()->onEnter();
}
void GameStateMachine::popState() {
	if (!gameStates.empty()) {
		GameState* state = gameStates.back();
		delete state;
		gameStates.pop_back();
	}
}
void GameStateMachine::replaceState(GameState* state) {
	popState();
	pushState(state);
}

GameStateMachine::~GameStateMachine() {
	while (!gameStates.empty())
		popState();
}
void GameStateMachine::update() {
	if (!gameStates.empty())
		gameStates.back()->update();
}
void GameStateMachine::render() const {
	if (!gameStates.empty())
		gameStates.back()->render();
}
void GameStateMachine::handleEvent(const SDL_Event& event) {
	if (!gameStates.empty())
		gameStates.back()->handleEvent(event);
}

void GameStateMachine::clear() {
	while (!gameStates.empty()) {
		popState();
	}
}
