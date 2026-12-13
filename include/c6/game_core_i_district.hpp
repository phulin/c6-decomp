#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IDistrict1
namespace GameCore::Interfaces {
class IDistrict1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c85aa0
    IDistrict1();
    // XP2 declaration 0x2c85ac0
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual uint GetID() const = 0;  // virtual slot 2
    // No separate body
    virtual GameCore::Player::DistrictID GetComponentID() const = 0;  // virtual slot 3
    // No separate body
    virtual GameCore::DistrictTypes GetType() const = 0;  // virtual slot 4
    // No separate body
    virtual GameCore::PlayerTypes GetOwner() const = 0;  // virtual slot 5
    // No separate body
    virtual GameCore::Player::CityID GetCityID() const = 0;  // virtual slot 6
    // No separate body
    virtual GameCore::PlotCoord GetLocation() const = 0;  // virtual slot 7
    // No separate body
    virtual bool IsCityCenter() const = 0;  // virtual slot 8
    // No separate body
    virtual bool IsComplete() const = 0;  // virtual slot 9
    // No separate body
    virtual bool IsPillaged() const = 0;  // virtual slot 10
    // No separate body
    virtual int GetMaxDamage(GameCore::DefenseTypes) const = 0;  // virtual slot 11
    // No separate body
    virtual GameCore::FixedPoint GetDefenseStrength() const = 0;  // virtual slot 12
    // No separate body
    virtual GameCore::FixedPoint GetYield(GameCore::YieldTypes) const = 0;  // virtual slot 13
    // No separate body
    virtual void FillCache(GameCore::District::Reflection::Constants1 *) const = 0;  // virtual slot 14
    // No separate body
    virtual void FillCache(GameCore::District::Reflection::Variants1 *, bool) const = 0;  // virtual slot 15
    // No separate body
    virtual void Push(lua_State *) const = 0;  // virtual slot 16
};
}
#endif // XP2 scaffold
