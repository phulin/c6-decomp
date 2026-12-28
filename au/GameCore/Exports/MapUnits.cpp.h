#if AU < 3
#include "GameCore/Map/SparseComponentIDGridEntry.hpp"
#endif
#if AU < 2
#include "GameCore/Map/UnitContainer.inl"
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
#include "Types/BlockAllocator.inl"
#include "Types/CustomBlockAllocator.inl"
#include "Types/LinearAlloc/Default.inl"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Types/LinearAlloc/DefaultStatic.inl"
#include "Types/LinearAlloc/LinearBlock.inl"
#include "Types/Ptr64Support/Storage.inl"
#include "Types/StaticArray.inl"
#include "Types/StaticArrayIterators.inl"
#include "Types/VectorLifetime.inl"
#include "Types/Vector.inl"
#include "Types/VectorAt.inl"
#include "Types/VectorCapacity.inl"
#include "Types/ptr64.inl"
#endif
#if AU < 3
#include "auto/GameCore/Interfaces/ICvUnknown.inl"
#include "auto/GameCore/Interfaces/IMapUnits1.inl"
#include "auto/GameCore/Map/ComponentIDFixedVector.inl"
#include "auto/GameCore/Player/ComponentID.inl"
#include "auto/Types/Functions.inl"
#include "auto/fastdelegate/DelegateMemento.inl"
#endif
#if AU < 3
#include "auto/GameCore/Exports/MapUnits.inl"
#endif
