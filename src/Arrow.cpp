#include "Arrow.h"
#include "texture.h"
#include "rectangle.h"
#include <SDL3/SDL.h>
#include "PlayState.h"

Arrow::Arrow(Texture* textura, Point2D<> position, PlayState* state)
	: MobileObject(state, Rectangle(position, 125.0f, 25.0f), Vector2D<>(200.0f, 0.0f)) {
	this->textura = textura;
}

void Arrow::render() const
{
	SDL_FRect destination = position.to_sdl();
	textura->renderFrame(destination, 0, 0);
}

bool Arrow::update(float delta) {
	MobileObject::update(delta);

	Point2D<> pos = position.getTopLeftCorner(); //Obtiene la posicion de la flecha
	Rectangle punta(Point2D<>(pos.getX() + position.getWidth() - 20, pos.getY()), 10.0f, 10.0f); //Crea un rectangle en la punta

	this->getState()->checkCollision(punta); //Revisa colisión de la punta con los globos
	return (position.getTopLeftCorner().getX() < 900); //Devuelve false si se sale de la pantalla
}

Arrow::~Arrow() {

}

void Arrow::save(std::ostream& os) const {
	os << "a" << '\n';
	os << position.getTopLeftCorner().getX() << '\n';
	os << position.getTopLeftCorner().getY() << '\n';
	os << velocity.getX() << '\n';
	os << velocity.getY() << '\n';
}

void Arrow::load(std::istream& is) {
	float x, y;
	is >> x;
	is >> y;
	position = Rectangle(Point2D<>(x, y), position.getWidth(), position.getHeight());
	is >> x;
	is >> y;
	velocity = Vector2D<>(x, y);
}
