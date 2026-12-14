#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/Commands/PlunderTradeRoute.hpp"

namespace xp2::GameCore::Unit::Commands::XP2 {

class PlunderTradeRoute : public GameCore::Unit::Commands::PlunderTradeRoute {
public:
    // XP2 declaration 0x2d94100
    virtual ~PlunderTradeRoute();
};

} // namespace xp2::GameCore::Unit::Commands::XP2
