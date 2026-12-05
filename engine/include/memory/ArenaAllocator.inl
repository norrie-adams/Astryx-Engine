#include "ArenaAllocator.hpp"
#include "core/Log.hpp"
#include <utility>
#include <new>
#include <type_traits>

template <typename T, typename... Args>
T* ArenaAllocator::construct(ArenaID id, Args&&... args) {
    void* storagePtr = m_Arenas[id].arena->allocate(sizeof(T), alignof(T));
    T* object = ::new (storagePtr) T(std::forward<Args>(args)...);
    registerDestructor(object, id);
    return object;
}

template <typename T>
void ArenaAllocator::registerDestructor(T* object, ArenaID id) {
    if constexpr (!std::is_trivially_destructible_v<T>) {
        m_destructorObjects.push_back(DestructorObject{
            .object = object,
            .destroy = [](void* ptr) 
            { static_cast<T*>(ptr)->~T(); },
            .arenaID = id
        });
    }
}

template <typename T>
T* ArenaAllocator::push_back(std::size_t size, std::size_t alignment, ArenaID id, T&& value) {
    T* valuePtr = construct<T>(id, std::forward<T>(value));
    Log::Info("Allocated ", size, " bytes to Arena ", id);
    Log::Info("Object allocated was of type: rvalue");
    return valuePtr;
}

template<typename T>
T* push_back(std::size_t size, std::size_t alignment, ArenaID id, const T& value) {
    T* valuePtr = construct<T>(id, std::forward<T>(value));
    Log::Info("Allocated ", size, " bytes to Arena ", id);
    Log::Info("Object allocated was of type: lvalue");
    return valuePtr;
}