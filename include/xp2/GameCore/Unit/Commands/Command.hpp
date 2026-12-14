#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Unit::Commands {

class Command {
protected:
    Command() = default;
public:
    // XP2 declaration 0x20216d0
    ~Command();
    // XP2 declaration 0x2140350
    Command(GameCore::Unit::Commands::Command &&);
    // XP2 declaration 0x21403f0
    Command(const GameCore::Unit::Commands::Command &);
private:
    GameCore::UnitCommandTypes eCommand;  // 0x0
    GameCore::SharedParameters::InstanceRef pkParameters;  // 0x8
    int iFlags;  // 0x18
};

} // namespace xp2::GameCore::Unit::Commands
