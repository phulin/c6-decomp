#pragma once

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::HeroAreaDamageHeal
namespace GameCore::Unit::Commands {
class HeroAreaDamageHeal : public GameCore::Unit::Commands::HeroBaseHandler {
public:
    // XP2 declaration 0x2d84130
    virtual ~HeroAreaDamageHeal();  // virtual slot 0
    // XP2 declaration 0x2d83940
    static void Register();
    // XP2 declaration 0x2d839c0
    static GameCore::Unit::Commands::HeroAreaDamageHeal * Create();
    // XP2 declaration 0x2d83a30
    HeroAreaDamageHeal();
    // XP2 declaration 0x2d83ab0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);  // virtual slot 3
    // XP2 declaration 0x2d83d40
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);  // virtual slot 5
    // XP2 declaration 0x2d840a0
    virtual Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;  // virtual slot 8
    // XP2 declaration 0x2d840e0
    static GameCore::Unit::Commands::Request MakeRequest();
    // XP2 declaration 0x2d83bb0
    static bool PlotHasValidTarget(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance & kPlot);
protected:
    int m_iStrength;  // offset 0x24
};
}
#endif // XP2 scaffold
