#pragma once

#include "vector2D.h"
#include "GameObject.h"
#include "EventHandler.h"
#include <list>
#include <SDL3_image/SDL_image.h>

class Game;
class GameState
{
public:
	GameState(Game* game);
	virtual void render() const;
	virtual void update();
	virtual void handleEvent(const SDL_Event& event);
	virtual ~GameState() = default;
	virtual void onEnter() {}
	Game* getGame() const {
		return game;
	}
protected:
	std::list<GameObject*> gameObjects;
	std::list<EventHandler*> eventHandlers;
private:
	Game* game;
};

