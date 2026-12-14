#pragma once

#include "Localization/String.hpp"

#include "xp2/types.hpp"
#include "GameCore/Unit/Commands/HeroBaseHandler.hpp"

namespace GameCore::Unit::Commands {

class HeroGrantEnvoy : public GameCore::Unit::Commands::HeroBaseHandler {
public:
    // XP2 declaration 0x2d86560
    static void Register();
    // XP2 declaration 0x2d865e0
    static GameCore::Unit::Commands::HeroGrantEnvoy * Create();
    // XP2 declaration 0x2d86650
    static void Construct();
    // XP2 declaration 0x2d866d0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d868c0
    // DWARF: static GameCore::Unit::Commands::HeroBaseHandler::TargetResult AnalyzePlotTarget(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance & kPlot);
    static xp2::Type<"GameCore::Unit::Commands::HeroBaseHandler::TargetResult"> AnalyzePlotTarget(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance & kPlot);
    // XP2 declaration 0x2d86970
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d86c00
    // DWARF: virtual Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;
    virtual Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2d86c70
    static GameCore::Unit::Commands::Request MakeRequest();
    // XP2 declaration 0x2d86cc0
    virtual ~HeroGrantEnvoy();
private:
    static const int UNITCOMMAND_USED_FLAG_HERO_GRANT_ENVOY = 1661555064;
    int m_iSuzerainFaith;  // 0x24
};

} // namespace GameCore::Unit::Commands
