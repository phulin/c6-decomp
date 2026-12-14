#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Player {

class Treasury {
public:
    // XP2 declaration 0x27f0b30
    Treasury(GameCore::Cache::Player::Instance * pkPlayer);
    // XP2 declaration 0x27f0bf0
    ~Treasury();
    // XP2 declaration 0x27f0c10
    void Initialize(const GameCore::Player::Treasury * pkTreasury, bool bInitailizeChildObjects);
    // XP2 declaration 0x27f0c20
    void Update(const GameCore::Player::Treasury * pkTreasury, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27f0e00
    void Uninitialize();
    // XP2 declaration 0x27f0e10
    static void Fill(const GameCore::Player::Treasury * pkTreasury, GameCore::PlayerTreasury::Reflection::Variants1 * pkBuffer);
    // XP2 declaration 0x27f0e80
    void Update(const GameCore::Cache::PlayerTreasury::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27f0ed0
    GameCore::FixedPoint GetGoldYield() const;
    // XP2 declaration 0x27f0ef0
    // DWARF: std::__1::string GetGoldYieldToolTip() const;
    xp2::Type<"std::__1::string"> GetGoldYieldToolTip() const;
    // XP2 declaration 0x27f0f10
    GameCore::FixedPoint GetGoldBalance() const;
    // XP2 declaration 0x27f0f30
    int GetTotalMaintenance() const;
    // XP2 declaration 0x27f0f60
    // DWARF: std::__1::string GetTotalMaintenanceToolTip() const;
    xp2::Type<"std::__1::string"> GetTotalMaintenanceToolTip() const;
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
    bool CanAfford(unsigned int uiCityID, unsigned int eProductionHash, GameCore::MilitaryFormationTypes eMilitaryFormation) const;
private:
    GameCore::Cache::Player::Instance * m_pkPlayer;  // 0x0
    xp2::Type<"GameAttribute"> m_GoldYield;  // 0x8
    xp2::Type<"GameAttribute"> m_TotalMaintenance;  // 0x68
    xp2::Type<"GameCore::PlayerTreasury::Reflection::Variants1"> m_Variants;  // 0xc8
};

} // namespace xp2::GameCore::Cache::Player
