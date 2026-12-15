#pragma once

#include "GameCore/Unit/HealthModifiers.hpp"

#include <cstdint>
#include <optional>

namespace Simulation::CoastalRaid {

struct Modifiers {
    bool conduct = false, capture_combat = false;
    std::int32_t bonus = 0, advanced = 0;
    [[nodiscard]] bool CanConductRaid() const;
    void SetConductRaid(bool);
    [[nodiscard]] std::int32_t GetRaidBonus() const;
    void ChangeRaidBonus(std::int32_t);
    [[nodiscard]] bool GetAdvancedCoastalRaid() const;
    void ChangeAdvancedCoastalRaid(std::int32_t);
    [[nodiscard]] bool CanCaptureCombatUnits() const;
};

}

namespace Simulation::Combat {

struct PlayerHealing;

enum class MilitaryFormation { standard, corps, army };
enum class FormationClass { land_combat, support, civilian, naval };

struct Era {
    std::int32_t chronology_index;
    std::int32_t embarked_strength;
};

// Resolved unit and owner inputs for unit combat.
struct MeleeUnit {
    std::int32_t owner = 0;
    std::uint32_t id = 0;
    bool major = false;
    bool barbarian = false;
    bool delayed_death = false;
    FormationClass formation_class = FormationClass::land_combat;
    MilitaryFormation formation = MilitaryFormation::standard;
    std::int32_t formation_adjustment = 0; // Owner bonus for this domain and formation.
    std::int32_t combat = 0;
    std::int32_t anti_air_combat = 0;
    std::optional<std::int32_t> max_melee_trained{}; // Present for units using this stat.
    std::int32_t combat_modifier = 0;
    std::optional<Era> era{};
    std::int32_t strength_per_era = 0;
    bool embarked = false;
    bool can_fight_embarked = false;
    bool hero = false;
    bool ignore_shores = false;
    bool ignore_rivers = false;

    std::int32_t damage = 0;
    std::int32_t max_damage = 100;
    bool no_reduction_for_damage = false;
    std::int32_t reduction_percent = 0;
    std::int32_t fuel_reduction = 0;
    std::int32_t versus_barbarian = 0;
    std::int32_t fortify_turns = 0;
    bool combat_adjacency = false;
    std::int32_t flanking_percent = 0;
    std::int32_t support_percent = 0;
    std::int32_t owned_luxuries = 0;
    std::int32_t attack_per_luxury = 0;
    std::int32_t remaining_moves_q8 = 0;
    std::int32_t per_unused_move = 0;

    bool eligible_to_heal = false;
    bool naval_domain = false;
    std::int32_t religious_strength = 0;
    CoastalRaid::Modifiers raid{};
    const PlayerHealing* owner_healing = nullptr;
    GameCore::Unit::HealthModifiers healing{};
    GameCore::Unit::HealthReligionModifiers religious_healing{};

    // When absent, infer sea or land from the healing domain flag.
    std::optional<std::int32_t> domain{};
    [[nodiscard]] std::int32_t combat_domain() const;

    std::int32_t per_adjacent_levy = 0, per_ally = 0, alliances = 0;
    std::int32_t friendly_territory = 0, attack_district = 0;
    std::int32_t per_holy_city = 0, per_military_policy = 0, per_neighbor = 0;
    std::int32_t higher_visibility = 0, each_visibility = 0;
    std::int32_t bombard_modifier = 0, plunder_percent = 0, blast_resistance = 0;
    std::int32_t captured_combat_unit_type = -1;
    std::int32_t bonus_attacks = 0, post_combat_heal = 0, anti_air_modifier = 0, direct_loyalty_damage = 0;

    std::int32_t ranged_modifier = 0, fallout_resistance = 0, water_resistance = 0;
    bool advanced_pillaging = false, bypass_walls = false, enable_wall_attack = false;
    bool cannot_attack = false, force_retreat = false, ignore_district_penalty = false;

