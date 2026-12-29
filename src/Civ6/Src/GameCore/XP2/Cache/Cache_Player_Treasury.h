#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player { class Instance; }
namespace GameCore::Cache::PlayerTreasury::EventStream { class Entry; }
namespace GameCore::Player { class Treasury; }

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerTreasury_Reflection.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Cache::Player {

class Treasury {
    GameCore::Cache::Player::Instance * m_pkPlayer;
    GameAttribute m_GoldYield;
    GameAttribute m_TotalMaintenance;
    GameCore::PlayerTreasury::Reflection::Variants1 m_Variants;
public:
    // XP2 declaration 0x27f0b30
    Treasury(GameCore::Cache::Player::Instance * pkPlayer);
    // XP2 declaration 0x27f0bf0
    ~Treasury();
    // XP2 declaration 0x27f0c10
    void Initialize(const GameCore::Player::Treasury * pkTreasury, bool bInitailizeChildObjects);
    // XP2 declaration 0x27f0e00
    void Uninitialize();
    // XP2 declaration 0x27f0c20
    void Update(const GameCore::Player::Treasury * pkTreasury, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27f0e80
    void Update(const GameCore::Cache::PlayerTreasury::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27f0ed0
    GameCore::FixedPoint GetGoldYield() const;
    // XP2 declaration 0x27f0ef0
    std::string GetGoldYieldToolTip() const;
    // XP2 declaration 0x27f0f10
    GameCore::FixedPoint GetGoldBalance() const;
    // XP2 declaration 0x27f0f30
    int GetTotalMaintenance() const;
    // XP2 declaration 0x27f0f60
    std::string GetTotalMaintenanceToolTip() const;
    // XP2 declaration 0x27f0f80
    int GetBuildingMaintenance() const;
    // XP2 declaration 0x27f0f90
    int GetDistrictMaintenance() const;
    // XP2 declaration 0x27f0fa0
    int GetUnitMaintenance() const;
    // XP2 declaration 0x27f0fb0
    int GetMaintDiscountPerUnit() const;
    // XP2 declaration 0x27f0fc0
    int GetWMDMaintenance() const;
    // XP2 declaration 0x27f0fd0
    bool CanAfford(uint uiCityID, uint eProductionHash, GameCore::MilitaryFormationTypes eMilitaryFormation) const;
    // XP2 declaration 0x27f0e10
    static void Fill(const GameCore::Player::Treasury * pkTreasury, GameCore::PlayerTreasury::Reflection::Variants1 * pkBuffer);
};

} // namespace GameCore::Cache::Player
