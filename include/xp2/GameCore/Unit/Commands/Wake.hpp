#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/Commands/BaseHandler.hpp"

namespace xp2::GameCore::Unit::Commands {

class Wake : public GameCore::Unit::Commands::BaseHandler {
public:
    // XP2 declaration 0x2d92060
    static void Register();
    // XP2 declaration 0x2d920e0
    static GameCore::Unit::Commands::Wake * Create();
    // XP2 declaration 0x2d921f0
    virtual ~Wake();
};

} // namespace xp2::GameCore::Unit::Commands
