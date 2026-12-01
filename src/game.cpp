#include "game.h"

#include <string>

#include <SDL3_image/SDL_image.h>

#include <fstream>

#include <limits>

#include "texture.h"

#include "rectangle.h"

#include "Bow.h"

#include <random>

using namespace std;

// Constantes
constexpr const char* const WINDOW_TITLE = "Bow & Arrow 1.0";
constexpr const char* IMAGE_ROOT = "../assets/images/";
constexpr const char* LEVEL_ROOT = "../assets/levels/";

// Estructura para especificar las texturas que hay que
// cargar y el tamaño de su matriz de frames
struct TextureSpec
{
	const char* name;
	int nrows = 1;
	int ncols = 1;
};

constexpr array<TextureSpec, Game::NUM_TEXTURES> textureList{
	TextureSpec{"bow.png", 1, 2},
	{"arrow.png"},
	{"balloons.png", 7, 6},
	{"butterfly.png", 4, 10}
};

Game::Game()
	: randomGenerator(std::random_device{}()),
	  xSpawn(200, 700),
	  colorBalloon(0, 6),
	  velocityBalloon(75.0f, 250.0f),
	  exit(false)
{
	// Carga SDL y crea la ventana con su renderizador
	if (!SDL_Init(SDL_INIT_VIDEO))
		throw "SDL_Init: "s + SDL_GetError();

	if (!SDL_CreateWindowAndRenderer(WINDOW_TITLE,
	                                 WINDOW_WIDTH, WINDOW_HEIGHT,
	                                 0, &window, &renderer))
		throw "window or renderer: "s + SDL_GetError();

	// Carga las texturas al inicio
	try {
		textures.fill(nullptr);
		string imgRoot = IMAGE_ROOT;

		for (size_t i = 0; i < textures.size(); i++) {
			auto [name, nrows, ncols] = textureList[i];
			textures[i] = new Texture(renderer, (imgRoot + name).c_str(), nrows, ncols);
		}
	}
	catch (...) {
		// TODO: liberar la memoria reservada
		throw; // relanza la excepción
	}

	// Configura que se pueden utilizar capas translúcidas
	// SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

	// TODO: crear los objetos del juego
	
	//ARCO
	bow = new Bow(getTexture(BOW), this);

	loadLevel();
}

void 
Game::loadLevel()
{
	ifstream file(string(LEVEL_ROOT) + to_string(nivel) + ".txt");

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
		else if (key == "butterflies") { // Crea las mariposas que pone en el archivo
			int n;
			file >> n;
			createButterflies(n);

		}
		else {
			file.ignore(numeric_limits<streamsize>::max(), '\n');
		}

	}

	file.close();
}

void
Game::createButterflies(int number)
{
	std::uniform_int_distribution<int> x(0, WINDOW_WIDTH - 50);
	std::uniform_int_distribution<int> y(0, WINDOW_HEIGHT - 50);
	std::uniform_real_distribution<float> speed(-100, 100);

	for (int i = 0; i < number; i++)
	{
		Rectangle pos(
			Point2D<>(x(randomGenerator), y(randomGenerator)),
			50, 50
		);

		Vector2D<> vel(speed(randomGenerator), speed(randomGenerator));

		butterflies.push_back(
			new Butterfly(getTexture(BUTTERFLY), this, pos, vel)
		);
	}
}

Game::~Game()
{
	// TODO: liberar la memoria reservada por la clase
	for (size_t i = 0; i < textures.size(); i++) delete textures[i];

	for (int i = 0; i < arrows.size(); i++) delete arrows[i];
	arrows.clear();

	for (int i = 0; i < balloons.size(); i++) delete balloons[i];
	balloons.clear();

	for (int i = 0; i < butterflies.size(); i++) delete butterflies[i];
	butterflies.clear();

	delete bow;
}

void
Game::render() const
{
	SDL_SetRenderDrawColor(renderer, 0, 140, 0, 255);
	SDL_RenderClear(renderer);
	
	bow->render(); //Renderiza arco
	for (int i = 0; i < arrows.size(); i++) arrows[i]->render();
	for (int i = 0; i < balloons.size(); i++) balloons[i]->render(); //Renderiza todos los globos

	//Renderiza el texto de los puntos
	SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
	string puntuacion = "Puntos: " + to_string(puntos);
	SDL_RenderDebugText(renderer, 25, 25, puntuacion.c_str());

	//Renderiza el texto de las flechas restantes
	string flechas = "Flechas: " + to_string(bow->getArrowsLeft());
	SDL_RenderDebugText(renderer, 695, 25, flechas.c_str());

	for (int i = 0; i < butterflies.size(); i++) {
		butterflies[i]->render();
	}

	SDL_RenderPresent(renderer);
}

