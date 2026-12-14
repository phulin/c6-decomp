#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/Commands/Command.hpp"

namespace xp2::GameCore::Unit::Commands {

class Request : public GameCore::Unit::Commands::Command {
public:
    // XP2 declaration 0x2140310
    Request(GameCore::Unit::Commands::Request &&);
    // XP2 declaration 0x21403b0
    Request(const GameCore::Unit::Commands::Request &);
private:
    bool bFromUser;  // 0x1c
};

} // namespace xp2::GameCore::Unit::Commands
