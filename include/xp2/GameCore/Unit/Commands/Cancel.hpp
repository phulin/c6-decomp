#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/Commands/BaseHandler.hpp"

namespace xp2::GameCore::Unit::Commands {

class Cancel : public GameCore::Unit::Commands::BaseHandler {
public:
    // XP2 declaration 0x2d7ef70
    static void Register();
    // XP2 declaration 0x2d7eff0
    static GameCore::Unit::Commands::Cancel * Create();
    // XP2 declaration 0x2d7f110
    virtual ~Cancel();
};

} // namespace xp2::GameCore::Unit::Commands
