#include "ColliderSquare.h"
#include "ColliderCircle.h"
#include "Collider.h"
#include "lib_data/MemoryManager.h"



bool ColliderSquare::SquareVsSquare(const ColliderSquare* a, const ColliderSquare* b)
{
    if (a->_b._x < b->_a._x || a->_a._x > b->_b._x)
    {
        return false;
    }
    if (a->_b._y < b->_a._y || a->_a._y > b->_b._y)
    {
        return false;
    }
    return true;
}

bool ColliderSquare::SquareVsCircle(const ColliderSquare* square, const ColliderCircle* circle)
{
    Vector2<float> center = circle->GetPosition(0.5f, 0.5f);
    int radius = circle->GetRadius();

    float closeX = std::max(square->_a._x, std::min(center._x, square->_b._x));
    float closeY = std::max(square->_a._y, std::min(center._y, square->_b._y));

    float dx = center._x - closeX;
    float dy = center._y - closeY;

    return (dx * dx + dy * dy) <= (radius * radius);
}
bool ColliderSquare::IsColliding(Collider* target)
{
    MemoryManager memory = MemoryManager::Get();
    IdCollider a = target->_idCollider;
    if (a == IdCollider::Circle)
    {
        ColliderCircle* other = dynamic_cast<ColliderCircle*>(target);
        return SquareVsCircle(this, other);
    }
    else if (a == IdCollider::Square)
    {
        ColliderSquare* other = dynamic_cast<ColliderSquare*>(target);
        return SquareVsSquare(this, other);
    }
}
