#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit::Commands { struct Command; }
namespace GameCore::Unit::Commands { struct Request; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"

namespace GameCore::Unit::Commands {

class HeroForceLevyMilitary : public GameCore::Unit::Commands::HeroBaseHandler {
public:
    // XP2 declaration 0x2d85e90
    static void Register();
    // XP2 declaration 0x2d85f10
    static GameCore::Unit::Commands::HeroForceLevyMilitary * Create();
    // XP2 declaration 0x2d85f80
    HeroForceLevyMilitary();
    // XP2 declaration 0x2d85fd0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d86390
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d864f0
    static GameCore::Unit::Commands::Request MakeRequest();
protected:
    // XP2 declaration 0x2d861b0
    bool CanLevyPlayerMilitary(GameCore::PlayerTypes eMyPlayer, GameCore::PlayerTypes eSubjectPlayer, GameCore::Unit::Commands::ResultsType * pkResults) const;
};

} // namespace GameCore::Unit::Commands
