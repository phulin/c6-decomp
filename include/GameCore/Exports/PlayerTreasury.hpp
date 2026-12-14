#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/IPlayerTreasury1.hpp"

namespace GameCore::Exports {

class PlayerTreasury : public GameCore::Interfaces::IPlayerTreasury1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    PlayerTreasury(GameCore::Player::Treasury * pkTreasury);
    PlayerTreasury(const GameCore::Cache::Player::Treasury * pkTreasury);
    ~PlayerTreasury();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c90ed0
    GameCore::FixedPoint GetGoldYield() const override;
    // XP2 declaration 0x2c90f00
    GameCore::FixedPoint GetGoldBalance() const override;
    // XP2 declaration 0x2c90f30
    int GetTotalMaintenance() const override;
    // XP2 declaration 0x2c90f70
    int GetBuildingMaintenance() const override;
    // XP2 declaration 0x2c90f90
    int GetDistrictMaintenance() const override;
    // XP2 declaration 0x2c90fb0
    int GetUnitMaintenance() const override;
    // XP2 declaration 0x2c90fd0
    int GetWMDMaintenance() const override;
    // XP2 declaration 0x2c90ff0
    bool CanAfford(unsigned int uiCityID, unsigned int eProductionHash, GameCore::MilitaryFormationTypes eMilitaryFormation) const override;
    // XP2 declaration 0x2c91070
    void FillCache(GameCore::PlayerTreasury::Reflection::Variants1 * pkBuffer) const override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::Player::Treasury * m_pkPlayerTreasury;  // 0x8
    const GameCore::Cache::Player::Treasury * m_pkCachePlayerTreasury;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace GameCore::Exports
