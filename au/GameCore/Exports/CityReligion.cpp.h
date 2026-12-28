#if AU < 3
#include "GameCore/City/CityReligiousPressure.hpp"
#endif
#if AU < 2
#include "FixedPointT.inl"
#include "GameCore/City/ReligionCombatBonus.inl"
#include "GameCore/City/Religion.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/Player/ComponentIDAssignment.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/ComponentIDEquality.inl"
#include "GameCore/Player/ComponentIDInvalid.inl"
#include "GameCore/Player/ComponentIDFromPointer.inl"
#include "GameCore/Player/ComponentIDNotEqual.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentIDValue.inl"
#include "Platform/StaticHeapAllocator.inl"
#include "fastdelegate/FastDelegate1.inl"
#include "fastdelegate/detail/ClosurePtr.inl"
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
#include "auto/GameCore/Interfaces/ICityReligion1.inl"
#include "auto/GameCore/Interfaces/ICvUnknown.inl"
#include "auto/GameCore/Player/CityID.inl"
#include "auto/GameCore/Player/ComponentID.inl"
#include "auto/Types/Functions.inl"
#include "auto/fastdelegate/DelegateMemento.inl"
#endif
#if AU < 3
#include "auto/GameCore/Cache/City/Religion.inl"
#include "auto/GameCore/Exports/CityReligion.inl"
#endif
