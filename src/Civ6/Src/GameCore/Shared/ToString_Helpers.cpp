#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include <cstring>
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include <string>
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "CivTech/Libs/Platform/Windows/Platform_Math.h"
#include "Reconstruction/src/ASL/StdLib/Lower_bound.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttributeModifier.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include <utility>

// Linux XP2 RVA 0x2ab1280
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::PromiseTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2ab12c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::GossipTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d556e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::UnitTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55720
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::PlayerTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55760
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::UnitAITypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d557a0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::MilitaryFormationTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d557e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::DirectionTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55820
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::UnitActivityTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55860
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::DomainTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d558a0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::UnitAutomateTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d558e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::EndTurnBlockingTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55920
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::EraTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55960
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::GreatPersonClassTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d559a0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::GreatPersonIndividualTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d559e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::GovernmentTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55a20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::GovernmentSlotTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55a60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::CivicTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55aa0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AgendaTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55ae0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::BeliefTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55b20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::BeliefYieldTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55b60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::DiplomaticVisibilityTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55ba0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::DiplomaticVisibilitySources & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55be0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::ReligionTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55c20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::TechTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55c60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::MapSizeTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55ca0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::ContinentTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55ce0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::ImprovementTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55d20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::DistrictTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55d60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::BuildingTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55da0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::GreatWorkListIndex & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55de0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::GreatWorkTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55e20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::HandicapTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55e60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::ResourceTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55ea0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::GovernorTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55f20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::CityTransferTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55f60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::CommemorationTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55fa0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::LoyaltyLevels & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55fe0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::SecretSocietyTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d56020
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::RandomEventTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d56060
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::TerrainClassTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d560a0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::ProjectTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d560e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::DeforestationTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d56120
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::DeforestationEffectTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d56160
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::YieldTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d561a0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::UnitPromotionClassTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d561e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::FreePowerSourceTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d56220
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::UnitAbilityTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2c9b120
AutoVariableString & operator<<(AutoVariableString & saveTo, const FixedPointT<8> & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom.AsInt());
    return saveTo;
}

// Linux XP2 RVA 0x2d55560
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::PlotCoord & readFrom) {
    saveTo.reserve(saveTo.size() + 64);
    saveTo.append_sprintf("x: %i, y: %i", readFrom.x, readFrom.y);
    return saveTo;
}

// Linux XP2 RVA 0x2d342c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const String::Basic & readFrom) {
    saveTo.append(readFrom.c_str());
    return saveTo;
}

// Linux XP2 RVA 0x2d555a0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::ComponentID & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2d555f0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::CityID & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2128eb0
bool TrackedValue::TrackedStepComparer::operator()(const TrackedStep& step, const int& priority) const {
    return std::get<3>(step) < priority;
}

// Argument packs used by XP2's localized value breakdowns.
template void TrackedValue::AddStep<const char*>(GameCore::FixedPoint, const char*, const char*&&);
template void TrackedValue::AddStep<const char (&)[17]>(GameCore::FixedPoint, const char*, const char (&)[17]);
template void TrackedValue::AddStep<int&>(GameCore::FixedPoint, const char*, int&);
template void TrackedValue::AddStep<const char*, int>(GameCore::FixedPoint, const char*, const char*&&, int&&);
template void TrackedValue::AddStep<const char*, int, int&>(GameCore::FixedPoint, const char*, const char*&&, int&&, int&);
template void TrackedValue::AddStep<const char*, int&, int&>(GameCore::FixedPoint, const char*, const char*&&, int&, int&);
template void TrackedValue::AddStep<const char*, int&, int&, int&>(GameCore::FixedPoint, const char*, const char*&&, int&, int&, int&);
template void TrackedValue::AddStep(GameCore::FixedPoint, unsigned, int, const char*, float&&);
template void TrackedValue::AddStep(GameCore::FixedPoint, unsigned, int, const char*, int&&);

// Linux XP2 RVA 0x2f88e98
const uint TrackedValue::TrackedValueSerializationVersion;

// Linux XP2 RVA 0x2d55690
AutoVariableString & operator<<(AutoVariableString & saveTo, const TrackedValue & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
