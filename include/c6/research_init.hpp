#pragma once

#include "c6/civics.hpp"
#include "c6/requirements.hpp"

namespace c6::builder { struct World; }
namespace c6::diplomacy { struct DiplomaticRelations; }
namespace c6::religion { struct GameReligion; }
namespace c6::policies { struct Rules; }
namespace c6::found_city { struct Record; }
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
    std::int32_t building = -1;
    std::optional<std::uint32_t> government_tier_hash{};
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

    const initialization::Player* roster = nullptr;

    [[nodiscard]] std::int32_t GetNumUniqueDistrictsCompleted(bool specialty) const;
};

// Signals whose remaining Boost::Manager callbacks need host bindings.
enum class BoostSignal {
    gold_changed,
    unit_created, unit_promoted, government_changed, policy_enacted,
    city_religion_changed,
    research_agreement, player_activation,
    suzerain_changed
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
    // Bind construction directly to the game when available.
    initialization::GameSignals* game_signals = nullptr;
    // Adapter for builder::World::OnImprovementConstructed.
    std::function<void(const plot_yield::Plot&, std::int32_t, const BoostRule&)> improvement{};
    const builder::World* build = nullptr;
    std::span<const std::int32_t> district_air_slots{};
    religion::GameReligion* religions = nullptr;
    const diplomacy::DiplomaticRelations* relations = nullptr;
    const policies::Rules* policies = nullptr;
    std::span<const std::uint32_t> government_tier_hashes{};
};

// Local game signals retain only the arguments read by these listeners.
struct BoostSignals {
    using Id = std::int32_t;
    requirements::Signal<Id, Id> technology, civic, unit_encountered;
    requirements::Signal<found_city::Record*, Id, Id, bool> building_constructed;
    requirements::Signal<const found_city::Record&, Id> building_themed;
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
    requirements::Signal<found_city::Record*, bool> city_built;
    requirements::Signal<Id, Id> continent_discovered, alliance_declared, alliance_level_changed,
        government_enacted;
    requirements::Signal<Id, Id, std::uint32_t, bool> war_declared;
    requirements::Signal<const BoostUnit&> great_person_created;
    requirements::Signal<Id> city_changed_religion;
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
    void CheckAirbaseForeignContinent(std::int32_t plot, const BoostRule&) const;
    void CheckCoastalCity(const found_city::Record&, bool copied, const BoostRule&) const;
    void CheckGreatPersonCount(const BoostUnit&, const BoostRule&) const;
    void CheckDistrictMinAppeal(const BoostDistrict&, const BoostRule&) const;
    void CheckNumImprovements(const plot_yield::Plot&, std::int32_t type, const BoostRule&) const;
    void CheckNumCitiesFollowingYourReligion(std::int32_t religion, const BoostRule&) const;
    void CheckUnitAndImprovement(std::int32_t owner, const BoostRule&) const;
    void OnAllianceDeclared(std::int32_t first, std::int32_t second, const BoostRule&) const;
    void OnDOW(std::int32_t initiator, std::int32_t target, std::uint32_t war, const BoostRule&) const;
    void OnContinentDiscovered(std::int32_t owner, std::int32_t continent, const BoostRule&) const;
    void HaveAllianceLevelNum(std::int32_t first, std::int32_t second, const BoostRule&) const;
    void CheckGovernmentTier(const BoostPlayer*, std::int32_t government, const BoostRule&) const;
    void CheckForTwoUnitTypes(const BoostUnit&, const BoostRule&) const;
    void CheckKillSpecificUnit(const BoostCombat&, const BoostRule&) const;
    void CheckKillWith(const BoostCombat&, const BoostRule&) const;
    void CheckNumBarbKills(const BoostCombat&, const BoostRule&) const;
    void CheckNumBuildings(const found_city::Record&, std::int32_t building, const BoostRule&) const;
    void CheckBuildingMountain(const found_city::Record&, std::int32_t building, const BoostRule&) const;
    void CheckNumThemedBuildings(const found_city::Record&, std::int32_t building, const BoostRule&) const;
    void CheckNumWonders(const found_city::Record&, std::int32_t building, const BoostRule&) const;
    void CheckWonderPastEra(const found_city::Record&, std::int32_t building, const BoostRule&) const;
    void OnBuildingConstructed(const found_city::Record&, std::int32_t building, const BoostRule&) const;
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

#if 0 // XP2 scaffold
// GameCore::Boost::Manager
public:
    // XP2 declaration 0x2849900  stock constructor
    BoostManager();
    // XP2 declaration 0x2849d10
    // XP2 declaration 0x2849d40
    virtual ~BoostManager();  // virtual slot 0
    // XP2 declaration 0x283ea20
    static const GameCore::Boost::Manager & Get();
    // XP2 declaration 0x283ea40  stock game-access
    static GameCore::Boost::Manager & Edit();
    // XP2 declaration 0x283ea60
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x283eae0
    static GameCore::Boost::Manager * CreateComponent();
    // XP2 declaration 0x283eb70
    const GameCore::Game::Instance & GetParent() const;
    // XP2 declaration 0x283eb80  stock game-access
    GameCore::Game::Instance & EditParent();
private:
    // XP2 declaration 0x2843050
    void CheckGoldAndUnit(GameCore::PlayerTypes ePlayer, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843100
    void CheckGoldProfit(GameCore::PlayerTypes ePlayer, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843af0
    void CheckNumPolicies(GameCore::Player::Instance * pPlayer, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843d60
    void CheckUnitLevel(const GameCore::Unit::Instance * unit, GameCore::UnitPromotionTypes promotion, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843fb0
    void CheckNumCityStatesSuzerain(GameCore::Player::Instance * pPlayer, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844070
    void CheckNationalPark(GameCore::PlayerTypes ePlayer, GameCore::PlotCoord plotcoord, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844120
    void CheckTurnNumber(const GameCore::Player::Instance * player, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844180
    void CheckResourceRevealed(const GameCore::Player::Instance * player, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x28447e0
    void OnResearchAgreement(const GameCore::Player::Instance * pPlayerOne, const GameCore::Player::Instance * pPlayerTwo, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844c20
    void OnPolicyEnacted(GameCore::Player::Instance * pPlayer, GameCore::PolicyTypes policy, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844e70
    void OnHaveMajorityReligion(GameCore::City::Instance * city, GameCore::ReligionTypes eReligion, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2842390
    void PublishTelemetry(const GameCore::Player::Instance * player, const char * systemBoosted);
#endif // XP2 scaffold
};

} // namespace c6::research

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<FixedPointT<8>, 1>::WeightedElement
namespace GameCore::Utilities {
struct WeightedVector<FixedPointT<8>, 1>::WeightedElement {
public:
    // XP2 declaration 0x297f860
    WeightedElement();
    // XP2 declaration 0x297f9f0
    WeightedElement(const GameCore::Utilities::WeightedVector<FixedPointT<8>, 1>::WeightedElement & source);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
    FixedPointT<8> m_Element;  // offset 0x0
    int m_iWeight;  // offset 0x4
    // No separate body
    bool operator<(const GameCore::Utilities::WeightedVector<FixedPointT<8>, 1>::WeightedElement &) const;
};
}
#endif // XP2 scaffold
