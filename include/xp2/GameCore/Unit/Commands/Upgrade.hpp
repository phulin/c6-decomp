#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/Commands/BaseHandler.hpp"

namespace xp2::GameCore::Unit::Commands {

class Upgrade : public GameCore::Unit::Commands::BaseHandler {
public:
    // XP2 declaration 0x2d92040
    virtual ~Upgrade();
};

} // namespace xp2::GameCore::Unit::Commands
