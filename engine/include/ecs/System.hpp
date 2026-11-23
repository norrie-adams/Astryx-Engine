#pragma once
#include "scene/Registry.hpp"
#include "Component.hpp"
#include "memory/ArenaAllocator.hpp"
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
    System(std::shared_ptr<Registry> registry, ArenaAllocator& allocator, PerformanceLevel level) : m_Registry(registry), m_Allocator(allocator) {
        switch (level) {
            case PerformanceLevel::Low:
                m_Allocator.createArena(16ULL * 1024 * 1024, ArenaLifetime::Frame); // 16mb, 256b alignment
                break;
            case PerformanceLevel::Medium:
                m_Allocator.createArena(32ULL * 1024 * 1024, ArenaLifetime::Frame); // 32mb, 256b alignment
                break;                
            case PerformanceLevel::High:
                m_Allocator.createArena(64ULL * 1024 * 1024, ArenaLifetime::Frame); // 64mb, 256b alignment
                break;
            case PerformanceLevel::Ultra:
                m_Allocator.createArena(128ULL * 1024  * 1024, ArenaLifetime::Frame); // 128mb, 256b aligment
                break;
            }
    };
    virtual ~System() = default;
    void execute();

    // Put here because of weird compiler errors, may be moved back later
    template <typename... Args>
    std::vector<Entity> matchEntites() {
        std::vector<Entity> m_matchingEntites;

        // Generates target mask
        SystemMask targetMask;
        (targetMask.set(ComponentIDGenerator::getComponentID<Args>()), ...);

        // Gets the sizes of pools and actual pools for system iteration
        size_t poolSizes[] = { m_Registry->getPool<Args>().m_entityIDs.size()... };
        ISparseSet* pools[] = { &m_Registry->getPool<Args>()... }; // makes a parallel array for pools
    
        // Finds smallest pool
        auto smallestPoolIterator = std::ranges::min_element(poolSizes);
        size_t smallestIndex = std::distance(std::begin(poolSizes), smallestPoolIterator);
        ISparseSet* smallestPool = pools[smallestIndex];

        // gets the entites of the pool and loops through each one to figure out what matches
        const std::vector<Entity>& targetEntites = smallestPool->getEntites();
        for (Entity entity : targetEntites) {
            if ((m_Registry->m_EntityMasks[entity] & targetMask) == targetMask) {
                m_matchingEntites.push_back(entity);
            }
        }
            return m_matchingEntites;
        }
};

#include "System.inl"