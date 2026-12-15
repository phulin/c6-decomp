#pragma once

#include "GameCore/Game/Component/IInstance.hpp"
#include "XP2/Types.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"

#include "GameCore/Player/Culture.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace Simulation { struct City; }
namespace GameCore::Map::Improvement { struct Builder; }
namespace GameCore::Game { struct DiplomaticRelations; }
namespace Simulation::Initialization { struct GrantPlayer; struct Initializer; }
namespace GameCore::Unit { struct Instance; }
namespace GameCore::Map::Player::Visibility { struct Manager; }
namespace GameCore::Game { struct Religion; }
namespace Simulation::Policies { struct Rules; }
namespace GameCore::City { struct Instance; }
namespace GameCore::Player { struct Stats; }
namespace GameCore::Trade { struct Manager; }
namespace Simulation::PlotYield { struct Plot; }

namespace Simulation::Research {

[[nodiscard]] GameCore::FixedPoint ChooseRandomCost(
    const GameCore::Utilities::WeightedVector<GameCore::FixedPoint, 1>&, GameCore::Random&);
[[nodiscard]] GameCore::TechTypes ChooseTechByWeight(
    const GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>&, GameCore::Random&);
[[nodiscard]] GameCore::CivicTypes ChooseCivicByWeight(
    const GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>&, GameCore::Random&);

// Signal fields from a resolved Boosts row. Award amounts still come from
// the first matching definition in the corresponding game manager.
struct BoostRule {
    static constexpr int research_tech = 10;
    static constexpr int culturvate_civic = 39;
    std::int32_t kind = -1;
    TechId boosting_tech = no_tech;
    Simulation::Civics::CivicId boosting_civic = Simulation::Civics::no_civic;
    TechId technology = no_tech;
    Simulation::Civics::CivicId civic = Simulation::Civics::no_civic;
    std::int32_t num_items = 0;
    std::int32_t unit = -1, unit2 = -1, district = -1, resource = -1, improvement = -1;
    std::vector<std::int32_t> valid_improvements{}; // Resource definition order.
    std::string requirement_set{};
    std::int32_t building = -1;
    std::optional<std::uint32_t> government_tier_hash{};
    std::int32_t government_slot_type = -1; // Resolved by exact slot name, like policies::Policy::type.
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
    std::int32_t plot = -1;
};

struct BoostCombat {
    const BoostUnit* attacker = nullptr;
    const BoostUnit* defender = nullptr;
    const BoostDistrict* attacking_district = nullptr;
    const BoostDistrict* defending_district = nullptr;
};

struct BoostPlayer {
    GameCore::Player::Techs& techs;
    GameCore::Player::Culture& culture;
    const ResearchEffects& effects;
    bool scratch = false;
    bool barbarian = false;
    bool major = true;
    GameCore::Player::Stats* stats = nullptr;
    std::function<std::int32_t()> majors_met{}, minors_met{};
    std::function<std::int32_t(std::int32_t)> districts{};

    const GameCore::Player::Instance* roster = nullptr;
    // Live unit ownership and build replacements belong to this player manager.
    const Initialization::GrantPlayer* unit_roster = nullptr;

