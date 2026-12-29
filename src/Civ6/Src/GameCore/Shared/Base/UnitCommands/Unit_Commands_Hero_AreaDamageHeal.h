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

class HeroAreaDamageHeal : public GameCore::Unit::Commands::HeroBaseHandler {
protected:
    int m_iStrength;
public:
    // XP2 declaration 0x2d83940
    static void Register();
    // XP2 declaration 0x2d839c0
    static GameCore::Unit::Commands::HeroAreaDamageHeal * Create();
    // XP2 declaration 0x2d83a30
    HeroAreaDamageHeal();
    // XP2 declaration 0x2d83ab0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d83d40
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d840a0
    virtual Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2d840e0
    static GameCore::Unit::Commands::Request MakeRequest();
    // XP2 declaration 0x2d83bb0
    static bool PlotHasValidTarget(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance & kPlot);
};

} // namespace GameCore::Unit::Commands
