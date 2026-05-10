#pragma once
#include "lib_data/Struct.h"

class PlayerOne
{
private:
	int speed = 50;
	Vector2<float> pos;
	int height;
	int width;

public:

	PlayerOne();
	
	void update();
	
	int GetSpeed();
};

