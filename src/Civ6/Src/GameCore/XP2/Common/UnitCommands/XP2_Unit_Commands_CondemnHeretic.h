#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit::Commands { struct Command; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_CondemnHeretic.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"

namespace GameCore::Unit::Commands::XP2 {

class CondemnHeretic : public GameCore::Unit::Commands::CondemnHeretic {
public:
    // XP2 declaration 0x2d92770
    static void Register();
    // XP2 declaration 0x2d927f0
    static GameCore::Unit::Commands::XP2::CondemnHeretic * Create();
    // XP2 declaration 0x2d92860
    CondemnHeretic();
    // XP2 declaration 0x2d92880
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d92c70
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
};

} // namespace GameCore::Unit::Commands::XP2
