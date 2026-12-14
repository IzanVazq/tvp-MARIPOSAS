#pragma once
#include "GameState.h"
#include <vector>

class GameStateMachine {
public:
	void pushState(GameState* state); 
	void replaceState(GameState* state);
	void popState();
	void render() const;
	void update();
	void handleEvent(const SDL_Event& event);
	~GameStateMachine();
	void clear();
private:
	std::vector<GameState*> gameStates;
};

