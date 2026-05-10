
#ifndef Struct_
#define Struct_
#include <vector>

template<typename T>
struct Vector2
{
	T _x, _y;
};
template<typename T, typename U>
struct Vector3
{
	T _x, _y, _z;
};
template<typename T>
struct Node
{
	T *_prev, *_next;
};

#endif // !Struct_