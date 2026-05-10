#pragma once
#include "lib_data/Struct.h"
#include <cmath>

class MyMaths
{
private:


public:

	void Collider(Vector2<float>* velocity, Vector2<int> wall_pos1, Vector2<int> wall_pos2);

	//void SetSpeed(int mass_me, int mass_he, int* speed);
};

namespace Math
{
	float GetDistance(Vector2<float> a, Vector2<float> b);
}