#pragma once

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::HeroGrantEnvoy
namespace GameCore::Unit::Commands {
class HeroGrantEnvoy : public GameCore::Unit::Commands::HeroBaseHandler {
public:
    // XP2 declaration 0x2d86cc0
    virtual ~HeroGrantEnvoy();  // virtual slot 0
    // XP2 declaration 0x2d86560
    static void Register();
    // XP2 declaration 0x2d865e0
    static GameCore::Unit::Commands::HeroGrantEnvoy * Create();
    // XP2 declaration 0x2d86650
    HeroGrantEnvoy();
    // XP2 declaration 0x2d866d0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);  // virtual slot 3
    // XP2 declaration 0x2d86970
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);  // virtual slot 5
    // XP2 declaration 0x2d86c00
    virtual Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;  // virtual slot 8
    // XP2 declaration 0x2d86c70
    static GameCore::Unit::Commands::Request MakeRequest();
    // XP2 declaration 0x2d868c0
    static GameCore::Unit::Commands::HeroBaseHandler::TargetResult AnalyzePlotTarget(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance & kPlot);
    static const int UNITCOMMAND_USED_FLAG_HERO_GRANT_ENVOY = 1661555064;
protected:
    int m_iSuzerainFaith;  // offset 0x24
};
}
#endif // XP2 scaffold
