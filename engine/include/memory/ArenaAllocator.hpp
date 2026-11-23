#pragma once
#include "memory/Arena.hpp"
#include <cstdint>
#include <vector>
#include <memory>
#include <utility>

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

class ArenaAllocator {
    public:
        ArenaAllocator() = default;
        ~ArenaAllocator() = default;
        ArenaID createArena(std::size_t size, ArenaLifetime lifetime);
        void resetArena(ArenaID id);
        void resetByLifetime(ArenaLifetime lifetime);
        void push_back(std::size_t size, std::size_t alignment, ArenaID id);
    private:
        ArenaID arenaID = 0;
        std::vector<ArenaInfo> m_Arenas; // Index = arenaID, Value = ArenaInfo struct
};