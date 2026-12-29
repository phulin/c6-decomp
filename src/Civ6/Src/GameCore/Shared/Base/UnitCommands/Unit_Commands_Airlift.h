#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore { struct PlotCoord; }
namespace GameCore::SharedParameters { struct SingleLocation; }
namespace GameCore::Unit::Commands { struct Command; }
namespace GameCore::Unit::Commands { struct Request; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Commands {

class Airlift : public GameCore::Unit::Commands::BaseHandler {
    using ClassParameters = GameCore::SharedParameters::SingleLocation;
public:
    // XP2 declaration 0x2d7d290
    static void Register();
    // XP2 declaration 0x2d7d310
    static GameCore::Unit::Commands::Airlift * Create();
    // XP2 declaration 0x2d7d370
    Airlift();
    // XP2 declaration 0x2d7d390
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d7dbc0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d7dea0
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2d7d350
    static GameCore::UnitCommandTypes GetCommandType();
    // XP2 declaration 0x2d7de10
    static bool MakeRequests(const GameCore::PlotCoord & kLocation, GameCore::Unit::Commands::Request * request);
    // XP2 declaration 0x2d7e570
    static GameCore::Unit::Commands::Airlift::ClassParameters * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    // XP2 declaration 0x2d7e4c0
    static const GameCore::Unit::Commands::Airlift::ClassParameters * GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters);
private:
    // XP2 declaration 0x2d7dac0
    bool IsValidAirliftLocation(const GameCore::Unit::Instance * pkUnit, const GameCore::PlotCoord kLocation, GameCore::BuildingTypes eRequiredBuilding);
};

} // namespace GameCore::Unit::Commands
