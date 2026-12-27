#pragma once

#include "Libraries.hpp"

#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/UnitAbilityTypes.hpp"
#include "GameCore/UnitPromotionTypes.hpp"
#include "Types/GUID.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Interfaces {

class IUnit2 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c93d30
    static ::Types::GUID GetInterfaceId();
    // XP2 declaration 0x2c93dc0
    // XP2 declaration 0x2c93dd0
    virtual ~IUnit2() = default;
    virtual void GetAbilities(::Types::Vector<GameCore::UnitAbilityTypes, ::Types::LinearAlloc::Default<1, 0> > &) const = 0;
    virtual void GetPromotions(::Types::Vector<GameCore::UnitPromotionTypes, ::Types::LinearAlloc::Default<1, 0> > &) const = 0;
};

} // namespace GameCore::Interfaces
