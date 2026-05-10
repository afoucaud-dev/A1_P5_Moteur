#pragma once

#include "lib_data/Struct.h"


struct SDL_Renderer;

struct Color
{
	int r;
	int g;
	int b;
	int a;
};

class Geometry
{
protected:
	float m_x;
	float m_y;
	int m_width;
	int m_height;

	Color m_color;


public:

	Geometry(int width, int height);

	Vector2<float> GetPosition(float anchorX = 0.5f, float anchorY = 0.5f) const;
	
	void SetPosition(float x, float y, float anchorX = 0.5f, float anchorY = 0.5f);

	void SetColor(const Color& color) { m_color = color; }

	virtual void Draw(SDL_Renderer* renderer) = 0;

};