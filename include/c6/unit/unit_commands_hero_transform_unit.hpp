#pragma once

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::HeroTransformUnit
namespace GameCore::Unit::Commands {
class HeroTransformUnit : public GameCore::Unit::Commands::HeroBaseHandler {
public:
    // XP2 declaration 0x2d8a8f0
    virtual ~HeroTransformUnit();  // virtual slot 0
    // XP2 declaration 0x2d89da0
    static void Register();
    // XP2 declaration 0x2d89e20
    static GameCore::Unit::Commands::HeroTransformUnit * Create();
private:
    using ClassParameters = GameCore::SharedParameters::SingleLocation;
public:
    // XP2 declaration 0x2d89e90
    HeroTransformUnit();
    // XP2 declaration 0x2d89f30
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);  // virtual slot 3
    // XP2 declaration 0x2d8a3e0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);  // virtual slot 5
    // XP2 declaration 0x2d8a650
    virtual Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;  // virtual slot 8
    // XP2 declaration 0x2d8a690
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;  // virtual slot 7
    // XP2 declaration 0x2d8a720
    static bool MakeRequests(const GameCore::PlotCoord & kLocation, GameCore::Unit::Commands::Request * pRequest);
    // XP2 declaration 0x2d8a8e0
    static GameCore::Unit::Commands::HeroTransformUnit::ClassParameters * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    // XP2 declaration 0x2d8a8d0
    static const GameCore::Unit::Commands::HeroTransformUnit::ClassParameters * GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters);
    // XP2 declaration 0x2d8a220
    bool PlotHasValidTarget(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance & kPlot);
protected:
    int m_iTargetUnitLifespan;  // offset 0x24
    uint m_uiTargetUnitTypeHash;  // offset 0x28
};
}
#endif // XP2 scaffold
