#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Resource; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Unit::Commands { struct Command; }
namespace GameCore::Unit::Commands { struct Request; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"

namespace GameCore::Unit::Commands {

class HeroCreateRandomResource : public GameCore::Unit::Commands::HeroBaseHandler {
public:
    // XP2 declaration 0x2d84b60
    static void Register();
    // XP2 declaration 0x2d84be0
    static GameCore::Unit::Commands::HeroCreateRandomResource * Create();
    // XP2 declaration 0x2d84c50
    HeroCreateRandomResource();
    // XP2 declaration 0x2d84ca0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d84f80
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d85240
    static GameCore::Unit::Commands::Request MakeRequest();
    // XP2 declaration 0x2d84f00
    static bool ResourceIsValidAtTarget(const GameCore::Definition::Resource * pkResourceInfo, const GameCore::Map::Plot::Instance * pkPlot);
};

} // namespace GameCore::Unit::Commands
