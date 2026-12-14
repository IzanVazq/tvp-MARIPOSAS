#pragma once
#include "GameState.h"
#include "Bow.h"
#include "Balloon.h"
#include "Arrow.h"
#include "Butterfly.h"
#include "Reward.h"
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

    int nivel = 1;
    bool saveloading = false;

    bool subirNivelPendiente = false;

    //Puntos
    int puntos = 0;
    int balPuntos = 10;
    int objetivo = 50;

    //Arco
    Bow* bow;

    //Vectores
    std::vector<Arrow*> arrows; //Flecha
    std::vector<Balloon*> balloons; //Vector de globos
    std::vector<Butterfly*> butterflies; //Vector Mariposa
    std::vector<Reward*> rewards; //Vector Recompensas

    //Métodos privados
    void loadLevel();
    void createButterflies(int num);
public:
    PlayState(Game* game);

    void render() const override;
    void update() override;
    void handleEvent(const SDL_Event& event) override;
    void shootArrow(Point2D<> arrowPos);
    void setReward(Point2D<> rewardPos, int reward);
    bool checkCollision(const Rectangle& rect);
    void applyReward(const Reward::Types type);
    void eraseObjects();
    void limpiarReferencias();

    void saveGame() const; //Guardar Nivel
    void loadGame(); //Cargar Nivel
};