    void ChangeCombatStrengthModifier(std::int32_t amount);
    void ChangeRangedStrengthModifier(std::int32_t amount);
    void ChangeWMDFalloutResistance(std::int32_t delta);
    void ChangeWaterDamageResistance(std::int32_t delta);
    void SetAdvancedPillaging(bool);
    [[nodiscard]] bool GetAdvancedPillaging() const;
    void SetBypassWalls(bool);
    void SetEnableWallAttack(bool);
    void SetCannotAttack(bool);
    void SetForceRetreat(bool);
    void SetIgnoreRangedVsDistrictPenalty(bool);
    void ChangeBonusAttacks(std::int32_t delta);
    [[nodiscard]] std::int32_t GetBonusAttacks() const;
    void ChangePostCombatHeal(std::int32_t delta);
    void ChangeAntiAirStrengthModifier(std::int32_t delta);
    void ChangeDirectLoyaltyDamage(std::int32_t delta);
    [[nodiscard]] std::int32_t GetDirectLoyaltyDamage() const;

    [[nodiscard]] std::int32_t GetCombatStrengthModifier() const;
    void ChangeBombardStrengthModifier(std::int32_t delta);
    [[nodiscard]] std::int32_t GetBombardStrengthModifier() const;
    void SetNoReductionForDamage(bool);
    [[nodiscard]] bool IsNoReductionForDamage() const;
    void ChangeStrengthReductionForDamageModifier(std::int32_t delta);
    [[nodiscard]] std::int32_t GetStrengthReductionForDamageModifier() const;
    void ChangeVersusBarbarian(std::int32_t delta);
    [[nodiscard]] std::int32_t GetVersusBarbarian() const;
    void ChangeFriendlyTerritoryCombatMod(std::int32_t delta);
    [[nodiscard]] std::int32_t GetFriendlyTerritoryCombatMod() const;
    void ChangeCombatBonusAgainstDistrict(std::int32_t delta);
    [[nodiscard]] std::int32_t GetCombatBonusAgainstDistrict() const;
    void ChangePerLuxuryAttackModifier(std::int32_t delta);
    [[nodiscard]] std::int32_t GetPerLuxuryAttackModifier() const;
    void ChangePerUnusedMovementCombatModifier(std::int32_t delta);
    [[nodiscard]] std::int32_t GetPerUnusedMovementCombatModifier() const;
    void ChangeNumberHolyCitiesCombatModifier(std::int32_t delta);
    [[nodiscard]] std::int32_t GetNumberHolyCitiesCombatModifier() const;
    void ChangeNumberMilitaryPoliciesCombatModifier(std::int32_t delta);
    [[nodiscard]] std::int32_t GetNumberMilitaryPoliciesCombatModifier() const;
    void ChangeNumberNeighborCombatModifier(std::int32_t delta);
    [[nodiscard]] std::int32_t GetNumberNeighborCombatModifier() const;
    void ChangeAdjacentLevyCombatModifier(std::int32_t delta);
    [[nodiscard]] std::int32_t GetAdjacentLevyCombatModifier() const;
    void ChangeNumberAlliesCombatModifier(std::int32_t delta);
    [[nodiscard]] std::int32_t GetNumberAlliesCombatModifier() const;
    void ChangeHigherDiploVizCombatModifier(std::int32_t delta);
    [[nodiscard]] std::int32_t GetHigherDiploVizCombatModifier() const;
    void ChangeEachDiploVizCombatModifier(std::int32_t delta);
    [[nodiscard]] std::int32_t GetEachDiploVizCombatModifier() const;
    void ChangePlunderYieldModifier(std::int32_t delta);
    [[nodiscard]] std::int32_t GetPlunderYieldModifier() const;
    void ChangeWMDBlastResistance(std::int32_t delta);
    [[nodiscard]] std::int32_t GetWMDBlastResistance() const;
    void SetCapturedCombatUnitType(std::int32_t type);
    [[nodiscard]] std::int32_t GetFlankingBonusModifier() const;
    [[nodiscard]] std::int32_t GetSupportBonusModifier() const;
    void ChangeFlankingBonusModifier(std::int32_t delta);
    void ChangeSupportBonusModifier(std::int32_t delta);

    [[nodiscard]] const GameCore::Unit::HealthModifiers& GetHealthModifiers() const;
    [[nodiscard]] const GameCore::Unit::HealthReligionModifiers& GetHealthReligionModifiers() const;

    [[nodiscard]] bool IsDead() const;
    void SetDamage(std::int32_t value, HealthEffects& effects);
    void ChangeDamage(std::int32_t delta, HealthEffects& effects);
    void ChangeTerritoryHealingReligion(Territory territory, std::int32_t delta);

    [[nodiscard]] std::int32_t GetEraStrengthModifier() const;
    [[nodiscard]] std::int32_t GetCombat(bool ignore_embarkation = false) const;
};

} // namespace Simulation::Combat
