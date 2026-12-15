#pragma once

#include "GameCore/City/ProductionRules.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/City/ProductionItem.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"

namespace Simulation { struct UnitTraining; }
namespace Simulation::Initialization {

// Prerequisite lookups for UNITCOMMAND_FORM_CORPS and UNITCOMMAND_FORM_ARMY.
struct FormationUnlock {
    Id civic = -1, tech = -1;
};

// Borrowed by a live manager for player startup and reset.
struct UnitManagerRules {
    TrainingTraits traits;
    BuildingCosts era;
    std::size_t resources, promotion_classes;
    FormationUnlock corps{}, army{};
};

// One manager per player. The training and promotion definitions must have
// the same order. The owner, training and promotion stores remain live.
struct UnitManager {
    GrantPlayer& owner;
    UnitTraining& training;
    PlayerPromotions& promotions;
    bool& no_settling = owner.no_settling;
    bool& no_foreign_heal = owner.healing.no_foreign_heal;
    bool& no_neutral_heal = owner.healing.no_neutral_heal;
    Id extra_build = 0, extra_spread = 0, upgrade_on_conquest = 0;
    Id& embarked_modifier = owner.embarked_modifier;
    Id& wall_attack = owner.wall_attack;
    Id& upgrade_cost_q8 = owner.upgrade_cost_q8;
    std::vector<Id> fuel_demands{};
    std::vector<Id>& embark_passes = owner.movement.embark_passes;
    std::vector<Id>& extra_build_by_type = owner.extra_build_by_type;
    std::vector<Id>& wall_attack_by_class = owner.wall_attack_by_class;

    GameCore::Player::Instance* parent = nullptr;
    std::uint64_t archive_id = none;
    const UnitManagerRules* rules = nullptr;
    void Construct();
    void Destroy();
    void Initialize(GameCore::Player::Instance&, const TrainingTraits&, const BuildingCosts&, std::size_t resources,
                    std::size_t promotion_classes, FormationUnlock corps = {}, FormationUnlock army = {});
    static void Clear(GrantPlayer&);
    void Uninitialize();
    void RecomputeAllCosts();
    void UpdateTechUnlocks(Hash formation, Simulation::Movement::Reporter&);
    void DoTechUpdates(Simulation::Movement::Reporter&);
    void Reset(const TrainingTraits&, const BuildingCosts&, std::size_t resources,
               std::size_t promotion_classes, FormationUnlock corps = {}, FormationUnlock army = {});
    void InitializeResourceCosts();
    static UnitManager& ForPlayer(const StartingGrants&, Id owner);
    void SetBannedProductionYield(PurchaseYield yield);
    void ChangeFreePass(Id type);
    void RemoveFreePass(Id type);
};

} // namespace Simulation::Initialization
