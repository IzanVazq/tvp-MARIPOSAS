#pragma once
#include "SceneObject.h"
#include "vector2D.h"
#include "texture.h"

class Reward : public SceneObject
{
public:
	enum Types {
		LEVEL_UP,
		EXTRA_ARROWS
	};

	Reward(PlayState* state, Texture* texture, Point2D<> position, Types type);
	~Reward();
	void render() const override;
	bool update(float delta) override;
	bool hit(const Rectangle& rect);
private:
	Texture* textura;
	Types type;

	int activeFrame = 0;
	float animTime = 0.0f;
	const float frameTime = 0.1f;

	float speed = 20.0f;

	bool picked = false;
};

