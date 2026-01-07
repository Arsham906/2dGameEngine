#include "ECS.h"
#include "../Logger/Logger.h"

int IComponent::nextId = 0;

int Entity::GetId() const
{
	return m_id;
}

/*bool Entity::operator==(const Entity& rhs) const
{
	return this->GetId() == rhs.GetId();
}*/

void System::AddEntityToSystem(Entity entity)
{
	entities.emplace_back(entity);
}

void System::RemoveEntityFromSystem(Entity entity)
{
	entities.erase(std::remove_if(entities.begin(), entities.end(), [&entity](Entity otherEntity) {
		return entity.GetId() == otherEntity.GetId();
		}), entities.end());
}

const Signature& System::GetComponentSignature() const
{
	return componentSignature;
}

const std::vector<Entity>& System::GetEntities() const
{
	return entities;
}

Entity Registry::createEntity()
{
	int entityId = numEntities++;
	if (entityId >= entityComponentSignatures.size()) entityComponentSignatures.resize(entityId + 1);
	Entity entity{ entityId };
	entitiesToBeAdded.insert(entity);
	Logger::log("entity created with id: " + std::to_string(entityId));
	return entity;
	//return Entity(1);
}