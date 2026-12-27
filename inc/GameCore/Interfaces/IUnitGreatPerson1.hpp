#pragma once

#include "Libraries.hpp"

namespace GameCore::UnitGreatPerson::Reflection { struct Variants1; }

#include "GameCore/GreatPersonClassTypes.hpp"
#include "GameCore/GreatPersonIndividualTypes.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "Types/GUID.hpp"

namespace GameCore::Interfaces {

class IUnitGreatPerson1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c94230
    static ::Types::GUID GetInterfaceId();
    virtual GameCore::GreatPersonIndividualTypes GetIndividual() const = 0;
    virtual GameCore::GreatPersonClassTypes GetClass() const = 0;
    virtual int GetActionCharges() const = 0;
    virtual void FillCache(GameCore::UnitGreatPerson::Reflection::Variants1 *) = 0;
};

} // namespace GameCore::Interfaces
