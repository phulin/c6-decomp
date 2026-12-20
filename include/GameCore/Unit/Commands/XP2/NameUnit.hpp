#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Unit/Commands/NameUnit.hpp"

namespace GameCore::Unit::Commands::XP2 {

class NameUnit : public GameCore::Unit::Commands::NameUnit {
public:
    static void Register(GameCore::XP2::Unit::Commands::Manager&);
    static std::unique_ptr<NameUnit> Create();
    NameUnit();
    ~NameUnit() override;
    bool CanStart(const Simulation::UnitCommands::Actor&, const Command&, bool, Simulation::UnitCommands::Values*) override;
};

} // namespace GameCore::Unit::Commands::XP2
