#ifndef COMPONANTS___
#define COMPONANTS___
#include "lib_data/Struct.h"
#include "lib_data/MemoryManager.h"
enum class IdComponant
{
	Transform = 0,
	MonoBehavior = 1,
	Collider = 2
};
class Componant 
{
public:
	Componant(IdComponant idType);
	virtual ~Componant() = default;
	uint32_t _id;
	IdComponant _idType;
};
#endif // !COMPONANTS___


