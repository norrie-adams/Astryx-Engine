#include "Registry.hpp"
#include "core/Helpers.hpp"
#include "core/Log.hpp"
#include "memory/ArenaAllocator.hpp"

// Returns a reference to a specific pool
template <typename T>
SparseSet<T>& Registry::getPool() {
    uint32_t componentID = ComponentIDGenerator::getComponentID<T>();
    ArenaID m_componentDataID = SparseSet<T>::m_componentData_StorageID;
    
    if (componentID >= m_ComponentPools.size()) {
        m_ComponentPools.resize(componentID + 1);
    }

    auto& pool = m_ComponentPools[componentID];

    if (pool == nullptr) {
        pool = std::make_unique<SparseSet<T>>(m_Allocator);
    }

    return *static_cast<SparseSet<T>*>(pool.get());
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