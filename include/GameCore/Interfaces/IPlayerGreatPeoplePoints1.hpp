#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IPlayerGreatPeoplePoints1 : public GameCore::Interfaces::ICvUnknown {
public:
    IPlayerGreatPeoplePoints1();
    static ::Types::GUID GetInterfaceId();

    virtual GameCore::FixedPoint GetPointsTotal(unsigned int uiGreatPersonClass) = 0;
    virtual void SetPointsTotal(unsigned int uiGreatPersonClass, GameCore::FixedPoint xValue) = 0;
    virtual void ChangePointsTotal(unsigned int uiGreatPersonClass, GameCore::FixedPoint xChange) = 0;
    virtual GameCore::FixedPoint CalculatePointsPerTurn(unsigned int uiGreatPersonClass) = 0;
    virtual void FillCache(GameCore::PlayerGreatPeoplePoints::Reflection::Variants1 * pkBuffer) = 0;
};

} // namespace GameCore::Interfaces