    [[nodiscard]] std::int32_t GetNumUniqueDistrictsCompleted(bool specialty) const;
};

// Host bindings for worlds without game signals.
enum class BoostSignal {
    gold_changed,
    unit_created, unit_promoted, policy_enacted,
    research_agreement
};

using BoostSet = std::shared_ptr<GameEffects::RequirementSets::SimpleRequirementSet>;
using BoostHandle = Requirements::Unsubscribe;

struct BoostWorld {
    const GameCore::Game::Techs& techs;
    const GameCore::Game::Culture& culture;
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
    const GameCore::Trade::Manager* trade = nullptr;
    std::int32_t barbarian_camp = -1;
    // Bind construction directly to the game when available.
    GameCore::Game::Signals* game_signals = nullptr;
    // Adapter for builder::World::OnImprovementConstructed.
    std::function<void(const PlotYield::Plot&, std::int32_t, const BoostRule&)> improvement{};
    const GameCore::Map::Improvement::Builder* build = nullptr;
    std::span<const std::int32_t> district_air_slots{};
    GameCore::Game::Religion* religions = nullptr;
    const GameCore::Game::DiplomaticRelations* relations = nullptr;
    const Policies::Rules* policies = nullptr;
    std::span<const std::uint32_t> government_tier_hashes{};
    const Initialization::Initializer* game = nullptr;
    const GameCore::Map::Player::Visibility::Manager* visibility = nullptr;
    std::span<const std::int32_t> alive_suzerains{};
};

// Local game signals retain only the arguments read by these listeners.
struct BoostSignals {
    using Id = std::int32_t;
    Requirements::Signal<Id, Id> technology, civic, unit_encountered;
    Requirements::Signal<GameCore::City::Instance*, Id, Id, bool> building_constructed;
    Requirements::Signal<const GameCore::City::Instance&, Id> building_themed;
    Requirements::Signal<const BoostCombat&> combat;
    Requirements::Signal<const BoostUnit&> unit_created, army_formed, corps_formed,
        artifact_extracted, pillaged;
    Requirements::Signal<Id, const BoostUnit&> camp_destroyed;
    Requirements::Signal<const BoostDistrict&> district_constructed;
    Requirements::Signal<const BoostPlayer&, const BoostPlayer&> players_met;
    Requirements::Signal<Id, const City&, Id> population_changed;
    Requirements::Signal<WorkerCityID, WorkerCityID> trade_route;
    Requirements::Signal<const BoostPlayer&, Id, const PlotYield::Plot&> resource_revealed;
    Requirements::Signal<const PlotYield::Plot&, Id> improvement_constructed, repaired;
    Requirements::Signal<const PlotYield::Plot&> plot_acquired;
    Requirements::Signal<GameCore::City::Instance*, bool> city_built;
    Requirements::Signal<Id, Id> continent_discovered, alliance_declared, alliance_level_changed,
        government_enacted;
    Requirements::Signal<Id, Id, std::uint32_t, bool> war_declared;
    Requirements::Signal<const BoostUnit&> great_person_created;
    Requirements::Signal<Id> city_changed_religion;
    Requirements::Signal<Id, Id> player_treasury_changed, policy_enacted;
    Requirements::Signal<Id> player_turn_start;
    Requirements::Signal<Id, Id, Id, Id, bool> gave_influence_token;
    Requirements::Signal<Id> natural_wonder, pantheon, religion, national_park, conquered_city;
};

}

namespace GameCore::Boost {

// Registered managers bind the live research components. Standalone callers
// can supply a BoostWorld and retain ownership of its players and effects.
struct Manager final : GameCore::Game::Component::IInstance {
    static void RegisterComponent(Simulation::Components::Game&, const char* name, GameCore::Game::CreateComponentFunc);
    static const Manager* Get(const Simulation::Components::Game&);
    static Manager* Edit(Simulation::Components::Game&);

    ~Manager() override;
    static std::unique_ptr<Manager> CreateComponent();
    Manager();
    [[nodiscard]] const GameCore::Game::IInstance* GetParent() const;
    [[nodiscard]] GameCore::Game::IInstance* EditParent();
    std::optional<Simulation::Research::BoostWorld> research;
    Simulation::Research::BoostWorld* world = nullptr;
    Simulation::Research::BoostSignals signals{};
    struct RequirementListener {
        Simulation::Research::BoostSet set;
        Simulation::Research::BoostHandle unsubscribe;
    };
    std::vector<RequirementListener> requirements{};
    std::vector<Simulation::Research::BoostHandle> handles{};

