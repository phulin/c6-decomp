#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

namespace GameCore::City::Commands {

struct Command {
    GameCore::CityCommandTypes eCommand;
    GameCore::SharedParameters::InstanceRef pkParameters;
    int iFlags;
    // XP2 declaration 0x1fe6f80
    Command();
    Command(GameCore::CityCommandTypes);
};

struct Request : public GameCore::City::Commands::Command {
    bool bFromUser;
    // XP2 declaration 0x1fe4be0
    Request();
    Request(GameCore::CityCommandTypes);
};

} // namespace GameCore::City::Commands

namespace Data { class TypedVariantMap; }

namespace GameCore::City::Commands {

using ResultsType = ::Data::TypedVariantMap;

inline Command::Command() : eCommand(CityCommandTypes::NO_CITY_COMMAND), iFlags(0) {}
}

namespace GameCore::City::Commands {
inline Request::Request() : bFromUser(false) {}
}
