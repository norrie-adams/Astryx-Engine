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
    Registry(ArenaAllocator& allocator, std::size_t maxEntites);
    uint32_t m_EntityCounter = 0;

    uint32_t createEntity();

    // Entity Storage ID
    ArenaID m_liveEntities_StorageID;
    ArenaID m_EntityMasks_StorageID;
    std::queue<Entity> m_reusedEntities;
    // Storage
    Entity* m_liveEntities = nullptr;
    ComponentMask* m_EntityMasks = nullptr;
    std::size_t m_maxEntites;

    // Component Pools
    ArenaID m_ComponentPools_StorageID;
    ISparseSet** m_componentPools;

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
