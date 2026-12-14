#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IPlayerTreasury1 : public GameCore::Interfaces::ICvUnknown {
public:
    IPlayerTreasury1();
    static ::Types::GUID GetInterfaceId();

    virtual GameCore::FixedPoint GetGoldYield() const = 0;
    virtual GameCore::FixedPoint GetGoldBalance() const = 0;
    virtual int GetTotalMaintenance() const = 0;
    virtual int GetBuildingMaintenance() const = 0;
    virtual int GetDistrictMaintenance() const = 0;
    virtual int GetUnitMaintenance() const = 0;
    virtual int GetWMDMaintenance() const = 0;
    virtual bool CanAfford(unsigned int uiCityID, unsigned int eProductionHash, GameCore::MilitaryFormationTypes eMilitaryFormation) const = 0;
    virtual void FillCache(GameCore::PlayerTreasury::Reflection::Variants1 * pkBuffer) const = 0;
};

} // namespace GameCore::Interfaces
