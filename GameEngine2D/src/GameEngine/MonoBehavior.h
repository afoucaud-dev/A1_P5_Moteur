#pragma once
#include "Componant.h"

class MonoBehavior : public Componant
{
public:
	MonoBehavior() : Componant(IdComponant::MonoBehavior) {}
	virtual void Update() = 0;
	//drawable
	virtual void Draw() = 0;
};

