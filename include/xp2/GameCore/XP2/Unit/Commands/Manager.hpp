#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/Commands/Manager.hpp"

namespace xp2::GameCore::XP2::Unit::Commands {

class Manager : public GameCore::Unit::Commands::Manager {
public:
    // XP2 declaration 0x2d7be40
    static GameCore::XP2::Unit::Commands::Manager * CreateComponent();
    // XP2 declaration 0x2d7beb0
    Manager();
    // XP2 declaration 0x2d7c030
    virtual ~Manager();
};

} // namespace xp2::GameCore::XP2::Unit::Commands
