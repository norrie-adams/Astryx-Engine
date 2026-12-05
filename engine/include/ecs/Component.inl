#include "Component.hpp"
#include "core/Helpers.hpp"
#include <memory>
#include <cstdint>

template <typename T>
SparseSet<T>::SparseSet(ArenaAllocator& allocator, std::size_t maxEntites) : m_Allocator(allocator) {
    m_maxEntites = maxEntites;
    // Create arenas
    m_denseIndexID_StorageID = allocator.createArena(sizeof(int) * maxEntites, ArenaLifetime::Scene);
    m_entityID_StorageID = allocator.createArena(sizeof(Entity) * maxEntites, ArenaLifetime::Scene);
    m_componentData_StorageID = allocator.createArena(sizeof(T) * maxEntites, ArenaLifetime::Scene);

    // Pointers to pools for indexing
    m_denseIndexIDs = static_cast<int*>(m_Allocator.m_Arenas[m_denseIndexID_StorageID].arena->allocate(sizeof(int) * maxEntites, alignof(int)));
    m_entityIDs = static_cast<Entity*>(m_Allocator.m_Arenas[m_entityID_StorageID].arena->allocate(sizeof(Entity) * maxEntites, alignof(Entity)));
    m_componentData = static_cast<T*>(m_Allocator.m_Arenas[m_componentData_StorageID].arena->allocate(sizeof(T) * maxEntites, alignof(T))); // 256 for size because that is maximum number of components
    // Initalize dense array
    for (std::size_t i = 0; i < maxEntites; i++) {
        m_denseIndexIDs[i] = -1;
    }
};

template<typename T>
SparseSet<T>::~SparseSet() {
    if constexpr (!std::is_trivially_destructible_v<T>) {
        for (std::size_t i = 0; i < m_componentNum; ++i) {
            std::destroy_at(&m_componentData[i]);
        }
    }
}


template <typename T>
void SparseSet<T>::insert (Entity ent, T component) {
    // Component Size Check
    if (m_componentNum == 256) {
        Log::Error("You can not add anymore components to Entity, ", ent, "!");
        return;
    }
    // Double component check
    if (m_denseIndexIDs[ent] != -1) {
        Log::Warn("Entity ", ent, "already has component ", getStructName<T>());
        return;
    }
    if (ent > m_maxEntites) {
        return;
    }
    
    // Component
    std::construct_at(&m_componentData[m_componentNum], std::move(component));
    // Entity
    m_entityIDs[m_componentNum] = static_cast<uint32_t>(ent);
    m_denseIndexIDs[ent] = static_cast<int>(m_componentNum);

    m_componentNum++;
}

// Uses "swap and pop"
template <typename T>
void SparseSet<T>::remove (Entity ent) {
    if (m_denseIndexIDs[ent] == -1) {
        return;
    }
    if (ent > m_maxEntites) {
        return;
    }
    // Get proper indexs
    uint32_t victimIndex = m_denseIndexIDs[ent];
    Entity replacementIndex = m_componentNum - 1; 

    std::destroy_at(&m_componentData[victimIndex]);

    // Swap
    if (victimIndex != replacementIndex) {
        // Move last object and destroy at other location
        std::construct_at(&m_componentData[victimIndex], std::move(m_componentData[replacementIndex]));
        std::destroy_at(&m_componentData[replacementIndex]);

        // Move Entity IDs
        Entity lastEntity = m_entityIDs[replacementIndex];
        m_entityIDs[victimIndex] = lastEntity;
        m_denseIndexIDs[lastEntity] = static_cast<int>(victimIndex);
    }

    // Reset entity ID in sparse array
    m_denseIndexIDs[ent] = -1;
    m_componentNum--;
}