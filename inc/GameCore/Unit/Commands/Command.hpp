#pragma once

#include "Libraries.hpp"

#include "GameCore/SharedParameters/InstanceRef.hpp"
#include "GameCore/UnitCommandTypes.hpp"

namespace GameCore::Unit::Commands {

struct Command {
    GameCore::UnitCommandTypes eCommand;
    GameCore::SharedParameters::InstanceRef pkParameters;
    int iFlags;
    // XP2 declaration 0x2021b80
    Command();
    Command(GameCore::UnitCommandTypes);
};

} // namespace GameCore::Unit::Commands
