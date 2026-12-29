#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit::Commands { struct Command; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_PlunderTradeRoute.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"

namespace GameCore::Unit::Commands::XP2 {

class PlunderTradeRoute : public GameCore::Unit::Commands::PlunderTradeRoute {
public:
    // XP2 declaration 0x2d939b0
    static void Register();
    // XP2 declaration 0x2d93a30
    static GameCore::Unit::Commands::XP2::PlunderTradeRoute * Create();
    // XP2 declaration 0x2d93aa0
    PlunderTradeRoute();
    // XP2 declaration 0x2d93ac0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d93e40
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
};

} // namespace GameCore::Unit::Commands::XP2
