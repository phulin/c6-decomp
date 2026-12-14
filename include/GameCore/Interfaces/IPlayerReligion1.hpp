#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IPlayerReligion1 : public GameCore::Interfaces::ICvUnknown {
public:
    IPlayerReligion1();
    static ::Types::GUID GetInterfaceId();

    virtual GameCore::FixedPoint GetFaithYield() const = 0;
    virtual GameCore::FixedPoint GetFaithBalance() const = 0;
    virtual bool CanAfford(unsigned int uiCityID, unsigned int eProductionHash, GameCore::MilitaryFormationTypes eMilitaryFormation) const = 0;
    virtual void FillCache(GameCore::PlayerReligion::Reflection::Variants1 * pkBuffer) const = 0;
};

} // namespace GameCore::Interfaces
