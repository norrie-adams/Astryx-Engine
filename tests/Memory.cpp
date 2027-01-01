#include "memory.hpp"
#include "memory/ArenaAllocator.hpp"
#include "memory/Arena.hpp"
#include <cstddef>
#include <string>
#include <gtest/gtest.h>
#include <gmock/gmock.h>

TEST_F(MemoryTest, AllocateMemory) {
    void* rawPtr = allocator.m_Arenas[testID].arena->allocate(128, alignof(std::max_align_t));
    EXPECT_NE(rawPtr, nullptr);
    allocator.resetArena(testID);
}

TEST_F(MemoryTest, ConstructTrivialObject) {
    int* numPtr = allocator.construct<int>(testID, 99);
    ASSERT_NE(numPtr, nullptr);
    EXPECT_EQ(*numPtr, 99);
    allocator.resetArena(testID);
}

TEST_F(MemoryTest, ConstructNonTrivialObject) {
    std::string* stringPtr = allocator.construct<std::string>(testID, "Test String");
    ASSERT_NE(stringPtr, nullptr);
    EXPECT_EQ(*stringPtr, "Test String");
    allocator.resetArena(testID);
}

TEST_F(MemoryTest, ResetMemory) {
    void* firstPtr = allocator.m_Arenas[testID].arena->allocate(128, alignof(std::max_align_t));
    ASSERT_NE(firstPtr, nullptr);
    EXPECT_GT(allocator.m_Arenas[testID].arena->offset(), 0u);

    allocator.resetArena(testID);
    EXPECT_EQ(allocator.m_Arenas[testID].arena->offset(), 0u);

    // Double checking that addresses are same for both
    void* secondPtr = allocator.m_Arenas[testID].arena->allocate(128, alignof(std::max_align_t));
    EXPECT_EQ(firstPtr, secondPtr);
}

TEST_F(MemoryTest, DestroyNonTrivialObject) {
    bool wasDestroyed = false;
    struct DestructorTracker {
        bool& flag;
        explicit DestructorTracker(bool& f) : flag(f) {}
        ~DestructorTracker() { flag = true; }
    };

    auto* tracker = allocator.construct<DestructorTracker>(testID, wasDestroyed);
    ASSERT_NE(tracker, nullptr);
    ASSERT_FALSE(wasDestroyed);

    allocator.resetArena(testID);
    EXPECT_TRUE(wasDestroyed); // Proves ~DestructorTracker() ran without touching dead memory
}
