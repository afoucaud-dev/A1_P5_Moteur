#include "ColliderCircle.h"
#include "Collider.h"
#include "ColliderSquare.h"
#include "lib_data/MemoryManager.h"



int ColliderCircle::GetRadius() const
{
    return _radius;
}


Vector2<float> ColliderCircle::GetPosition(float anchorX, float anchorY) const
{
    Vector2<float> pos;

    pos._x = _pos._x + (_radius * 2) * anchorX;
    pos._y = _pos._y + (_radius * 2) * anchorY;

    return pos;
}



bool ColliderCircle::CircleVsCircle( ColliderCircle* circle1,  ColliderCircle* circle2)
{
    Vector2<float> center1 = circle1->GetPosition(0.5f, 0.5f);
    Vector2<float> center2 = circle2->GetPosition(0.5f, 0.5f);

    float distance = Math::GetDistance(circle1->_pos, circle2->_pos);
    float radiusDist = circle1->GetRadius() + circle2->GetRadius();

    return distance <= radiusDist;
}




bool ColliderCircle::CircleVsSquare( ColliderCircle* circle,  ColliderSquare* square)
{
    Vector2<float> center = circle->GetPosition(0.5f, 0.5f);
    int radius = circle->GetRadius();

    float closeX = std::max(square->_a._x, std::min(center._x, square->_b._x));
    float closeY = std::max(square->_a._y, std::min(center._y, square->_b._y));

    float dx = center._x - closeX;
    float dy = center._y - closeY;

    return (dx * dx + dy * dy) <= (radius * radius);
}




bool ColliderCircle::IsColliding(Collider* target)
{
    MemoryManager memory = MemoryManager::Get();
    IdCollider a = target->_idCollider;
    if (a == IdCollider::Circle)
    {
        ColliderCircle* other = dynamic_cast<ColliderCircle*>(target);
        return CircleVsCircle(this, other);
    }
    else if (a == IdCollider::Square)
    {
        ColliderSquare* other = dynamic_cast<ColliderSquare*>(target);
        return CircleVsSquare(this, other);
    }
}