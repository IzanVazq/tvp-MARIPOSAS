#include "MobileObject.h"

MobileObject::MobileObject(PlayState* state, const Rectangle& position, const Vector2D<>& velocity)
    : SceneObject(state, position) {
    this->velocity = velocity;
}

MobileObject::~MobileObject() {
}

bool MobileObject::update(float delta) {
    position.move(velocity * delta);
    return true;
}
