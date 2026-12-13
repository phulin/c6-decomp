#pragma once

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::HeroRestoreUnitMoves
namespace GameCore::Unit::Commands {
class HeroRestoreUnitMoves : public GameCore::Unit::Commands::HeroBaseHandler {
public:
    // XP2 declaration 0x2d89d80
    virtual ~HeroRestoreUnitMoves();  // virtual slot 0
    // XP2 declaration 0x2d893e0
    static void Register();
    // XP2 declaration 0x2d89460
    static GameCore::Unit::Commands::HeroRestoreUnitMoves * Create();
private:
    using ClassParameters = GameCore::SharedParameters::SingleLocation;
public:
    // XP2 declaration 0x2d894d0
    HeroRestoreUnitMoves();
    // XP2 declaration 0x2d89560
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);  // virtual slot 3
    // XP2 declaration 0x2d89910
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);  // virtual slot 5
    // XP2 declaration 0x2d89b20
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;  // virtual slot 7
    // XP2 declaration 0x2d89bb0
    static bool MakeRequests(const GameCore::PlotCoord & kLocation, GameCore::Unit::Commands::Request * pRequest);
    // XP2 declaration 0x2d89d70
    static GameCore::Unit::Commands::HeroRestoreUnitMoves::ClassParameters * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    // XP2 declaration 0x2d89d60
    static const GameCore::Unit::Commands::HeroRestoreUnitMoves::ClassParameters * GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters);
    // XP2 declaration 0x2d89810
    static bool PlotHasValidTarget(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance & kPlot);
private:
    int m_iRange;  // offset 0x24
};
}
#endif // XP2 scaffold
