#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore { struct PlotCoord; }
namespace GameCore::SharedParameters { struct SingleLocation; }
namespace GameCore::Unit::Commands { struct Command; }
namespace GameCore::Unit::Commands { struct Request; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Commands {

class SpreadDissent : public GameCore::Unit::Commands::BaseHandler {
    using ClassParameters = GameCore::SharedParameters::SingleLocation;
public:
    // XP2 declaration 0x2d90cb0
    static void Register();
    // XP2 declaration 0x2d90d30
    static GameCore::Unit::Commands::SpreadDissent * Create();
    // XP2 declaration 0x2d90d90
    SpreadDissent();
    // XP2 declaration 0x2d90db0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d90f60
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d91300
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2d90d70
    static GameCore::UnitCommandTypes GetCommandType();
    // XP2 declaration 0x2d91270
    static bool MakeRequests(const GameCore::PlotCoord & kLocation, GameCore::Unit::Commands::Request * request);
    // XP2 declaration 0x2d914d0
    static GameCore::Unit::Commands::SpreadDissent::ClassParameters * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    static const GameCore::Unit::Commands::SpreadDissent::ClassParameters * GetParameters(const GameCore::SharedParameters::InstanceRef);
};

} // namespace GameCore::Unit::Commands

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
namespace GameCore::Unit::Commands {
inline SpreadDissent::ClassParameters* SpreadDissent::EditParameters(SharedParameters::InstanceRef pkParameters) {
    return static_cast<ClassParameters*>(pkParameters.get());
}
}
