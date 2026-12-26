#include "Types/VectorLifetime.inl"
#include "GameCore/Cache/District/Instance.hpp"
#include "GameCore/Cache/District/EventStream/Entry.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/Player/Units.hpp"
#include "GameCore/Cache/Unit/Instance.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "Types/Vector.inl"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::Cache::District {

// Linux XP2 RVA 0x2715cc0
GameCore::DistrictTypes Instance::GetType() const {
    return m_kConstants.m_eDistrictType;
}

// Linux XP2 RVA 0x2715cd0
bool Instance::IsComplete() const {
    return m_kVariants.m_bIsComplete;
}

// Linux XP2 RVA 0x2715ce0
bool Instance::IsPillaged() const {
    return m_kVariants.m_bIsPillaged;
}

// Linux XP2 RVA 0x271b360
uint Instance::GetID() const {
    return m_kConstants.m_id;
}

// Linux XP2 RVA 0x2728250
void Instance::Uninitialize() {
    m_kVariants.m_aChildUnits.clear();
}

// Linux XP2 RVA 0x27282f0
void Instance::Update(const GameCore::Cache::District::EventStream::Entry & kEventData, bool) {
    m_kConstants = kEventData.m_kConstants;
    m_kVariants = kEventData.m_kVariants;
}

// Linux XP2 RVA 0x2728310
GameCore::PlayerTypes Instance::GetOwner() const {
    return m_kVariants.m_eOwner;
}

// Linux XP2 RVA 0x2728320
int Instance::GetDamage(GameCore::DefenseTypes eDefenseType) const {
    switch (static_cast<unsigned int>(eDefenseType)) {
    case 0x5e97d629: return m_kVariants.m_iGarrisonDamage;
    case 0x6da56a3d: return m_kVariants.m_iOuterDefensesDamage;
    default: return -1;
    }
}

// Linux XP2 RVA 0x2728610
int Instance::GetAirUnitCount() const {
    return m_kVariants.m_aChildUnits.size();
}

// Linux XP2 RVA 0x2728710
int Instance::GetAirSlots() const {
    return m_kVariants.m_iAirSlots;
}

// Linux XP2 RVA 0x2770c40
bool Instance::IsCityCenter() const {
    return m_kConstants.m_bIsCityCenter;
}

// Linux XP2 RVA 0x2770c50
GameCore::Player::CityID Instance::GetCityID() const {
    return {m_kVariants.m_eOwner, m_kVariants.m_iCityID};
}

// Linux XP2 RVA 0x277ebe0
int Instance::GetExtraRegionalRange() const {
    return m_kVariants.m_iExtraRegionalRange;
}

// Linux XP2 RVA 0x27822d0
int Instance::GetExtraRegionalEntertainment() const {
    return m_kVariants.m_iExtraRegionalEntertainment;
}

// Linux XP2 RVA 0x27822e0
bool Instance::IsUnderSiege() const {
    return m_kVariants.m_bUnderSiege;
}

} // namespace GameCore::Cache::District

namespace GameCore::Cache::District {

// Linux XP2 RVA 0x2728100
Instance::Instance() = default;

} // namespace GameCore::Cache::District

namespace GameCore::Cache::District {

// Linux XP2 RVA 0x2781ff0
int Instance::GetX() const {
    return m_kConstants.m_kLocation.x;
}

// Linux XP2 RVA 0x2782000
int Instance::GetY() const {
    return m_kConstants.m_kLocation.y;
}

// Linux XP2 RVA 0x2715cf0
GameCore::PlotCoord Instance::GetLocation() const {
    return m_kConstants.m_kLocation;
}

// Linux XP2 RVA 0x2728340
int Instance::GetMaxDamage(GameCore::DefenseTypes eDefenseType) const {
    if (const auto* district = GameCore::City::CManager::GetDistrict(GetComponentID())) return district->GetMaxDamage(eDefenseType);
    return -1;
}

// Linux XP2 RVA 0x2728380
GameCore::FixedPoint Instance::GetBaseDefenseStrength() const {
    if (const auto* district = GameCore::City::CManager::GetDistrict(GetComponentID())) return district->GetBaseDefenseStrength();
    return -1;
}

// Linux XP2 RVA 0x27283d0
GameCore::FixedPoint Instance::GetDefenseStrength() const {
    if (const auto* district = GameCore::City::CManager::GetDistrict(GetComponentID())) return district->GetDefenseStrength(false);
    return -1;
}

// Linux XP2 RVA 0x2728420
GameCore::FixedPoint Instance::GetAttackStrength() const {
    if (const auto* district = GameCore::City::CManager::GetDistrict(GetComponentID())) return district->GetAttackStrength(false);
    return -1;
}

// Linux XP2 RVA 0x2728470
bool Instance::CanAttack() const {
    if (const auto* district = GameCore::City::CManager::GetDistrict(GetComponentID())) return district->CanAttack();
    return false;
}

// Linux XP2 RVA 0x27284b0
GameCore::FixedPoint Instance::GetYield(GameCore::YieldTypes eYield) const {
    if (const auto* district = GameCore::City::CManager::GetDistrict(GetComponentID())) return district->GetYield(eYield);
    return -1;
}

// Linux XP2 RVA 0x2728510
GameCore::FixedPoint Instance::GetAdjacencyYield(GameCore::YieldTypes eYield) const {
    if (const auto* district = GameCore::City::CManager::GetDistrict(GetComponentID())) return district->GetAdjacencyYield(eYield, true);
    return -1;
}

// Linux XP2 RVA 0x27285d0
int Instance::GetYieldIncludingBuildings(GameCore::YieldTypes eYield) const {
    if (const auto* district = GameCore::City::CManager::GetDistrict(GetComponentID())) return district->GetYieldIncludingBuildings(eYield);
    return -1;
}

// Linux XP2 RVA 0x2728620
bool Instance::GetAirUnits(ComponentIDArray& kUnitList) {
    for (auto child = m_kVariants.m_aChildUnits.begin(); child != m_kVariants.m_aChildUnits.end(); ++child) {
        if (child->GetType() != 1) continue;
        auto* unit = Context::GetPlayer(GetOwner()).GetUnits().Find(child->GetID());
        if (unit && !unit->IsDelayedDeath() && unit->GetDomain() == static_cast<GameCore::DomainTypes>(1)) kUnitList.push_back(unit->GetComponentID());
    }
    return kUnitList.size() != 0;
}

// Linux XP2 RVA 0x2728750
GameCore::Player::DistrictID Instance::GetComponentID() const {
    return GameCore::Player::DistrictID(m_kVariants.m_eOwner, m_kConstants.m_id);
}

} // namespace GameCore::Cache::District
