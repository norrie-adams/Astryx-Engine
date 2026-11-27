#include "memory/ArenaAllocator.hpp"
#include "memory/Arena.hpp"
#include <cstdint>
#include <utility>
#include "core/Log.hpp"

ArenaID ArenaAllocator::createArena(std::size_t size, ArenaLifetime lifetime) {
    auto arena = std::make_unique<Arena>(size);
    ArenaID id = arenaID;
    ArenaInfo info {
        id,
        std::move(arena),
        lifetime
    };
    m_Arenas.push_back(std::move(info));
    Log::Info("Created arena of size: ", size, "successfully.");
    arenaID++;
    return id;
}

void ArenaAllocator::push_back(std::size_t size, std::size_t alignment, ArenaID id) {
    m_Arenas[id].arena->allocate(size, alignment);
    Log::Info("Allocated ", size, " bytes to Arena ", id);
}

void ArenaAllocator::resetArena(ArenaID id) {
    m_Arenas[id].arena->reset();
}

void ArenaAllocator::resetByLifetime(ArenaLifetime lifetime) {
    for (auto& info : m_Arenas) {
        if (info.arena && info.lifetime == lifetime) {
            info.arena->reset();
        }
    }
}