void
Game::update()
{
	float delta = 1.0f / FRAME_RATE;
	// TODO
	timer += delta;
	//Crea globo cada _balloonInverval segundos
	if (timer > balloonInverval) { 
		timer = 0.0f;
		balloon* balloonAux = new balloon(getTexture(BALLOONS), xSpawn(randomGenerator), velocityBalloon(randomGenerator), colorBalloon(randomGenerator), this);
		balloons.push_back(balloonAux);
	}
	//Update de globos y los Destruye los globos y elimina su puntero al salir de la pantalla
	for (int i = 0; i < balloons.size();) {
		if (!balloons[i]->update(delta)) {
			delete balloons[i];
			balloons.erase(balloons.begin() + i);
		}
		else i++;
	}
	//
	for (int i = 0; i < arrows.size();) {
		if (!arrows[i]->update(delta)) {
			delete arrows[i];
			arrows.erase(arrows.begin() + i);
		}
		else i++;
	}

	for (int i = 0; i < butterflies.size();) {
		if (!butterflies[i]->update(delta)) {
			delete butterflies[i];
			butterflies.erase(butterflies.begin() + i);
		}
		else {
			i++;
		}
	}

	//Carga 
	bow->update(delta);
	if (bow->getArrowsLeft() == 0 && arrows.empty()) {
		exit = true;
	}

	if (puntos >= objetivo) {
		this->nextLevel();
	}
}

void
Game::run()
{
	while (!exit) {
		// TODO: implementar bucle del juego
		Uint64 start = SDL_GetTicks();

		handleEvents();
		update();
		render();

		Uint64 elapsed = SDL_GetTicks() - start;

		if (elapsed < FRAME_PERIOD) {
			SDL_Delay(FRAME_PERIOD - elapsed);
		}
	}
}

void
Game::handleEvents()
{
	SDL_Event event;

	// Only quit is handled directly, everything else is delegated
	while (SDL_PollEvent(&event)) {
		if (event.type == SDL_EVENT_QUIT)
			exit = true;

		if (event.type == SDL_EVENT_KEY_DOWN && (event.key.mod & SDL_KMOD_CTRL)) {
			if (event.key.key == SDLK_S) saveGame();
			else if (event.key.key == SDLK_O) loadGame();
		}
	
		bow->handleEvent(event);
	}
}

bool //colisiones revisador
Game::checkCollision(const Rectangle& rect)
{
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

	return false;
}

void
Game::shootArrow(Rectangle arrowPos) {
	Arrow* arrowAux = new Arrow(getTexture(ARROW), arrowPos, this);
	arrows.push_back(arrowAux);
}

void
Game::nextLevel() {
	nivel++;
	puntos = 0;

	for (int i = 0; i < arrows.size(); i++) delete arrows[i];
	arrows.clear();

	for (int i = 0; i < balloons.size(); i++) delete balloons[i];
	balloons.clear();

	for (int i = 0; i < butterflies.size(); i++) delete butterflies[i];
	butterflies.clear();

	this->loadLevel();
}

void
Game::saveGame() const {
	std::ofstream file("saved.txt");

	if (!file.is_open()) return;

	file << nivel << '\n';
	file << puntos << '\n';

	bow->save(file);

	//Globos
	file << balloons.size() << '\n';

	for (int i = 0; i < balloons.size(); i++) {
		balloons[i]->save(file);
	}

	//Flechas
	file << arrows.size() << '\n';

	for (int i = 0; i < arrows.size(); i++)
	{
		arrows[i]->save(file);
	}

	//Mariposas
	file << butterflies.size() << '\n';

	for (int i = 0; i < butterflies.size(); i++)
	{
		butterflies[i]->save(file);
	}

	file.close();

}

void
Game::loadGame() {
	std::ifstream file("saved.txt");

	if (!file.is_open()) return;

	for (int i = 0; i < arrows.size(); i++) delete arrows[i];
	arrows.clear();

	for (int i = 0; i < balloons.size(); i++) delete balloons[i];
	balloons.clear();

	for (int i = 0; i < butterflies.size(); i++) delete butterflies[i];
	butterflies.clear();

	file >> nivel;
	file >> puntos;

	bow->load(file);

	int num;

	file >> num;

	for (int i = 0; i < num; i++)
	{
		balloon* b = new balloon(getTexture(BALLOONS), 0, 0, 0, this);

		b->load(file);
		balloons.push_back(b);
	}

	//Flechas
	file >> num;

	for (int i = 0; i < num; i++)
	{
		Arrow* a = new Arrow(
			getTexture(ARROW),
			Rectangle(Point2D<>(0, 0), 125, 25),
			this
		);

		a->load(file);
		arrows.push_back(a);
	}

	//Mariposas
	file >> num;

	for (int i = 0; i < num; i++)
	{
		Butterfly* b = new Butterfly(
			getTexture(BUTTERFLY),
			this,
			Rectangle(Point2D<>(0, 0), 50, 50),
			Vector2D<>()
		);

		b->load(file);
		butterflies.push_back(b);
	}

	file.close();
}
