#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::SharedParameters { struct SingleLocation; }
namespace GameCore::Unit::Commands { struct Command; }
namespace GameCore::Unit::Commands { struct Request; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"

namespace GameCore::Unit::Commands {

class PriorityTarget : public GameCore::Unit::Commands::BaseHandler {
    using ClassParameters = GameCore::SharedParameters::SingleLocation;
public:
    // XP2 declaration 0x2d8ea10
    static void Register();
    // XP2 declaration 0x2d8ea90
    static GameCore::Unit::Commands::PriorityTarget * Create();
    // XP2 declaration 0x2d8ead0
    PriorityTarget();
    // XP2 declaration 0x2d8eaf0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d8efd0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d8f120
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2d8f0d0
    static GameCore::Unit::Commands::Request MakeRequest();
    static GameCore::Unit::Commands::PriorityTarget::ClassParameters * EditParameters(GameCore::SharedParameters::InstanceRef);
    // XP2 declaration 0x2d8f3d0
    static const GameCore::Unit::Commands::PriorityTarget::ClassParameters * GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters);
};

} // namespace GameCore::Unit::Commands

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

namespace GameCore::Unit::Commands {
inline const PriorityTarget::ClassParameters* PriorityTarget::GetParameters(const SharedParameters::InstanceRef pkParameters) {
    return static_cast<const ClassParameters*>(pkParameters.get());
}
}
