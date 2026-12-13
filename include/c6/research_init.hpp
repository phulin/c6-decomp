#pragma once

#include "c6/civics.hpp"
#include "c6/requirements.hpp"

namespace c6::stats { struct Stats; }
namespace c6::trade { struct Manager; }
namespace c6::plot_yield { struct Plot; }

namespace c6::research {

struct WeightedPrereq {
    std::int32_t type;
    std::int32_t weight;
};

[[nodiscard]] std::int32_t ChooseRandomCost(std::span<const std::int32_t> costs_q8, Random&);
[[nodiscard]] TechId ChooseTechByWeight(std::span<const WeightedPrereq>, Random&);
[[nodiscard]] civics::CivicId ChooseCivicByWeight(std::span<const WeightedPrereq>, Random&);

// Signal fields from a resolved Boosts row. Award amounts still come from
// the first matching definition in the corresponding game manager.
struct BoostRule {
    static constexpr int research_tech = 10;
    static constexpr int culturvate_civic = 39;
    std::int32_t kind = -1;
    TechId boosting_tech = no_tech;
    civics::CivicId boosting_civic = civics::no_civic;
    TechId technology = no_tech;
    civics::CivicId civic = civics::no_civic;
    std::int32_t num_items = 0;
    std::int32_t unit = -1, unit2 = -1, district = -1, resource = -1, improvement = -1;
    std::vector<std::int32_t> valid_improvements{}; // Resource definition order.
    std::string requirement_set{};
};

// Resolved signal inputs. A missing combat member is different from a
// surviving one, and a district can be present alongside a unit.
struct BoostUnit {
    std::int32_t owner, type;
    bool dead = false, barbarian = false;
};

struct BoostDistrict {
    std::int32_t owner, type;
    bool max_damage = false;
};

struct BoostCombat {
    const BoostUnit* attacker = nullptr;
    const BoostUnit* defender = nullptr;
    const BoostDistrict* attacking_district = nullptr;
    const BoostDistrict* defending_district = nullptr;
};

struct BoostPlayer {
    PlayerTechs& techs;
    civics::PlayerCulture& culture;
    const ResearchEffects& effects;
    bool scratch = false;
    bool barbarian = false;
    bool major = true;
    stats::Stats* stats = nullptr;
    std::function<std::int32_t()> majors_met{}, minors_met{};
    // Player::Districts::GetNumDistrictsOfType(type, true, false).
    std::function<std::int32_t(std::int32_t)> districts{};
    std::function<std::int32_t(std::int32_t)> build_unit{}, units_of_type{};

    [[nodiscard]] std::int32_t GetNumUniqueDistrictsCompleted(bool specialty) const;
};

// Signals whose remaining Boost::Manager callbacks need host bindings.
enum class BoostSignal {
    building_constructed, city_founded, improvement_constructed, gold_changed,
    unit_created, unit_promoted, government_changed, policy_enacted, war_declared,
    continent_discovered, alliance_declared, city_religion_changed, district_constructed,
    research_agreement, building_themed, great_person_activated, player_activation,
    suzerain_changed, alliance_level_changed
};

using BoostSet = std::shared_ptr<requirements::SimpleRequirementSet>;
using BoostHandle = requirements::Unsubscribe;

struct BoostWorld {
    const GameTechs& techs;
    const civics::GameCulture& culture;
    std::vector<BoostRule> definitions{};
    std::function<std::optional<BoostPlayer>(std::int32_t)> player{};
    bool game_present = true;
    // Requirement callbacks retain the player objects present at initialization.
    // Refresh the span for live counts without moving those objects.
    std::span<const BoostPlayer> alive_majors{};
    std::function<BoostSet(const BoostPlayer&, std::string_view)> requirement_set{};
    // Called at the original position in the row sequence. Bind to the
    // matching local signal where available, or to the external producer.
    std::function<BoostHandle(BoostSignal, const BoostRule&)> subscribe{};
    std::function<bool(std::int32_t, std::int32_t)> same_or_replacement{};
    const trade::Manager* trade = nullptr;
    std::int32_t barbarian_camp = -1;
    // Adapter for builder::World::OnImprovementConstructed.
    std::function<void(const plot_yield::Plot&, std::int32_t, const BoostRule&)> improvement{};
};

// Local game signals retain only the arguments read by these listeners.
struct BoostSignals {
    using Id = std::int32_t;
    requirements::Signal<Id, Id> technology, civic, unit_encountered;
    requirements::Signal<const BoostCombat&> combat;
    requirements::Signal<const BoostUnit&> unit_created, army_formed, corps_formed,
        artifact_extracted, pillaged;
    requirements::Signal<Id, const BoostUnit&> camp_destroyed;
    requirements::Signal<const BoostDistrict&> district_constructed;
    requirements::Signal<const BoostPlayer&, const BoostPlayer&> players_met;
    requirements::Signal<Id, const City&, Id> population_changed;
    requirements::Signal<WorkerCityID, WorkerCityID> trade_route;
    requirements::Signal<const BoostPlayer&, Id, const plot_yield::Plot&> resource_revealed;
    requirements::Signal<const plot_yield::Plot&, Id> improvement_constructed, repaired;
    requirements::Signal<const plot_yield::Plot&> plot_acquired;
    requirements::Signal<Id> natural_wonder, pantheon, religion, national_park, conquered_city;
};

// The game, players and effect bindings are borrowed. Uninitialize before
// destroying the manager or replacing the world.
struct BoostManager {
    BoostWorld* parent = nullptr;
    BoostSignals signals{};
    struct RequirementListener {
        BoostSet set;
        BoostHandle unsubscribe;
    };
    std::vector<RequirementListener> requirements{};
    std::vector<BoostHandle> handles{};

