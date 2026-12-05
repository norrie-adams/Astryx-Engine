#pragma once
#include "scene/Registry.hpp"
#include "Component.hpp"
#include "memory/ArenaAllocator.hpp"
#include "core/Settings.hpp"
#include <bitset>
#include <iostream>
#include <algorithm>
#include <memory>

using SystemMask = std::bitset<256>;

class System {
protected:
    std::shared_ptr<Registry> m_Registry;
    ArenaAllocator& m_Allocator;

public:
    System(std::shared_ptr<Registry> registry, ArenaAllocator& allocator, PerformanceLevel level, uint32_t maxEntites) 
        : m_Registry(registry), m_Allocator(allocator) {};
    virtual ~System() = default;

    // Put here because of weird compiler errors, may be moved back later
    template <typename... Args>
    void matchEntites(ArenaID id) {
        // Generates target mask
        SystemMask targetMask;
        (targetMask.set(ComponentIDGenerator::getComponentID<Args>()), ...);

        // Gets the sizes of pools and actual pools for system iteration
        size_t poolSizes[] = { m_Registry->getPool<Args>().size()... };
        ISparseSet* pools[] = { &m_Registry->getPool<Args>()... }; // makes a parallel array for pools
    
        // Finds smallest pool
        auto smallestPoolIterator = std::ranges::min_element(poolSizes);
        size_t smallestIndex = std::distance(std::begin(poolSizes), smallestPoolIterator);
        ISparseSet* smallestPool = pools[smallestIndex];

        // gets the entites of the pool and loops through each one to figure out what matches
        const Entity* targetEntites = smallestPool->getEntites();
        for (std::size_t i = 0; i < smallestPool->size(); i++) {
            Entity entity = targetEntites[i];
            if ((m_Registry->m_EntityMasks[entity] & targetMask) == targetMask) {
                m_Allocator.push_back(sizeof(entity), alignof(entity), id, entity);
            }
        }
    }
};

#include "System.inl"