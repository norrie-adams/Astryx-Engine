#pragma once
#include <vector>
#include <cstdint>
#include <bitset>
#include <memory>
#include <queue>

#include "ecs/Entity.hpp"
#include "ecs/Component.hpp"
#include "memory/ArenaAllocator.hpp"

using ComponentMask = std::bitset<256>;

class ComponentIDGenerator {
    private:
        inline static uint32_t counter;
    public: 
        template <typename T>
        static uint32_t getComponentID() {
            static uint32_t id = counter++;
            return id;
        }   
};

class Registry : public ComponentIDGenerator {
private:
    ArenaAllocator& m_Allocator;

public:
    Registry(ArenaAllocator& allocator) : m_Allocator(allocator) {};
    uint32_t m_EntityCounter = 0;

    uint32_t createEntity();

    // Entity Vectors
    std::vector<Entity> m_liveEntities;
    std::queue<Entity> m_reusedEntities;
    std::vector<ComponentMask> m_EntityMasks;

    // Component Pools
    std::vector<std::unique_ptr<ISparseSet>> m_ComponentPools;

    void deleteEntity(uint32_t ID);

    template<typename T>
    bool hasComponent(Entity ent);

    template <typename T> 
    void addComponent(Entity ent, T component);
    template <typename T>
    void removeComponent(Entity ent);

    template <typename T>
    SparseSet<T>& getPool();

};

#include "Registry.inl"

extern std::shared_ptr<Registry> g_Registry;
