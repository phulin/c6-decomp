#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerReligion.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerReligion_Reflection.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttributeModifier.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerReligion.inl"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8ff50
PlayerReligion::PlayerReligion(GameCore::Player::Religion * pkReligion)
    : m_pkPlayerReligion(pkReligion), m_pkCachePlayerReligion(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8ff90
PlayerReligion::PlayerReligion(const GameCore::Cache::Player::Religion * pkReligion)
    : m_pkPlayerReligion(nullptr), m_pkCachePlayerReligion(pkReligion), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c90040
void PlayerReligion::Destroy() {
    DecrementReference();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8ff30
void PlayerReligion::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c8ff40
void * PlayerReligion::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c8ffe0
void * PlayerReligion::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IPlayerReligion1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IPlayerReligion1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c90200
void PlayerReligion::FillCache(GameCore::PlayerReligion::Reflection::Variants1 * pkBuffer) const {
    pkBuffer->m_xFaithYield = m_pkPlayerReligion->GetFaithYield();
    pkBuffer->m_xFaithBalance = m_pkPlayerReligion->GetFaithBalance();
    pkBuffer->m_eReligion = m_pkPlayerReligion->GetReligionTypeCreated();
    pkBuffer->m_ePantheonBelief = m_pkPlayerReligion->GetPantheon();
    pkBuffer->m_bHasReligiousFoundingUnit = m_pkPlayerReligion->HasReligiousFoundingUnit();
    pkBuffer->m_bHasLaunchedInquisition = m_pkPlayerReligion->HasLaunchedInquisition();
    pkBuffer->m_eReligionMajorityOfCities = m_pkPlayerReligion->GetReligionInMajorityOfCities();
    pkBuffer->m_iGetNumBeliefsEarned = m_pkPlayerReligion->GetNumBeliefsEarned();
    pkBuffer->m_bCanCreatePantheon = m_pkPlayerReligion->CanCreatePantheon(true);
}

// Linux XP2 RVA 0x2c90080
GameCore::FixedPoint PlayerReligion::GetFaithBalance() const {
    if (m_pkPlayerReligion) return m_pkPlayerReligion->GetFaithBalance();
    return m_pkCachePlayerReligion->GetFaithBalance();
}

// Linux XP2 RVA 0x2c90050
GameCore::FixedPoint PlayerReligion::GetFaithYield() const {
    if (m_pkPlayerReligion) return m_pkPlayerReligion->GetFaithYield();
    return m_pkCachePlayerReligion->GetFaithYield();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

bool PlayerReligion::CanAfford(uint uiCityID, uint uiTypeHash, GameCore::MilitaryFormationTypes eFormation) const {
    if (m_pkPlayerReligion) {
        const auto & buildings = GameCore::Definitions::GetBuildingDefinitions();
        auto building = std::find_if(buildings.begin(), buildings.end(), [&](const GameCore::Definition::Building * pkBuilding) { return pkBuilding->GetTypeHash() == uiTypeHash; });
        if (building != buildings.end()) return m_pkPlayerReligion->CanAffordBuilding(uiCityID, static_cast<GameCore::BuildingTypes>((*building)->GetCollectionIndex()));
        const auto & units = GameCore::Definitions::GetUnitDefinitions();
        auto unit = std::find_if(units.begin(), units.end(), [&](const GameCore::Definition::Unit * pkUnit) { return pkUnit->GetTypeHash() == uiTypeHash; });
        if (unit != units.end()) return m_pkPlayerReligion->CanAffordUnit(uiCityID, static_cast<GameCore::UnitTypes>((*unit)->GetCollectionIndex()), eFormation);
        return false;
    }
    return m_pkCachePlayerReligion->CanAfford(uiCityID, uiTypeHash, eFormation);
}

} // namespace GameCore::Exports
