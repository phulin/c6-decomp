#pragma once

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::HeroGrantRandomTechBoost
namespace GameCore::Unit::Commands {
class HeroGrantRandomTechBoost : public GameCore::Unit::Commands::HeroBaseHandler {
public:
    // XP2 declaration 0x2d87400
    virtual ~HeroGrantRandomTechBoost();  // virtual slot 0
    // XP2 declaration 0x2d86ce0
    static void Register();
    // XP2 declaration 0x2d86d60
    static GameCore::Unit::Commands::HeroGrantRandomTechBoost * Create();
    // XP2 declaration 0x2d86dd0
    HeroGrantRandomTechBoost();
    // XP2 declaration 0x2d86e20
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);  // virtual slot 3
    // XP2 declaration 0x2d871e0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);  // virtual slot 5
    // XP2 declaration 0x2d873b0
    static GameCore::Unit::Commands::Request MakeRequest();
    // XP2 declaration 0x2d870e0
    static GameCore::Unit::Commands::HeroBaseHandler::TargetResult AnalyzePlotTarget(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance & kPlot);
    static const int UNITCOMMAND_USED_FLAG_HERO_GRANT_RANDOM_TECH = 1976160056;
};
}
#endif // XP2 scaffold
