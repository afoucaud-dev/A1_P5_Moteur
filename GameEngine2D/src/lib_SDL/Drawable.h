#pragma once
#include <SDL3/SDL.h>

class Drawable
{
public:

	virtual void Draw(SDL_Renderer* renderer) = 0;

};