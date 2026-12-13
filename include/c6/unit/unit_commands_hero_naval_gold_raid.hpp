#pragma once

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::HeroNavalGoldRaid
namespace GameCore::Unit::Commands {
class HeroNavalGoldRaid : public GameCore::Unit::Commands::HeroBaseHandler {
public:
    // XP2 declaration 0x2d88aa0
    virtual ~HeroNavalGoldRaid();  // virtual slot 0
    // XP2 declaration 0x2d87f00
    static void Register();
    // XP2 declaration 0x2d87f80
    static GameCore::Unit::Commands::HeroNavalGoldRaid * Create();
private:
    using ClassParameters = GameCore::SharedParameters::SingleLocation;
public:
    // XP2 declaration 0x2d87ff0
    HeroNavalGoldRaid();
    // XP2 declaration 0x2d88070
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);  // virtual slot 3
    // XP2 declaration 0x2d88480
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);  // virtual slot 5
    // XP2 declaration 0x2d887d0
    virtual Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;  // virtual slot 8
    // XP2 declaration 0x2d88840
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;  // virtual slot 7
    // XP2 declaration 0x2d888d0
    static bool MakeRequests(const GameCore::PlotCoord & kLocation, GameCore::Unit::Commands::Request * pRequest);
    // XP2 declaration 0x2d88a90
    static GameCore::Unit::Commands::HeroNavalGoldRaid::ClassParameters * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    // XP2 declaration 0x2d88a80
    static const GameCore::Unit::Commands::HeroNavalGoldRaid::ClassParameters * GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters);
    // XP2 declaration 0x2d88310
    static bool PlotHasValidTarget(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance & kPlot);
protected:
    int m_iBaseRaidGold;  // offset 0x24
};
}
#endif // XP2 scaffold
