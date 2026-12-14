#pragma once

#include "XP2/Types.hpp"
#include "GameAttribute.hpp"
#include "GameCore/PlayerTreasury/Reflection/Variants1.hpp"

#include <string>

namespace Simulation { struct TreasuryInputs; }

namespace GameCore::Cache::Player {

class Treasury {
public:
    Treasury(GameCore::Cache::Player::Instance * pkPlayer);
    ~Treasury();
    // XP2 declaration 0x27f0c10
    void Initialize(const GameCore::Player::Treasury * pkTreasury, bool bInitailizeChildObjects);
    // XP2 declaration 0x27f0c20
    void Update(const GameCore::Player::Treasury * pkTreasury, bool bUpdateChildObjects, bool bSyncCheck);
    void Uninitialize();
    static void Fill(const GameCore::Player::Treasury * pkTreasury, GameCore::PlayerTreasury::Reflection::Variants1 * pkBuffer, const Simulation::TreasuryInputs& inputs);
    void Update(const GameCore::Cache::PlayerTreasury::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    FixedPointT<8> GetGoldYield() const;
    // XP2 declaration 0x27f0ef0
    // DWARF: std::__1::string GetGoldYieldToolTip() const;
    std::string GetGoldYieldToolTip() const;
    FixedPointT<8> GetGoldBalance() const;
    int GetTotalMaintenance() const;
    // XP2 declaration 0x27f0f60
    // DWARF: std::__1::string GetTotalMaintenanceToolTip() const;
    std::string GetTotalMaintenanceToolTip() const;
    int GetBuildingMaintenance() const;
    int GetDistrictMaintenance() const;
    int GetUnitMaintenance() const;
    int GetMaintDiscountPerUnit() const;
    int GetWMDMaintenance() const;
    // XP2 declaration 0x27f0fd0
    bool CanAfford(unsigned int uiCityID, unsigned int eProductionHash, GameCore::MilitaryFormationTypes eMilitaryFormation) const;
private:
    GameCore::Cache::Player::Instance * m_pkPlayer;  // 0x0
    ::GameAttribute m_GoldYield;  // 0x8
    ::GameAttribute m_TotalMaintenance;  // 0x68
    GameCore::PlayerTreasury::Reflection::Variants1 m_Variants;  // 0xc8
};

} // namespace GameCore::Cache::Player
