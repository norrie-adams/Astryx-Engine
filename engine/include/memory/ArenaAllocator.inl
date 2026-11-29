#include "ArenaAllocator.hpp"
#include <utility>

template <typename T, typename... Args>
T* ArenaAllocator::construct(ArenaID id, Args&&... args) {
    void* storagePtr = m_Arenas[id].arena->allocate(sizeof(T), alignof(T));
    return ::new (storagePtr) T(std::forward<Args>(args)...)
}

template <typename T>
T* ArenaAllocator::push_back(std::size_t size, std::size_t alignment, ArenaID id, T&& value) {
    T* valuePtr = construct<T>(id, std::forward<T>(value));
    Log::Info("Allocated ", size, " bytes to Arena ", id);
    return valuePtr;
}