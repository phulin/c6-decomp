#include "GameCore/Unit/Sight/PlotEntry.hpp"
// types
#if AU < 3
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/IncursionData.hpp"
#include "Localization/ParameterArgument.hpp"
#endif
#if AU < 2
#include "FAutoVariableAccess.inl"
#include "FixedPointT.inl"
#include "GameAttribute.inl"
#include "GameAttributeModifier.inl"
#include "GameCore/Optional.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/Player/Treasury.inl"
#include "GameCore/Player/TreasuryUnitMaintenance.inl"
#include "Platform/StaticHeapAllocator.inl"
#include "TrackedValue.inl"
#include "TrackedValueLoad.inl"
#include "TrackedValueShrinkToFit.inl"
#include "fastdelegate/FastDelegate1.inl"
#include "fastdelegate/detail/ClosurePtr.inl"
#endif
#if AU < 1
#include "FAutoArchivePriority.inl"
#include "FAutoArchive.inl"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoVariableConstructor.inl"
#include "Types/ArrayWrapper.inl"
#include "Types/LinearAlloc/Default.inl"
#include "Types/LinearAlloc/DefaultStatic.inl"
#include "Types/LinearAlloc/LinearBlock.inl"
#include "Types/Ptr64Support/Storage.inl"
#include "Types/VectorLifetime.inl"
#include "Types/Vector.inl"
#include "Types/VectorAt.inl"
#include "Types/VectorCapacity.inl"
#include "Types/pair.inl"
#include "Types/ptr64.inl"
#endif
#if AU < 3
#include "auto/AutoVariableString.inl"
#include "auto/FAutoArchive.inl"
#include "auto/FAutoArchiveHeader.inl"
#include "auto/GameAttribute.inl"
#include "auto/GameCore/Interfaces/ICvUnknown.inl"
#include "auto/GameCore/Interfaces/IPlayerTreasury1.inl"
#include "auto/GameCore/Player/Treasury.inl"
#include "auto/TrackedValue.inl"
#include "auto/Types/Functions.inl"
#include "auto/fastdelegate/DelegateMemento.inl"
#endif
#if AU < 3
#include "auto/GameCore/Exports/PlayerTreasury.inl"
#endif
