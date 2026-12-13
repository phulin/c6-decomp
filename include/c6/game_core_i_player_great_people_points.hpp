#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IPlayerGreatPeoplePoints1
namespace GameCore::Interfaces {
class IPlayerGreatPeoplePoints1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8fbc0
    IPlayerGreatPeoplePoints1();
    // XP2 declaration 0x2c8fbe0
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual GameCore::FixedPoint GetPointsTotal(uint) = 0;  // virtual slot 2
    // No separate body
    virtual void SetPointsTotal(uint, GameCore::FixedPoint) = 0;  // virtual slot 3
    // No separate body
    virtual void ChangePointsTotal(uint, GameCore::FixedPoint) = 0;  // virtual slot 4
    // No separate body
    virtual GameCore::FixedPoint CalculatePointsPerTurn(uint) = 0;  // virtual slot 5
    // No separate body
    virtual void FillCache(GameCore::PlayerGreatPeoplePoints::Reflection::Variants1 *) = 0;  // virtual slot 6
};
}
#endif // XP2 scaffold
