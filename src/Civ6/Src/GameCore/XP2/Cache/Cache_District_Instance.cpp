#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_EventStream.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "au/GameCore/Cache/District/Instance.cpp.h"

namespace GameCore::Cache::District {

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

} // namespace GameCore::Cache::District

namespace GameCore::Cache::District {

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

} // namespace GameCore::Cache::District

namespace GameCore::Cache::District {
Instance::Instance() = default;
}
