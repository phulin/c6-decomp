#pragma once
#include "Simulation/Religion/Faith.hpp"

#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Treasury.hpp"

#include <cstdint>
#include <functional>
#include <optional>
#include <span>

namespace GameCore::Game { struct Religion; }
namespace GameCore::Player { struct Quests; struct Religion; }
namespace Simulation::DismissalCommands { struct State; }
namespace GameCore::Diplomacy::Deal { class Manager; }

namespace GameCore::Player {

struct Diplomacy;

struct Congress;

struct Stats;

struct Scoring;

struct Governors;

} // namespace GameCore::Player

namespace GameCore::Trade { struct Manager; }

namespace Simulation {

struct UnitActivation;
}

namespace GameCore::Player { struct Espionage; }

namespace Simulation {

struct TradeUpkeep {
    GameCore::Trade::Manager& manager;
    std::int32_t player;
};

struct DealUpkeep {
    GameCore::Diplomacy::Deal::Manager& manager;
    std::int32_t player;
};

struct GreatPeopleUpkeep {
    GameCore::Player::GreatPeoplePoints& points;
    PlotYield::YieldTypes types;
};

struct FaithUpkeep {
    GameCore::Player::Religion& player;
    const GameCore::Game::Religion& game;
    Simulation::Religion::FaithInputs inputs;
    Simulation::Religion::FaithEffects& effects;
};

// Bound to one player. The referenced managers, definitions and spans must
// remain live through activation. Inputs are read at each manager's call site,
// so earlier steps can change a later step's inputs (e.g. building upkeep).
struct PlayerUpkeep {
    const GameCore::Game::Techs& tech_rules;
    GameCore::Player::Techs& techs;
    GameCore::Player::Treasury& treasury;
    const GameCore::Game::Culture& civic_rules;
    GameCore::Player::Culture& culture;
    GameCore::Player::Influence& influence;
    GameCore::Player::Resources& resources;

    std::int32_t turn = 0;
    GameCore::Player::Scoring* scoring = nullptr;
    Research::ScienceInputs science{};
    Research::ResearchEffects research_effects{};
    TreasuryInputs gold{};
    std::function<void()> disband{};
    std::optional<DealUpkeep> deals{};
    std::optional<FaithUpkeep> faith{};
    std::optional<GreatPeopleUpkeep> great_people{};
    Simulation::Civics::CultureTurn culture_turn{};
    Influence::Context influence_context{};
    Influence::Observer observe_influence{};
    std::span<const ResourceCity> resource_cities{};
    std::span<const BuildingResourceCost> building_costs{};
    ResourceEffects resource_effects{};
    GameCore::Player::Diplomacy* diplomacy = nullptr;
    GameCore::Player::Congress* congress = nullptr;
    UnitActivation* unit_activation = nullptr;
    GameCore::Player::Governors* governors = nullptr;
    std::optional<TradeUpkeep> trade{};
    GameCore::Player::Quests* quests = nullptr;
    GameCore::Player::Espionage* espionage = nullptr;
    GameCore::Player::Stats* stats = nullptr;
    const PowerNetwork* power = nullptr;
    DismissalCommands::State* levies = nullptr;
};

} // namespace Simulation
