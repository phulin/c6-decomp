#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::PlayerTreasury
namespace GameCore::Exports {
class PlayerTreasury : public GameCore::Interfaces::IPlayerTreasury1 {
public:
    // XP2 declaration 0x2c90dd0
    PlayerTreasury(GameCore::Player::Treasury * pkTreasury);
    // XP2 declaration 0x2c90e10
    PlayerTreasury(const GameCore::Cache::Player::Treasury * pkTreasury);
    // XP2 declaration 0x2c90e50
    ~PlayerTreasury();
    // XP2 declaration 0x2c90e60
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c90ed0
    virtual GameCore::FixedPoint GetGoldYield() const;  // virtual slot 2
    // XP2 declaration 0x2c90f00
    virtual GameCore::FixedPoint GetGoldBalance() const;  // virtual slot 3
    // XP2 declaration 0x2c90ff0
    virtual bool CanAfford(uint uiCityID, uint eProductionHash, GameCore::MilitaryFormationTypes eMilitaryFormation) const;  // virtual slot 9
    // XP2 declaration 0x2c90f30
    virtual int GetTotalMaintenance() const;  // virtual slot 4
    // XP2 declaration 0x2c90f70
    virtual int GetBuildingMaintenance() const;  // virtual slot 5
    // XP2 declaration 0x2c90f90
    virtual int GetDistrictMaintenance() const;  // virtual slot 6
    // XP2 declaration 0x2c90fb0
    virtual int GetUnitMaintenance() const;  // virtual slot 7
    // XP2 declaration 0x2c90fd0
    virtual int GetWMDMaintenance() const;  // virtual slot 8
    // XP2 declaration 0x2c91070
    virtual void FillCache(GameCore::PlayerTreasury::Reflection::Variants1 * pkBuffer) const;  // virtual slot 10
protected:
    GameCore::Player::Treasury * m_pkPlayerTreasury;  // offset 0x8
    const GameCore::Cache::Player::Treasury * m_pkCachePlayerTreasury;  // offset 0x10
    // XP2 declaration 0x2c90ec0
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x18
protected:
    // XP2 declaration 0x2c910c0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c910d0
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c90db0
    static void operator delete(void * p);
    // XP2 declaration 0x2c90dc0
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
