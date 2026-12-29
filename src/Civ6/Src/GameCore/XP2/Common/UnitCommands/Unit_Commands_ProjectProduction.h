#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit::Commands { struct Command; }
namespace GameCore::Unit::Commands { struct Request; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"

namespace GameCore::Unit::Commands {

class ProjectProduction : public GameCore::Unit::Commands::BaseHandler {
public:
    // XP2 declaration 0x2d8f420
    static void Register();
    // XP2 declaration 0x2d8f4a0
    static GameCore::Unit::Commands::ProjectProduction * Create();
    // XP2 declaration 0x2d8f4e0
    ProjectProduction();
    // XP2 declaration 0x2d8f500
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d8f660
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d8f880
    static GameCore::Unit::Commands::Request MakeRequest();
};

} // namespace GameCore::Unit::Commands
