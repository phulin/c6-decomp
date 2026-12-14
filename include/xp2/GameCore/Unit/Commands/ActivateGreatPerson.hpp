#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/Commands/BaseHandler.hpp"

namespace xp2::GameCore::Unit::Commands {

class ActivateGreatPerson : public GameCore::Unit::Commands::BaseHandler {
public:
    // XP2 declaration 0x2d7d070
    static GameCore::Unit::Commands::Request MakeRequest();
    // XP2 declaration 0x2d7d1d0
    virtual ~ActivateGreatPerson();
};

} // namespace xp2::GameCore::Unit::Commands
