#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/Commands/HeroBaseHandler.hpp"

namespace xp2::GameCore::Unit::Commands {

class HeroRestoreUnitMoves : public GameCore::Unit::Commands::HeroBaseHandler {
public:
    // XP2 declaration 0x2d893e0
    static void Register();
    // XP2 declaration 0x2d89460
    static GameCore::Unit::Commands::HeroRestoreUnitMoves * Create();
    // XP2 declaration 0x2d894d0
    HeroRestoreUnitMoves();
    // XP2 declaration 0x2d89560
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d89810
    static bool PlotHasValidTarget(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance & kPlot);
    // XP2 declaration 0x2d89910
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d89b20
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2d89bb0
    static bool MakeRequests(const GameCore::PlotCoord & kLocation, GameCore::Unit::Commands::Request * pRequest);
    // XP2 declaration 0x2d89d60
    // DWARF: static const GameCore::Unit::Commands::HeroRestoreUnitMoves::ClassParameters * GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters);
    static const xp2::Type<"GameCore::Unit::Commands::HeroRestoreUnitMoves::ClassParameters"> * GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters);
    // XP2 declaration 0x2d89d70
    // DWARF: static GameCore::Unit::Commands::HeroRestoreUnitMoves::ClassParameters * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    static xp2::Type<"GameCore::Unit::Commands::HeroRestoreUnitMoves::ClassParameters"> * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    // XP2 declaration 0x2d89d80
    virtual ~HeroRestoreUnitMoves();
private:
    int m_iRange;  // 0x24
};

} // namespace xp2::GameCore::Unit::Commands
