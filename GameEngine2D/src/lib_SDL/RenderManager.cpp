#include "RenderManager.h"

RenderManager* RenderManager::Instance = nullptr;
RenderManager* RenderManager::Get()
{
	if (Instance == nullptr)
		Instance = new RenderManager;
	return Instance;
}
RenderManager::RenderManager() : window(nullptr), renderer(nullptr) {}



RenderManager::~RenderManager()
{
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
}



bool RenderManager::Init(int width, int height)
{
	SDL_Init(SDL_INIT_VIDEO);

	window = SDL_CreateWindow(
		NULL,
		width,
		height,
		0
	);

	renderer = SDL_CreateRenderer(window, NULL);
	return window && renderer;
}



void RenderManager::Clear()
{
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
	SDL_RenderClear(renderer);
}



void RenderManager::Present()
{
	SDL_RenderPresent(renderer);
}


void RenderManager::DrawRect(Vector2<float> a, Vector2<float> b)
{
	int width = b._x - a._x;
	int height = b._y - a._y;

	SDL_FRect rect;
	rect.x = a._x;
	rect.y = a._y;
	rect.w = static_cast<float>(width);
	rect.h = static_cast<float>(height);

	SDL_RenderRect(renderer, &rect);
}


void RenderManager::DrawCircle(Vector2<float> pos, int radius)
{
	float perimeter = 2 * M_PI;
	float step = perimeter / DEFAULT_PRECISION;

	float lastX = radius * cos(0) + pos._x;
	float lastY = radius * sin(0) + pos._y;

	for (int i = 1; i <= DEFAULT_PRECISION; i++)
	{
		float currentX = radius * cos(step * i) + pos._x;
		float currentY = radius * sin(step * i) + pos._y;

		SDL_RenderLine(renderer, lastX, lastY, currentX, currentY);

		lastX = currentX;
		lastY = currentY;
	}
}