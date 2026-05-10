#ifndef ENTITYMANAGER_H__
#define ENTITYMANAGER_H__

#include "Entity.h"
#include "Componant.h"
#include "Scene.h"
#include "Memory.h"

class SceneManager
{
public:
	static SceneManager* Get();
	Scene* New();
	Entity* AddEntity(Scene* scene);
	void AddComponant(Entity* entity,Componant* addThis);
	void SuppComponant(Entity* entity,Componant* suppThis);
	void SuppEntity(Scene* scene,Entity* suppThis);
	void UpdateScene(Scene* scene);
	template<typename T>
	T* GetComponant(IdComponant componantType,Entity* entity);
protected:
	SceneManager();
	~SceneManager();

	static SceneManager* Instance;

	Memory<Scene>* _data;
};
#endif // !ENTITYMANAGER_H__


