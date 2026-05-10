
#include <SDL3/SDL.h>
#include "TimeManager.h"
#include <iostream>
#include "lib_data/MemoryManager.h"

TimeManager* TimeManager::Instance = nullptr;
TimeManager* TimeManager::Get()
{
	if (!Instance)
		Instance = new TimeManager();
	return Instance;
}
TimeManager::TimeManager() : fpsCap(true) {
	MemoryManager memoryManager = MemoryManager::Get();
	_data = memoryManager.NewTable<CD>();
	fps = New();
	fps->_o = SDL_GetTicksNS();
	fps->_cd = 60;
	fps->_percentReduction = 0;
}
TimeManager::~TimeManager()
{
	MemoryManager memoryManager = MemoryManager::Get();

	memoryManager.FreeTable(_data->_id);
}

CD* TimeManager::New()
{
	MemoryManager memoryManager = MemoryManager::Get();

	return memoryManager.GetParent<CD>(memoryManager.AddData<CD>(_data->_id));
}
void TimeManager::Delete(uint32_t id)
{
	MemoryManager memoryManager = MemoryManager::Get();

	memoryManager.FreeData<CD>(_data->_id, id);
}
bool TimeManager::Cooldown(CD t)
{
	Uint64 now = SDL_GetTicksNS();
	double deltaTime = (now - t._o) / 1e9;
	double cd = t._cd * t._percentReduction;

	if (deltaTime >= cd)
	{
		t._o = now;
		return true;
	}
	return false;
}
void TimeManager::FpsCap()
{
	Uint64 now = SDL_GetTicksNS();

	double deltaTime = (now - fps->_o) / 1e9;
	double diff = fps->_cd * fps->_percentReduction - deltaTime;

	//Cap FPS
	if (diff > 0)
	{
		SDL_DelayNS(Uint32(diff * 1e9));
	}
}
// a penser pour l'affichage des fps