#include"MemoryManager.h"

MemoryManager& MemoryManager::Get()
{
	static MemoryManager instance;
	return instance;
}
void MemoryManager::FreeTable(uint32_t id)
{
	auto it = _ids.find(id);
	if (it == _ids.end())
	{
		std::cout << "Bug : ID " << id << " not found" << std::endl;
		return;
	}
	_ids.erase(it);
	_unused_ids.push(id);
}