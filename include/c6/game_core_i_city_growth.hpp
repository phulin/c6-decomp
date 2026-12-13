#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::ICityGrowth1
namespace GameCore::Interfaces {
class ICityGrowth1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7bdf0
    ICityGrowth1();
    // XP2 declaration 0x2c7be10
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual void FillCache(GameCore::CityGrowth::Reflection::Constants1 *) = 0;  // virtual slot 2
    // No separate body
    virtual void FillCache(GameCore::CityGrowth::Reflection::Variants1 *, bool) = 0;  // virtual slot 3
};
}
#endif // XP2 scaffold
