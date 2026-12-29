#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit::Commands { struct Command; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Upgrade.h"

namespace GameCore::Unit::Commands::XP2 {

class Upgrade : public GameCore::Unit::Commands::Upgrade {
public:
    // XP2 declaration 0x2d94120
    static void Register();
    // XP2 declaration 0x2d941a0
    static GameCore::Unit::Commands::XP2::Upgrade * Create();
    // XP2 declaration 0x2d94210
    Upgrade();
    // XP2 declaration 0x2d94230
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
};

} // namespace GameCore::Unit::Commands::XP2
