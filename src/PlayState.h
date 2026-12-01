#pragma once
#include "GameState.h"
#include "Balloon.h"
#include "game.h"
#include <random>
#include <array>

class PlayState : public GameState
{
private:
    //Temporizador de Balloon
    float delta = 1.0f / Game::FRAME_RATE;
    float timer = 0.0f;
    float balloonInverval = 2.0f;

    //Aleatorios
    std::mt19937_64 randomGenerator;
    std::uniform_int_distribution<int> xSpawn;
    std::uniform_int_distribution<int> colorBalloon;
    std::uniform_real_distribution<float> velocityBalloon;

    //Vectores
    std::vector<Balloon*> balloons; //Vector de globos
public:
    PlayState(Game* game);

    void render() const override;
    void update() override;
    void handleEvent(const SDL_Event& event) override;
};
