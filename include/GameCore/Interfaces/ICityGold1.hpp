#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class ICityGold1 : public GameCore::Interfaces::ICvUnknown {
public:
    ICityGold1();
    static ::Types::GUID GetInterfaceId();

    virtual int GetPurchaseCost(GameCore::YieldTypes ePurchaseYield, unsigned int itemHash, GameCore::MilitaryFormationTypes eMilitaryFormation) = 0;
    virtual int GetPlotPurchaseCost(GameCore::PlotCoord kCoord) = 0;
    virtual bool CanPlaceUnit(unsigned int unitHash) = 0;
    virtual void FillCache(xp2::Type<"GameCore::CityGold::Reflection::Constants1"> * pkData) = 0;
    virtual void FillCache(xp2::Type<"GameCore::CityGold::Reflection::Variants1"> * pkData, bool bOnlyChanged) = 0;
};

} // namespace GameCore::Interfaces
