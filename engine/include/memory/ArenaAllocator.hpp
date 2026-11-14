#pragma once
#include "memory/Arena.hpp"
#include <cstdint>
#include <vector>

using ArenaID = uint32_t;

enum class ArenaLifetime {
    Frame,
    Scene,
    Engine
};

struct ArenaInfo {
    ArenaID id;
    Arena* arena;
    ArenaLifetime lifetime;
};

class ArenaAllocator {
    public:
        ArenaAllocator() = default;
        ~ArenaAllocator() = default;
        void createArena(std::size_t size, ArenaLifetime lifetime);
        void resetArena();
    private:
        std::vector<Arena> m_Arenas;
};