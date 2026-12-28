#if AU < 3
#include "GameCore/City/FeatureAppealModifier.hpp"
#endif
#if AU < 2
#include "GameCore/City/Growth.inl"
#include "GameCore/City/GrowthCity.inl"
#include "GameCore/ParentPtr.inl"
#include "Platform/StaticHeapAllocator.inl"
#endif
#if AU < 1
#include "Types/ArrayWrapper.inl"
#include "Types/LinearAlloc/Default.inl"
#include "Types/LinearAlloc/DefaultStatic.inl"
#include "Types/LinearAlloc/LinearBlock.inl"
#include "Types/Ptr64Support/Storage.inl"
#include "Types/VectorLifetime.inl"
#include "Types/Vector.inl"
#include "Types/VectorAt.inl"
#include "Types/VectorCapacity.inl"
#include "Types/ptr64.inl"
#endif
#if AU < 3
#include "auto/GameCore/City/Growth.inl"
#endif
#if AU < 3
#include "auto/GameCore/Lua/ICityGrowth.inl"
#endif
