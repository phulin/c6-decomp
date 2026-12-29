#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"

namespace GameCore::XP2::Unit::Commands {

class Manager : public GameCore::Unit::Commands::Manager {
public:
    // XP2 declaration 0x2d7be40
    static GameCore::XP2::Unit::Commands::Manager * CreateComponent();
    // XP2 declaration 0x2d7beb0
    Manager();
    // XP2 declaration 0x2d7bed0
    virtual void RegisterCommands();
};

} // namespace GameCore::XP2::Unit::Commands
