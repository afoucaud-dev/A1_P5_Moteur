#ifndef IDMANAGER_H__
#define IDMANAGER_H__
#include <map>
#include <vector>
#include <queue>
#include <iostream>
#include "lib_data/God.h"


class MemoryManager
{
public:
	static MemoryManager& Get();

	template<typename T>
	T* NewTable();

	void FreeTable(uint32_t id);

	template<typename T>
	God* AddData(uint32_t id);
	template<typename T>
	T* GetParent(God* enfant);
	template<typename T>
	void FreeData(uint32_t id, uint32_t freeThis);
	template<typename T>
	void FreeData(uint32_t id1, uint32_t id2, uint32_t freeThis);

private:
	MemoryManager() : nextID(0) {};
	friend class SceneManager;
	std::map<uint32_t, God*> _ids;

	std::queue<uint32_t> _unused_ids;
	int nextID;
};

#include "MemoryManager.inl"
#endif // !IDMANAGER_H__