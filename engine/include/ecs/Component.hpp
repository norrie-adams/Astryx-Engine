#pragma once

#include "Entity.hpp"
#include "memory/ArenaAllocator.hpp"
#include <vector>

class ISparseSet {
    public:
        virtual ~ISparseSet() = default;
        virtual void remove(Entity ent) = 0;
        virtual const Entity* getEntites() const = 0;
        virtual const ArenaID getComponentPoolID() const = 0;
        virtual const std::size_t size() const = 0;
};

template <typename T> 
class SparseSet : public ISparseSet {
private:
    ArenaAllocator& m_Allocator;
    inline static ArenaID m_denseIndexID_StorageID;
    inline static ArenaID m_entityID_StorageID;
    inline static ArenaID m_componentData_StorageID;
    std::size_t m_componentNum = 0;
    std::size_t m_maxEntites;

public:
    SparseSet(ArenaAllocator& allocator, std::size_t maxEntites);
    int* m_denseIndexIDs = nullptr;
    Entity* m_entityIDs = nullptr;
    T* m_componentData = nullptr;

    void insert (Entity ent, T component);
    void remove (Entity ent);

    const Entity* getEntites() const override {
        return m_entityIDs;
    }

    const std::size_t size() const override {
        return m_componentNum;
    }
};

#include "Component.inl"