#if AU < 2
#include "Platform/StaticHeapAllocator.inl"
#endif
#if AU < 1
#include "Types/BufferVector.inl"
#include "Types/LinearAlloc/FixedBuffer.inl"
#include "Types/VectorAt.inl"
#include "Types/VectorCapacity.inl"
#endif
