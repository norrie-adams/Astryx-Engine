#include "memory/Arena.hpp"
#include <cstddef>
#include <new>
#include <memory>
#include "core/Log.hpp"

void* Arena::allocate(std::size_t size, std::size_t alignment) {
    std::byte* currentPtr = m_Buffer + m_Offset;
    std::size_t space = m_Capacity - m_Offset;
    void* alignedPtr = currentPtr;  
    if (std::align(alignment, size, alignedPtr, space) == nullptr) {
        Log::Error("Failed to allocate memory of size: ", size);
        throw std::bad_alloc();
    };
    // Offset formula (1000 byte buffer example) = 1008 (alignment) - 1000 (buffer) + 4 (size) = 1004 -> new address
    m_Offset = static_cast<std::byte*>(alignedPtr) - m_Buffer + size;
    return alignedPtr;
}

bool Arena::empty() {
    if (m_Offset == 0) {
        return true;
    }
    return false;
}