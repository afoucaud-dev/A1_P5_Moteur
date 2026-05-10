#include "Geometry.h"

Geometry::Geometry(int width, int height)
{
	m_x = 0;
	m_y = 0;
	m_width = width;
	m_height = height;

	m_color = { 255,255,255,255 };
}

Vector2<float> Geometry::GetPosition(float anchorX, float anchorY) const
{
	Vector2<float> pos;

	pos._x = m_x + m_width * anchorX;
	pos._y = m_y + m_height * anchorY;

	return pos;
}

void Geometry::SetPosition(float x, float y, float anchorX, float anchorY)
{
	m_x = x - m_width * anchorX;
	m_y = y - m_height * anchorY;
}