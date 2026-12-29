#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Treasury_EventStream.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Reconstruction/inc/Localization/String.hpp"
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

#include <cstring>
#include "Reconstruction/inc/Localization/String.hpp"
#include "au/GameCore/Cache/Player/TreasuryUpdate.cpp.h"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27f0c10
void Treasury::Initialize(const GameCore::Player::Treasury* pkSource, bool) { Update(pkSource, false, false); }

// Linux XP2 RVA 0x27f0c20
void Treasury::Update(const GameCore::Player::Treasury* pkTreasury, bool, bool bSyncCheck) {
    if (bSyncCheck) {
        const auto kGoldYield = pkTreasury->CalculateGoldYield(true);
        const auto sOldGold = m_GoldYield.GenerateToolTip();
        const auto sNewGold = kGoldYield.GenerateToolTip();
        const auto kMaintenance = pkTreasury->CalculateTotalMaintenance(true);
        const auto sOldMaintenance = m_TotalMaintenance.GenerateToolTip();
        const auto sNewMaintenance = kMaintenance.GenerateToolTip();
        GameCore::PlayerTreasury::Reflection::Variants1 kVariants;
        std::memset(static_cast<void*>(&kVariants), 0, sizeof(kVariants));
        Fill(pkTreasury, &kVariants);
    }
    Fill(pkTreasury, &m_Variants);
    m_GoldYield = pkTreasury->CalculateGoldYield(true);
    m_TotalMaintenance = pkTreasury->CalculateTotalMaintenance(true);
}

} // namespace GameCore::Cache::Player
