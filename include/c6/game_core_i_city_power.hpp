#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::ICityPower1
namespace GameCore::Interfaces {
class ICityPower1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7c370
    ICityPower1();
    // XP2 declaration 0x2c7c390
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual GameCore::FixedPoint GetFreePower() const = 0;  // virtual slot 2
    // No separate body
    virtual GameCore::FixedPoint GetTemporaryPower() const = 0;  // virtual slot 3
    // No separate body
    virtual GameCore::FixedPoint GetRequiredPower() const = 0;  // virtual slot 4
    // No separate body
    virtual GameCore::FixedPoint GetMissingPower() const = 0;  // virtual slot 5
    // No separate body
    virtual bool IsFullyPowered() const = 0;  // virtual slot 6
};
}
#endif // XP2 scaffold
