#pragma once

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::HeroResourceInspire
namespace GameCore::Unit::Commands {
class HeroResourceInspire : public GameCore::Unit::Commands::HeroBaseHandler {
public:
    // XP2 declaration 0x2d893c0
    virtual ~HeroResourceInspire();  // virtual slot 0
    // XP2 declaration 0x2d88ac0
    static void Register();
    // XP2 declaration 0x2d88b40
    static GameCore::Unit::Commands::HeroResourceInspire * Create();
    // XP2 declaration 0x2d88bb0
    HeroResourceInspire();
    // XP2 declaration 0x2d88c40
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);  // virtual slot 3
    // XP2 declaration 0x2d88f50
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);  // virtual slot 5
    // XP2 declaration 0x2d892e0
    virtual Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;  // virtual slot 8
    // XP2 declaration 0x2d89370
    static GameCore::Unit::Commands::Request MakeRequest();
    // XP2 declaration 0x2d88cc0
    static bool PlotHasValidTarget(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance & kPlot, GameCore::Unit::Commands::ResultsType * pkResults);
protected:
    int m_iRewardScience;  // offset 0x24
    int m_iRewardCulture;  // offset 0x28
};
}
#endif // XP2 scaffold
