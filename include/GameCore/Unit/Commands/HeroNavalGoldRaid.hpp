#pragma once

#include "Localization/String.hpp"

#include "XP2/Types.hpp"
#include "GameCore/Unit/Commands/HeroBaseHandler.hpp"

namespace GameCore::Unit::Commands {

class HeroNavalGoldRaid : public GameCore::Unit::Commands::HeroBaseHandler {
public:
    static void Register(GameCore::XP2::Unit::Commands::Manager& registry, HeroCommands& state);
    static std::unique_ptr<HeroNavalGoldRaid> Create(HeroCommands& state);
    explicit HeroNavalGoldRaid(HeroCommands& state);
    bool CanStart(const Actor& actor, const Command& command, bool preview, Values* results) override;
    bool PlotHasValidTarget(const Actor& actor, const HeroPlot& plot) const;
    void Start(Actor& actor, const Command& command) override;
    // XP2 declaration 0x2d887d0
    // DWARF: virtual Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;
    virtual Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;
    std::shared_ptr<Simulation::UnitCommands::Parameters> MakeParameters() const override;
    // XP2 declaration 0x2d888d0
    static bool MakeRequests(const GameCore::PlotCoord & kLocation, GameCore::Unit::Commands::Request * pRequest);
    // XP2 declaration 0x2d88a80
    // DWARF: static const GameCore::Unit::Commands::HeroNavalGoldRaid::ClassParameters * GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters);
    static const xp2::Type<"GameCore::Unit::Commands::HeroNavalGoldRaid::ClassParameters"> * GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters);
    // XP2 declaration 0x2d88a90
    // DWARF: static GameCore::Unit::Commands::HeroNavalGoldRaid::ClassParameters * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    static xp2::Type<"GameCore::Unit::Commands::HeroNavalGoldRaid::ClassParameters"> * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    ~HeroNavalGoldRaid() override;
private:
    int m_iBaseRaidGold;  // 0x24
};

} // namespace GameCore::Unit::Commands
