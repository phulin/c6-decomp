#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Unit/Commands/HeroBaseHandler.hpp"

namespace GameCore::Unit::Commands {

class HeroRestoreUnitMoves : public GameCore::Unit::Commands::HeroBaseHandler {
public:
    static void Register(GameCore::XP2::Unit::Commands::Manager& registry, HeroCommands& state);
    static std::unique_ptr<HeroRestoreUnitMoves> Create(HeroCommands& state);
    explicit HeroRestoreUnitMoves(HeroCommands& state);
    bool CanStart(const Actor& actor, const Command& command, bool preview, Values* results) override;
    bool PlotHasValidTarget(const Actor& actor, const HeroPlot& plot) const;
    void Start(Actor& actor, const Command& command) override;
    std::shared_ptr<Simulation::UnitCommands::Parameters> MakeParameters() const override;
    // XP2 declaration 0x2d89bb0
    static bool MakeRequests(const GameCore::PlotCoord & kLocation, GameCore::Unit::Commands::Request * pRequest);
    // XP2 declaration 0x2d89d60
    // DWARF: static const GameCore::Unit::Commands::HeroRestoreUnitMoves::ClassParameters * GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters);
    static const xp2::Type<"GameCore::Unit::Commands::HeroRestoreUnitMoves::ClassParameters"> * GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters);
    // XP2 declaration 0x2d89d70
    // DWARF: static GameCore::Unit::Commands::HeroRestoreUnitMoves::ClassParameters * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    static xp2::Type<"GameCore::Unit::Commands::HeroRestoreUnitMoves::ClassParameters"> * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    ~HeroRestoreUnitMoves() override;
private:
    int m_iRange;  // 0x24
};

} // namespace GameCore::Unit::Commands
