#pragma once

#include "Localization/String.hpp"

#include "xp2/types.hpp"
#include "GameCore/Unit/Commands/HeroBaseHandler.hpp"

namespace GameCore::Unit::Commands {

class HeroAreaDamageHeal : public GameCore::Unit::Commands::HeroBaseHandler {
public:
    // XP2 declaration 0x2d83940
    static void Register();
    // XP2 declaration 0x2d839c0
    static GameCore::Unit::Commands::HeroAreaDamageHeal * Create();
    // XP2 declaration 0x2d83a30
    static void Construct();
    // XP2 declaration 0x2d83ab0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d83bb0
    static bool PlotHasValidTarget(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance & kPlot);
    // XP2 declaration 0x2d83d40
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d840a0
    // DWARF: virtual Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;
    virtual Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2d840e0
    static GameCore::Unit::Commands::Request MakeRequest();
    // XP2 declaration 0x2d84130
    virtual ~HeroAreaDamageHeal();
private:
    int m_iStrength;  // 0x24
};

} // namespace GameCore::Unit::Commands
