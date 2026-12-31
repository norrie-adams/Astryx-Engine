#pragma once
#include "memory/Arena.hpp"
#include <cstdint>
#include <vector>
#include <memory>
#include <utility>

// High enough number that won't ever be reached, so invalid
#define INVALID_ARENA_ID = 4294967295

using ArenaID = uint32_t;

enum class ArenaLifetime {
    Frame,
    Scene,
    Engine
};

struct ArenaInfo {
    ArenaID id;
    std::unique_ptr<Arena> arena;
    ArenaLifetime lifetime;
};

struct DestructorObject {
    ArenaID arenaID;
    void (*destroy)(void*);
    void* object;
};

class ArenaAllocator {
    public:
        ArenaAllocator() = default;
        ~ArenaAllocator() = default;
        ArenaID createArena(std::size_t size, ArenaLifetime lifetime);
        void resetArena(ArenaID id);
        void resetByLifetime(ArenaLifetime lifetime);

        // rvalue push_back
        template<typename T>
        T* push_back(std::size_t size, std::size_t alignment, ArenaID id, T&& value);
        // lvalue push_back
        template<typename T>
        T* push_back(std::size_t size, std::size_t alignment, ArenaID id, const T& value);
        template<typename T, typename... Args>
        T* construct(ArenaID id, Args&&... args);
        template<typename T>
        void registerDestructor(T* object, ArenaID id);

        std::vector<ArenaInfo> m_Arenas; // Index = arenaID, Value = ArenaInfo struct
    private:
        ArenaID arenaID = 0;
        std::vector<DestructorObject> m_destructorObjects;
};

#include "ArenaAllocator.inl"