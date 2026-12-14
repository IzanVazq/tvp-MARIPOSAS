#include "PlayState.h"
#include "PauseState.h"
#include "game.h"
#include <string>
#include <fstream>
#include <istream>
#include <ostream>
#include <algorithm>

using namespace std;

PlayState::PlayState(Game* game)
    : GameState(game),
    randomGenerator(std::random_device{}()), xSpawn(200, 700),
    colorBalloon(0, 6), velocityBalloon(75.0f, 250.0f) {

    //Arco
    bow = new Bow(game->getTexture(Game::BOW), this);
    gameObjects.push_back(bow);
    eventHandlers.push_back(bow);

    loadLevel();
}

void PlayState::loadLevel() {

    ifstream file(string(Game::LEVEL_ROOT) + to_string(nivel) + ".txt");

    string key;

    while (file >> key) {

        if (key == "arrows") {
            int n;
            file >> n;
            bow->setArrowsLeft(n);
        }
        else if (key == "baldelay") {
            int t;
            file >> t;
            balloonInverval = t / 1000.0f;
        }
        else if (key == "balpoints") {
            int p;
            file >> p;
            balPuntos = p;
        }
        else if (key == "goal") {
            int g;
            file >> g;
            objetivo = g;
        }
        else if (key == "butterflies" && !saveloading) { // Crea las mariposas que pone en el archivo
            int n;
            file >> n;
            createButterflies(n);

        }
        else {
            file.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    saveloading = false;
    file.close();
}

void PlayState::render() const {
    SDL_Renderer* renderer = getGame()->getRenderer();

    SDL_SetRenderDrawColor(renderer, 0, 140, 0, 255);
    SDL_RenderClear(renderer);

    //Renderiza el texto de los puntos
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    string puntuacion = "Puntos: " + to_string(puntos);
    SDL_RenderDebugText(renderer, 25, 25, puntuacion.c_str());

    //Renderiza el texto de las flechas restantes
    string flechas = "Flechas: " + to_string(bow->getArrowsLeft());
    SDL_RenderDebugText(renderer, 695, 25, flechas.c_str());

    GameState::render();
}

void PlayState::update() {

    timer += delta;

    if (timer > balloonInverval) {
        timer = 0.0f;

        Balloon* balloonAux = new Balloon(
            this,
            getGame()->getTexture(Game::BALLOONS),
            xSpawn(randomGenerator),
            velocityBalloon(randomGenerator),
            colorBalloon(randomGenerator)
        );

        balloons.push_back(balloonAux);
        gameObjects.push_back(balloonAux);
    }

    GameState::update();

    limpiarReferencias();

    if (subirNivelPendiente) {

        subirNivelPendiente = false;

        nivel++;
        puntos = 0;

        eraseObjects();

        loadLevel();
    }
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

    if (event.type == SDL_EVENT_KEY_DOWN && (event.key.mod & SDL_KMOD_CTRL)) {
        if (event.key.key == SDLK_S) saveGame();
        else if (event.key.key == SDLK_O) loadGame();
    }

    GameState::handleEvent(event);
}

bool PlayState::checkCollision(const Rectangle& rect) {

    //Colisiones Globos
    for (int i = 0; i < balloons.size(); i++) {
        if (balloons[i]->hit(rect)) {
            puntos += balPuntos;
            return true;
        }
    }

    //Colisiones Mariposas
    for (int i = 0; i < butterflies.size(); i++)
    {
        if (butterflies[i]->hit(rect))
        {
            puntos -= 10;
            return true;
        }
    }

    //Colisiones Recompensas
    for (int i = 0; i < rewards.size(); i++)
    {
        if (rewards[i]->hit(rect)) return true;
    }

    return false;
}

void PlayState::shootArrow(Point2D<> arrowPos) {
    Arrow* arrowAux = new Arrow(getGame()->getTexture(Game::ARROW), arrowPos, this);
    arrows.push_back(arrowAux);
    gameObjects.push_back(arrowAux);
}

void PlayState::setReward(Point2D<> rewardPos, int reward) {
    Reward::Types type;
    if (reward == 1) type = Reward::LEVEL_UP;
    else type = Reward::EXTRA_ARROWS;

    Reward* rewAux = new Reward(this, getGame()->getTexture(Game::REWARD), rewardPos, type);
    rewards.push_back(rewAux);
    gameObjects.push_back(rewAux);
}

void PlayState::applyReward(const Reward::Types type) {

    if (type == Reward::LEVEL_UP) {
        subirNivelPendiente = true;
    }
    else if (type == Reward::EXTRA_ARROWS) {
        bow->setArrowsLeft(bow->getArrowsLeft() + 3);
    }
}
void PlayState::createButterflies(int num) {

    std::uniform_int_distribution<int> x(0, Game::WINDOW_WIDTH - 50);
    std::uniform_int_distribution<int> y(0, Game::WINDOW_HEIGHT - 50);
    std::uniform_real_distribution<float> speed(-100, 100);

    for (int i = 0; i < num; i++)
    {
        Rectangle pos(Point2D<>(x(randomGenerator), y(randomGenerator)), 50, 50);

        Vector2D<> vel(speed(randomGenerator), speed(randomGenerator));

        Butterfly* butterAux = new Butterfly(getGame()->getTexture(Game::BUTTERFLY), this, pos, vel);
        butterflies.push_back(butterAux);
        gameObjects.push_back(butterAux);
    }
}

void PlayState::saveGame() const {
    std::ofstream file("saved.txt");

    //Nivel y puntos
    file << nivel << '\n';
    file << puntos << '\n';

    //Arco
    for (GameObject* object : gameObjects) object->save(file);
}

void PlayState::loadGame() {
    saveloading = true;

    eraseObjects();

    std::ifstream file("saved.txt");

    file >> nivel;
    file >> puntos;

    loadLevel();

    string key;

    while (file >> key) {
        if (key == "b") {
            bow->load(file);
        }
        else if (key == "g") {
            Balloon* balloonAux = new Balloon(this, getGame()->getTexture(Game::BALLOONS), xSpawn(randomGenerator), velocityBalloon(randomGenerator), colorBalloon(randomGenerator));
            balloonAux->load(file);
            balloons.push_back(balloonAux);
            gameObjects.push_back(balloonAux);

        }
        else if (key == "a") {
            Arrow* arrowAux = new Arrow(getGame()->getTexture(Game::ARROW), Point2D<>(0,0), this);
            arrowAux->load(file);
            arrows.push_back(arrowAux);
            gameObjects.push_back(arrowAux);
        }
        else if (key == "f") {
            Butterfly* butterAux = new Butterfly(getGame()->getTexture(Game::BUTTERFLY), this, Rectangle(Point2D<>(0, 0), 50, 50), Vector2D<>(0, 0));
            butterAux->load(file);
            butterflies.push_back(butterAux);
            gameObjects.push_back(butterAux);
        }
        else file.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    file.close();
}

void PlayState::eraseObjects() {

    auto it = gameObjects.begin();

    while (it != gameObjects.end()) {

        GameObject* object = *it;

        if (object != bow) {
            delete object;
            it = gameObjects.erase(it);
        }
        else {
            ++it;
        }
    }

    arrows.clear();
    balloons.clear();
    butterflies.clear();
    rewards.clear();
}

void PlayState::limpiarReferencias() {

    auto existe = [this](auto* objeto) {
        return std::find(
            gameObjects.begin(),
            gameObjects.end(),
            objeto
        ) != gameObjects.end();
        };

    std::erase_if(arrows, [&](Arrow* p) {
        return !existe(p);
        });

    std::erase_if(balloons, [&](Balloon* p) {
        return !existe(p);
        });

    std::erase_if(butterflies, [&](Butterfly* p) {
        return !existe(p);
        });

    std::erase_if(rewards, [&](Reward* p) {
        return !existe(p);
        });
}
