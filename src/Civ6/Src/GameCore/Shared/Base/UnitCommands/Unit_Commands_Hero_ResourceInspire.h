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

class HeroResourceInspire : public GameCore::Unit::Commands::HeroBaseHandler {
protected:
    int m_iRewardScience;
    int m_iRewardCulture;
public:
    // XP2 declaration 0x2d88ac0
    static void Register();
    // XP2 declaration 0x2d88b40
    static GameCore::Unit::Commands::HeroResourceInspire * Create();
    // XP2 declaration 0x2d88bb0
    HeroResourceInspire();
    // XP2 declaration 0x2d88c40
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d88f50
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d892e0
    virtual Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2d89370
    static GameCore::Unit::Commands::Request MakeRequest();
    // XP2 declaration 0x2d88cc0
    static bool PlotHasValidTarget(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance & kPlot, GameCore::Unit::Commands::ResultsType * pkResults);
};

} // namespace GameCore::Unit::Commands
