
#include "Player.h"
#include "InputManager.h"
#include "SceneManager.h"

Player::Player(Entity* me, SDL_Keycode up, SDL_Keycode down,Vector2<float> pos) :
	_me(me),
	_up(up),
	_down(down),
	renderManager(RenderManager::Get()),
	speed(10)
{
	for (int i = 0; i < _me->_componants->_memory.size(); i++)
	{
		Collider *result;
		switch (_me->_componants->_memory[i]->_idType)
		{
		case IdComponant::Transform:
			_pos = dynamic_cast<Transform*>(_me->_componants->_memory[i]);
			_pos->_transform = pos;
			break;
		case IdComponant::Collider:
			result = dynamic_cast<Collider*>(_me->_componants->_memory[i]);
			if (result->_idCollider == IdCollider::Square)
				collider = dynamic_cast<ColliderSquare*>(result);
			break;
		default:
			break;
		}
	}
}

// Update
void Player::Update()
{
	//action (input for player)
	InputManager* inputManager = InputManager::Get();
	inputManager->Update();
	if (inputManager->IsHeld(_up))
	{
		_pos->_transform._y += speed;
	}
	else if (inputManager->IsHeld(_down))
	{
		_pos->_transform._y -= speed;
	}
}

// Render
void Player::Draw()
{
	// render un rect de la taille du collider à la position du transform 
	// le render et le collider doit prendre le même espace
	renderManager->DrawRect(collider->_a, collider->_b);
}