#include "Ball.h"
#include "RenderManager.h"

Ball::Ball(Entity* me,Vector2<float> pos) :
	_me(me),
	renderManager(RenderManager::Get()),
	speed(100),
	d(false)
{
	for (int i = 0; i < _me->_componants->_memory.size(); i++)
	{
		Collider* result;
		switch (_me->_componants->_memory[i]->_idType)
		{
		case IdComponant::Transform:
			_pos = dynamic_cast<Transform*>(_me->_componants->_memory[i]);
			_pos->_transform = pos;
			break;
		case IdComponant::Collider:
			result = dynamic_cast<Collider*>(_me->_componants->_memory[i]);
			if (result->_idCollider == IdCollider::Circle)
				collider = dynamic_cast<ColliderCircle*>(result);
			break;
		default:
			break;
		}
	}
}

void Ball::Update()
{
	if (!d)
		_pos->_transform._x += speed;
	else
		_pos->_transform._x -= speed;
}


void Ball::Draw()
{
	renderManager->DrawCircle(collider->GetPosition(0.5f, 0.5f), collider->GetRadius());
}