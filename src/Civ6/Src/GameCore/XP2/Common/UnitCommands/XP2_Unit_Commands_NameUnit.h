#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit::Commands { struct Command; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_NameUnit.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"

namespace GameCore::Unit::Commands::XP2 {

class NameUnit : public GameCore::Unit::Commands::NameUnit {
public:
    // XP2 declaration 0x2d93770
    static void Register();
    // XP2 declaration 0x2d937f0
    static GameCore::Unit::Commands::XP2::NameUnit * Create();
    // XP2 declaration 0x2d93860
    NameUnit();
    // XP2 declaration 0x2d93880
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
};

} // namespace GameCore::Unit::Commands::XP2
