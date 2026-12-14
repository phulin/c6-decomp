#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/Commands/BaseHandler.hpp"

namespace xp2::GameCore::Unit::Commands {

class ExitFormation : public GameCore::Unit::Commands::BaseHandler {
public:
    // XP2 declaration 0x2d83400
    virtual ~ExitFormation();
};

} // namespace xp2::GameCore::Unit::Commands
