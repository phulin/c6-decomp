#if AU < 3
#include "GameCore/City/FeatureAppealModifier.hpp"
#endif
#if AU < 2
#include "FixedPointT.inl"
#include "GameCore/City/Growth.inl"
#include "GameCore/City/GrowthCity.inl"
#include "GameCore/ParentPtr.inl"
#include "Platform/StaticHeapAllocator.inl"
#include "fastdelegate/FastDelegate1.inl"
#include "fastdelegate/detail/ClosurePtr.inl"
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
#include "auto/GameCore/Cache/City/Growth.inl"
#include "auto/GameCore/City/Growth.inl"
#include "auto/GameCore/Interfaces/ICityGrowth1.inl"
#include "auto/GameCore/Interfaces/ICvUnknown.inl"
#include "auto/Types/Functions.inl"
#include "auto/fastdelegate/DelegateMemento.inl"
#endif
#if AU < 3
#include "auto/GameCore/Exports/CityGrowth.inl"
#endif
