#include "GameCore/Player/DiplomaticModifierTracker.hpp"
#include "GameCore/Player/CityWarWeariness.hpp"
#include "GameCore/Player/MessageData.hpp"
#include "GameCore/Unit/Sight/PlotEntry.hpp"
// types
#if AU < 3
#include "GameCore/Game/Economic/ResourceMonopolySummary.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/GovernmentSlot.hpp"
#include "GameCore/Player/GovernmentSlotReplacement.hpp"
#include "GameCore/Player/GovernmentTypeSlotModifier.hpp"
#include "GameCore/Player/IncursionData.hpp"
#endif
#if AU < 2
#include "FAutoVariableAccess.inl"
#include "GameCore/AI/BehaviorTree/BehaviorTreePriority.inl"
#include "GameCore/City/CultureTourism.inl"
#include "GameCore/IndexList.inl"
#include "GameCore/IndexListDestructor.inl"
#include "GameCore/ParentPtr.inl"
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
#include "auto/GameCore/City/Culture.inl"
#include "auto/GameCore/Player/OldPromiseData_Do_Not_Use.inl"
#include "auto/GameCore/Player/PromiseData.inl"
#include "auto/Serialization/Functions.inl"
#include "auto/Serialization/IStream.inl"
#include "auto/Serialization/OStream.inl"
#include "auto/fastdelegate/DelegateMemento.inl"
#endif
