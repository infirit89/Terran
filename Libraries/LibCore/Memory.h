#pragma once

#ifdef TR_ENABLE_PROFILING
#include <cstddef>
void* operator new(size_t size);
void* operator new[](size_t size);

void operator delete(void* memory) noexcept;
void operator delete[](void* memory) noexcept;
#endif
