#pragma once

#include "c6/plot_yield.hpp"
#include "c6/random.hpp"

#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <vector>

namespace c6::initialization { struct StartingUnit; struct Initializer; struct GameSignals; struct GreatPeoplePointsStream; }
namespace c6 { struct PlayerUpkeep; }

namespace c6::great_people {

using Int = std::int32_t;
using Q8 = std::int32_t;
using Entry = plot_yield::TimelineEntry;
inline constexpr Int none = -1;

// Era IDs are resolved collection indexes. Techs, civics and Great People
// use the same chronology comparison, including the tie in favor of first.
// Linux XP2 RVA 0x26ade70
template<class Eras>
[[nodiscard]] Int GetMaxEra(const Eras& eras, Int first, Int second) {
    if (first < 0 || second < 0 || std::size_t(first) >= eras.size()
        || std::size_t(second) >= eras.size()) return none;
    return eras[first].chronology >= eras[second].chronology ? first : second;
}

struct Era {
    Int chronology, base_cost;
};

struct PersonClass {
    Int pseudo_yield = none;
    std::vector<Int> exclusions{};
    std::optional<Int> max_player_instances{};
    bool available_in_timeline = true;
    bool generate_duplicates = false;
    bool has_unit = true;
    bool found_religion = false;
    Int unit = none, district = none; // Collection indices for grants
};

struct Individual {
    Int person_class, era;
    Int action_charges = 0;
    bool birth_modifiers = false; // Resolved nonempty birth modifier query
    std::optional<std::uint32_t> hash{};
};

struct MapLimit {
    Int person_class;
    std::optional<Int> max_world_instances;
};

struct PointRule {
    Int source, person_class, points; // Resolved district or building and whole points
};

struct ProjectPointRule {
    Int project, person_class, points;
    Int model = none, parameter = 0;
};

struct District {
    Int type;
    bool complete = true, pillaged = false;
    Int plot_index = none; // Resolved city plot index
    std::vector<Q8> changes{};
    Int multiplier = 0, adjuster = 0;
    DistrictWork* instance = nullptr; // Live construction and point state, when bound.

    [[nodiscard]] Q8 GetGreatPersonPointChange(Int type) const;
    void ChangeGreatPersonPointChange(Int type, Q8 delta);
    [[nodiscard]] Int GetGreatPersonPointMultiplier() const;
    void ChangeGreatPersonPointMultiplier(Q8 delta);
    [[nodiscard]] Int GetGreatPersonPointAdjuster() const;
    void ChangeGreatPersonPointAdjuster(Q8 delta);
};

struct HappinessBonus {
    Happiness happiness;
    Int person_class, amount;
};

struct CityView {
    std::span<const District> districts{};
    const CityCitizens* citizens = nullptr;
    const CityBuildings* buildings = nullptr;
    Int bonus_percent = 0;
    Happiness happiness = Happiness::None;
    std::span<const HappinessBonus> happiness_bonuses{};
    // Null for a city without CityBuild AI.
    std::vector<Q8>* pseudo_yields = nullptr;
    found_city::Record* record = nullptr; // Live bonus percent and happiness entries.

