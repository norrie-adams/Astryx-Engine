#include "memory/ArenaAllocator.hpp"
#include "memory/Arena.hpp"
#include <cstdint>
#include <utility>
#include <iterator>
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
    Log::Info("Created arena of size: ", Log::formatBytes(size), " successfully.");
    arenaID++;
    return id;
}

void ArenaAllocator::resetArena(ArenaID id) {
    for (std::size_t i = m_destructorObjects.size(); i > 0; i--) {
        auto& obj = m_destructorObjects[i - 1];
        if (obj.arenaID == id) {
            obj.destroy(obj.object);
            m_destructorObjects.erase(m_destructorObjects.begin() + (i - 1));
        }
    }
    m_Arenas[id].arena->reset();
}

void ArenaAllocator::resetByLifetime(ArenaLifetime lifetime) {
    for (auto& info : m_Arenas) {
        if (info.lifetime == lifetime) {
            resetArena(info.id);
        }
    }
}