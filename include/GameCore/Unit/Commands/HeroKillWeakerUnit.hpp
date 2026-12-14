#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Unit/Commands/HeroBaseHandler.hpp"

namespace GameCore::Unit::Commands {

class HeroKillWeakerUnit : public GameCore::Unit::Commands::HeroBaseHandler {
public:
    static void Register(GameCore::XP2::Unit::Commands::Manager& registry, HeroCommands& state);
    static std::unique_ptr<HeroKillWeakerUnit> Create(HeroCommands& state);
    explicit HeroKillWeakerUnit(HeroCommands& state);
    bool CanStart(const Actor& actor, const Command& command, bool preview, Values* results) override;
    bool PlotHasValidTarget(const Actor& actor, const HeroPlot& plot) const;
    void Start(Actor& actor, const Command& command) override;
    std::shared_ptr<Simulation::UnitCommands::Parameters> MakeParameters() const override;
    // XP2 declaration 0x2d87d10
    static bool MakeRequests(const GameCore::PlotCoord & kLocation, GameCore::Unit::Commands::Request * pRequest);
    // XP2 declaration 0x2d87ec0
    // DWARF: static const GameCore::Unit::Commands::HeroKillWeakerUnit::ClassParameters * GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters);
    static const xp2::Type<"GameCore::Unit::Commands::HeroKillWeakerUnit::ClassParameters"> * GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters);
    // XP2 declaration 0x2d87ed0
    // DWARF: static GameCore::Unit::Commands::HeroKillWeakerUnit::ClassParameters * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    static xp2::Type<"GameCore::Unit::Commands::HeroKillWeakerUnit::ClassParameters"> * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    ~HeroKillWeakerUnit() override;
private:
    int m_iRange;  // 0x24
};

} // namespace GameCore::Unit::Commands
