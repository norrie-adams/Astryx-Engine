#include "scene/Registry.hpp"
#include "ecs/System.hpp"
#include "core/Log.hpp"
#include "stats/ecs/entites.hpp"
#include "memory/ArenaAllocator.hpp"
#include <cstddef>
#include <bitset>
#include <queue>

Registry::Registry(ArenaAllocator& allocator, std::size_t maxEntites) : m_Allocator(allocator) {
    m_Allocator.createArena(sizeof(Entity) * maxEntites, ArenaLifetime::Scene);
    m_maxEntites = maxEntites;
}

Entity Registry::createEntity() {
    Log::Info("YES HI ITS ME! YOU actually created something so this works!");
    if (m_reusedEntities.size() != 0) {
        Entity id = m_reusedEntities.front();
        m_reusedEntities.pop();
        return id;
    }
    Entity id = m_EntityCounter;
    m_EntityCounter++;
    m_Allocator.push_back(sizeof(id), alignof(id), m_liveEntities_StorageID, id);
    ecsStats.entityCount += 1;
    return id;
};

void Registry::deleteEntity(Entity entity) {
    // Entity
    m_EntityMasks[entity].reset();
    m_reusedEntities.push(entity);
    // Component
    for (auto& pool : m_ComponentPools) {
        if (pool != nullptr) {
            pool->remove(entity);
        }
    }
    ecsStats.entityCount -= 1;
    Log::Info("Successfully deleted Entity: ", entity, "without having a fit and screaming in all caps unlike when an Entity was created!");
}
