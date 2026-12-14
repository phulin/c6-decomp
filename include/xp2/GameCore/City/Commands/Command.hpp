#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City::Commands {

class Command {
public:
    // XP2 declaration 0x1fe4bf0
    ~Command();
private:
    GameCore::CityCommandTypes eCommand;  // 0x0
    GameCore::SharedParameters::InstanceRef pkParameters;  // 0x8
    int iFlags;  // 0x18
};

} // namespace xp2::GameCore::City::Commands
