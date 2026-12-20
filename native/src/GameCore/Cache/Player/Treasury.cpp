#include "GameCore/Cache/Player/Treasury.hpp"
#include "GameCore/Cache/City/EventStream/Manager.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/PlayerTreasury/EventStream/Entry.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "Localization/String.hpp"

// Linux XP2 RVA 0x27f0e00
void GameCore::Cache::Player::Treasury::Uninitialize() {
}

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27f0b30
Treasury::Treasury(GameCore::Cache::Player::Instance * pkPlayer)
    : m_pkPlayer(pkPlayer), m_GoldYield(true, {}, {}), m_TotalMaintenance(true, {}, {}) {}

// Linux XP2 RVA 0x27f0e80
void Treasury::Update(const GameCore::Cache::PlayerTreasury::EventStream::Entry & kEventData, bool) {
    m_Variants = kEventData.m_kVariants;
    m_GoldYield = kEventData.m_GoldYield;
    m_TotalMaintenance = kEventData.m_TotalMaintenance;
}

// Linux XP2 RVA 0x27f0f30
int Treasury::GetTotalMaintenance() const {
    return m_TotalMaintenance.Value().AsInt();
}

// Linux XP2 RVA 0x27f0f80
int Treasury::GetBuildingMaintenance() const {
    return m_Variants.m_iBuildingMaintenance;
}

// Linux XP2 RVA 0x27f0f90
int Treasury::GetDistrictMaintenance() const {
    return m_Variants.m_iDistrictMaintenance;
}

// Linux XP2 RVA 0x27f0fa0
int Treasury::GetUnitMaintenance() const {
    return m_Variants.m_iUnitMaintenance;
}

// Linux XP2 RVA 0x27f0fb0
int Treasury::GetMaintDiscountPerUnit() const {
    return m_Variants.m_iUnitMaintenanceDiscountPerUnit;
}

// Linux XP2 RVA 0x27f0fc0
int Treasury::GetWMDMaintenance() const {
    return m_Variants.m_iWMDMaintenance;
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27f0bf0
Treasury::~Treasury() = default;

} // namespace GameCore::Cache::Player
