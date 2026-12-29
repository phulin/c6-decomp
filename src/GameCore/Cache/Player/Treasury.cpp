#include "GameCore/Types/Functions.inl"
#include "auto/GameCore/HashID.inl"
#include "GameCore/Player/TreasuryAccess.inl"
#include "auto/GameCore/Cache/Player/Instance.inl"
#include "GameCore/MilitaryFormationTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/HashID.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/UnitTypes.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/Optional.inl"
#include "FixedPointT.inl"
#include "GameCore/Cache/Player/Treasury.hpp"
#include "GameCore/Cache/City/EventStream/Manager.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/PlayerTreasury/EventStream/Entry.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "Localization/String.hpp"
#include "au/GameCore/Cache/Player/Treasury.cpp.h"



namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27f0b30
Treasury::Treasury(GameCore::Cache::Player::Instance * pkPlayer)
    : m_pkPlayer(pkPlayer),
      m_GoldYield(true, GameCore::FixedPoint(0), GameCore::FixedPoint(0)),
      m_TotalMaintenance(true, GameCore::FixedPoint(0), GameCore::FixedPoint(0)) {}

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


} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27f0ed0
GameCore::FixedPoint Treasury::GetGoldYield() const {
    return m_GoldYield.Value();
}

// Linux XP2 RVA 0x27f0f10
GameCore::FixedPoint Treasury::GetGoldBalance() const {
    return m_Variants.m_xGoldBalance;
}

// Linux XP2 RVA 0x27f0e10
void Treasury::Fill(const GameCore::Player::Treasury * pkTreasury, GameCore::PlayerTreasury::Reflection::Variants1 * pkBuffer) {
    pkBuffer->m_xGoldBalance = pkTreasury->GetGoldBalance();
    pkBuffer->m_iBuildingMaintenance = pkTreasury->GetBuildingMaintenance();
    pkBuffer->m_iDistrictMaintenance = pkTreasury->GetDistrictMaintenance();
    pkBuffer->m_iUnitMaintenance = pkTreasury->GetUnitMaintenance();
    pkBuffer->m_iUnitMaintenanceDiscountPerUnit = pkTreasury->GetMaintDiscountPerUnit();
    pkBuffer->m_iWMDMaintenance = pkTreasury->GetWMDMaintenance();
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {
Treasury::~Treasury() = default;
}

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27f0ef0
std::string Treasury::GetGoldYieldToolTip() const {
    return m_GoldYield.GenerateToolTip();
}

// Linux XP2 RVA 0x27f0f60
std::string Treasury::GetTotalMaintenanceToolTip() const {
    return m_TotalMaintenance.GenerateToolTip();
}

} // namespace GameCore::Cache::Player

void GameCore::Cache::Player::Treasury::Uninitialize() {
}

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27f0fd0
bool Treasury::CanAfford(uint uiCityID, uint eProductionHash, GameCore::MilitaryFormationTypes eMilitaryFormation) const {
    GameCore::HashID hashID(eProductionHash);
    const auto indexT = GameCore::Types::GetIndexT<GameCore::BuildingTypes>(hashID);
    if (indexT != static_cast<GameCore::BuildingTypes>(-1)) {
        auto& treasury = GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetTreasury();
        return treasury.CanAffordBuilding(uiCityID, indexT);
    }
    const auto indexT2 = GameCore::Types::GetIndexT<GameCore::UnitTypes>(hashID);
    if (indexT2 != static_cast<GameCore::UnitTypes>(-1)) {
        auto& treasury2 = GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetTreasury();
        return treasury2.CanAffordUnit(uiCityID, indexT2, eMilitaryFormation);
    }
    const auto indexT3 = GameCore::Types::GetIndexT<GameCore::DistrictTypes>(hashID);
    if (indexT3 != static_cast<GameCore::DistrictTypes>(-1)) {
        auto& treasury3 = GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetTreasury();
        return treasury3.CanAffordDistrict(uiCityID, indexT3);
    }
    return false;
}

} // namespace GameCore::Cache::Player
