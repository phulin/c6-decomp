#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IUnitGreatPerson1 : public GameCore::Interfaces::ICvUnknown {
public:
    IUnitGreatPerson1();
    static ::Types::GUID GetInterfaceId();

    virtual GameCore::GreatPersonIndividualTypes GetIndividual() const = 0;
    virtual GameCore::GreatPersonClassTypes GetClass() const = 0;
    virtual int GetActionCharges() const = 0;
    virtual void FillCache(GameCore::UnitGreatPerson::Reflection::Variants1 * pkBuffer) = 0;
};

} // namespace GameCore::Interfaces
