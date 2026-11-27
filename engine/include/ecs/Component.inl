#include "Component.hpp"

template <typename T>
SparseSet<T>::SparseSet(ArenaAllocator& allocator, std::size_t maxEntites) : m_Allocator(allocator) {
    // Create arenas
    m_denseIndexID_StorageID = allocator.createArena(sizeof(int) * maxEntites, ArenaLifetime::Scene);
    m_entityID_StorageID = allocator.createArena(sizeof(Entity) * maxEntites, ArenaLifetime::Scene);
    m_componentData_StorageID = allocator.createArena(sizeof(T) * maxEntites, ArenaLifetime::Scene);

    // Data
    m_denseIndexIDs = reinterpret_cast<int*>(m_Allocator.m_Arenas[m_denseIndexID_StorageID].arena->data());
    m_entityIDs = reinterpret_cast<Entity*>(m_Allocator.m_Arenas[m_entityID_StorageID].arena->data());
    m_componentData = reinterpret_cast<T*>(m_Allocator.m_Arenas[m_componentData_StorageID].arena->data());
};

template <typename T>
void SparseSet<T>::insert (Entity ent, T component) {
    // resizes to match entity IDs and adds ID to the list
    if (ent > maxEntites) {
        Log::Error("You can not spawn any more entites!");
        return;
    }
    m_denseIndexIDs[ent] = static_cast<int>(m_componentData.size());

    // Upload actual component data
    m_Allocator.push_back(sizeof(T), alignof(T), m_componentData_StorageID);

    // Upload entity ID
    m_Allocator.push_back(sizeof(Entity), alignof(Entity), m_entityID_StorageID);
}

// Uses "swap and pop"
template <typename T>
void SparseSet<T>::remove (Entity ent) {
    // Get proper indexs
    uint32_t victimIndex = m_denseIndexIDs[ent];
    Entity replacementIndex = m_entityIDs.back();

    // Swap
    if (victimIndex != m_entityIDs.size() - 1) {
        Entity lastSurvivor = m_entityIDs.back();

        m_entityIDs[victimIndex] = lastSurvivor;
        m_componentData[victimIndex] = m_componentData.back();

        m_denseIndexIDs[lastSurvivor] = victimIndex;
    }

    // Pop
    m_componentData.pop_back();
    m_entityIDs.pop_back();

    // Reset entity ID in sparse array
    m_denseIndexIDs[ent] = -1;
}