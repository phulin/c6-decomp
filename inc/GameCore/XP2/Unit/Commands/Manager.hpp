#pragma once

#include "Libraries.hpp"

#include "GameCore/Unit/Commands/Manager.hpp"

namespace GameCore::XP2::Unit::Commands {

class Manager : public GameCore::Unit::Commands::Manager {
public:
    // XP2 declaration 0x2d7be40
    static GameCore::XP2::Unit::Commands::Manager * CreateComponent();
    // XP2 declaration 0x2d7beb0
    Manager() = default;
    // XP2 declaration 0x2d7bed0
    virtual void RegisterCommands();
};

} // namespace GameCore::XP2::Unit::Commands
