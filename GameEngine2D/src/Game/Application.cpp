#include "Application.h"
#include "Player.h"
#include "InputManager.h"
#include "Ball.h"
#include "ColliderSquare.h"
#include "ColliderCircle.h"

#define Width 2000
#define Height 1000

Application* Application::Instance = nullptr;
Application* Application::Get()
{
	if (Instance == nullptr)
		Instance = new Application;
	return Instance;
}
Application::Application()
{
	MemoryManager memo = MemoryManager::Get();
	timeManager = TimeManager::Get();
	sceneManager = dynamic_cast<SceneManager*>(SceneManager::Get());
	renderManager = RenderManager::Get();
}
void Application::Init()
{
	renderManager->Init(Width, Height);
	m_scene.push_back(sceneManager->New()); //[0] = scene1;

	//init entity for pong
	sceneManager->AddEntity(m_scene[0]); //player 1
#define Player1 m_scene[0]->_data._memory[0]
	sceneManager->AddComponant(Player1, new Player(Player1,K_Z, K_S, {Width/20,Height/2}));
	sceneManager->AddComponant(Player1, new ColliderSquare({200,-50},{-200,50}));

	sceneManager->AddEntity(m_scene[0]); //player 2
#define Player2 m_scene[0]->_data._memory[1]
	sceneManager->AddComponant(Player2, new Player(Player2,K_UP, K_DOWN, { Width - Width / 20,Height / 2 }));
	sceneManager->AddComponant(Player2, new ColliderSquare({ 200,-50 }, { -200,50 }));

	sceneManager->AddEntity(m_scene[0]); //player 2
#define Ball1 m_scene[0]->_data._memory[2]
	sceneManager->AddComponant(Ball1, new Ball(Ball1,{Width/2,Height/2}));
	sceneManager->AddComponant(Ball1, new ColliderCircle(10,{0,0}));

	for (int i = 0; i < Ball1->_componants->_memory.size(); i++)
	{
		Collider* result;
		switch (Ball1->_componants->_memory[i]->_idType)
		{
		case IdComponant::Transform:
			ball_pos = dynamic_cast<Transform*>(Ball1->_componants->_memory[i]);
			break;
		default:
			break;
		}
	}
}

void Application::Update()
{
	//init?
	Scene* scene1 = sceneManager->New();
	bool win = false;

	// Boucle GamePlay
	while (true)
	{
		sceneManager->UpdateScene(scene1);
		// fpscap
		timeManager->FpsCap();
		// Win Condition
		if (ball_pos->_transform._x <= 0 || ball_pos->_transform._x >= Width)
			win = true;
		if (win)
			break;
	}
}