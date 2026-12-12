#include "Balloon.h"
#include "texture.h"
#include "rectangle.h"
#include <SDL3/SDL.h>
#include "PlayState.h"

Balloon::Balloon(PlayState* state, Texture* textura, int xSpawn, float velocidad, int color)
	: MobileObject(state, Rectangle(Point2D<>(xSpawn, 600.0f), 125.0f, 125.0f), Vector2D<>(0.0f, -velocidad)) {
	this->color = color,
	this->textura = textura;

	static std::random_device rd;
	static std::mt19937 gen(rd());
	static std::uniform_int_distribution<int> dist(0, 2);
	this->reward = dist(gen);
}


void Balloon::render() const { //Dibuja globo
	SDL_FRect destination = position.to_sdl();
	textura->renderFrame(destination, color, activeFrame);
}

bool Balloon::update(float delta) { //Mueve el globo y devuelve false si sale del límite establecido
	if (!exploted) MobileObject::update(delta);
	else {
		animTime += delta;
		if (animTime >= frameTime) {
			animTime = 0.0f;
			activeFrame++;
		}
		if (activeFrame >= 6) animEnd = true;
	}

	if (animEnd && reward != 0) {
		getState()->setReward(position.getTopLeftCorner() + Point2D<>(0, 0), reward);
		reward = false;
	}
	return (position.getTopLeftCorner().getY() > -150 && !animEnd);
}

Balloon::~Balloon() { //Destruye globo

}

bool Balloon::hit(const Rectangle& obj) {
	if (exploted) {
		return false;
	}

	if (SceneObject::hit(obj)) {
		exploted = true;
		return true;
	}
	return false;
}

void Balloon::save(std::ostream& os) const {
	os << "g" << '\n';
	os << position.getTopLeftCorner().getX() << '\n';
	os << position.getTopLeftCorner().getY() << '\n';
	os << velocity.getX() << '\n';
	os << velocity.getY() << '\n';
	os << color << '\n';
	
}

void Balloon::load(std::istream& is) {
	float x, y;
	is >> x;
	is >> y;
	position = Rectangle(Point2D<>(x, y), position.getWidth(), position.getHeight());
	is >> x;
	is >> y;
	velocity = Vector2D<>(x, y);
	is >> color;
}
