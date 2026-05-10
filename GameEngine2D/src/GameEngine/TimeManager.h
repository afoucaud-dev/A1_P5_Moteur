#ifndef TIMEMANAGER_H__
#define TIMEMANAGER_H__
#include "SDL3/SDL.h"
#include <vector>
#include "lib_data/God.h"

class CD : public God
{
public:
	CD(uint32_t id) :
		_id(id),
		_o(SDL_GetTicksNS()),
		_cd(1),
		_percentReduction(1)
	{};
	uint32_t _id;
	Uint64 _o;
	double _cd;
	double _percentReduction;
};

class TimeManager
{
public:
	static TimeManager* Get();

	CD* New();
	void Delete(uint32_t id);
	void FpsCap();
	bool Cooldown(CD cd);
private:
	TimeManager();
	~TimeManager();

	CD* _data;

	static TimeManager* Instance;
	CD* fps;
	bool fpsCap;
};

#endif // !IMEMANAGER_H__
