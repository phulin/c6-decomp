#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Unit::Commands { struct Command; }
namespace GameCore::Unit::Commands { struct Request; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"

namespace GameCore::Unit::Commands {

class HeroGrantRandomTechBoost : public GameCore::Unit::Commands::HeroBaseHandler {
public:
    static const int UNITCOMMAND_USED_FLAG_HERO_GRANT_RANDOM_TECH = 1976160056;
    // XP2 declaration 0x2d86ce0
    static void Register();
    // XP2 declaration 0x2d86d60
    static GameCore::Unit::Commands::HeroGrantRandomTechBoost * Create();
    // XP2 declaration 0x2d86dd0
    HeroGrantRandomTechBoost();
    // XP2 declaration 0x2d86e20
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d871e0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d873b0
    static GameCore::Unit::Commands::Request MakeRequest();
    // XP2 declaration 0x2d870e0
    static GameCore::Unit::Commands::HeroBaseHandler::TargetResult AnalyzePlotTarget(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance & kPlot);
};

} // namespace GameCore::Unit::Commands
