#ifndef APPLICATION_H__
#define APPLICATION_H__


#include "SceneManager.h"
#include "TimeManager.h"
#include "lib_SDL/RenderManager.h"
#include "Transform.h"
#include <vector>

class Application
{
public:
	static Application* Get();

	void Init();

	void Update();
private:
	Application();
	SceneManager* sceneManager;
	TimeManager* timeManager;
	RenderManager* renderManager;
	static Application* Instance;
	Transform* ball_pos;
	std::vector<Scene*> m_scene;
};

#endif // !APPLICATION_H__