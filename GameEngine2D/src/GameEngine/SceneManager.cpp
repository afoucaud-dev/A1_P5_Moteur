#include "SceneManager.h"

#include "Entity.h"
#include "MonoBehavior.h"
#include "Transform.h"
#include "Collider.h"

#include "ColliderSquare.h"
#include "ColliderCircle.h"

SceneManager* SceneManager::Instance = nullptr;
SceneManager* SceneManager::Get()
{
	if (Instance == nullptr)
		Instance = new SceneManager();
	return Instance;
}
SceneManager::SceneManager()
{
	MemoryManager memoryManager = MemoryManager::Get();
	_data = memoryManager.NewTable<Memory<Scene>>();
}
SceneManager::~SceneManager()
{
	MemoryManager memoryManager = MemoryManager::Get();
	memoryManager.FreeTable(_data->_id);
}
Scene* SceneManager::New()
{
	uint32_t id;
	if (_data->_unused_ids.size()) {
		id = _data->_unused_ids.front();
		_data->_unused_ids.pop();
	}
	else {
		id = _data->nextID;
		_data->nextID++;
	}
	Scene* result = new Scene(id);
	_data->_memory[id] = result;
	return result;
}
Entity* SceneManager::AddEntity(Scene* scene)
{
	uint32_t id;
	if (scene->_data._unused_ids.size()) {
		id = scene->_data._unused_ids.front();
		scene->_data._unused_ids.pop();
	}
	else {
		id = scene->_data.nextID;
		scene->_data.nextID++;
	}
	Entity* result = new Entity(id);
	scene->_data._memory[id] = result;
	AddComponant(result, new Transform());
	return result;
}
void SceneManager::AddComponant(Entity* entity, Componant* addThis)
{
	uint32_t result;
	if (entity->_componants->_unused_ids.size()) {
		result = entity->_componants->_unused_ids.front();
		entity->_componants->_unused_ids.pop();
	}
	else {
		result = entity->_componants->nextID;
		entity->_componants->nextID++;
	}
	addThis->_id = result;
	entity->_componants->_memory[result] = addThis;
}
void SceneManager::SuppComponant(Entity* entity,Componant* suppThis)
{
	auto it = _data[entity->_id]._memory.find(suppThis->_id);
	if (it == _data[entity->_id]._memory.end())
	{
		std::cout << "Bug : ID " << suppThis->_id << " not found" << std::endl;
		return;
	}
	if (suppThis == entity->_componants->_memory[suppThis->_id])
	{
		entity->_componants->_memory.erase(suppThis->_id);
	}
	else
	{
		std::cout << "Bug : Componant is not from the selected entity" << std::endl;
		return;
	}
}
void SceneManager::SuppEntity(Scene* scene,Entity* suppThis)
{
	auto it = scene->_data._memory.find(suppThis->_id);
	if (it == scene->_data._memory.end())
	{
		std::cout << "Bug : ID " << suppThis->_id << " not found" << std::endl;
		return;
	}
	_data->_memory.erase(suppThis->_id);
}

void SceneManager::UpdateScene(Scene* scene)
{
	for (MonoBehavior *a : _data->_memory[scene->_data._id]->_monobehavior)
		a->Update();
	for (MonoBehavior *a : _data->_memory[scene->_data._id]->_monobehavior)
		a->Draw();
}
template<typename T>
T* SceneManager::GetComponant(IdComponant componantType, Entity* entity)
{
	for (Componant a : entity->_componants)
	{
		switch (a._idType)
		{
		case IdComponant::Transform == componantType:
			return dynamic_cast<Transform*>(*a);
			break;
		case IdComponant::MonoBehavior == componantType:
			return dynamic_cast<MonoBehavior*>(*a);
			break;
		case IdComponant::Collider == componantType:
			Collider* result = dynamic_cast<Collider*>(*a);
			if (result->_idCollider == IdCollider::Circle)
				return dynamic_cast<ColliderCircle*>(result);
			else
				return dynamic_cast<ColliderSquare*>(result);
			break;
		default:
			break;
		}
	}
}