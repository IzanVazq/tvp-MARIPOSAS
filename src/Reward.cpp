#include "Reward.h"
#include "texture.h"
#include "rectangle.h"
#include <SDL3/SDL.h>
#include "PlayState.h"

Reward::Reward(PlayState* state, Texture* textura, Point2D<> position, Types type)
	: SceneObject(state, Rectangle(position, 50, 50)) {
	this->textura = textura;
	this->type = type;
}

Reward::~Reward() {
}

void Reward::render() const { //Dibuja globo
	SDL_FRect destination = position.to_sdl();
	textura->renderFrame(destination, type, activeFrame);
}

bool Reward::update(float delta) {

    position.move(Vector2D<>(0.0f, speed * delta));

    //Animación guay
    animTime += delta;
    if (animTime >= frameTime) {
        animTime = 0.0f;
        activeFrame = (activeFrame + 1) % 8;
    }

    return (position.getTopLeftCorner().getY() < 600 && !picked);
}

bool Reward::hit(const Rectangle& obj) {
	if (!picked && SceneObject::hit(obj)) {
		getState()->applyReward(type);
		picked = true;
		return true;
	}
	return false;
}
