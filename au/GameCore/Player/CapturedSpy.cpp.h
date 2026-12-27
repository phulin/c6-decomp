#if AU < 2
#include "Platform/StaticHeapAllocator.inl"
#endif
#if AU < 1
#include "Types/VectorAt.inl"
#include "Types/VectorCapacity.inl"
#endif
#if AU < 3
#include "auto/AutoVariableString.inl"
#include "auto/GameCore/Player/CapturedSpy.inl"
#endif
