#if AU < 3
#include "GameCore/City/CityReligiousPressure.hpp"
#endif
#if AU < 2
#include "GameCore/City/ReligionCombatBonus.inl"
#include "GameCore/City/Religion.inl"
#include "GameCore/ParentPtr.inl"
#include "Platform/StaticHeapAllocator.inl"
#endif
#if AU < 1
#include "Types/ArrayWrapper.inl"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Types/LinearAlloc/LinearBlock.inl"
#include "Types/Ptr64Support/Storage.inl"
#include "Types/VectorLifetime.inl"
#include "Types/Vector.inl"
#include "Types/VectorAt.inl"
#include "Types/VectorCapacity.inl"
#include "Types/ptr64.inl"
#endif
#if AU < 3
#include "auto/GameCore/City/Religion.inl"
#include "auto/GameCore/City/ReligionInCity.inl"
#endif
#if AU < 3
#include "auto/GameCore/Lua/ICityReligion.inl"
#endif
