#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::ICityCitizens1
namespace GameCore::Interfaces {
class ICityCitizens1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7b1e0
    ICityCitizens1();
    // XP2 declaration 0x2c7b200
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual bool IsPlotWorked(const GameCore::PlotCoord &) const = 0;  // virtual slot 2
    // No separate body
    virtual void FillCache(GameCore::CityCitizens::Reflection::Constants1 *) = 0;  // virtual slot 3
    // No separate body
    virtual void FillCache(GameCore::CityCitizens::Reflection::Variants1 *, bool) = 0;  // virtual slot 4
};
}
#endif // XP2 scaffold
