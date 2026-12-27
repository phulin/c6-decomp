#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class CityID; }
namespace GameCore::Trade { class Route; }

#include "GameEffects/IModifierObjectInterface.hpp"
#include "GameEffects/ModifierObjectInterfaceTypeId.hpp"

namespace GameEffects {

class ITradeRouteInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x25a3b60
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual GameCore::Trade::Route * EditRoute() = 0;
    virtual const GameCore::Trade::Route * GetRoute() const = 0;
    virtual const GameCore::Player::CityID GetOriginCity() const = 0;
    virtual const GameCore::Player::CityID GetDestinationCity() const = 0;
};

} // namespace GameEffects
