#ifndef PLAYER_H__
#include "MonoBehavior.h"
#include "Entity.h"
#include "SDL3/SDL.h"
#include "Transform.h"
#include "ColliderSquare.h"
#include "RenderManager.h"
#include "lib_SDL/Rectangle.h"

class Player : public MonoBehavior
{
public:
	Player(Entity* me,SDL_Keycode up, SDL_Keycode down,Vector2<float> pos);
	void Update()override;
	void Draw()override;
private:
	RenderManager* renderManager;

	Entity* _me;
	SDL_Keycode _up, _down;
	Transform* _pos;
	ColliderSquare* collider;
	int speed;
};
#endif // !PLAYER_H__