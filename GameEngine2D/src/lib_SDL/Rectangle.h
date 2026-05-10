#pragma once

#include "Geometry.h"
//#include "lib_gen/MyMaths.h"
#include <SDL3/SDL.h>


class Rectangle : public Geometry
{
private:

public:

	Rectangle(int width, int height);

	void Draw(SDL_Renderer* renderer) override;

	int GetWidth() const;

	int GetHeight() const;

	bool IsColliding(const Rectangle* target) const;
};