#pragma once
#include "MobileObject.h"
#include "rectangle.h"
#include "vector2D.h"
#include "texture.h"

class Arrow : public MobileObject
{
private:
	Texture* textura;
public:
	Arrow(Texture* textura, Point2D<> position, PlayState* state);
	~Arrow();
	void render() const override;
	bool update(float delta) override;
	void save(std::ostream& os) const override;
	void load(std::istream& is) override;
};
