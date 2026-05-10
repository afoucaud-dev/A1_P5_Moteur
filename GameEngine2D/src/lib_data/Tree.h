#ifndef Tree_
#define Tree_

#include <vector>
#include <iostream>
#include "God.h"

template<typename T>
class Tree : public God
{
public:
	Tree(uint32_t id) : _id(id) {};
	uint32_t _id;
	std::vector<God> _me;
};
#endif // !Tree_