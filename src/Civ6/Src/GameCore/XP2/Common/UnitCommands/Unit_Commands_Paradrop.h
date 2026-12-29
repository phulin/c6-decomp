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

class Paradrop : public GameCore::Unit::Commands::BaseHandler {
    using ClassParameters = GameCore::SharedParameters::SingleLocation;
public:
    // XP2 declaration 0x2d8cff0
    static void Register();
    // XP2 declaration 0x2d8d070
    static GameCore::Unit::Commands::Paradrop * Create();
    // XP2 declaration 0x2d8d0d0
    Paradrop();
    // XP2 declaration 0x2d8d0f0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d8d6d0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d8d9f0
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2d8d0b0
    static GameCore::UnitCommandTypes GetCommandType();
    // XP2 declaration 0x2d8d960
    static bool MakeRequests(const GameCore::PlotCoord & kLocation, GameCore::Unit::Commands::Request * request);
    // XP2 declaration 0x2d8de60
    static GameCore::Unit::Commands::Paradrop::ClassParameters * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    // XP2 declaration 0x2d8de30
    static const GameCore::Unit::Commands::Paradrop::ClassParameters * GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters);
private:
    // XP2 declaration 0x2d8d620
    bool IsDepartingFromAirfield(const GameCore::Unit::Instance * pkUnit, const GameCore::PlotCoord kLocation);
};

} // namespace GameCore::Unit::Commands

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

namespace GameCore::Unit::Commands {
inline Paradrop::ClassParameters* Paradrop::EditParameters(SharedParameters::InstanceRef pkParameters) {
    return static_cast<ClassParameters*>(pkParameters.get());
}
}
namespace GameCore::Unit::Commands {
inline const Paradrop::ClassParameters* Paradrop::GetParameters(const SharedParameters::InstanceRef pkParameters) {
    return static_cast<const ClassParameters*>(pkParameters.get());
}
}
