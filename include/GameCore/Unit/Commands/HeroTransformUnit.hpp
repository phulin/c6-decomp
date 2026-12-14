#pragma once

#include "Localization/String.hpp"

#include "xp2/types.hpp"
#include "GameCore/Unit/Commands/HeroBaseHandler.hpp"

namespace GameCore::Unit::Commands {

class HeroTransformUnit : public GameCore::Unit::Commands::HeroBaseHandler {
public:
    // XP2 declaration 0x2d89da0
    static void Register();
    // XP2 declaration 0x2d89e20
    static GameCore::Unit::Commands::HeroTransformUnit * Create();
    // XP2 declaration 0x2d89e90
    static void Construct();
    // XP2 declaration 0x2d89f30
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d8a220
    bool PlotHasValidTarget(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance & kPlot);
    // XP2 declaration 0x2d8a3e0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d8a650
    // DWARF: virtual Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;
    virtual Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2d8a690
    virtual std::shared_ptr<c6::unit_commands::Parameters> MakeParameters() const;
    // XP2 declaration 0x2d8a720
    static bool MakeRequests(const GameCore::PlotCoord & kLocation, GameCore::Unit::Commands::Request * pRequest);
    // XP2 declaration 0x2d8a8d0
    // DWARF: static const GameCore::Unit::Commands::HeroTransformUnit::ClassParameters * GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters);
    static const xp2::Type<"GameCore::Unit::Commands::HeroTransformUnit::ClassParameters"> * GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters);
    // XP2 declaration 0x2d8a8e0
    // DWARF: static GameCore::Unit::Commands::HeroTransformUnit::ClassParameters * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    static xp2::Type<"GameCore::Unit::Commands::HeroTransformUnit::ClassParameters"> * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    // XP2 declaration 0x2d8a8f0
    virtual ~HeroTransformUnit();
private:
    int m_iTargetUnitLifespan;  // 0x24
    unsigned int m_uiTargetUnitTypeHash;  // 0x28
};

} // namespace GameCore::Unit::Commands
