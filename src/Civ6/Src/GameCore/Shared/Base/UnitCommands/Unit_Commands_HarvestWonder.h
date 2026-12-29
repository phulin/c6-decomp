#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit::Commands { struct Command; }
namespace GameCore::Unit::Commands { struct Request; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"

namespace GameCore::Unit::Commands {

class HarvestWonder : public GameCore::Unit::Commands::BaseHandler {
public:
    // XP2 declaration 0x2d83530
    static void Register();
    // XP2 declaration 0x2d835b0
    static GameCore::Unit::Commands::HarvestWonder * Create();
    // XP2 declaration 0x2d835f0
    HarvestWonder();
    // XP2 declaration 0x2d83610
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d83620
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d838d0
    static GameCore::Unit::Commands::Request MakeRequest();
};

} // namespace GameCore::Unit::Commands
