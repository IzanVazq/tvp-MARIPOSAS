#pragma once
#include "SceneObject.h"
#include "SDL3/SDL.h"
#include "rectangle.h"
#include "vector2D.h"
#include "texture.h"
#include "EventHandler.h"

class Bow : public SceneObject, public EventHandler
{
private:
	Texture* textura;
	float dir = 0.0f; //Dirección de movimiento vertical
	float speed = 200.0f; //Velocidad de movimiento
	int arrowsLeft = 10;
	bool charged = false; //Estado del arco
public:
	Bow(Texture* textura, PlayState* state);
	~Bow();
	void render() const override;
	bool update(float delta) override;
	void handleEvent(const SDL_Event& event) override;
	void save(std::ostream& os) const override;
	void load(std::istream& is) override;
	int getArrowsLeft() const {
		return arrowsLeft;
	}
	void setArrowsLeft(int n) {
		arrowsLeft = n;
	}
};

