#pragma once

#include "c6/civics.hpp"
#include "c6/influence.hpp"
#include "c6/stockpile.hpp"
#include "c6/treasury.hpp"

#include <cstdint>
#include <functional>
#include <span>

namespace c6 {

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

    research::ScienceInputs science{};
    research::ResearchEffects research_effects{};
    TreasuryInputs gold{};
    std::function<void()> disband{};
    std::int32_t culture_q8 = 0;
    bool anarchy_ended = false;
    bool dark_or_golden_age_started = false;
    influence::Context influence_context{};
    influence::Observer observe_influence{};
    std::span<const ResourceCity> resource_cities{};
    std::span<const BuildingResourceCost> building_costs{};
    ResourceEffects resource_effects{};
};

} // namespace c6
