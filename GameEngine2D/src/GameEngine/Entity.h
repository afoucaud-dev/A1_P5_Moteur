#ifndef ENTITY_H__
#define ENTITY_H__
#include <map>
#include "Componant.h"
#include "lib_data/God.h"

class Entity : public God
{
public:
	Entity(uint32_t id) : _id(id){}
	uint32_t _id;
	Memory<Componant>* _componants;
};
#endif // !ENTITY_H__



