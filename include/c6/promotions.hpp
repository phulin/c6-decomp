#pragma once

#include "c6/espionage.hpp"
#include "c6/production.hpp"
#include "c6/starting_grants.hpp"

namespace c6::initialization {

// Prerequisite lookups for UNITCOMMAND_FORM_CORPS and UNITCOMMAND_FORM_ARMY.
struct FormationUnlock {
    Id civic = -1, tech = -1;
};

// One manager per player. The training and promotion definitions must have
// the same order. The owner, training and promotion stores remain live.
struct UnitManager {
    GrantPlayer& owner;
    UnitTraining& training;
    PlayerPromotions& promotions;
    bool no_settling = false, no_foreign_heal = false, no_neutral_heal = false;
    Id extra_build = 0, extra_spread = 0, embarked_modifier = 0, upgrade_on_conquest = 0;
    Id wall_attack = 0, upgrade_cost_q8 = 0;
    std::vector<Id> fuel_demands{}, extra_build_by_type{}, wall_attack_by_class{}, embark_passes{};

    void Reset(const TrainingTraits&, const BuildingCosts&, std::size_t resources,
               std::size_t promotion_classes, FormationUnlock corps = {}, FormationUnlock army = {});
    void InitializeResourceCosts();
};

} // namespace c6::initialization
