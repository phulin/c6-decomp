#pragma once

#include "Libraries.hpp"

namespace GameCore::Unit::Commands { struct Command; }
namespace GameCore::Unit::Commands { struct Request; }
namespace GameCore::Unit { class Instance; }
namespace Localization { class String; }

#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Unit/Commands/BaseHandler.hpp"
#include "GameCore/Unit/Commands/ResultsType.hpp"

namespace GameCore::Unit::Commands {

class RaidClan : public GameCore::Unit::Commands::BaseHandler {
    GameCore::ImprovementTypes m_eBarbCampImprovement;
public:
    // XP2 declaration 0x2d90480
    static void Register();
    // XP2 declaration 0x2d90500
    static GameCore::Unit::Commands::RaidClan * Create();
    // XP2 declaration 0x2d90570
    RaidClan();
    // XP2 declaration 0x2d905d0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d90890
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d90b00
    virtual Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2d90c40
    static GameCore::Unit::Commands::Request MakeRequest();
};

} // namespace GameCore::Unit::Commands
