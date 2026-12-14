#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/Commands/BaseHandler.hpp"

namespace xp2::GameCore::Unit::Commands {

class BuildingProduction : public GameCore::Unit::Commands::BaseHandler {
public:
    // XP2 declaration 0x2d7ea10
    static GameCore::UnitCommandTypes GetCommandType();
    // XP2 declaration 0x2d7ef50
    virtual ~BuildingProduction();
};

} // namespace xp2::GameCore::Unit::Commands
