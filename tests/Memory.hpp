#include "AstryxTest.hpp"
#include "memory/ArenaAllocator.hpp"

class MemoryTest : public AstryxTest {
    public:
    ArenaID testID = allocator.createArena(128, ArenaLifetime::Frame);
};