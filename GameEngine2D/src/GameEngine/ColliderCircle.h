#pragma once
#include "Collider.h"
#include "ColliderSquare.h"
#include "lib_gen/MyMaths.h"

class ColliderCircle : public Collider
{
private:
	Vector2<float> _pos;
	int _radius;

public:
	ColliderCircle(int radius, Vector2<float> pos) :
		Collider(IdCollider::Square),
		_radius(radius),
		_pos(pos) {};

	bool IsColliding(Collider* target) override;

	Vector2<float> GetPosition(float anchorX, float anchorY) const;

	int GetRadius() const;

	bool CircleVsCircle( ColliderCircle* circle1,  ColliderCircle* circle2);

	bool CircleVsSquare( ColliderCircle* circle, ColliderSquare* square);
};