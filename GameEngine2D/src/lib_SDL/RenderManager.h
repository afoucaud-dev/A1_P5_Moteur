#pragma once
#include <SDL3/SDL.h>
#include "lib_data/Struct.h"

#define DEFAULT_PRECISION 30
#define M_PI    3.14159265358979323846264338327950288


class RenderManager
{
private:
	static RenderManager* Instance;
	SDL_Window* window;
	SDL_Renderer* renderer;

public:
	static RenderManager* Get();
	RenderManager();

	~RenderManager();

	bool Init(int width, int height);

	void Clear();

	void Present();

	void DrawRect(Vector2<float> a, Vector2<float> b);

	void DrawCircle(Vector2<float> pos, int radius);
};

