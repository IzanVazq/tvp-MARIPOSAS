#pragma once
#include "GameObject.h"
#include "rectangle.h"

class PlayState;
class SceneObject : public GameObject
{
protected:
    Rectangle position;
    PlayState* getState() const;
public:
    SceneObject(PlayState* state, const Rectangle& position);
    virtual ~SceneObject();
    bool hit(const Rectangle& rect) const;
};
