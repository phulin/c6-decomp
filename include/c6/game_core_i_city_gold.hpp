#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::ICityGold1
namespace GameCore::Interfaces {
class ICityGold1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7bc40
    ICityGold1();
    // XP2 declaration 0x2c7bc60
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual int GetPurchaseCost(GameCore::YieldTypes, uint, GameCore::MilitaryFormationTypes) = 0;  // virtual slot 2
    // No separate body
    virtual int GetPlotPurchaseCost(GameCore::PlotCoord) = 0;  // virtual slot 3
    // No separate body
    virtual bool CanPlaceUnit(uint) = 0;  // virtual slot 4
    // No separate body
    virtual void FillCache(GameCore::CityGold::Reflection::Constants1 *) = 0;  // virtual slot 5
    // No separate body
    virtual void FillCache(GameCore::CityGold::Reflection::Variants1 *, bool) = 0;  // virtual slot 6
};
}
#endif // XP2 scaffold
