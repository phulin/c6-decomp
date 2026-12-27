#pragma once

#include "Libraries.hpp"

#include "GameCore/CityCommandTypes.hpp"
#include "GameCore/SharedParameters/InstanceRef.hpp"

namespace GameCore::City::Commands {

struct Command {
    GameCore::CityCommandTypes eCommand;
    GameCore::SharedParameters::InstanceRef pkParameters;
    int iFlags;
    // XP2 declaration 0x1fe6f80
    Command();
    Command(GameCore::CityCommandTypes);
};

} // namespace GameCore::City::Commands
