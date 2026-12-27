#pragma once

#include "Libraries.hpp"

namespace GameCore::PlayerReligion::Reflection { struct Variants1; }

#include "GameCore/FixedPoint.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/MilitaryFormationTypes.hpp"
#include "Types/GUID.hpp"
#include "uint.hpp"

namespace GameCore::Interfaces {

class IPlayerReligion1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c90310
    static ::Types::GUID GetInterfaceId();
    virtual GameCore::FixedPoint GetFaithYield() const = 0;
    virtual GameCore::FixedPoint GetFaithBalance() const = 0;
    virtual bool CanAfford(uint, uint, GameCore::MilitaryFormationTypes) const = 0;
    virtual void FillCache(GameCore::PlayerReligion::Reflection::Variants1 *) const = 0;
};

} // namespace GameCore::Interfaces