    [[nodiscard]] Int GetGreatPersonPointBonusPercent() const;
    void ChangeGreatPersonPointBonusPercent(Int delta);
    [[nodiscard]] Q8 GetCityHappinessGreatPersonModifier(Happiness state, Int type) const;
};

struct Player {
    Int id = none;
    bool alive = false;
    std::optional<bool> can_earn_great_people{}; // Absent civilization level
    bool human = true;
    Int government_percent = 0; // Government bonus 0xf8705d00
    std::span<const CityView> cities{};
    // Missing leader or civilization definitions skip both trait tests.
    std::optional<std::vector<Int>> leader_traits{}, civilization_traits{};
    std::function<bool(Int type)> has_spawn_location{};
    plot_yield::Player* plot_player = nullptr; // Owns the shared resource yield modifiers.
};

struct GreatPeople;
struct GreatGrants;

struct GreatPersonEarnedBoost {
    Int person_class;
    bool tech_boost, other_players;
    bool operator==(const GreatPersonEarnedBoost&) const;
};

class GreatPeoplePoints {
public:
    explicit GreatPeoplePoints(GreatPeople& game); // Unattached, before Initialize.
    // Keep definition counts stable between resets.
    GreatPeoplePoints(GreatPeople& game, Player* owner);
    std::uint64_t archive_id = UINT32_MAX;
    void Initialize(Player& owner);
    void Uninitialize();
    void Reset();
    [[nodiscard]] Player* GetPlayer() const;
    [[nodiscard]] Player& EditPlayer();
    void OnProjectAdvanced(Int project, std::uint32_t city, const initialization::Player& listener);
    void OnGreatPersonCreated(const initialization::StartingUnit& unit, Int person, Int yield, Int percent,
                              PlayerUpkeep&, Random& gameplay);
    [[nodiscard]] std::vector<GreatPersonEarnedBoost> GetGreatPersonEarnedBoosts(Int type) const;
    std::vector<GreatPersonEarnedBoost> earned_boosts;
    void AddGreatPersonEarnedBoost(Int type, bool tech_boost, bool other_players);
    void RemoveGreatPersonEarnedBoost(Int type, bool tech_boost, bool other_players);
    [[nodiscard]] bool CanEarnPoints() const;
    [[nodiscard]] bool IsGreatPersonClassNoPoints(Int type) const;
    void SetGreatPersonClassNoPoints(Int type, bool blocked);
    [[nodiscard]] Int GetFreeGreatPersonPoints() const;
    void ChangeFreeGreatPersonPoints(Int delta);
    [[nodiscard]] Int GetPointsRefundPercent() const;
    void ChangePointsRefundPercent(Int delta);
    [[nodiscard]] Int GetPatronageDiscountPercent(Int yield) const;
    void ChangePatronageDiscountPercent(Int yield, Int delta);
    [[nodiscard]] bool IsNoPatronageWith(Int yield) const;
    void SetNoPatronageWith(Int yield, bool blocked);
    [[nodiscard]] Q8 GetPointsTotal(Int type) const;
    void SetPointsTotal(Int type, Q8 amount);
    void ChangePointsTotal(Int type, Q8 delta);
    [[nodiscard]] Q8 GetPointsEarnedThisTurn(Int type) const;
    [[nodiscard]] Q8 GetBonusPointsPerTurn(Int type) const;
    void SetBonusPointsPerTurn(Int type, Q8 amount);
    void ChangeBonusPointsPerTurn(Int type, Q8 delta);
    [[nodiscard]] Int GetBonusPointsPerTurnPercent(Int type) const;
    void ChangeBonusPointsPerTurnPercent(Int type, Int delta);
    [[nodiscard]] Q8 CalculatePointsPerTurn(Int type);
    [[nodiscard]] Q8 GetCachedPointsPerTurn(Int type) const;
    void DoTurn();
    [[nodiscard]] Q8 GetFaithFromUnusedGreatPeoplePoints() const;
    [[nodiscard]] Q8 GetYieldModifierPerEarnedGreatPerson(Int yield) const;
    void SetYieldModifierPerEarnedGreatPerson(Int yield, Q8 amount);
    void ChangeYieldModifierPerEarnedGreatPerson(Int yield, Q8 delta);
    [[nodiscard]] Q8 GetYieldModifierFromEarnedGreatPeople(Int yield) const;

private:
    friend struct initialization::GreatPeoplePointsStream;
    GreatPeople& game;
    Player* player;
    std::vector<Q8> totals, earned, bonus;
    std::vector<Int> bonus_percent, blocked_classes;
    std::vector<Q8> yield_modifiers;
    std::vector<Int> patronage_discounts;
    bool no_faith = false, no_gold = false;
    Int free_points = 0, refund_percent = 0;

