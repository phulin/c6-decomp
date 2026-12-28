#if AU < 2
#include "FixedPointT.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/Unit/Experience.inl"
#include "GameCore/Unit/ExperienceVeteranName.inl"
#include "Platform/StaticHeapAllocator.inl"
#include "fastdelegate/FastDelegate1.inl"
#include "fastdelegate/detail/ClosurePtr.inl"
#endif
#if AU < 1
#include "String/Base.inl"
#include "String/BasicT.inl"
#include "String/Buffer.inl"
#include "String/TempT.inl"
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
#include "auto/GameCore/Interfaces/ICvUnknown.inl"
#include "auto/GameCore/Interfaces/IUnitExperience1.inl"
#include "auto/GameCore/Unit/Experience.inl"
#include "auto/Types/Functions.inl"
#include "auto/fastdelegate/DelegateMemento.inl"
#endif
#if AU < 3
#include "auto/GameCore/Exports/UnitExperience.inl"
#endif
#if AU < 3
#include "auto/GameCore/Cache/Unit/Experience.inl"
#endif
