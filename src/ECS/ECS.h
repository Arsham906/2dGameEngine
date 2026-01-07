#pragma once

#include <vector>
#include <bitset>
#include <set>
#include <unordered_map>
#include <typeIndex>

const unsigned int MAX_COMPONENTS = 32;
typedef std::bitset<MAX_COMPONENTS> Signature;

class IComponent {
protected:
	static int nextId;
};

template<typename T>
class Component: public IComponent
{
public:
	static int GetId()
	{
		static int id = nextId++;
		return id;
	}
};

class Entity
{
private:
	int m_id;

public:
	Entity(int id) : m_id(id) {};
	int GetId() const;
	bool operator ==(const Entity& rhs) const {
		return m_id == rhs.GetId();
	}
	bool operator !=(const Entity& rhs) const {
		return !(*this == rhs);
	}
	bool operator <(const Entity& rhs) const {
		return m_id < rhs.GetId();
	}
	bool operator >(const Entity& rhs) const {
		return m_id > rhs.GetId();
	}

};

class System
{
private:
	std::vector<Entity> entities;
	Signature componentSignature;

public:
	System() = default;
	~System() = default;
	void AddEntityToSystem(Entity entity);
	void RemoveEntityFromSystem(Entity entity);
	const Signature& GetComponentSignature() const;
	const std::vector<Entity>& GetEntities() const;

	template<typename TComponent> void RequireComponent();

};

class IPool
{
public:
	virtual ~IPool() {}
};

template<typename T>
class Pool: public IPool
{
public:
	Pool(int size = 100) { m_pool.resize(100); }
	~Pool() {}

	void set(int index, T component)
	{
		m_pool[index] = component;
	}

	std::vector<T>& at(unsigned int index) { return m_pool[index]; }

	std::vector<T>& operator[](unsigned int index) { return *this->at(index); }

	void Resize(unsigned int size) { m_pool.resize(size); }

	int GetSize() const { return m_pool.size(); }

private:
	std::vector<T> m_pool;
};

class Registry
{
public:
	// Entity management
	Entity createEntity();

	// Component management
	template<typename T, typename ...TArgs> void addComponent(Entity entity, TArgs&& ...args);
	template<typename T> void RemoveComponent(Entity entity);
	template<typename T> bool HasComponent(Entity entity);

	// Systme management
	AddSystem();
	HasSystem();
	RemoveSystem();
	GetSystem();

private:
	int numEntities{};
	std::unordered_map<std::type_index, System*> systems;
	std::vector<IPool*> componentPools;
	std::vector<Signature> entityComponentSignatures;
	std::set<Entity> entitiesToBeAdded;
	std::set<Entity> entitiesToBeRemoved;
};

template<typename TComponent>
inline void System::RequireComponent()
{
	const auto componentId = Component<TComponent>::GetId();
	componentSignature.set(componentId);
}

template<typename T, typename ...TArgs>
inline void Registry::addComponent(Entity entity, TArgs && ...args)
{
	const auto entityId = entity.GetId();
	const auto componentId = Component<T>::GetId();
	if (componentId >= componentPools.size()) componentPools.resize(componentId + 1, nullptr);

	if (!componentPools[componentId])
	{
		Pool<T>* newComponentPool = new Pool<T>();
		componentPools[componentId] = newComponentPool;
	}

	T newComponent(std::forward<TArgs>(args)...);

	Pool<T>* componentPool = componentPools[componentId];

	if (componentId >= componentPool->GetSize()) componentPool->Resize(numEntities);
	componentPool->set(entityId, newComponent);

	if (entityId >= entityComponentSignatures.size()) entityComponentSignatures.resize(entityId + 1, NULL);
	entityComponentSignatures[entityId].set(componentId);
}

template<typename T>
inline bool Registry::HasComponent(Entity entity)
{
	auto componentId = Component<T>::GetId();
	auto entityId = entity.GetId();

	return entityComponentSignatures[entityId].test(componentId);
}

template<typename T>
inline void Registry::RemoveComponent(Entity entity)
{
	auto componentId = Component<T>::GetId();
	auto entityId = entity.GetId();

	entitiesToBeRemoved.erase(Entity{ entityId });
	entityComponentSignatures[entityId].set(componentId, false);
}






