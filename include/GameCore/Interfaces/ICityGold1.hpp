#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::CityGold::Reflection {
struct Constants1;
struct Variants1;
}

namespace GameCore::Interfaces {

class ICityGold1 : public GameCore::Interfaces::ICvUnknown {
public:
    ICityGold1();
    static ::Types::GUID GetInterfaceId();

    virtual int GetPurchaseCost(GameCore::YieldTypes ePurchaseYield, unsigned int itemHash, GameCore::MilitaryFormationTypes eMilitaryFormation) = 0;
    virtual int GetPlotPurchaseCost(GameCore::PlotCoord kCoord) = 0;
    virtual bool CanPlaceUnit(unsigned int unitHash) = 0;
    virtual void FillCache(GameCore::CityGold::Reflection::Constants1 * pkData) = 0;
    virtual void FillCache(GameCore::CityGold::Reflection::Variants1 * pkData, bool bOnlyChanged) = 0;
};

} // namespace GameCore::Interfaces
