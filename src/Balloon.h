#pragma once
#include "MobileObject.h"
#include "rectangle.h"
#include "vector2D.h"
#include "texture.h"

class Balloon : public MobileObject
{
private:
	int color; // Indice del coso
	bool exploted = false; //Estado del globo
	int activeFrame = 0;
	float animTime = 0.0f;
	const float frameTime = 0.1f;
	bool animEnd = false;
	int reward = 0;
	Texture* textura;

public:
	Balloon(PlayState* state, Texture* textura, int xSpawn, float velocidad, int color);
	~Balloon();
	void render() const override;
	bool update(float delta) override;
	void save(std::ostream& os) const override;
	void load(std::istream& is) override;
	bool hit(const Rectangle& obj);
};

