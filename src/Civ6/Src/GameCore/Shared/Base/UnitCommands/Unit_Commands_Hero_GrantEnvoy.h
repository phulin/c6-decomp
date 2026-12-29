#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Unit::Commands { struct Command; }
namespace GameCore::Unit::Commands { struct Request; }
namespace GameCore::Unit { class Instance; }
namespace Localization { class String; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"

namespace GameCore::Unit::Commands {

class HeroGrantEnvoy : public GameCore::Unit::Commands::HeroBaseHandler {
public:
    static const int UNITCOMMAND_USED_FLAG_HERO_GRANT_ENVOY = 1661555064;
protected:
    int m_iSuzerainFaith;
public:
    // XP2 declaration 0x2d86560
    static void Register();
    // XP2 declaration 0x2d865e0
    static GameCore::Unit::Commands::HeroGrantEnvoy * Create();
    // XP2 declaration 0x2d86650
    HeroGrantEnvoy();
    // XP2 declaration 0x2d866d0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d86970
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d86c00
    virtual Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2d86c70
    static GameCore::Unit::Commands::Request MakeRequest();
    // XP2 declaration 0x2d868c0
    static GameCore::Unit::Commands::HeroBaseHandler::TargetResult AnalyzePlotTarget(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance & kPlot);
};

} // namespace GameCore::Unit::Commands
