#pragma once
#include "Collider.h"
class ColliderSquare : public Collider
{
public:
	Vector2<float> _a, _b; // coin haut gauche, coin bas droit 

	friend class ColliderCircle;

	ColliderSquare(Vector2<float> up_left, Vector2<float> down_right) :
		Collider(IdCollider::Circle),
		_a(up_left),
		_b(down_right)
	{}
	bool IsColliding(Collider* target)override;

	bool SquareVsSquare(const ColliderSquare* a, const ColliderSquare* b);

	bool SquareVsCircle(const ColliderSquare* square, const ColliderCircle* circle);
};
