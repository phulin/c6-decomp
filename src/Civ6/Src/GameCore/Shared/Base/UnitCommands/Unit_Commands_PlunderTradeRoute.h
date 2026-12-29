#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit::Commands { struct Command; }
namespace GameCore::Unit::Commands { struct Request; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"

namespace GameCore::Unit::Commands {

class PlunderTradeRoute : public GameCore::Unit::Commands::BaseHandler {
public:
    // XP2 declaration 0x2d8e360
    static void Register();
    // XP2 declaration 0x2d8e3e0
    static GameCore::Unit::Commands::PlunderTradeRoute * Create();
    // XP2 declaration 0x2d8e420
    PlunderTradeRoute();
    // XP2 declaration 0x2d8e440
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d8e780
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d8e9a0
    static GameCore::Unit::Commands::Request MakeRequest();
};

} // namespace GameCore::Unit::Commands
