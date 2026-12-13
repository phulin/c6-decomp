#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IPlayerGovernors1
namespace GameCore::Interfaces {
class IPlayerGovernors1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8f9c0
    IPlayerGovernors1();
    // XP2 declaration 0x2c8d1c0
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual int GetMinGovernorPromotionsEarned() const = 0;  // virtual slot 2
    // No separate body
    virtual int GetMaxGovernorPromotionsEarned() const = 0;  // virtual slot 3
    // No separate body
    virtual float GetAverageGovernorPromotionsEarned() const = 0;  // virtual slot 4
};
}
#endif // XP2 scaffold
