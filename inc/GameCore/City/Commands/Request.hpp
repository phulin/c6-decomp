#pragma once

#include "Libraries.hpp"

#include "GameCore/City/Commands/Command.hpp"
#include "GameCore/CityCommandTypes.hpp"

namespace GameCore::City::Commands {

struct Request : public GameCore::City::Commands::Command {
    bool bFromUser;
    // XP2 declaration 0x1fe4be0
    Request();
    Request(GameCore::CityCommandTypes);
};

} // namespace GameCore::City::Commands
