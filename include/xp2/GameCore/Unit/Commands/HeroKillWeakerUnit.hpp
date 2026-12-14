#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/Commands/HeroBaseHandler.hpp"

namespace xp2::GameCore::Unit::Commands {

class HeroKillWeakerUnit : public GameCore::Unit::Commands::HeroBaseHandler {
public:
    // XP2 declaration 0x2d87420
    static void Register();
    // XP2 declaration 0x2d874a0
    static GameCore::Unit::Commands::HeroKillWeakerUnit * Create();
    // XP2 declaration 0x2d87510
    HeroKillWeakerUnit();
    // XP2 declaration 0x2d875a0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d87850
    static bool PlotHasValidTarget(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance & kPlot);
    // XP2 declaration 0x2d879e0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d87c80
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2d87d10
    static bool MakeRequests(const GameCore::PlotCoord & kLocation, GameCore::Unit::Commands::Request * pRequest);
    // XP2 declaration 0x2d87ec0
    // DWARF: static const GameCore::Unit::Commands::HeroKillWeakerUnit::ClassParameters * GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters);
    static const xp2::Type<"GameCore::Unit::Commands::HeroKillWeakerUnit::ClassParameters"> * GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters);
    // XP2 declaration 0x2d87ed0
    // DWARF: static GameCore::Unit::Commands::HeroKillWeakerUnit::ClassParameters * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    static xp2::Type<"GameCore::Unit::Commands::HeroKillWeakerUnit::ClassParameters"> * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    // XP2 declaration 0x2d87ee0
    virtual ~HeroKillWeakerUnit();
private:
    int m_iRange;  // 0x24
};

} // namespace xp2::GameCore::Unit::Commands
