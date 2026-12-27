#pragma once

#include "Libraries.hpp"

namespace GameCore::Unit::Commands { struct Command; }
namespace GameCore::Unit::Commands { struct Request; }
namespace GameCore::Unit { class Instance; }

#include "GameCore/Unit/Commands/BaseHandler.hpp"
#include "GameCore/Unit/Commands/ResultsType.hpp"
#include "GameCore/UnitCommandTypes.hpp"

namespace GameCore::Unit::Commands {

class ExitFormation : public GameCore::Unit::Commands::BaseHandler {
public:
    // XP2 declaration 0x2d83160
    static void Register();
    // XP2 declaration 0x2d831e0
    static GameCore::Unit::Commands::ExitFormation * Create();
    // XP2 declaration 0x2d83240
    ExitFormation();
    // XP2 declaration 0x2d83260
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d83290
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d83220
    static GameCore::UnitCommandTypes GetCommandType();
    // XP2 declaration 0x2d83320
    static bool MakeRequests(GameCore::Unit::Commands::Request * request);
};

} // namespace GameCore::Unit::Commands
