#pragma once

#include "Localization/String.hpp"

#include "xp2/types.hpp"
#include "GameCore/Unit/Commands/HeroBaseHandler.hpp"

namespace GameCore::Unit::Commands {

class HeroResourceInspire : public GameCore::Unit::Commands::HeroBaseHandler {
public:
    // XP2 declaration 0x2d88ac0
    static void Register();
    // XP2 declaration 0x2d88b40
    static GameCore::Unit::Commands::HeroResourceInspire * Create();
    // XP2 declaration 0x2d88bb0
    static void Construct();
    // XP2 declaration 0x2d88c40
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d88cc0
    static bool PlotHasValidTarget(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance & kPlot, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d88f50
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d892e0
    // DWARF: virtual Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;
    virtual Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2d89370
    static GameCore::Unit::Commands::Request MakeRequest();
    // XP2 declaration 0x2d893c0
    virtual ~HeroResourceInspire();
private:
    int m_iRewardScience;  // 0x24
    int m_iRewardCulture;  // 0x28
};

} // namespace GameCore::Unit::Commands