    [[nodiscard]] Q8 apply_bonuses(Int type, Q8 total) const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Player::GreatPeoplePoints
public:
    // XP2 declaration 0x2b33f70
    ~GreatPeoplePoints();
#endif // XP2 scaffold
};

struct Rejection {
    Int individual, player;
    Rejection();
    Rejection(Int person, Int owner);
    [[nodiscard]] bool MatchesIndividual(Int person) const;

#if 0 // XP2 scaffold
// GameCore::Game::GreatPeople::RejectionEntry
public:
    // XP2 declaration 0x29ce450
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

struct NewPersonInitializationParameters {
    bool finish_moves, outside_timeline;
    Int yield, percent;
    NewPersonInitializationParameters();
};

struct GuaranteeEntry {
    Int person_class, player, era;
    GuaranteeEntry();
    GuaranteeEntry(Int type, Int recipient, Int required_era);

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Game::GreatPeople::GuaranteeEntry
public:
    // XP2 declaration 0x29ce4d0
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

struct Listeners {
    Listeners() = default;
    Listeners(const Listeners&) = delete;
    Listeners& operator=(const Listeners&) = delete;
    ~Listeners();
    std::function<void()> points{}, game_era{}, player_era{};
    void Clear();
};

struct GreatPeople {
    // Class, individual and era definitions in collection order.
    std::vector<PersonClass> classes{};
    std::vector<Individual> individuals{};
    std::vector<Era> eras{};
    std::vector<PointRule> district_rules{}, citizen_rules{}, building_rules{};
    std::vector<MapLimit> map_limits{};
    std::span<const ProjectDefinition> projects{};
    std::vector<ProjectPointRule> project_rules{}; // Reference order, null class for unresolved rows.
    std::vector<Int> belief_classes{};
    bool has_game = true, has_map_definition = true;
    Int start_era = none, current_era = none, turn = none;
    Economic economic{100};
    Int purchase_divisor = 5, yield_modifier_cap = 30;
    float faith_per_unused_point = 1.0f;
    std::size_t yield_count = 6;
    Random* gameplay = nullptr;

    // Past entries are shared with score and plot yields. Current slots
    // stay indexed by class, including empty slots.
    plot_yield::GreatPeople past{};
    std::vector<Entry> present{};
    std::vector<Rejection> rejections{};
    std::vector<GreatPeoplePoints*> alive{}; // Player manager order
    std::function<void(Int player, Int type, Q8 total, Q8 delta)> points_changed{};
    std::function<void(Int player)> report_points{}; // 0x884c48ce
    std::function<void(Int player)> notify_claim{}; // 0xeb9cfe56
    std::function<void()> report_timeline{}; // 0x49ebbfc5
    // With no live roster the legacy spawn and recruitment callbacks remain available.
    GreatGrants* grants = nullptr;
    std::vector<GuaranteeEntry> guarantees{};
    bool has_game_effects = true;
    std::function<bool(Entry&, Int player)> grant_person{};

    bool timeline_initialized = false;
    initialization::Initializer* parent = nullptr;
    Listeners listeners{};
    std::function<void()> initialize_logging{};
    void Initialize(initialization::Initializer*, bool has_game_eras);
    void Reset();
    void Uninitialize();
    void SubscribeToSignals(bool has_game_eras);
    void UnsubscribeFromSignals();
    void OnGameEraChanged(Int previous, Int next);
    void OnPlayerEraChanged(Int player, Int previous, Int next);

