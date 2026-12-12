#pragma once
#include <ostream>
#include <istream>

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
    virtual void save(std::ostream& file) const {}
    virtual void load(std::istream& file) {}
};
