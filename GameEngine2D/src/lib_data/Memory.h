#pragma once
#include "lib_data/God.h"
#include <map>
#include <memory>
#include <queue>

template<typename T>
class Memory : public God
{
public:
	Memory(uint32_t id) : _id(id) {};
	uint32_t _id;
	std::map<uint32_t, T*> _memory;
	std::queue<int> _unused_ids;
	int nextID;
};