#pragma once

#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitCommand.hpp"

#include <optional>
#include <span>
#include <string_view>

namespace GameCore::Game { struct Signals; class GlobalParameters; }
namespace GameCore::Map::Player::Visibility { struct Instance; }
namespace Simulation::CultureOperations { struct Tourism; }

namespace Simulation::UnitCommands {

// Borrow the same definitions and event subscribers as the game that owns the registry.
struct UnitRules {
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>& units;
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>& commands;
    const GameCore::Game::GlobalParameters& parameters;
    GameCore::Game::Signals& signals;
    const CultureOperations::Tourism* tourism = nullptr;
    std::optional<std::span<const std::string_view>> enabled_mods{};
    int local_observer = -1;
    const GameCore::Map::Player::Visibility::Instance* local_visibility = nullptr;
};

} // namespace Simulation::UnitCommands
