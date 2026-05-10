#ifndef MEMORYMANAGER_INL__
#define MEMORYMANAGER_INL__

#include "MemoryManager.h"
#include <iostream>
#include "Memory.h"
#include <memory>


template<typename T>
T* MemoryManager::NewTable()
{ // create a new Table (take a Memory<T>* as a T (decltype))
	uint32_t result;
	if (_unused_ids.size()) {
		result = _unused_ids.front();
		_unused_ids.pop();
	}
	else {
		result = nextID;
		nextID++;
	}
	T* that = new T(result);
	that->_id = result;
	_ids[result] = that;
	return that;
}

template<typename T>
God* MemoryManager::AddData(uint32_t id) {//créait un espace memoire et renvoie son pointeur
	auto it = _ids.find(id);
	if (it == _ids.end())
	{
		std::cout << "Bug : ID " << id << " not found" << std::endl;
		return nullptr;
	}
	Memory<T>* t = dynamic_cast<Memory<T>*> (_ids[id]);
	if (!t)
	{
		std::cout << "Bug : not the good Type" << std::endl;
		return nullptr; // bug
	}
	uint32_t result;
	if (t->_unused_ids.size()) {
		result = t->_unused_ids.front();
		t->_unused_ids.pop();
	}
	else {
		result = t->nextID;
		t->nextID++;
	}
	T* that = new T(result);
	that->_id = result;
	t->_memory[result] = that;
	return that;
}

template<typename T>
T* MemoryManager::GetParent(God* enfant)
{
	return dynamic_cast<T*>(enfant);
}

template<typename T>
void MemoryManager::FreeData(uint32_t id, uint32_t freeThis) {
	auto it = _ids.find(id);
	if (it == _ids.end())
	{
		std::cout << "Bug : ID " << id << " not found" << std::endl;
		return;
	}
	Memory<T>* t = dynamic_cast<Memory<T>*> (_ids[freeThis]);
	auto it2 = t->_memory.find(freeThis);
	if (it2 == t->_memory.end())
	{
		std::cout << "Bug : ID " << freeThis << " not found in " << id << std::endl;
		return;
	}
	t->_memory.erase(it2);
}
template<typename T>
void MemoryManager::FreeData(uint32_t id1, uint32_t id2, uint32_t freeThis) {
	auto it = _ids.find(id1);
	if (it == _ids.end())
	{
		std::cout << "Bug : ID " << id1 << " not found" << std::endl;
		return;
	}
	auto it2 = _ids->second.find(id2);
	if (it2 == _ids->second.end())
	{
		std::cout << "Bug : ID " << id2 << " not found" << std::endl;
		return;
	}
	Memory<T>* t = dynamic_cast<Memory<T>*> (it2->second);
	auto it3 = t->_memory.find(freeThis);
	if (it3 == t->_memory.end())
	{
		std::cout << "Bug : ID " << freeThis << " not found in " << id2 << std::endl;
		return;
	}
	delete it3->second;
}
#endif // !MEMORYMANAGER_INL__
