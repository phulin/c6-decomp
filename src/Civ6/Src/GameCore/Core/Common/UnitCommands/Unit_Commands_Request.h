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

struct Request : public GameCore::Unit::Commands::Command {
    bool bFromUser;
    // XP2 declaration 0x20214d0
    Request();
    Request(GameCore::UnitCommandTypes);
};

inline Command::Command() : eCommand(UnitCommandTypes::NO_COMMAND), iFlags(0) {}
}

namespace GameCore::Unit::Commands {
inline Request::Request() : bFromUser(false) {}
}
