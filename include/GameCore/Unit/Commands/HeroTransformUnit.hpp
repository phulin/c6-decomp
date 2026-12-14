#pragma once

#include "Localization/String.hpp"

#include "XP2/Types.hpp"
#include "GameCore/Unit/Commands/HeroBaseHandler.hpp"

namespace GameCore::Unit::Commands {

class HeroTransformUnit : public GameCore::Unit::Commands::HeroBaseHandler {
public:
    static void Register(GameCore::XP2::Unit::Commands::Manager& registry, HeroCommands& state);
    static std::unique_ptr<HeroTransformUnit> Create(HeroCommands& state);
    explicit HeroTransformUnit(HeroCommands& state);
    bool CanStart(const Actor& actor, const Command& command, bool preview, Values* results) override;
    bool PlotHasValidTarget(const Actor& actor, const HeroPlot& plot) const;
    void Start(Actor& actor, const Command& command) override;
    // XP2 declaration 0x2d8a650
    // DWARF: virtual Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;
    virtual Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;
    std::shared_ptr<Simulation::UnitCommands::Parameters> MakeParameters() const override;
    // XP2 declaration 0x2d8a720
    static bool MakeRequests(const GameCore::PlotCoord & kLocation, GameCore::Unit::Commands::Request * pRequest);
    // XP2 declaration 0x2d8a8d0
    // DWARF: static const GameCore::Unit::Commands::HeroTransformUnit::ClassParameters * GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters);
    static const xp2::Type<"GameCore::Unit::Commands::HeroTransformUnit::ClassParameters"> * GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters);
    // XP2 declaration 0x2d8a8e0
    // DWARF: static GameCore::Unit::Commands::HeroTransformUnit::ClassParameters * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    static xp2::Type<"GameCore::Unit::Commands::HeroTransformUnit::ClassParameters"> * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    ~HeroTransformUnit() override;
private:
    int m_iTargetUnitLifespan;  // 0x24
    unsigned int m_uiTargetUnitTypeHash;  // 0x28
};

} // namespace GameCore::Unit::Commands