    void Initialize(GameCore::Game::IInstance*) override;
    void Subscribe(Simulation::Research::BoostWorld&);
    void Uninitialize() override;
    void Reset();
    void RemoveRequirement(const GameEffects::RequirementSets::SimpleRequirementSet*);
    void TriggerBoost(const Simulation::Research::BoostRule&, const Simulation::Research::BoostPlayer*) const;
    void CheckAirbaseForeignContinent(std::int32_t plot, const Simulation::Research::BoostRule&) const;
    void CheckCoastalCity(const GameCore::City::Instance&, bool copied, const Simulation::Research::BoostRule&) const;
    void CheckGreatPersonCount(const Simulation::Research::BoostUnit&, const Simulation::Research::BoostRule&) const;
    void CheckDistrictMinAppeal(const Simulation::Research::BoostDistrict&, const Simulation::Research::BoostRule&) const;
    void CheckNumImprovements(const Simulation::PlotYield::Plot&, std::int32_t type, const Simulation::Research::BoostRule&) const;
    void CheckNumCitiesFollowingYourReligion(std::int32_t religion, const Simulation::Research::BoostRule&) const;
    void CheckUnitAndImprovement(std::int32_t owner, const Simulation::Research::BoostRule&) const;
    void OnAllianceDeclared(std::int32_t first, std::int32_t second, const Simulation::Research::BoostRule&) const;
    void OnDOW(std::int32_t initiator, std::int32_t target, std::uint32_t war, const Simulation::Research::BoostRule&) const;
    void OnContinentDiscovered(std::int32_t owner, std::int32_t continent, const Simulation::Research::BoostRule&) const;
    void HaveAllianceLevelNum(std::int32_t first, std::int32_t second, const Simulation::Research::BoostRule&) const;
    void CheckGovernmentTier(const Simulation::Research::BoostPlayer*, std::int32_t government, const Simulation::Research::BoostRule&) const;
    void CheckForTwoUnitTypes(const Simulation::Research::BoostUnit&, const Simulation::Research::BoostRule&) const;
    void CheckKillSpecificUnit(const Simulation::Research::BoostCombat&, const Simulation::Research::BoostRule&) const;
    void CheckKillWith(const Simulation::Research::BoostCombat&, const Simulation::Research::BoostRule&) const;
    void CheckNumBarbKills(const Simulation::Research::BoostCombat&, const Simulation::Research::BoostRule&) const;
    void CheckNumBuildings(const GameCore::City::Instance&, std::int32_t building, const Simulation::Research::BoostRule&) const;
    void CheckBuildingMountain(const GameCore::City::Instance&, std::int32_t building, const Simulation::Research::BoostRule&) const;
    void CheckNumThemedBuildings(const GameCore::City::Instance&, std::int32_t building, const Simulation::Research::BoostRule&) const;
    void CheckNumWonders(const GameCore::City::Instance&, std::int32_t building, const Simulation::Research::BoostRule&) const;
    void CheckWonderPastEra(const GameCore::City::Instance&, std::int32_t building, const Simulation::Research::BoostRule&) const;
    void OnBuildingConstructed(const GameCore::City::Instance&, std::int32_t building, const Simulation::Research::BoostRule&) const;
    void CheckNumCities(const Simulation::Research::BoostDistrict&, const Simulation::Research::BoostRule&) const;
    void CheckNumDistricts(const Simulation::Research::BoostDistrict&, const Simulation::Research::BoostRule&) const;
    void CheckNumLandUnits(const Simulation::Research::BoostUnit&, const Simulation::Research::BoostRule&) const;
    void CheckNumArmies(const Simulation::Research::BoostUnit&, const Simulation::Research::BoostRule&) const;
    void CheckNumCorps(const Simulation::Research::BoostUnit&, const Simulation::Research::BoostRule&) const;
    void CheckNumTradeRoutes(Simulation::WorkerCityID, Simulation::WorkerCityID, const Simulation::Research::BoostRule&) const;
    void CheckPercentCivsMetAndDistrict(const Simulation::Research::BoostPlayer&, const Simulation::Research::BoostPlayer*, const Simulation::Research::BoostRule&) const;
    void CheckNumCityStatesMet(const Simulation::Research::BoostPlayer&, const Simulation::Research::BoostPlayer*, const Simulation::Research::BoostRule&) const;
    void CheckUniqueSpecialtyDistricts(std::int32_t owner, const Simulation::Research::BoostRule&) const;
    void OnCampDestroyed(std::int32_t type, const Simulation::Research::BoostUnit&, const Simulation::Research::BoostRule&) const;
    void OnCityPopulationChanged(std::int32_t owner, const Simulation::City&, std::int32_t delta,
                                 const Simulation::Research::BoostRule&) const;
    void OnCivsMet(const Simulation::Research::BoostPlayer&, const Simulation::Research::BoostPlayer&, const Simulation::Research::BoostRule&) const;
    void OnEncounterUnit(std::int32_t owner, std::int32_t type, const Simulation::Research::BoostRule&) const;
    void PlayerResourceCheck(const Simulation::Research::BoostPlayer&, std::int32_t resource,
                             const Simulation::PlotYield::Plot&, const Simulation::Research::BoostRule&) const;
    void OnResearchedTech(std::int32_t owner, Simulation::Research::TechId id, const Simulation::Research::BoostRule&) const;
    void OnCulturvatedCivic(std::int32_t owner, Simulation::Civics::CivicId id, const Simulation::Research::BoostRule&) const;
    void TriggerFromPlayer(std::int32_t owner, const Simulation::Research::BoostRule&) const;
    void TriggerFromPlot(const Simulation::PlotYield::Plot&, const Simulation::Research::BoostRule&) const;
    void TriggerFromUnit(const Simulation::Research::BoostUnit&, const Simulation::Research::BoostRule&) const;
    void OnUnitCreated(const Simulation::Research::BoostUnit&, const Simulation::Research::BoostRule&) const;
    void OnArtifactExtracted(const Simulation::Research::BoostUnit&, const Simulation::Research::BoostRule&) const;

