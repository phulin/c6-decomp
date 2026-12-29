#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"

namespace Platform {

template void StaticHeapAllocator<1, 0>::StaticFree(void*);
template void StaticHeapAllocator<51, 0>::StaticFree(void*);

} // namespace Platform
