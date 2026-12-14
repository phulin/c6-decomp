#pragma once

#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Treasury.hpp"

#include <cstdint>
#include <functional>
#include <optional>
#include <span>

namespace c6 {

namespace quests { struct PlayerQuests; }
namespace dismissal_commands { struct State; }
namespace deals { class Manager; }
namespace diplomacy { struct PlayerDiplomacy; }
namespace congress { struct Player; }
namespace stats { struct Stats; }
namespace score { struct Scoring; }
namespace governors { struct Governors; }
namespace trade { struct Manager; }
struct UnitActivation;
struct PlayerEspionage;

struct TradeUpkeep {
    trade::Manager& manager;
    std::int32_t player;
};

struct DealUpkeep {
    deals::Manager& manager;
    std::int32_t player;
};

struct GreatPeopleUpkeep {
    great_people::GreatPeoplePoints& points;
    plot_yield::YieldTypes types;
};

struct FaithUpkeep {
    religion::PlayerReligion& player;
    const religion::GameReligion& game;
    religion::FaithInputs inputs;
    religion::FaithEffects& effects;
};

// Bound to one player. The referenced managers, definitions and spans must
// remain live through activation. Inputs are read at each manager's call site,
// so earlier steps can change a later step's inputs (e.g. building upkeep).
struct PlayerUpkeep {
    const research::GameTechs& tech_rules;
    research::PlayerTechs& techs;
    Treasury& treasury;
    const civics::GameCulture& civic_rules;
    civics::PlayerCulture& culture;
    influence::PlayerInfluence& influence;
    PlayerResources& resources;

    std::int32_t turn = 0;
    score::Scoring* scoring = nullptr;
    research::ScienceInputs science{};
    research::ResearchEffects research_effects{};
    TreasuryInputs gold{};
    std::function<void()> disband{};
    std::optional<DealUpkeep> deals{};
    std::optional<FaithUpkeep> faith{};
    std::optional<GreatPeopleUpkeep> great_people{};
    civics::CultureTurn culture_turn{};
    influence::Context influence_context{};
    influence::Observer observe_influence{};
    std::span<const ResourceCity> resource_cities{};
    std::span<const BuildingResourceCost> building_costs{};
    ResourceEffects resource_effects{};
    diplomacy::PlayerDiplomacy* diplomacy = nullptr;
    congress::Player* congress = nullptr;
    UnitActivation* unit_activation = nullptr;
    governors::Governors* governors = nullptr;
    std::optional<TradeUpkeep> trade{};
    quests::PlayerQuests* quests = nullptr;
    PlayerEspionage* espionage = nullptr;
    stats::Stats* stats = nullptr;
    const PowerNetwork* power = nullptr;
    dismissal_commands::State* levies = nullptr;
};

} // namespace c6
