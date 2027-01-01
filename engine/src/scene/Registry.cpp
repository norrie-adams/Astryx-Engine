#include "scene/Registry.hpp"
#include "ecs/System.hpp"
#include "core/Log.hpp"
#include "stats/ecs/entities.hpp"
#include "memory/ArenaAllocator.hpp"
#include <cstddef>
#include <bitset>
#include <memory>
#include <queue>

Registry::Registry(ArenaAllocator& allocator, std::size_t maxEntites) : m_Allocator(allocator) {
    m_liveEntities_StorageID = m_Allocator.createArena(sizeof(Entity) * maxEntites, ArenaLifetime::Scene);
    m_EntityMasks_StorageID = m_Allocator.createArena(sizeof(ComponentMask) * maxEntites, ArenaLifetime::Scene);
    m_ComponentPools_StorageID = m_Allocator.createArena(sizeof(ISparseSet*) * 256, ArenaLifetime::Scene);

    m_liveEntities = static_cast<Entity*>(m_Allocator.m_Arenas[m_liveEntities_StorageID].arena->allocate(sizeof(Entity) * maxEntites, alignof(Entity)));
    m_EntityMasks = static_cast<ComponentMask*>(m_Allocator.m_Arenas[m_EntityMasks_StorageID].arena->allocate(sizeof(ComponentMask) * maxEntites, alignof(ComponentMask)));
    m_componentPools = static_cast<ISparseSet**>(m_Allocator.m_Arenas[m_ComponentPools_StorageID].arena->allocate(sizeof(ISparseSet*) * 256, alignof(ISparseSet*)));

    for (std::size_t i = 0; i < maxEntites; i++) {
        std::construct_at(&m_EntityMasks[i]);
    }

    for (std::size_t i = 0; i < 256; i++) {
        m_componentPools[i] = nullptr;
    }

    m_maxEntites = maxEntites;
}

Entity Registry::createEntity() {
    Log::Info("YES HI ITS ME! YOU actually created something so this works!");
    if (m_reusedEntities.size() != 0) {
        Entity id = m_reusedEntities.front();
        m_reusedEntities.pop();
        m_liveEntities[id] = id;
        ecsStats.entityCount++;
        return id;
    }
    Entity id = m_EntityCounter;
    m_EntityCounter++;
    m_liveEntities[id] = id;
    ecsStats.entityCount++;
    return id;
};

void Registry::deleteEntity(Entity entity) {
    // Entity
    m_liveEntities[entity] = -1;
    m_EntityMasks[entity].reset();
    m_reusedEntities.push(entity);
    // Component
    for (std::size_t i = 0; i < 256; i++) {
        auto& pool = m_componentPools[i];
        if (pool != nullptr) {
            pool->remove(entity);
        }
    }
    ecsStats.entityCount -= 1;
    Log::Info("Successfully deleted Entity: ", entity, "without having a fit and screaming in all caps unlike when an Entity was created!");
}
