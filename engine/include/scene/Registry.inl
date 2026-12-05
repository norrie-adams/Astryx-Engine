#include "Registry.hpp"
#include "core/Helpers.hpp"
#include "core/Log.hpp"
#include "memory/ArenaAllocator.hpp"
#include <stdexcept>

// Returns a reference to a specific pool
template <typename T>
SparseSet<T>& Registry::getPool() {
    uint32_t componentID = ComponentIDGenerator::getComponentID<T>();

    if (componentID >= 256) {
        Log::Error("Component ID exceeds max component amount");
        throw std::out_of_range("Component ID exceeds maximum of 256");
    }

    auto& pool = m_componentPools[componentID];

    if (pool == nullptr) {
        ArenaID storage = m_Allocator.createArena(sizeof(SparseSet<T>), ArenaLifetime::Scene);
        m_componentPools[componentID] = m_Allocator.construct<SparseSet<T>>(storage, m_Allocator, m_maxEntites);
    }

    return *static_cast<SparseSet<T>*>(m_componentPools[componentID]);
};

template <typename T> 
void Registry::addComponent(Entity ent, T component) {
    // Entity Masks
    uint32_t componentID = ComponentIDGenerator::getComponentID<T>();

    if (ent >= m_maxEntites) { 
        Log::Warn("Max entity limited reached");
    }

    if (m_EntityMasks[ent].test(componentID)) {
        Log::Warn("Already added component: ", getStructName<T>(), "to entity: ", ent, ". Will not be readded.");
        return;
    }    
    m_EntityMasks[ent].set(componentID);

    // Component Pools
    auto& pool = getPool<T>();
    pool.insert(ent, std::move(component));
    Log::Info("Added Component: ", getStructName<T>(), " to Entity: ", ent);
}

template <typename T>
void Registry::removeComponent(Entity ent) {
    uint32_t componentID = ComponentIDGenerator::getComponentID<T>();
    if (ent < m_Allocator.m_Arenas[m_EntityMasks_StorageID].arena->size() && m_EntityMasks[ent].test(componentID)) {
        m_EntityMasks[ent].reset(componentID);
        auto& pool = getPool<T>();
        pool.remove(ent);
    } else {
        Log::Warn("Tried to remove missing component: ", getStructName<T>(), " from Entity: ", ent, "but failed.");
    }
}

// helper function
template <typename T> 
bool Registry::hasComponent(Entity ent) {
    uint32_t componentID = ComponentIDGenerator::getComponentID<T>();
    return m_EntityMasks[ent].test(componentID);
}