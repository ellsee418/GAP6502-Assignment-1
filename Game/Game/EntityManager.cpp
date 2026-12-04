#include "EntityManager.h"
#include "Collision.hpp"
#include "Renderer.h"
#include "Entity.h"
#include "ScopeTimer.h"

//instance count
#include "Enemy.h"
#include "Projectile.h"

EntityManager* EntityManager::sInstance = nullptr;

EntityManager* EntityManager::Get()
{
	if (!sInstance) Init();
	return sInstance;
}

void EntityManager::Init()
{
	sInstance = new EntityManager();
	InstanceCount<Entity>::Reset();
	InstanceCount<Enemy>::Reset();
	InstanceCount<Projectile>::Reset();
}

void EntityManager::DeInit()
{
	InstanceCount<Entity>::PrintTotal();
	InstanceCount<Enemy>::PrintTotal();
	InstanceCount<Projectile>::PrintTotal();

	ResetEntities();
	delete sInstance;
	sInstance = nullptr;
}

void EntityManager::Update()
{
	HandleEntities();
	Renderer::Get()->RenderGame(m_entities);
}

void EntityManager::AddEntity(IEntity* entity)
{
	m_entities.push_back(entity);
}

void EntityManager::ResetEntities()
{
	for (int i = 0; i < m_entities.size(); ++i)
	{
		if (m_entities[i])
			delete m_entities[i];
	}
	m_entities.clear();
}

void EntityManager::HandleEntities()
{
	_SCOPE_TIMER;
	size_t vecSize = m_entities.size();// cache size
	for (size_t i = 0; i < vecSize; ++i)
	{
		IEntity* e = m_entities[i];
		e->Update();
		if (!e->Active()) continue;
		HandleCollidingBounds(e);

		for (size_t j = i + 1; j < vecSize; ++j)// check pairs once -> a,b == b,a
		{
			IEntity* o = m_entities[j];
			if (!o->Active()) continue;
			HandleCollidingEntity(e, o);
			if (!e->Active()) break;// skip rest of loop if dead
		}
	}
	FreeDeadProjectiles();
}

void EntityManager::FreeDeadProjectiles()
{
	for (int i = 0; i < m_entities.size(); ++i)
	{
		if (m_entities[i]->Active()) continue;
		if (m_entities[i]->Type() == EntityType::Projectile)
		{
			delete m_entities[i];
			m_entities.erase(m_entities.begin() + i);
		}
	}
}

EntityManager::EntityManager()
{
}

EntityManager::~EntityManager()
{
	ResetEntities();
}
