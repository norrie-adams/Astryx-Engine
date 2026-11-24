#pragma once
#include <cstddef>

class Arena {
    private:
        std::byte* m_Buffer;
        std::size_t m_Offset;
        std::size_t m_Capacity;
    public:
        explicit Arena(std::size_t size) : 
        m_Buffer(static_cast<std::byte*>(::operator new(size))), m_Capacity(size), m_Offset(0) {};
        ~Arena() { ::operator delete(m_Buffer); };
        void* allocate(std::size_t size, std::size_t alignment);
        void reset() { m_Offset=0; }

        // Helpers
        std::byte* data() { return m_Buffer; }
        std::size_t offset() const { return m_Offset; }
        std::size_t size() const { return m_Offset; }
        template <typename T> 
        T& at(std::size_t index) {
            return reinterpret_cast<T*>(m_Buffer)[index];
        }
        bool empty();


        // Non-copyable, non-moveable
        Arena(const Arena&) = delete; 
        Arena& operator=(const Arena&) = delete;
};  