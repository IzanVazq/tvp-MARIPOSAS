#include "SceneObject.h"
#include "PlayState.h"

SceneObject::SceneObject(PlayState* state, const Rectangle& position)
    : GameObject(state) {
    this->position = position;
}

SceneObject::~SceneObject() {
}

bool SceneObject::hit(const Rectangle& rect) const {
    return position.hasIntersection(rect);
}

PlayState* SceneObject::getState() const {
    return (PlayState*) state;
}  
