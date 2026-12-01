#pragma once

class GameState;

class GameObject
{
protected:
    GameState* state;
public:
    GameObject(GameState* state);
    virtual ~GameObject();
    virtual void render() const = 0;
    virtual bool update(float delta) = 0;
};
