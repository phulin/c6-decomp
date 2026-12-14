#pragma once

#include "Localization/String.hpp"

#include "xp2/types.hpp"
#include "GameCore/Unit/Commands/HeroBaseHandler.hpp"

namespace GameCore::Unit::Commands {

class HeroNavalGoldRaid : public GameCore::Unit::Commands::HeroBaseHandler {
public:
    // XP2 declaration 0x2d87f00
    static void Register();
    // XP2 declaration 0x2d87f80
    static GameCore::Unit::Commands::HeroNavalGoldRaid * Create();
    // XP2 declaration 0x2d87ff0
    static void Construct();
    // XP2 declaration 0x2d88070
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d88310
    static bool PlotHasValidTarget(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance & kPlot);
    // XP2 declaration 0x2d88480
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d887d0
    // DWARF: virtual Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;
    virtual Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2d88840
    virtual std::shared_ptr<c6::unit_commands::Parameters> MakeParameters() const;
    // XP2 declaration 0x2d888d0
    static bool MakeRequests(const GameCore::PlotCoord & kLocation, GameCore::Unit::Commands::Request * pRequest);
    // XP2 declaration 0x2d88a80
    // DWARF: static const GameCore::Unit::Commands::HeroNavalGoldRaid::ClassParameters * GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters);
    static const xp2::Type<"GameCore::Unit::Commands::HeroNavalGoldRaid::ClassParameters"> * GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters);
    // XP2 declaration 0x2d88a90
    // DWARF: static GameCore::Unit::Commands::HeroNavalGoldRaid::ClassParameters * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    static xp2::Type<"GameCore::Unit::Commands::HeroNavalGoldRaid::ClassParameters"> * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    // XP2 declaration 0x2d88aa0
    virtual ~HeroNavalGoldRaid();
private:
    int m_iBaseRaidGold;  // 0x24
};

} // namespace GameCore::Unit::Commands
