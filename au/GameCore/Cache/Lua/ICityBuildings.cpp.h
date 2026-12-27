#if AU < 2
#include "Platform/StaticHeapAllocator.inl"
#endif
#if AU < 1
#include "Types/VectorAt.inl"
#include "Types/VectorCapacity.inl"
#endif
#if AU < 3
#include "auto/GameCore/Cache/City/Buildings.inl"
#include "auto/GameCore/Cache/Lua/ICity.inl"
#include "auto/GameCore/Cache/Lua/ICityBuildings.inl"
#endif
