#pragma once
#include <vector>
#include "MonoBehavior.h"
#include "Entity.h"
#include "Memory.h"
class Scene
{
public:
	Memory<Entity> _data;
	std::vector<MonoBehavior*> _monobehavior;

};

