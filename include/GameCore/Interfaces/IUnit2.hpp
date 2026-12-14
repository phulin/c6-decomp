#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IUnit2 : public GameCore::Interfaces::ICvUnknown {
public:
    IUnit2();
    static ::Types::GUID GetInterfaceId();
    virtual ~IUnit2();

    virtual void GetAbilities(std::vector<GameCore::UnitAbilityTypes> & aAbilities) const = 0;
    virtual void GetPromotions(std::vector<GameCore::UnitPromotionTypes> & aPromotions) const = 0;
};

} // namespace GameCore::Interfaces
