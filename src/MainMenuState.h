#pragma once
#include "GameState.h"

class MainMenuState : public GameState
{
private:
    bool hoverJugar = false;

public:
    MainMenuState(Game* game);

    void render() const override;
    void handleEvent(const SDL_Event& event) override;
};

