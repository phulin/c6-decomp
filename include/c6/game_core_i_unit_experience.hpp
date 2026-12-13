#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IUnitExperience1
namespace GameCore::Interfaces {
class IUnitExperience1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c94090
    IUnitExperience1();
    // XP2 declaration 0x2c940b0
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual void FillCache(GameCore::UnitExperience::Reflection::Variants1 *) = 0;  // virtual slot 2
    // No separate body
    virtual uint GetPromotionListSize() = 0;  // virtual slot 3
    // No separate body
    virtual void GetPromotionList(bool *, uint) = 0;  // virtual slot 4
};
}
#endif // XP2 scaffold