    void TechAcquired(std::int32_t owner, Simulation::Research::TechId id) const;
    void CivicAcquired(std::int32_t owner, Simulation::Civics::CivicId id) const;

private:
    [[nodiscard]] std::optional<Simulation::Research::BoostPlayer> FindPlayer(std::int32_t owner) const;
    [[nodiscard]] bool SameUnit(std::int32_t first, std::int32_t second) const;

public:
    // XP2 declaration 0x2842390
    void PublishTelemetry(const GameCore::Player::Instance * player, const char * systemBoosted);
    void CheckGoldAndUnit(std::int32_t owner, const Simulation::Research::BoostRule& row) const;
    void CheckGoldProfit(std::int32_t owner, const Simulation::Research::BoostRule&) const;
    void CheckNumPolicies(const Simulation::Research::BoostPlayer* player, const Simulation::Research::BoostRule&) const;
    void CheckUnitLevel(const GameCore::Unit::Instance* unit, std::int32_t promotion, const Simulation::Research::BoostRule& row) const;
    void CheckNumCityStatesSuzerain(const Simulation::Research::BoostPlayer* player, const Simulation::Research::BoostRule&) const;
    void CheckNationalPark(std::int32_t owner, Simulation::PlotCoord, const Simulation::Research::BoostRule& row) const;
    void CheckTurnNumber(std::int32_t owner, const Simulation::Research::BoostRule&) const;
    void CheckResourceRevealed(std::int32_t owner, const Simulation::Research::BoostRule&) const;
    void OnResearchAgreement(const GameCore::Player::Instance* first, const GameCore::Player::Instance* second,
                             const Simulation::Research::BoostRule& row) const;
    void OnPolicyEnacted(const Simulation::Research::BoostPlayer* player, std::int32_t policy, const Simulation::Research::BoostRule& row) const;
    void OnHaveMajorityReligion(std::int32_t owner, const Simulation::Research::BoostRule&) const;
};

} // namespace GameCore::Boost
