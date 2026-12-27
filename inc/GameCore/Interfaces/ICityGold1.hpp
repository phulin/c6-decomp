#pragma once

#include "Libraries.hpp"

namespace GameCore::CityGold::Reflection { struct Constants1; }
namespace GameCore::CityGold::Reflection { struct Variants1; }
namespace GameCore { struct PlotCoord; }

#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/MilitaryFormationTypes.hpp"
#include "GameCore/YieldTypes.hpp"
#include "Types/GUID.hpp"
#include "uint.hpp"

namespace GameCore::Interfaces {

class ICityGold1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7bc60
    static ::Types::GUID GetInterfaceId();
    virtual int GetPurchaseCost(GameCore::YieldTypes, uint, GameCore::MilitaryFormationTypes) = 0;
    virtual int GetPlotPurchaseCost(GameCore::PlotCoord) = 0;
    virtual bool CanPlaceUnit(uint) = 0;
    virtual void FillCache(GameCore::CityGold::Reflection::Constants1 *) = 0;
    virtual void FillCache(GameCore::CityGold::Reflection::Variants1 *, bool) = 0;
};

} // namespace GameCore::Interfaces
