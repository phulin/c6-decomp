#pragma once

#include "GameCore/City/ProductionItem.hpp"
#include "GameCore/City/ProductionRules.hpp"
#include "GameCore/Player/ResourceEffects.hpp"
#include "XP2/Types.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace GameCore::Tag { struct Repository; }
namespace GameCore::Player { class Resources; }
namespace GameCore::City { struct Buildings; struct Instance; struct BuildQueueNode; }
namespace Simulation { struct City; struct PopulationEffects; }
namespace Simulation::Relics { struct Buildings; }

namespace GameCore::Player { struct Trade; }
namespace GameCore::City { struct Religion; }
namespace GameCore::Player { struct Espionage; }

namespace Simulation {

struct TrainingDefinition {
    std::string type{};
    std::int32_t cost = 0; // Unadjusted definition cost for completion yields.
    std::optional<std::int32_t> formation_class{};
    std::optional<std::int32_t> population_cost{};
    std::int32_t strategic_resource = -1;
    std::optional<std::int32_t> resource_cost{}; // Unit_XP2 row
    std::span<const std::int32_t> upgrades{}; // -1 for a missing reference
    std::int32_t technology = -1;
    std::int32_t civic = -1;
    std::int32_t prerequisite_population = 0;
    bool major_only = false;
    std::int32_t domain = -1, combat = 0;
    bool stackable = false, tracks_religion = false, move_after_purchase = false;
    std::int32_t model = -1, parameter = 0;
    std::span<const std::int32_t> prerequisite_buildings{}; // -1 for a missing reference
    std::int32_t mandatory_obsolete_tech = -1, mandatory_obsolete_civic = -1;
    std::int32_t obsolete_tech = -1, obsolete_civic = -1;
    std::span<const std::int32_t> replaced_by{}, replaces{};
    std::int32_t trait = -1;
    bool can_train = true, found_city = false, allow_barbarians = false;
    std::map<std::uint32_t, bool> properties{};
    bool can_form_military_formation = true, use_max_melee_trained_strength = false;
    std::int32_t ranged = 0, bombard = 0, build_charges = 0, prerequisite_district = -1;
    bool enabled_by_religion = false, requires_inquisition = false, spy = false, trader = false;
    std::int32_t religious_strength = 0;
    std::uint32_t hash = 0;
    // Optional native string pointers distinguish a null field from an empty name.
    std::optional<std::string> domain_name{}, promotion_class{};
    std::int32_t civic_era = -1, tech_era = -1;
};

struct PlayerUnitProduction {
    struct Entry {
        std::int32_t multiplier_q8 = 256;
        std::int32_t extra_copies = 0;
        std::int32_t resource_cost = 0;
        std::int32_t cost = 0; // Current player cost, before city and formation modifiers.
    };
    std::vector<Entry> entries{};
    // XP2 retains these when it clears all four cost and copy arrays.
    std::vector<bool> build_disabled{};
    PurchaseYield banned = PurchaseYield::none, favored = PurchaseYield::none;
    std::int32_t favored_modifier_q8 = 0;
    std::vector<std::int32_t> free_passes{}, build_units{}; // Standalone table without a grants roster.
    std::array<std::int32_t, 4> unlock_civics{-1, -1, -1, -1}, unlock_techs{-1, -1, -1, -1};
    bool gains_all_follower_beliefs = false, launched_inquisition = false, free_cities = false;
    std::int32_t spy_capacity = 0;
    const GameCore::Player::Espionage* espionage = nullptr;
    const GameCore::Player::Trade* trade = nullptr;
    void ChangeProductionModifier(GameCore::UnitTypes index, int percent);
    [[nodiscard]] bool FindFreePass(std::int32_t index) const;
    void SetBuildDisabled(std::int32_t index, bool value);
    void SetFavoredProductionYield(PurchaseYield yield);
    void ChangeFavoredProductionYieldModifier(std::int32_t percent);
    [[nodiscard]] bool IsBuildDisabled(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetCorpsArmyUnlockCivic(bool land, bool corps) const;
    [[nodiscard]] std::int32_t GetCorpsArmyUnlockTech(bool land, bool corps) const;
    void SetCorpsArmyUnlockCivic(bool land, bool corps, std::int32_t civic);
    void SetCorpsArmyUnlockTech(bool land, bool corps, std::int32_t tech);
    [[nodiscard]] std::int32_t GetSpyCapacity() const;
    [[nodiscard]] PurchaseYield GetBannedProductionYield() const noexcept;
    [[nodiscard]] PurchaseYield GetFavoredProductionYield() const noexcept;
    [[nodiscard]] std::int32_t GetFavoredProductionYieldModifier() const noexcept;
    [[nodiscard]] std::int32_t GetCost(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetUnitProductionMultiplier(std::int32_t index) const;
    void ChangeExtraUnitCopy(std::int32_t index, std::int32_t delta);
    void ChangeExtraUnitCopyTag(std::string tag, std::int32_t delta,
        std::span<const TrainingDefinition> definitions, const GameCore::Tag::Repository& tags);
    [[nodiscard]] std::int32_t GetExtraUnitCopy(std::int32_t index) const;
    [[nodiscard]] std::int32_t GetResourceCost(std::int32_t index, std::int32_t formation,
        bool has_definition = true) const;
    std::int32_t RecomputeResourceCost(std::int32_t index, const TrainingDefinition& definition,
        const Economic& economic);
};

enum class UnitProductionEvent : std::uint32_t {
    front = 0x2842ce14, progress = 0x4d2a6519, finished = 0x3182bc8e
};

// Instance-only queries for forming a corps or army in the field.
// BuildQueue passes no unit and checks its own definition separately.
struct FormationUnit {
    std::int32_t type, domain, formation;
    bool combat;
    std::int32_t air_slots;
    bool can_move, levied;
};

struct CityTraining;
}

namespace GameCore::City { struct Districts; }

namespace Simulation {

// Borrow the owner, city and catalog for as long as the queue is bound.
// Creation is bound to the city's location. A failed creation returns no ID.
struct UnitTraining {
    std::span<const TrainingDefinition> definitions;
    PlayerUnitProduction& player;
    City* city;
    bool major = true;
    GameCore::Player::Resources* resources = nullptr;
    ResourceEffects resource_effects{};
    std::function<void(std::int32_t resource, std::int32_t amount)> consume_for_unit{};
    std::function<bool(std::int32_t technology)> has_tech{};
    std::function<bool(std::int32_t civic)> has_civic{};
    std::function<std::int32_t(std::int32_t unit)> build_unit{};
    // Additional external restrictions on execution and queue revalidation.
    std::function<bool(std::int32_t unit, std::int32_t formation, bool queued)> requirements{};
    // Resolve cost and hash if a unit update exposes a different front.
    std::function<ProductionRules(const GameCore::City::BuildQueueNode&)> rules_for{};
    Economic economic{100};
    std::span<const std::int32_t> yield_percent{};
    std::function<void(std::int32_t yield, std::int32_t amount_q8)> grant_yield{};
    std::function<std::optional<std::uint32_t>(std::int32_t unit, std::int32_t formation)> create_unit{};
    std::function<void(std::uint32_t id)> game_signal{};
    std::function<void(std::uint32_t id)> player_signal{};
    bool settler_consume_pop = true;
    std::span<const std::int32_t> population_unit_created{};
    const PopulationEffects* population_effects = nullptr;
    std::function<void(UnitProductionEvent, std::int32_t unit, std::int32_t formation)> report{};

