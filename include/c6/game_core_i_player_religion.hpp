#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IPlayerReligion1
namespace GameCore::Interfaces {
class IPlayerReligion1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c902f0
    IPlayerReligion1();
    // XP2 declaration 0x2c90310
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual GameCore::FixedPoint GetFaithYield() const = 0;  // virtual slot 2
    // No separate body
    virtual GameCore::FixedPoint GetFaithBalance() const = 0;  // virtual slot 3
    // No separate body
    virtual bool CanAfford(uint, uint, GameCore::MilitaryFormationTypes) const = 0;  // virtual slot 4
    // No separate body
    virtual void FillCache(GameCore::PlayerReligion::Reflection::Variants1 *) const = 0;  // virtual slot 5
};
}
#endif // XP2 scaffold
