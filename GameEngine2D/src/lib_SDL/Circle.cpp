#include "Circle.h"

Circle::Circle(int radius, int precision) : Geometry(radius * 2, radius * 2)
{
	m_precision = precision;
}

void Circle::Draw(SDL_Renderer* renderer)
{
	float perimeter = 2 * M_PI;
	float step = perimeter / m_precision;

	float radius = GetRadius();

	Vector2<float> center = GetPosition(0.5f, 0.5f);

	float lastX = radius * cos(0) + center._x;
	float lastY = radius * sin(0) + center._y;

	for (int i = 1; i <= m_precision; i++)
	{
		float currentX = radius * cos(step * i) + center._x;
		float currentY = radius * sin(step * i) + center._y;

		SDL_RenderLine(renderer, lastX, lastY, currentX, currentY);

		lastX = currentX;
		lastY = currentY;
	}
}


int Circle::GetRadius() const
{
	return m_width / 2;
}