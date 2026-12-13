#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IPlayerCulturalIdentity1
namespace GameCore::Interfaces {
class IPlayerCulturalIdentity1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8e190
    IPlayerCulturalIdentity1();
    // XP2 declaration 0x2c8d1a0
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual int GetMinIdentityPerTurn() const = 0;  // virtual slot 2
    // No separate body
    virtual int GetMaxIdentityPerTurn() const = 0;  // virtual slot 3
    // No separate body
    virtual float GetAverageIdentityPerTurn() const = 0;  // virtual slot 4
    // No separate body
    virtual int GetMinLoyalty() const = 0;  // virtual slot 5
    // No separate body
    virtual int GetMaxLoyalty() const = 0;  // virtual slot 6
    // No separate body
    virtual float GetAverageLoyalty() const = 0;  // virtual slot 7
    // No separate body
    virtual int GetMinLoyaltyPerTurn() const = 0;  // virtual slot 8
    // No separate body
    virtual int GetMaxLoyaltyPerTurn() const = 0;  // virtual slot 9
    // No separate body
    virtual float GetAverageLoyaltyPerTurn() const = 0;  // virtual slot 10
};
}
#endif // XP2 scaffold
