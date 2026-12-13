#pragma once

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::HeroKillWeakerUnit
namespace GameCore::Unit::Commands {
class HeroKillWeakerUnit : public GameCore::Unit::Commands::HeroBaseHandler {
public:
    // XP2 declaration 0x2d87ee0
    virtual ~HeroKillWeakerUnit();  // virtual slot 0
    // XP2 declaration 0x2d87420
    static void Register();
    // XP2 declaration 0x2d874a0
    static GameCore::Unit::Commands::HeroKillWeakerUnit * Create();
private:
    using ClassParameters = GameCore::SharedParameters::SingleLocation;
public:
    // XP2 declaration 0x2d87510
    HeroKillWeakerUnit();
    // XP2 declaration 0x2d875a0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);  // virtual slot 3
    // XP2 declaration 0x2d879e0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);  // virtual slot 5
    // XP2 declaration 0x2d87c80
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;  // virtual slot 7
    // XP2 declaration 0x2d87d10
    static bool MakeRequests(const GameCore::PlotCoord & kLocation, GameCore::Unit::Commands::Request * pRequest);
    // XP2 declaration 0x2d87ed0
    static GameCore::Unit::Commands::HeroKillWeakerUnit::ClassParameters * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    // XP2 declaration 0x2d87ec0
    static const GameCore::Unit::Commands::HeroKillWeakerUnit::ClassParameters * GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters);
    // XP2 declaration 0x2d87850
    static bool PlotHasValidTarget(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance & kPlot);
private:
    int m_iRange;  // offset 0x24
};
}
#endif // XP2 scaffold
