#pragma once
#include "Componant.h"

enum class IdCollider
{
	Circle = 0,
	Square = 1,
};

class Collider : public Componant
{
public:
	Collider(IdCollider idCollider) : Componant(IdComponant::Collider),_idCollider(idCollider) {};
	virtual bool IsColliding(Collider* target) = 0;
	IdCollider _idCollider;
};