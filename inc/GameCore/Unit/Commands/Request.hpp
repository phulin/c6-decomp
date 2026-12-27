#pragma once

#include "Libraries.hpp"

#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/UnitCommandTypes.hpp"

namespace GameCore::Unit::Commands {

struct Request : public GameCore::Unit::Commands::Command {
    bool bFromUser;
    // XP2 declaration 0x20214d0
    Request();
    Request(GameCore::UnitCommandTypes);
};

} // namespace GameCore::Unit::Commands
