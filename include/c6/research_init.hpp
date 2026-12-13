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

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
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
    // XP2 declaration 0x2842da0  stock behavior
    void CheckAirbaseForeignContinent(const GameCore::Map::Plot::Instance * plot, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2842ed0  stock behavior
    void CheckCoastalCity(const GameCore::City::Instance * city, bool bCopiedCity, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843050
    void CheckGoldAndUnit(GameCore::PlayerTypes ePlayer, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843100
    void CheckGoldProfit(GameCore::PlayerTypes ePlayer, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843160  stock behavior
    void CheckGreatPersonCount(const GameCore::Unit::Instance * unit, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843570  stock behavior
    void CheckNumBuildings(const GameCore::City::Instance * city, GameCore::BuildingTypes building, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843620  stock behavior
    void CheckBuildingMountain(const GameCore::City::Instance * city, GameCore::BuildingTypes building, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843750  stock behavior
    void CheckDistrictMinAppeal(const GameCore::District::Instance * district, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843940  stock behavior
    void CheckNumImprovements(GameCore::Map::Plot::Instance * plot, GameCore::ImprovementTypes eImprovement, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843af0
    void CheckNumPolicies(GameCore::Player::Instance * pPlayer, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843b50  stock behavior
    void CheckNumThemedBuildings(const GameCore::City::Instance * city, GameCore::BuildingTypes building, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843c30  stock behavior
    void CheckNumWonders(const GameCore::City::Instance * city, GameCore::BuildingTypes building, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843c90  stock behavior
    void CheckWonderPastEra(const GameCore::City::Instance * city, GameCore::BuildingTypes building, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843d60
    void CheckUnitLevel(const GameCore::Unit::Instance * unit, GameCore::UnitPromotionTypes promotion, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843fb0
    void CheckNumCityStatesSuzerain(GameCore::Player::Instance * pPlayer, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844070
    void CheckNationalPark(GameCore::PlayerTypes ePlayer, GameCore::PlotCoord plotcoord, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x28440a0  stock behavior
    void CheckNumCitiesFollowingYourReligion(GameCore::ReligionTypes religion, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844120
    void CheckTurnNumber(const GameCore::Player::Instance * player, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844180
    void CheckResourceRevealed(const GameCore::Player::Instance * player, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844300  stock behavior
    void CheckUnitAndImprovement(GameCore::PlayerTypes ePlayer, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x28444b0  stock behavior
    void OnBuildingConstructed(const GameCore::City::Instance * city, GameCore::BuildingTypes building, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844750  stock behavior
    void OnAllianceDeclared(const GameCore::Player::Instance * pPlayerOne, const GameCore::Player::Instance * pPlayerTwo, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x28447e0
    void OnResearchAgreement(const GameCore::Player::Instance * pPlayerOne, const GameCore::Player::Instance * pPlayerTwo, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844690  stock behavior
    void OnDOW(const GameCore::Player::Instance * pInitiator, const GameCore::Player::Instance * pTarget, GameCore::WarTypes eWarType, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844c20
    void OnPolicyEnacted(GameCore::Player::Instance * pPlayer, GameCore::PolicyTypes policy, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844e70
    void OnHaveMajorityReligion(GameCore::City::Instance * city, GameCore::ReligionTypes eReligion, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844ec0  stock behavior
    void OnContinentDiscovered(GameCore::PlayerTypes player, GameCore::ContinentTypes continent, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844f00  stock behavior
    void HaveAllianceLevelNum(GameCore::PlayerTypes ePlayer1, GameCore::PlayerTypes ePlayer2, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2845060  stock behavior
    void CheckGovernmentTier(GameCore::Player::Instance * pPlayer, GameCore::GovernmentTypes eGovernment, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2842390
    void PublishTelemetry(const GameCore::Player::Instance * player, const char * systemBoosted);
#endif // XP2 scaffold
};

} // namespace c6::research

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Utilities::WeightedVector<FixedPointT<8>, 1>
namespace GameCore::Utilities {
class WeightedVector<FixedPointT<8>, 1> {
private:
    /* template argument T = FixedPointT<8> */
    /* template argument Nui = 1 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<FixedPointT<8>, 1>::WeightedElement, 1>;
    using iterator = GameCore::Utilities::WeightedVector<FixedPointT<8>, 1>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<FixedPointT<8>, 1>::WeightedElement *;
public:
    // XP2 declaration 0x297ac90
    WeightedVector();
    // XP2 declaration 0x297ae60
    ~WeightedVector();
    // No separate body
    const FixedPointT<8> & GetElement(unsigned int) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // No separate body
    int GetTotalWeight();
    // XP2 declaration 0x297ad10
    unsigned int push_back(const FixedPointT<8> & element, int iWeight);
    // No separate body
    void clear();
    // No separate body
    void resize(uint);
    // No separate body
    void reserve(uint);
    // XP2 declaration 0x297ad60
    int size() const;
    // No separate body
    GameCore::Utilities::WeightedVector<FixedPointT<8>, 1>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<FixedPointT<8>, 1>::const_iterator begin() const;
    // No separate body
    GameCore::Utilities::WeightedVector<FixedPointT<8>, 1>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<FixedPointT<8>, 1>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<FixedPointT<8>, 1>::iterator erase(GameCore::Utilities::WeightedVector<FixedPointT<8>, 1>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    FixedPointT<8> ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    FixedPointT<8> RemoveAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    FixedPointT<8> ChooseByWeight(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    FixedPointT<8> ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<FixedPointT<8>, 1>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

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
