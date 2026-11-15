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
    Log::Info("Created", lifetime, " arena of size: ", size, "successfully.");
    arenaID++;
    return id;
}

void ArenaAllocator::resetArena(ArenaID id) {
    m_Arenas[id].arena->reset();
};