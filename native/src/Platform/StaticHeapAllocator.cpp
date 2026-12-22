#include "Platform/StaticHeapAllocator.inl"

namespace Platform {

template void* StaticHeapAllocator<1, 0>::StaticAlloc(size_t, size_t);
template void StaticHeapAllocator<1, 0>::StaticFree(void*);

} // namespace Platform
