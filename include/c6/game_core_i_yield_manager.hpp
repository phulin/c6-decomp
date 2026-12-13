#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IYieldManager1
namespace GameCore::Interfaces {
class IYieldManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c94b40
    IYieldManager1();
    // XP2 declaration 0x2c94b60
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual int GetYieldFrom(GameCore::DistrictTypes, GameCore::YieldTypes, uint) = 0;  // virtual slot 2
    // No separate body
    virtual int GetYieldFrom(GameCore::ImprovementTypes, GameCore::YieldTypes, uint) = 0;  // virtual slot 3
    // No separate body
    virtual int GetPlayerYieldFrom(GameCore::PlayerTypes, GameCore::ImprovementTypes, GameCore::YieldTypes, uint, GameCore::Interfaces::YieldContributions::Container *) = 0;  // virtual slot 4
};
}
#endif // XP2 scaffold
