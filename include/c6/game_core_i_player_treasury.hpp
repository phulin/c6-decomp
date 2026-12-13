#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IPlayerTreasury1
namespace GameCore::Interfaces {
class IPlayerTreasury1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c91080
    IPlayerTreasury1();
    // XP2 declaration 0x2c910a0
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual GameCore::FixedPoint GetGoldYield() const = 0;  // virtual slot 2
    // No separate body
    virtual GameCore::FixedPoint GetGoldBalance() const = 0;  // virtual slot 3
    // No separate body
    virtual int GetTotalMaintenance() const = 0;  // virtual slot 4
    // No separate body
    virtual int GetBuildingMaintenance() const = 0;  // virtual slot 5
    // No separate body
    virtual int GetDistrictMaintenance() const = 0;  // virtual slot 6
    // No separate body
    virtual int GetUnitMaintenance() const = 0;  // virtual slot 7
    // No separate body
    virtual int GetWMDMaintenance() const = 0;  // virtual slot 8
    // No separate body
    virtual bool CanAfford(uint, uint, GameCore::MilitaryFormationTypes) const = 0;  // virtual slot 9
    // No separate body
    virtual void FillCache(GameCore::PlayerTreasury::Reflection::Variants1 *) const = 0;  // virtual slot 10
};
}
#endif // XP2 scaffold
