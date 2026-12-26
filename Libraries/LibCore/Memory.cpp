#include "Memory.h"

#ifdef TR_ENABLE_PROFILING
#include "tracy/Tracy.hpp"

#include <cstdlib>
#include <mutex>

static std::mutex s_memory_mutex;
void* operator new(size_t size)
{
    std::lock_guard lock(s_memory_mutex);
    void* ptr = std::malloc(size);
    TracyAlloc(ptr, size);
    return ptr;
}

void* operator new[](size_t size)
{
    std::lock_guard lock(s_memory_mutex);
    void* ptr = std::malloc(size);
    TracyAlloc(ptr, size);
    return ptr;
}

void operator delete(void* memory) noexcept
{
    std::lock_guard lock(s_memory_mutex);
    TracyFree(memory);
    std::free(memory);
}
void operator delete[](void* memory) noexcept
{
    std::lock_guard lock(s_memory_mutex);
    TracyFree(memory);
    std::free(memory);
}
#endif
