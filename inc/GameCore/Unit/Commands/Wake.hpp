#pragma once

#include "Libraries.hpp"

namespace GameCore::Unit::Commands { struct Command; }
namespace GameCore::Unit { class Instance; }

#include "GameCore/Unit/Commands/BaseHandler.hpp"
#include "GameCore/Unit/Commands/ResultsType.hpp"

namespace GameCore::Unit::Commands {

class Wake : public GameCore::Unit::Commands::BaseHandler {
public:
    // XP2 declaration 0x2d92060
    static void Register();
    // XP2 declaration 0x2d920e0
    static GameCore::Unit::Commands::Wake * Create();
    // XP2 declaration 0x2d92120
    Wake();
    // XP2 declaration 0x2d92140
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d92190
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
};

} // namespace GameCore::Unit::Commands
