#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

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

namespace GameCore::Unit::Commands {

struct Request : public GameCore::Unit::Commands::Command {
    bool bFromUser;
    // XP2 declaration 0x20214d0
    Request();
    Request(GameCore::UnitCommandTypes);
};

} // namespace GameCore::Unit::Commands
