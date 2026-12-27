#if AU < 3
#include "GameCore/Game/Economic/ResourceMonopolySummary.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/IncursionData.hpp"
#endif
#if AU < 2
#include "FixedPointT.inl"
#include "GameCore/AI/BehaviorTree/BehaviorTreePriority.inl"
#include "GameCore/IndexList.inl"
#include "GameCore/IndexListDestructor.inl"
#include "GameCore/RandomAccess.inl"
#include "GameEffects/Memory/Allocator.inl"
#include "Platform/StaticHeapAllocator.inl"
#include "fastdelegate/FastDelegate1.inl"
#include "fastdelegate/FastDelegate2.inl"
#include "fastdelegate/detail/ClosurePtr.inl"
#endif
#if AU < 1
#include "FAutoArchivePriority.inl"
#include "FAutoArchive.inl"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoVariableConstructor.inl"
#include "Types/StaticArray.inl"
#include "Types/StaticArrayIterators.inl"
#include "Types/VectorAt.inl"
#include "Types/VectorCapacity.inl"
#include "Types/pair.inl"
#endif
#if AU < 3
#include "auto/AutoVariableString.inl"
#include "auto/FAutoArchive.inl"
#include "auto/FAutoArchiveHeader.inl"
#include "auto/GameCore/Player/OldPromiseData_Do_Not_Use.inl"
#include "auto/GameCore/Player/PromiseData.inl"
#include "auto/GameCore/Random.inl"
#include "auto/Serialization/Functions.inl"
#include "auto/Serialization/IStream.inl"
#include "auto/Serialization/OStream.inl"
#include "auto/fastdelegate/DelegateMemento.inl"
#endif
