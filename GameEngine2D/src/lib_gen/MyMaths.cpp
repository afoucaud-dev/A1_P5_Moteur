#include "MyMaths.h"


void MyMaths::Collider(Vector2<float>* velocity, Vector2<int> wall_pos1, Vector2<int> wall_pos2)
{
	Vector2<float> m;
	m._x = wall_pos2._x - wall_pos1._x;
	m._y = wall_pos2._y - wall_pos1._y;

	Vector2<float> n;
	n._x = -m._y;
	n._y = m._x;

	float normalization = std::sqrt(m._y * m._y + m._x * m._x);

	n._x /= normalization;
	n._y /= normalization;

	float dot = velocity->_x * n._x + velocity->_y * n._y;


	velocity->_x = velocity->_x - 2.0f * dot * n._x;
	velocity->_y = velocity->_y - 2.0f * dot * n._y;
}


namespace Math
{
	float GetDistance(Vector2<float> a, Vector2<float> b)
	{
		float x = (a._x - b._x);
		float y = (a._y - b._y);
		float distanceX = x * x;
		float distanceY = y * y;
		float distance = sqrt(distanceX + distanceY);

		return distance;
	}
}
