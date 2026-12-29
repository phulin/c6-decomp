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

class Upgrade : public GameCore::Unit::Commands::BaseHandler {
    using ClassParameters = GameCore::SharedParameters::SingleLocation;
public:
    // XP2 declaration 0x2d917b0
    static void Register();
    // XP2 declaration 0x2d91830
    static GameCore::Unit::Commands::Upgrade * Create();
    // XP2 declaration 0x2d91890
    Upgrade();
    // XP2 declaration 0x2d918b0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d918f0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d91fa0
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2d91870
    static GameCore::UnitCommandTypes GetCommandType();
    // XP2 declaration 0x2d91f10
    static bool MakeRequests(const GameCore::PlotCoord & kLocation, GameCore::Unit::Commands::Request * request);
    // XP2 declaration 0x2d92030
    static GameCore::Unit::Commands::Upgrade::ClassParameters * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    static const GameCore::Unit::Commands::Upgrade::ClassParameters * GetParameters(const GameCore::SharedParameters::InstanceRef);
};

} // namespace GameCore::Unit::Commands

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
namespace GameCore::Unit::Commands {
inline Upgrade::ClassParameters* Upgrade::EditParameters(SharedParameters::InstanceRef pkParameters) {
    return static_cast<ClassParameters*>(pkParameters.get());
}
}