    // A live binding replaces create_unit and also handles purchase occupancy and movement.
    CityTraining* creation = nullptr;
    const GameCore::City::Buildings* buildings = nullptr;
    const Relics::Buildings* great_works = nullptr;
    const GameCore::City::Religion* city_religion = nullptr;
    std::span<const std::int32_t> religions{};
    std::function<bool(std::int32_t religion, std::int32_t unit)> enabled_by_religion{};
    bool sea_domain_valid = false, train_when_contaminated = false;
    bool corps_command = true, army_command = true;
    const GameCore::Tag::Repository* tags = nullptr;
    void SetCanEverTrain(const TrainingTraits&) const;
    [[nodiscard]] bool CanEverTrain(std::int32_t index) const;
    [[nodiscard]] bool IsUnitObsolete(std::int32_t index) const;
    [[nodiscard]] std::int32_t HasAvailableReplacementForUnit(std::int32_t index) const;
    [[nodiscard]] bool CanFormMilitaryFormation(std::int32_t domain, std::int32_t formation,
        const FormationUnit* unit = nullptr) const;
    [[nodiscard]] std::int32_t GetNumUnitsFromCity(std::int32_t type, std::uint32_t home_city) const;
    [[nodiscard]] std::optional<std::uint32_t> CreateAtCity(std::int32_t unit, std::int32_t formation,
        const GameCore::City::Districts* districts, bool use_replacement = false) const;

    // A bound record supplies the live settler flag and per-unit population changes.
    const GameCore::City::Instance* population_source = nullptr;
    [[nodiscard]] bool SettlerConsumesPopulation() const;
    [[nodiscard]] std::int32_t GetPopulationUnitCreated(std::int32_t index) const noexcept;
    [[nodiscard]] bool HasPrerequisites(const TrainingDefinition& definition) const;
    [[nodiscard]] std::int32_t GetNextUpgrade(const TrainingDefinition& definition) const;
    [[nodiscard]] std::int32_t GetNextUpgrade(std::int32_t index) const;
    [[nodiscard]] bool CheckForUnitUpgradeCycle(const TrainingDefinition& definition) const;
    [[nodiscard]] std::int32_t GetAvailableUpgrade(const TrainingDefinition& definition) const;
};

} // namespace Simulation
