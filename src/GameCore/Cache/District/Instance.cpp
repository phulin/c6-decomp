#include "Types/VectorLifetime.inl"
#include "GameCore/Cache/District/Instance.hpp"
#include "GameCore/Cache/District/EventStream/Entry.hpp"
#include "GameCore/District/Instance.hpp"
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

} // namespace GameCore::Cache::District