    void Initialize(BoostWorld*);
    void Uninitialize();
    void Reset();
    void RemoveRequirement(const requirements::SimpleRequirementSet*);
    void TriggerBoost(const BoostRule&, const BoostPlayer*) const;
    void CheckForTwoUnitTypes(const BoostUnit&, const BoostRule&) const;
    void CheckKillSpecificUnit(const BoostCombat&, const BoostRule&) const;
    void CheckKillWith(const BoostCombat&, const BoostRule&) const;
    void CheckNumBarbKills(const BoostCombat&, const BoostRule&) const;
    void CheckNumCities(const BoostDistrict&, const BoostRule&) const;
    void CheckNumDistricts(const BoostDistrict&, const BoostRule&) const;
    void CheckNumLandUnits(const BoostUnit&, const BoostRule&) const;
    void CheckNumArmies(const BoostUnit&, const BoostRule&) const;
    void CheckNumCorps(const BoostUnit&, const BoostRule&) const;
    void CheckNumTradeRoutes(WorkerCityID, WorkerCityID, const BoostRule&) const;
    void CheckPercentCivsMetAndDistrict(const BoostPlayer&, const BoostPlayer*, const BoostRule&) const;
    void CheckNumCityStatesMet(const BoostPlayer&, const BoostPlayer*, const BoostRule&) const;
    void CheckUniqueSpecialtyDistricts(std::int32_t owner, const BoostRule&) const;
    void OnCampDestroyed(std::int32_t type, const BoostUnit&, const BoostRule&) const;
    void OnCityPopulationChanged(std::int32_t owner, const City&, std::int32_t delta,
                                 const BoostRule&) const;
    void OnCivsMet(const BoostPlayer&, const BoostPlayer&, const BoostRule&) const;
    void OnEncounterUnit(std::int32_t owner, std::int32_t type, const BoostRule&) const;
    void PlayerResourceCheck(const BoostPlayer&, std::int32_t resource,
                             const plot_yield::Plot&, const BoostRule&) const;
    void OnResearchedTech(std::int32_t owner, TechId id, const BoostRule&) const;
    void OnCulturvatedCivic(std::int32_t owner, civics::CivicId id, const BoostRule&) const;
    void TriggerFromPlayer(std::int32_t owner, const BoostRule&) const;
    void TriggerFromPlot(const plot_yield::Plot&, const BoostRule&) const;
    void TriggerFromUnit(const BoostUnit&, const BoostRule&) const;
    void OnUnitCreated(const BoostUnit&, const BoostRule&) const;
    void OnArtifactExtracted(const BoostUnit&, const BoostRule&) const;

    void TechAcquired(std::int32_t owner, TechId id) const;
    void CivicAcquired(std::int32_t owner, civics::CivicId id) const;

private:
    [[nodiscard]] std::optional<BoostPlayer> FindPlayer(std::int32_t owner) const;
    [[nodiscard]] bool SameUnit(std::int32_t first, std::int32_t second) const;
};

} // namespace c6::research
