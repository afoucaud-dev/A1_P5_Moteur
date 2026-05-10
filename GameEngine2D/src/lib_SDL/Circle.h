#pragma once

#include "Geometry.h"
#include "lib_gen/MyMaths.h"
#include <SDL3/SDL.h>

#define DEFAULT_PRECISION 30
#define M_PI    3.14159265358979323846264338327950288   /**< pi */

class Circle : public Geometry
{
private:
	int m_precision;

public:

	Circle(int radius, int precision = DEFAULT_PRECISION);

	void Draw(SDL_Renderer* renderer) override;

	int GetRadius() const;

	bool IsColliding(const Circle* target);
};