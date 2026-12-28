#include "GameCore/Unit/Sight/PlotEntry.hpp"
// types
#if AU < 3
#include "GameCore/PlotCoord.hpp"
#endif
#if AU < 2
#include "FAutoVariableAccess.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/Player/Treasury.inl"
#include "GameCore/Player/TreasuryUnitMaintenance.inl"
#include "Platform/StaticHeapAllocator.inl"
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
#include "auto/GameCore/Lua/IPlayerTreasury.inl"
#include "auto/GameCore/Player/Treasury.inl"
#include "auto/fastdelegate/DelegateMemento.inl"
#endif