    [[nodiscard]] const Individual* IndividualAt(std::uint32_t key) const;
    [[nodiscard]] const Individual* FindIndividual(std::uint32_t key) const;
    [[nodiscard]] Int GetIndividualTypeIndex(std::uint32_t key) const;
    [[nodiscard]] Int GetIndividualIndex(std::uint32_t key) const;
    [[nodiscard]] Int CountPeopleReceivedByPlayerInEra(Int era, Int player) const;
    [[nodiscard]] Int GetPersonBeenRecruitedBy(Int person) const;
    [[nodiscard]] Int GetLastEra() const;
    [[nodiscard]] Int GetNextEra(Int era) const;
    [[nodiscard]] Int AdjustForGameSpeed(Int cost) const;
    [[nodiscard]] Int CalculatePersonCost(Int type, Int era) const;
    [[nodiscard]] Int CalculateNewPersonEra() const;
    [[nodiscard]] bool IsPersonAnywhereInTimeline(Int person) const;
    [[nodiscard]] bool IsPersonClaimedAnywhereInTimeline(Int person, Int player) const;
    [[nodiscard]] Int CountPeopleAnywhereInTimeline(Int type) const;
    [[nodiscard]] Int GetMaximumPeopleAllowedInTimeline(Int type, bool ignore_map) const;
    void FindNewPeopleCandidates(Int type, Int era, bool ignore_map, Int player,
                                 std::vector<Int>& candidates) const;
    [[nodiscard]] Entry RollNewPerson(Int type, Int era, bool ignore_map, Int player);
    void InitializeTimeline(bool already_initialized);
    bool RemoveAndReplacePerson(Entry& entry);
    [[nodiscard]] const Entry* GetAvailablePersonForClass(Int type) const;
    [[nodiscard]] Entry* EditAvailablePersonForClass(Int type);
    [[nodiscard]] const Entry* GetAvailablePerson(Int person) const;
    [[nodiscard]] Entry* EditAvailablePerson(Int person);
    [[nodiscard]] bool IsClassAvailable(Int type) const;
    [[nodiscard]] Int GetAvailablePersonByClass(Int type) const;
    [[nodiscard]] Int GetAvailablePersonEraByClass(Int type) const;
    [[nodiscard]] Int GetNumActiveClaims(Int player) const;
    [[nodiscard]] Int GetClassOfIndividual(Int person) const;
    [[nodiscard]] bool CanEverEarnClass(const GreatPeoplePoints& points, Int type, bool spawn) const;
    [[nodiscard]] bool CanEverEarnIndividual(const GreatPeoplePoints& points, Int person) const;
    [[nodiscard]] Int GetRecruitCost(const GreatPeoplePoints& points, Int person) const;
    [[nodiscard]] Int GetRejectCost(const GreatPeoplePoints& points, Int person) const;
    [[nodiscard]] bool CanRecruitPerson(const GreatPeoplePoints& points, Int person) const;
    [[nodiscard]] bool CanClaimPerson(const GreatPeoplePoints& points, Int person) const;
    [[nodiscard]] bool CanRejectPerson(const GreatPeoplePoints& points, Int person) const;
    void OnGreatPersonPointsChanged(GreatPeoplePoints* points, Int type, Q8 total, Q8 delta);
    void ClaimPerson(GreatPeoplePoints& points, Int person);
    void RecruitPerson(GreatPeoplePoints& points, Int person);
    [[nodiscard]] PlotCoord GetBestSpawnLocation(Int type, Int player) const;
    [[nodiscard]] bool HasPassiveEffect(Int person) const;
    bool CreatePerson(Int player, std::uint32_t key, const PlotCoord& location);
    bool GrantPerson(Entry& entry, Int player, NewPersonInitializationParameters parameters = {});
    bool AwardFreePersonByClass(Int player, Int type);
    void AddGuarantee(Int player, Int type, Int era);
    void CheckGuarantees(Int era, Int player);
    [[nodiscard]] Int GetPatronizeCost(const GreatPeoplePoints&, Int person, Int yield) const;
    [[nodiscard]] bool CanPatronizePerson(const GreatPeoplePoints&, Int person, Int yield) const;
    void PatronizePerson(GreatPeoplePoints&, Int person, Int yield);
    void RejectPerson(GreatPeoplePoints& points, Int person);
    void CheckLapsedClaims();

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>
public:
    // XP2 declaration 0x2246c80
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> &&);
    // XP2 declaration 0x2248f10
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a1710
    void clear();
    // XP2 declaration 0x22d7ff0
    void reserve(uint32_t count);
    // XP2 declaration 0x22d8030
    void push_back(GameCore::Definition::GreatPersonIndividual * value);
    // XP2 declaration 0x2295f70
    c6::great_people::GreatPeople::iterator begin();
    // XP2 declaration 0x25c5b70
    c6::great_people::GreatPeople::const_iterator begin() const;
    // No separate body
    c6::great_people::GreatPeople::const_iterator cbegin() const;
    // XP2 declaration 0x2295f80
    c6::great_people::GreatPeople::iterator end();
    // XP2 declaration 0x25c5b80
    c6::great_people::GreatPeople::const_iterator end() const;
    // No separate body
    c6::great_people::GreatPeople::const_iterator cend() const;
    // XP2 declaration 0x228cc80
    const GameCore::Definition::GreatPersonIndividual * AtRow(int32_t rowid) const;
    // No separate body
    const GameCore::Definition::GreatPersonIndividual * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x205b740  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x205b730  stock catalog-lookup
    uint32_t GetCount() const;
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Game::GreatPeople
public:
    // XP2 declaration 0x29ce530  stock constructor
    GreatPeople();
    // XP2 declaration 0x29ce810
    // XP2 declaration 0x29ce8a0
    virtual ~GreatPeople();  // virtual slot 0
    // No separate body
    GreatPeople(const GameCore::Game::GreatPeople &);
    // No separate body
    GameCore::Game::GreatPeople & operator=(const GameCore::Game::GreatPeople &);
    // XP2 declaration 0x29d0d70
    void GetEarnConditionsText(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual, String::Basic & sText) const;
    // XP2 declaration 0x29d0e10
    void GetActionNameText(GameCore::GreatPersonIndividualTypes eIndividual, String::Basic & sText, bool bIncludePastGreatWorks) const;
    // XP2 declaration 0x29d0fb0
    void GetActionUsageText(GameCore::GreatPersonIndividualTypes eIndividual, String::Basic & sText, bool bIncludePastGreatWorks) const;
    // XP2 declaration 0x29d1c90
    void GetActionEffectText(GameCore::GreatPersonIndividualTypes eIndividual, String::Basic & sText, bool bIncludePastGreatWorks) const;
    // XP2 declaration 0x29d20e0
    void GetPassiveNameText(GameCore::GreatPersonIndividualTypes eIndividual, String::Basic & sText) const;
    // XP2 declaration 0x29d2240
    void GetPassiveEffectText(GameCore::GreatPersonIndividualTypes eIndividual, String::Basic & sText) const;
private:
    // XP2 declaration 0x29ceaa0
    void InitializeLogging() const;
    // XP2 declaration 0x29d3040
    void LogPersonGrantedToPlayer(const c6::great_people::GreatPeople::TimelineEntry & kEntry) const;
    // XP2 declaration 0x29d2e40
    void LogPersonAddedToPresentTimeline(const c6::great_people::GreatPeople::TimelineEntry & kEntry) const;
    // XP2 declaration 0x29d32c0
    void LogEvent(const char * sEvent, const c6::great_people::GreatPeople::TimelineEntry & kEntry) const;
#endif // XP2 scaffold
};

// Native construction order differs from the shared aggregate's storage order.
[[nodiscard]] Entry NewTimelineEntry();
[[nodiscard]] Entry NewTimelineEntry(Int person, Int type, Int era, Int cost);
[[nodiscard]] Int ChooseAtRandom(std::span<const Int> candidates, Random& gameplay);

} // namespace c6::great_people

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Game::GreatPeople::TimelineEntry
namespace GameCore::Game {
struct GreatPeople::TimelineEntry {
public:
    // XP2 declaration 0x29ce2d0
    AutoVariableString toString() const;
    // XP2 declaration 0x29ce340
    String::Basic toLogString() const;
    GameCore::GreatPersonIndividualTypes m_eIndividual;  // offset 0x0
    GameCore::GreatPersonClassTypes m_eClass;  // offset 0x4
    GameCore::EraTypes m_eEra;  // offset 0x8
    int m_iCost;  // offset 0xc
    GameCore::PlayerTypes m_eClaimant;  // offset 0x10
    int m_iTurnGranted;  // offset 0x14
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Rules::Era::Shared::Instance
namespace GameCore::Rules::Era::Shared {
class Instance {
public:
    // XP2 declaration 0x26adc10
    Instance();
    // XP2 declaration 0x26adfb0  stock game-access
    GameCore::EraTypes GetEraOfPrereqs(GameCore::DistrictTypes district);
    // XP2 declaration 0x26ae150
    GameCore::EraTypes GetEraOfPrereqs(GameCore::PolicyTypes policy);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>
namespace GameCore::Utilities {
class WeightedVector<GameCore::GreatPersonIndividualTypes, 10> {
private:
    /* template argument T = GameCore::GreatPersonIndividualTypes */
    /* template argument Nui = 10 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::WeightedElement, 10>;
    using iterator = GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::WeightedElement *;
public:
    // XP2 declaration 0x29d4200
    WeightedVector();
    // XP2 declaration 0x29d4270
    ~WeightedVector();
    // No separate body
    const GameCore::GreatPersonIndividualTypes & GetElement(unsigned int) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // No separate body
    int GetTotalWeight();
    // XP2 declaration 0x29d41c0
    unsigned int push_back(const GameCore::GreatPersonIndividualTypes & element, int iWeight);
    // XP2 declaration 0x29d4190
    void clear();
    // No separate body
    void resize(uint);
    // No separate body
    void reserve(uint);
    // XP2 declaration 0x29d4210
    int size() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::const_iterator begin() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::iterator erase(GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    GameCore::GreatPersonIndividualTypes ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::GreatPersonIndividualTypes RemoveAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::GreatPersonIndividualTypes ChooseByWeight(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::GreatPersonIndividualTypes ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::WeightedElement
namespace GameCore::Utilities {
struct WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::WeightedElement {
public:
    // XP2 declaration 0x29d9330
    WeightedElement();
    // XP2 declaration 0x29d94b0
    WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::WeightedElement & source);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
    GameCore::GreatPersonIndividualTypes m_Element;  // offset 0x0
    int m_iWeight;  // offset 0x4
    // No separate body
    bool operator<(const GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::WeightedElement &) const;
};
}
#endif // XP2 scaffold
