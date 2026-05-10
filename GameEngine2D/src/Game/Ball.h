#pragma once
#include "MonoBehavior.h"
#include "Entity.h"
#include "SDL3/SDL.h"
#include "Transform.h"
#include "ColliderCircle.h"
#include "RenderManager.h"

class Ball : public MonoBehavior
{
public:
	Ball(Entity* me,Vector2<float> pos);
	void Update()override;
	void Draw()override;
private:
	RenderManager* renderManager;

	Entity* _me;
	Transform* _pos;
	ColliderCircle* collider;
	bool d;
	int speed;
};

