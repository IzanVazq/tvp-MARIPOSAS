#pragma once
#include "GameState.h"

class PlayState : public GameState
{
public:
    PlayState(Game* game);

    void render() const override;
    void handleEvent(const SDL_Event& event) override;
};
