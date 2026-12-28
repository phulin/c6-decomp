#if AU < 3
#include "GameCore/Game/Economic/ResourceMonopolySummary.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/IncursionData.hpp"
#endif
#if AU < 2
#include "FAutoVariableAccess.inl"
#include "FixedPointT.inl"
#include "GameCore/AI/BehaviorTree/BehaviorTreePriority.inl"
#include "GameCore/IndexList.inl"
#include "GameCore/IndexListDestructor.inl"
#include "GameEffects/Memory/Allocator.inl"
#include "Platform/StaticHeapAllocator.inl"
#include "RecycledIDContainer.inl"
#include "fastdelegate/FastDelegate1.inl"
#include "fastdelegate/detail/ClosurePtr.inl"
#endif
#if AU < 1
#include "FAutoVariableDestructor.inl"
#include "FAutoVariableConstructor.inl"
#include "String/Base.inl"
#include "String/BasicT.inl"
#include "String/Buffer.inl"
#include "String/TempT.inl"
#include "Types/StaticArray.inl"
#include "Types/StaticArrayIterators.inl"
#include "Types/VectorAt.inl"
#include "Types/VectorCapacity.inl"
#include "Types/pair.inl"
#endif
#if AU < 3
#include "auto/GameCore/AI/BehaviorTree/DataEntry.inl"
#include "auto/GameCore/AI/BehaviorTree/StringTable.inl"
#include "auto/GameCore/Player/OldPromiseData_Do_Not_Use.inl"
#include "auto/GameCore/Player/PromiseData.inl"
#include "auto/Serialization/Functions.inl"
#include "auto/Serialization/IStream.inl"
#include "auto/Serialization/OStream.inl"
#include "auto/fastdelegate/DelegateMemento.inl"
#endif
#if AU < 4
#include "Serialization/Array.inl"
#include "Serialization/Associative.inl"
#include "Serialization/GameContainers.inl"
#include "Serialization/RecycledIDStreams.inl"
#include "Serialization/StandardContainers.inl"
#include "Serialization/StaticArray.inl"
#include "Serialization/StringStreams.inl"
#endif
