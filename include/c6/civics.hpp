#pragma once

#include "c6/research.hpp"

#include <array>
#include <bitset>
#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <span>
#include <string>
#include <utility>
#include <vector>

namespace c6 { struct PlayerDistrictProduction; struct ZoningDefinition; }
namespace c6::initialization { struct Player; }
namespace c6::relics { struct Culture; }
namespace c6::tourism { struct City; struct Player; }
namespace c6::culture_operations { struct NationalParks; }
namespace c6::policies {
struct Rules;
struct PlayerPolicies;
struct Context;
enum class Signal;
}

namespace c6::initialization { struct GameSignals; struct Initializer; }

namespace c6::civics {

using CivicId = std::int32_t;
inline constexpr CivicId no_civic = -1;

struct Civic {
    std::int32_t cost;
    std::int32_t era = -1;
    bool repeatable = false;
    bool hidden_until_prereq_complete = false;
    // Definition references and matching random costs in collection order.
    std::vector<CivicId> prerequisites{};
    bool random_prereqs = false;
    std::vector<std::int32_t> random_costs{};
    bool present = true;
    // Optional ordered Boosts row indices. A negative index is a null reference.
    // Without a collection, derive the references from matching rows.
    std::optional<std::vector<std::int32_t>> boost_refs{};
    std::uint32_t hash = 0;
    std::string type_name{};
    void SetCivicType(const char* name);

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Definition::Civic
public:
    // XP2 declaration 0x2228540
    Civic();
    // XP2 declaration 0x22799e0
    // XP2 declaration 0x2279ac0
    virtual ~Civic();  // virtual slot 0
    // No separate body
    Civic(const GameCore::Definition::Civic &);
    // No separate body
    Civic(GameCore::Definition::Civic &&);
    // No separate body
    GameCore::Definition::Civic & operator=(const GameCore::Definition::Civic &);
    // No separate body
    GameCore::Definition::Civic & operator=(GameCore::Definition::Civic &&);
    // XP2 declaration 0x210bf90
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22286a0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x1fccdd0  stock catalog-id
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b5ec0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x20172a0  stock catalog-id
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b2a0  stock catalog-id
    const char * GetTypeName() const;
    // No separate body
    const char * GetAdvisorType() const;
    // XP2 declaration 0x21ef140
    void SetAdvisorType(const char * advisorType);
    // XP2 declaration 0x2832d40  stock definition
    bool IsBarbarianFree() const;
    // XP2 declaration 0x22286b0
    void SetIsBarbarianFree(bool barbarianFree);
    // XP2 declaration 0x1fcebc0  stock definition
    const char * GetCivicType() const;
    // XP2 declaration 0x297acd0  stock definition
    uint32 GetCivicTypeHash() const;
    // XP2 declaration 0x20a0e60  stock definition
    int32 GetCost() const;
    // XP2 declaration 0x22286c0
    void SetCost(int32 cost);
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x21ef1e0
    void SetDescription(const char * description);
    // XP2 declaration 0x2baaa90  stock definition
    bool IsEmbarkAll() const;
    // XP2 declaration 0x22286d0
    void SetIsEmbarkAll(bool embarkAll);
    // XP2 declaration 0x2baaaa0  stock definition
    const char * GetEmbarkUnitType() const;
    // XP2 declaration 0x21ef240
    void SetEmbarkUnitType(const char * embarkUnitType);
    // XP2 declaration 0x21e3a60  stock definition
    const char * GetEraType() const;
    // XP2 declaration 0x21ef2a0
    void SetEraType(const char * eraType);
    // XP2 declaration 0x21e3a50
    const char * GetName() const;
    // XP2 declaration 0x21ef2c0
    void SetName(const char * name);
    // XP2 declaration 0x2035480  stock definition
    bool IsRepeatable() const;
    // XP2 declaration 0x22286e0
    void SetIsRepeatable(bool repeatable);
    // No separate body
    GameCore::Optional<int> GetUITreeRow() const;
    // XP2 declaration 0x22286f0
    void SetUITreeRow(const GameCore::Optional<int> & uITreeRow);
    // XP2 declaration 0x1fcc9f0  stock definition
    const GameCore::Definition::BoostReferenceCollection & GetBoostCollectionRef() const;
    // XP2 declaration 0x2288020
    void SetBoostCollectionRef(GameCore::Definition::BoostReferenceCollection && boostCollectionRef);
    // XP2 declaration 0x21d5620
    const GameCore::Definition::BuildingReferenceCollection & GetBuildingCollectionReference() const;
    // XP2 declaration 0x22880e0
    void SetBuildingCollectionReference(GameCore::Definition::BuildingReferenceCollection && buildingCollectionReference);
    // XP2 declaration 0x21d5630
    const GameCore::Definition::DistrictReferenceCollection & GetDistrictCollectionReference() const;
    // XP2 declaration 0x2288370
    void SetDistrictCollectionReference(GameCore::Definition::DistrictReferenceCollection && districtCollectionReference);
    // XP2 declaration 0x20de400  stock definition
    const GameCore::Definition::Era * GetEraReference() const;
    // XP2 declaration 0x2288430
    void SetEraReference(const GameCore::Definition::Era * eraReference);
    // XP2 declaration 0x20363d0
    const GameCore::Definition::GovernmentReferenceCollection & GetGovernmentCollection() const;
    // XP2 declaration 0x2288720
    void SetGovernmentCollection(GameCore::Definition::GovernmentReferenceCollection && governmentCollection);
    // No separate body
    const GameCore::Definition::Improvement_TourismReferenceCollection & GetImprovementTourismCollection() const;
    // XP2 declaration 0x2288aa0
    void SetImprovementTourismCollection(GameCore::Definition::Improvement_TourismReferenceCollection && improvementTourismCollection);
    // No separate body
    const GameCore::Definition::UnitReferenceCollection & GetMandatoryObsoleteCivicCollection() const;
    // XP2 declaration 0x2288b60
    void SetMandatoryObsoleteCivicCollection(GameCore::Definition::UnitReferenceCollection && mandatoryObsoleteCivicCollection);
    // No separate body
    const GameCore::Definition::UnitReferenceCollection & GetObsoleteCivicCollection() const;
    // XP2 declaration 0x2288b90
    void SetObsoleteCivicCollection(GameCore::Definition::UnitReferenceCollection && obsoleteCivicCollection);
    // XP2 declaration 0x2036490
    const GameCore::Definition::PolicyReferenceCollection & GetPolicyCollection() const;
    // XP2 declaration 0x2288e20
    void SetPolicyCollection(GameCore::Definition::PolicyReferenceCollection && policyCollection);
    // XP2 declaration 0x25200d0  stock definition
    const GameCore::Definition::CivicPrereqReferenceCollection & GetPrereqCivicCollection() const;
    // XP2 declaration 0x22891a0
    void SetPrereqCivicCollection(GameCore::Definition::CivicPrereqReferenceCollection && prereqCivicCollection);
    // No separate body
    const GameCore::Definition::StartingCivicReferenceCollection & GetStartingCivicCollection() const;
    // XP2 declaration 0x2289520
    void SetStartingCivicCollection(GameCore::Definition::StartingCivicReferenceCollection && startingCivicCollection);
    // XP2 declaration 0x21d55d0
    const GameCore::Definition::UnitReferenceCollection & GetUnitCollection() const;
    // XP2 declaration 0x22895e0
    void SetUnitCollection(GameCore::Definition::UnitReferenceCollection && unitCollection);
    // XP2 declaration 0x231b270
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
#endif // XP2 scaffold
};

struct CivicNode {
    CivicId type = no_civic;
    bool active = true;
    std::int32_t cost_q8 = -256;
    std::vector<CivicId> prerequisites{};
    [[nodiscard]] CivicId GetType() const;
    [[nodiscard]] bool IsActive() const;
    [[nodiscard]] std::int32_t GetCost() const;
    [[nodiscard]] const std::vector<CivicId>& GetPrereqs() const;
    void AddPrereq(CivicId id);

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Game::CivicNode
public:
    // XP2 declaration 0x297ae50
    ~CivicNode();
    // XP2 declaration 0x297b730
    GameCore::Game::CivicNode & operator=(const GameCore::Game::CivicNode &);
    // XP2 declaration 0x297b860
    CivicNode(const GameCore::Game::CivicNode &);
    // XP2 declaration 0x297bb80
    CivicNode(GameCore::Game::CivicNode &&);
    // XP2 declaration 0x297bcf0
    GameCore::Game::CivicNode & operator=(GameCore::Game::CivicNode &&);
    // XP2 declaration 0x29773f0
    CivicNode();
    // XP2 declaration 0x2977420
    CivicNode(GameCore::CivicTypes eType, bool bActive, GameCore::FixedPoint xCost);
    // XP2 declaration 0x2977500
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

struct Era {
    std::int32_t chronology;
    std::vector<CivicId> civics{};
};

using Requirement = research::BoostRequirement;

struct Boost {
    CivicId civic;
    std::int32_t percent;
    // Resolved prerequisites of the referenced units, building, improvement and district.
    std::vector<Requirement> requirements{};
    research::TechId boosting_tech = research::no_tech;
    std::int32_t boost_kind = -1;
    std::int32_t num_items = 0;
};

struct GameCulture final : components::Component {
    explicit GameCulture(std::int32_t speed_percent = 100);

    std::vector<Civic> definitions;
    // One nullable PrereqCivic name per unit or improvement in collection order.
    std::vector<std::optional<std::string>> unit_civics, improvement_civics;
    std::vector<std::int32_t> great_work_object_types;
    std::vector<CivicNode> nodes;
    std::vector<CivicId> iteration;
    std::vector<Boost> boosts;
    std::vector<Era> eras;
    std::int32_t current_era = -1;
    std::int32_t after_era_percent_change = 20;
    std::int32_t before_era_percent_change = -20;
    std::int32_t culture_per_citizen = 100;
    std::int32_t tourism_to_move_citizen = 200;
    std::int32_t different_religion_reduction = 50;
    std::int32_t trade_route_bonus = 25;
    std::int32_t open_borders_bonus = 25;
    std::int32_t conflicting_government_multiplier = 1;

    // The game and its Great Work storage share the gameplay stream.
    relics::Culture* works = nullptr;
    using Lookup = std::function<std::int32_t(std::uint32_t)>;
    Lookup slot_index{}, object_index{};
    void Initialize() override;
    void InitializeNewGame() override;
    void InitializePostLoad() override;
    void Uninitialize() override;
    [[nodiscard]] const Civic* FindCivic(std::uint32_t key) const;
    void ValidateCivics();
    void ClearCivics();
    void Reset();
    void InitializeNewGame(Random& gameplay, bool game_present = true);
    void BuildCivics(Random& gameplay, bool game_present = true);
    [[nodiscard]] std::int32_t GetNumCivics() const;
    [[nodiscard]] CivicNode* EditCivicNode(CivicId id);
    [[nodiscard]] const CivicNode* GetCivicNode(CivicId id) const;
    [[nodiscard]] std::span<const CivicId> GetCivicPrerequisites(CivicId id) const;
    [[nodiscard]] bool HasCivic(CivicId id) const;
    [[nodiscard]] std::int32_t GetCivicCost(CivicId id, bool base_cost = false) const;
    [[nodiscard]] bool HasBoost(CivicId id) const;
    [[nodiscard]] std::int32_t GetBoostValue(const Boost& boost) const;

private:
    Economic economic_;

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>
public:
    // XP2 declaration 0x22466d0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic> &&);
    // XP2 declaration 0x2249a70
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x229ef40
    void clear();
    // XP2 declaration 0x22b5e90
    void reserve(uint32_t count);
    // XP2 declaration 0x22b5ed0
    void push_back(GameCore::Definition::Civic * value);
    // XP2 declaration 0x2287d40
    c6::civics::GameCulture::iterator begin();
    // XP2 declaration 0x203b150
    c6::civics::GameCulture::const_iterator begin() const;
    // No separate body
    c6::civics::GameCulture::const_iterator cbegin() const;
    // XP2 declaration 0x2287d50
    c6::civics::GameCulture::iterator end();
    // XP2 declaration 0x203b160
    c6::civics::GameCulture::const_iterator end() const;
    // No separate body
    c6::civics::GameCulture::const_iterator cend() const;
    // XP2 declaration 0x1fcc9d0  stock catalog-lookup
    const GameCore::Definition::Civic * At(uint32_t index) const;
    // XP2 declaration 0x210bf40
    const GameCore::Definition::Civic * AtRow(int32_t rowid) const;
    // No separate body
    const GameCore::Definition::Civic * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x2017410  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x2017400  stock catalog-lookup
    uint32_t GetCount() const;
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Game::Culture
public:
    // XP2 declaration 0x29772c0  stock game-access
    static const GameCore::Game::Culture & Get();
    // XP2 declaration 0x29772e0  stock game-access
    static GameCore::Game::Culture & Edit();
    // XP2 declaration 0x2977300
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2977380
    static GameCore::Game::Culture * CreateComponent();
    // XP2 declaration 0x2977680  stock constructor
    GameCulture();
    // XP2 declaration 0x2977850
    // XP2 declaration 0x29778b0
    virtual ~GameCulture();  // virtual slot 0
    // No separate body
    GameCulture(const GameCore::Game::Culture &);
    // No separate body
    GameCore::Game::Culture & operator=(const GameCore::Game::Culture &);
    // XP2 declaration 0x21dffe0
    eastl::vector<GameCore::CivicTypes, eastl::allocator>::const_iterator begin() const;
    // XP2 declaration 0x21dfff0
    eastl::vector<GameCore::CivicTypes, eastl::allocator>::const_iterator end() const;
    // XP2 declaration 0x27467b0
    const GameCore::Game::CivicList & GetActiveCivics() const;
#endif // XP2 scaffold
};

namespace detail {
[[nodiscard]] bool MatchesCivic(const CivicNode&, CivicId);
[[nodiscard]] bool InvalidCivicNode(const GameCulture&, const CivicNode&);
[[nodiscard]] bool InvalidIterationCivic(const GameCulture&, CivicId);
[[nodiscard]] bool InvalidCivicPrereq(const GameCulture&, CivicId);
[[nodiscard]] bool UnitCivicMatches(const Civic&, std::uint32_t hash);
[[nodiscard]] bool ImprovementCivicMatches(const Civic&, std::uint32_t hash);
void RemoveByValue(std::vector<CivicId>& queue, CivicId id);
void Remove(std::vector<CivicId>& queue, std::span<const CivicId> other);

struct WeightedElement {
    CivicId id;
    std::int32_t weight;
    bool operator==(const WeightedElement&) const = default;
};
using Pool = std::vector<WeightedElement>;
Pool::iterator Erase(Pool& pool, std::size_t index);
CivicId RemoveAtRandom(Pool& pool, Random& gameplay);
}  // namespace detail

enum class InsertMode { Replace, Front, Back };
enum class PlayerKind { Major, Barbarian, Other };

struct CultureInputs {
    bool in_anarchy = false;
    std::span<const std::int32_t> cities_q8{};
    std::int32_t beliefs_q8 = 0;
    std::int32_t tokens_q8 = 0;
    std::int32_t tributaries_q8 = 0;
    std::int32_t delegations = 0;  // Whole yield.
    std::int32_t embassies = 0;
    std::int32_t tributaries_percent_q8 = 0;
    std::int32_t great_people_percent_q8 = 0;
    std::int32_t alliances_q8 = 0;  // Amount converted into a modifier after the other steps.
    // Live cities in owner order take precedence over the resolved Q8 array.
    std::span<const CityYields* const> cities{};
};

enum class Report : std::uint32_t {
    culture_changed = 0x8aba2360,
    queue_changed = 0xac2769a3,
    progress_changed = 0xc5613042,
    completed = 0x87667464,
    completed_notification = 0xb73826b0,
    anarchy_started = 0x862d3681,
    civic_completion_changed = 0x0a981150,
    policy_unlocked = 0x607bbe26,
    policy_locked = 0x20abbc3b,
    policy_obsoleted = 0xd127ff37,
    policy_changed = 0x44855c91,
    policies_changed = 0xd559f80d,
    anarchy_ended = 0x77838837,
    government_changed = 0x90fb33e4,
    consider_government = 0xb6bfb191,
    fill_civic_slot = 0x6331a2b6,
    choose_civic = 0xe1d3d3ac,
    culture_turn = 0x80f1366d,
    my_dominant_culture = 0xf813f600,
    other_dominant_culture = 0x14b5c70d,
    my_victory_soon = 0xe5c810ca,
    other_victory_soon = 0x63eaf28c
};

// Bound to the active player. Argument is the civic, government, other player or -1.
// For other_* notifications, the other player is the recipient.
using Observer = std::function<void(Report, std::int32_t)>;

struct PlayerCulture;

struct TourismLocation {
    std::int32_t plot;
    std::int32_t tourism;
    // XP2 clears the list and writes at most one entry with player -1.
    std::optional<std::int32_t> visitors{};
    // Historical streams can retain per-player counts until redistribution.
    std::int32_t visitor_player = -1;
    std::vector<std::pair<std::int32_t, std::int32_t>> other_visitors{};
    [[nodiscard]] bool MatchesPlot(std::int32_t index) const;
    [[nodiscard]] bool MatchesVisitorPlot(std::int32_t index) const;
    static bool HigherTourism(const TourismLocation& first, const TourismLocation& second);
    static void Sort(std::span<TourismLocation> plots);
    bool operator==(const TourismLocation&) const = default;
};

struct TourismCity {
    std::int32_t religious = 0;
    std::int32_t nonreligious = 0;
    std::int32_t min_era = -1;
    std::int32_t enhanced_percent = 0;
    std::function<void(PlayerCulture&)> record{};
    const tourism::City* live = nullptr; // Supplies both recording and current outputs when bound.
};

struct Major {
    std::int32_t id;
    std::int32_t team;
    PlayerCulture& culture;
    std::bitset<64> met{};
    std::int32_t majority_religion = -1;
    std::int32_t era = -1;
    std::int32_t government = -1;
    std::int32_t intolerance = 0;
    bool trade_route = false;       // Between the active player and this major.
    bool open_borders_from = false;
};

struct TourismWorld {
    const Major& owner;
    std::span<const Major> alive_majors; // Manager order, including owner.
    std::int32_t ever_alive_majors;
    std::span<const TourismCity> cities{};
    std::function<void(PlayerCulture&)> record_parks{};
    std::int32_t religion_created = -1;
    std::int32_t alliances_q8 = 0;
    std::optional<std::int32_t> monopoly_bonus{}; // Absent when disallowed.
    bool game_present = true;
    bool winning_team = false;
    bool culture_victory_enabled = true;
    culture_operations::NationalParks* parks = nullptr; // Live manager takes precedence over record_parks.
};

enum class CivicStep {
    player_acquired, ai_gain_civic, unit_costs, district_costs, game_acquired, game_boosted
};
enum class BoostReport : std::uint32_t { triggered = 0x3feaad02, notification = 0xf94c970d };

// Borrowed by the player for synchronous acquisitions and inspirations.
struct CivicEffects {
    std::int32_t team = -1;
    std::span<const Major> alive_majors{};
    std::function<void(CivicStep, CivicId)> dispatch{};
    // Civic, whole progress before the award, source.
    std::function<void(BoostReport, CivicId, std::int32_t, std::int32_t)> boost{};
    bool game_present = true;
    const TourismWorld* tourism = nullptr;
    Observer report{};
};

struct CultureTurn {
    CultureInputs yield{};
    const TourismWorld* tourism = nullptr; // Majors only.
    policies::PlayerPolicies* policies = nullptr;
    const policies::Context* context = nullptr;
    std::int32_t turn = 0; // Used with dark and golden when no policy context is provided.
    std::int32_t era_start_turn = -1;
    bool dark = false;
    bool golden = false;
    Observer report{};
    std::function<void(const policies::PlayerPolicies&, policies::Signal, std::int32_t)> policy_signal{};
};

struct CultureBombTrigger {
    std::int32_t building = -1, district = -1, improvement = -1;
    bool capture_owned = true;
    bool operator==(const CultureBombTrigger&) const = default;
};

// Argument processor results. Missing definition references resolve to -1.
struct AddCultureBombTrigger {
    CultureBombTrigger trigger{};
    bool Initialize(const CultureBombTrigger& arguments = {});
    bool Apply(PlayerCulture&) const;
    bool Remove(PlayerCulture&) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AddCultureBombTrigger
public:
    // XP2 declaration 0x2430e50
    virtual ~AddCultureBombTrigger();  // virtual slot 0
    // XP2 declaration 0x2468ff0
    AddCultureBombTrigger();
    // XP2 declaration 0x23439e0
    static const char * GetTypeName();
    // XP2 declaration 0x23439f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AllDistrictsCultureBomb {
    bool Initialize();
    bool Apply(PlayerCulture&, std::span<const ZoningDefinition>) const;
    bool Remove(PlayerCulture&, std::span<const ZoningDefinition>) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AllDistrictsCultureBomb
public:
    // XP2 declaration 0x2438720
    virtual ~AllDistrictsCultureBomb();  // virtual slot 0
    // XP2 declaration 0x2616910
    AllDistrictsCultureBomb();
    // XP2 declaration 0x23d8ac0
    static const char * GetTypeName();
    // XP2 declaration 0x23d8ad0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GreatWorkObjectTourismModifier {
    GreatWorkObjectTourismModifier();
    std::int32_t type, modifier;
    bool no_tourism;
    bool operator==(const GreatWorkObjectTourismModifier&) const = default;

#if 0 // XP2 scaffold
// GameCore::Player::GreatWorkObjectTourismModifier
public:
    // XP2 declaration 0x2a81ca0
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

struct PlayerCulture {
    explicit PlayerCulture(const GameCulture& game);

    std::vector<bool> acquired;
    std::vector<bool> boost_triggered;
    std::vector<std::int32_t> progress_q8;
    std::vector<CivicId> queue;
    std::int32_t overflow_q8 = 0;
    std::int32_t culture_rate_change_q8 = 0;
    bool completed_this_turn = false;
    CivicId completed_civic = no_civic;
    bool government_change_considered = false;
    std::int32_t lifetime_culture_q8 = 0;
    std::int32_t staycationers = 0;
    std::int32_t total_tourists_from_my_civ = 0;  // Resolved for this update.
    std::int32_t modified_boost = 0;
    std::int32_t free_boosts_on_new_era = 0;
    std::int32_t repeated = 0;

    std::int32_t last_turn_staycationers = 0;
    std::int32_t last_turn_tourists_to = 0;
    std::int32_t tourism_modifier = 0;
    std::int32_t alliance_tourism_q8 = 0;
    std::int32_t extra_trade_route_modifier = 0;
    std::int32_t religious_tourism_reduction = 0;
    std::int32_t overall_tourism_reduction = 0;
    std::int32_t always_full_religious_tourism = 0;
    std::array<std::int32_t, 64> tourism_on_q8{};
    std::array<std::int32_t, 64> tourists_from{};
    std::array<bool, 64> dominant_over{};
    std::array<std::int32_t, 64> turns_until_dominant{};
    std::vector<TourismLocation> locations;
    std::int32_t alliance_culture_q8 = 0;
    std::int32_t auto_themed_building = -1;
    std::vector<CultureBombTrigger> culture_bomb_triggers;
    std::vector<std::pair<std::int32_t, std::int32_t>> tourism_into_favor;
    bool culture_bomb_converts_city = false;
    std::vector<std::pair<std::int32_t, CivicId>> feature_unlocks;
    std::int32_t national_park_tourism_modifier_q8 = 0;
    std::vector<GreatWorkObjectTourismModifier> great_work_tourism;
    std::vector<std::pair<std::int32_t, std::int32_t>> building_favor;
    std::int32_t free_civic_boost_wonder_era = 0;
    std::int32_t other_government_intolerance_multiplier_q8 = 256;
    std::int32_t other_government_intolerance_modifier = 0;
    std::int32_t auto_themed_building_slots = std::numeric_limits<std::int32_t>::max();
    std::int32_t auto_themed_wonder_slots = std::numeric_limits<std::int32_t>::max();
    std::int32_t all_great_works_tourism_modifier = 0, all_great_works_yield_modifier = 0;
    // Optional binding for the global civic acquisition signal.
    const CivicEffects* effects = nullptr;
    research::BoostManager* boost_manager = nullptr;
    std::int32_t owner = -1;
    resource_reveal::Resources* resources = nullptr;
    // When attached, the player's event listener delivers the resource callback.
    initialization::GameSignals* game_signals = nullptr;

    initialization::Player* parent = nullptr;
    std::uint64_t archive_id = UINT32_MAX;

    void Initialize(initialization::Player&, const GameCulture&, policies::PlayerPolicies&, const policies::Rules&);
    void Uninitialize();
    [[nodiscard]] const initialization::Player& GetPlayer() const;
    [[nodiscard]] initialization::Player& EditPlayer();
    [[nodiscard]] std::vector<CivicId>& EditCivicQueue();
    void Reset(const GameCulture&, policies::PlayerPolicies&, const policies::Rules&);
    void SetCivicCompletedThisTurn(bool value, const Observer& report = {});
    bool operator==(const PlayerCulture&) const = default;
    [[nodiscard]] std::int32_t GetStaycationers() const;
    [[nodiscard]] std::int32_t GetLifetimeCulture() const;
    [[nodiscard]] bool CivicCompletedThisTurn() const;
    [[nodiscard]] CivicId GetCivicCompletedThisTurn() const;
    [[nodiscard]] bool GovernmentChangeConsidered() const;
    void SetGovernmentChangeConsidered(bool value, const std::function<void()>& update_blocking);

    [[nodiscard]] std::int32_t GetCultureRateChange() const;
    void SetCultureRateChange(std::int32_t value_q8, const Observer& = {});
    void ChangeCultureRateChange(std::int32_t delta_q8, const Observer& = {});
    [[nodiscard]] GameAttribute CalculateCultureYield(const CultureInputs&) const;
    [[nodiscard]] std::int32_t GetCultureYield(const CultureInputs&) const;
    [[nodiscard]] static bool IsInAnarchy(const policies::PlayerPolicies&);
    static void EndAnarchy(policies::PlayerPolicies&);
    void CheckGovernmentNotifications(const Observer&) const;
    void DoCulture(const GameCulture&, const CultureTurn&);

    void ChangeStaycationers(std::int32_t delta);
    [[nodiscard]] std::int32_t GetLastTurnStaycationers() const;
    void SetLastTurnStaycationers(std::int32_t value);
    [[nodiscard]] std::int32_t GetLastTurnTouristsTo() const;
    void SetLastTurnTouristsTo(std::int32_t value);
    [[nodiscard]] std::int32_t GetTourismModifier() const;
    void ChangeTourismModifier(std::int32_t delta);
    void ChangeReligiousTourismReduction(std::int32_t delta);
    [[nodiscard]] std::int32_t GetReligiousTourismReduction() const;
    void SetAlwaysFullReligiousTourism(bool enabled);
    [[nodiscard]] bool IsAlwaysFullReligiousTourism() const;
    void ChangeExtraTradeRouteTourismModifier(std::int32_t delta);
    [[nodiscard]] std::int32_t GetExtraTradeRouteTourismModifier() const;
    void ChangeOverallTourismReduction(std::int32_t delta);
    [[nodiscard]] std::int32_t GetOverallTourismReduction() const;
    void ChangeOtherGovernmentIntoleranceMultiplier(std::int32_t whole);
    [[nodiscard]] std::int32_t GetOtherGovernmentIntoleranceMultiplier() const;
    void ChangeOtherGovernmentIntoleranceModifier(std::int32_t delta);
    [[nodiscard]] std::int32_t GetOtherGovernmentIntoleranceModifier(
        const policies::Rules&, std::int32_t first, std::int32_t second) const;
    [[nodiscard]] static std::int32_t GetTurnAdopted(const policies::PlayerPolicies&);

    void SetAutoThemedBuilding(std::int32_t type);
    [[nodiscard]] std::int32_t GetAutoThemedBuilding() const;
    void ChangeAutoThemedWondersWithXSlots(std::int32_t count);
    [[nodiscard]] std::int32_t GetAutoThemedWondersWithXSlots() const;
    void ChangeAutoThemedBuildingsWithXSlots(std::int32_t count);
    [[nodiscard]] std::int32_t GetAutoThemedBuildingsWithXSlots() const;
    void ChangeAllGreatWorksTourismReplacement(std::int32_t value);
    void ChangeAllGreatWorksYieldReplacement(std::int32_t value);
    [[nodiscard]] std::int32_t GetAllGreatWorksYieldReplacement() const;
    void SetGreatWorkObjectTourismModifier(std::int32_t type, std::int32_t value);
    void ChangeGreatWorkObjectTourismModifier(std::int32_t type, std::int32_t delta);
    void SetGreatWorkObjectNoTourism(std::int32_t type, bool enabled);

    void AddTourismIntoFavor(std::int32_t tourism, std::int32_t favor);
    void RemoveTourismIntoFavor(std::int32_t tourism, std::int32_t favor);
    [[nodiscard]] std::int32_t GetTourismIntoFavorCalculated(const tourism::Player&) const;
    void SetFavorPerTurnFromBuilding(std::int32_t building, std::int32_t value);
    [[nodiscard]] std::int32_t GetFavorPerTurnFromBuilding(std::int32_t building) const;
    [[nodiscard]] std::int32_t CalcFavorPerTurnFromCurrentBuildings(
        const tourism::Player&, std::int32_t building_count) const;

    [[nodiscard]] std::int32_t GetTouristsAt(std::int32_t plot) const;
    void AddTourismAtPlot(std::int32_t plot, std::int32_t amount);
    void RecordTourism(const TourismWorld&);
    [[nodiscard]] std::int32_t ComputeTourismOn(const GameCulture&, const TourismWorld&,
        const Major& other) const;
    [[nodiscard]] std::int32_t GetTourismOn(std::int32_t player) const;
    void ChangeTourismOn(std::int32_t player, std::int32_t delta_q8);
    [[nodiscard]] std::int32_t GetTouristsFrom(std::int32_t player) const;
    [[nodiscard]] std::int32_t GetTheoreticalTouristsFrom(const GameCulture&, const TourismWorld&,
        const Major& origin) const;
    [[nodiscard]] std::int32_t ComputeTouristsFrom(const GameCulture&, const TourismWorld&,
        const Major& origin) const;
    [[nodiscard]] std::int32_t GetTotalTouristsFromMyCiv(const GameCulture&, const TourismWorld&) const;
    void RecomputeTourismOn(const GameCulture&, const TourismWorld&, const Major& other);
    void ApplyTourism(const GameCulture&, const TourismWorld&);
    void DistributeTourists(const TourismWorld&);
    [[nodiscard]] std::int32_t GetTouristsTo(const TourismWorld&) const;
    [[nodiscard]] bool IsDominantOver(std::int32_t player) const;
    void SetDominantOver(std::int32_t player, bool value);
    [[nodiscard]] std::int32_t GetTurnsUntilDominant(std::int32_t player) const;
    void SetTurnsUntilDominant(std::int32_t player, std::int32_t turns);
    [[nodiscard]] std::int32_t ComputeTurnsUntilDominant(const TourismWorld&, const Major&) const;
    [[nodiscard]] std::int32_t GetTurnsUntilVictory(const TourismWorld&) const;
    void CheckForDominance(const TourismWorld&, const Observer& = {});

    void ChangeFreeCivicBoostWonderEra(std::int32_t delta);
    [[nodiscard]] std::int32_t GetFreeCivicBoostWonderEra() const;
    [[nodiscard]] bool HasCivicsForUnit(const GameCulture&, std::int32_t unit) const;
    [[nodiscard]] bool HasCivicsForImprovement(const GameCulture&, std::int32_t improvement) const;

    void SetCultureBombConvertsCity(bool value);
    [[nodiscard]] bool DoesCultureBombConvertsCity() const;
    void AddBuildingCultureBombTrigger(std::int32_t type, bool capture_owned);
    void AddDistrictCultureBombTrigger(std::int32_t type, bool capture_owned);
    void AddImprovementCultureBombTrigger(std::int32_t type, bool capture_owned);
    void RemoveBuildingCultureBombTrigger(std::int32_t type, bool capture_owned);
    void RemoveDistrictCultureBombTrigger(std::int32_t type, bool capture_owned);
    void RemoveImprovementCultureBombTrigger(std::int32_t type, bool capture_owned);
    [[nodiscard]] bool IsImprovementCultureBombTrigger(std::int32_t type, bool* capture_owned = nullptr) const;
    [[nodiscard]] bool IsBuildingCultureBombTrigger(std::int32_t type, bool* capture_owned = nullptr) const;
    [[nodiscard]] bool IsDistrictCultureBombTrigger(const PlayerDistrictProduction&,
        std::int32_t type, bool* capture_owned = nullptr) const;

    [[nodiscard]] bool HasCivic(const GameCulture& game, CivicId id) const;
    [[nodiscard]] bool HasBoostBeenTriggered(const GameCulture& game, CivicId id) const;
    [[nodiscard]] std::int32_t GetCulturalProgress(const GameCulture& game, CivicId id) const;
    [[nodiscard]] std::int32_t GetCultureCost(const GameCulture& game, CivicId id) const;
    [[nodiscard]] std::int32_t GetTurnsLeft(
        const GameCulture& game, CivicId id, std::int32_t yield_q8) const;
    [[nodiscard]] std::int32_t GetTurnsLeft(
        const GameCulture& game, CivicId id, const CultureInputs& input) const;
    [[nodiscard]] std::int32_t GetTurnsLeftOnCurrentCivic(
        const GameCulture& game, const CultureInputs& input) const;
    [[nodiscard]] std::int32_t EstimateTurnsTo(
        const GameCulture& game, CivicId id, std::int32_t yield_q8) const;
    [[nodiscard]] std::int32_t GetNumCivicsCompleted(const GameCulture& game, bool repeats) const;
    [[nodiscard]] std::int32_t GetPercentCompleteAllCivics(const GameCulture& game) const;
    [[nodiscard]] bool IsRemainingCivic(const GameCulture& game, CivicId id) const;
    [[nodiscard]] bool MoreCivics(const GameCulture& game) const;
    [[nodiscard]] bool CanProgress(const GameCulture& game, CivicId id) const;
    [[nodiscard]] bool IsCivicRevealed(const GameCulture& game, CivicId id) const;

    [[nodiscard]] const std::vector<CivicId>& GetCivicQueue() const noexcept;
    [[nodiscard]] CivicId GetProgressingCivic() const;
    [[nodiscard]] bool IsProgressingCivic(CivicId id) const;
    void SetProgressingCivic(const GameCulture& game, CivicId id, InsertMode mode, const Observer& = {});
    void SetProgressingCivic(std::vector<CivicId> incoming, InsertMode mode, const Observer& = {});

    // Progress setters report completion. Cross-player signals are separate.
    void SetCivic(const GameCulture& game, CivicId id, bool value);
    bool SetCulturalProgress(const GameCulture& game, CivicId id, std::int32_t value_q8,
        const TourismWorld* tourism = nullptr, const Observer& = {});
    bool ChangeCulturalProgress(const GameCulture& game, CivicId id, std::int32_t delta_q8,
        const TourismWorld* tourism = nullptr, const Observer& = {});
    bool ChangeCurrentCulturalProgress(const GameCulture& game, std::int32_t delta_q8);
    // Civic portion only. Supply the final yield and resolved age/anarchy transitions.
    void DoCulture(const GameCulture& game, std::int32_t yield_q8,
        bool anarchy_ended = false, bool dark_or_golden_age_started = false);
    void DoEndTurn();
    void OnPlayerCivicCulturevated(const GameCulture& game, CivicId id, PlayerKind source,
        PlayerKind recipient, std::span<const PlayerCulture> alive_majors,
        const initialization::Initializer* live = nullptr);

    [[nodiscard]] bool CanTriggerBoost(const GameCulture& game, CivicId id,
        const research::GameTechs& techs, const research::PlayerTechs& player_techs,
        std::int32_t unique_districts_available) const;
    [[nodiscard]] std::int32_t GetModifiedBoost() const;
    void ChangeModifiedBoost(std::int32_t change);
    [[nodiscard]] bool CanTriggerThisBoost(const GameCulture& game, const Boost& boost,
        const research::GameTechs& techs, const research::PlayerTechs& player_techs,
        std::int32_t unique_districts_available) const;
    void TriggerBoost(const GameCulture& game, CivicId id, std::int32_t source = 0);
    void ReverseBoost(const GameCulture& game, CivicId id);
    void GrantRandomBoostsByEra(const GameCulture& game, std::int32_t count,
        std::int32_t first, std::int32_t last, Random& gameplay);
    void GrantRandomBoostGoodyHut(const GameCulture& game, std::int32_t count, Random& gameplay,
        std::int32_t source = 1);
    void GrantRandomCivics(const GameCulture& game, std::int32_t count, Random& gameplay,
        const CultureTurn& input = {});
    void SetNumFreeCivicBoostOnNewEra(const GameCulture& game, std::int32_t change,
        bool immediate, std::int32_t player_era, Random& gameplay);

private:
    [[nodiscard]] detail::Pool BoostCandidates(const GameCulture& game,
        std::int32_t first, std::int32_t last) const;
    void CheckStorage(const GameCulture& game) const;
    void CheckContext(const GameCulture&, const CultureTurn&) const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Player::Culture
public:
    // XP2 declaration 0x2a6fdd0  stock constructor
    PlayerCulture(GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x2a71590
    ~PlayerCulture();
    // XP2 declaration 0x2a718a0
    GameCore::Player::Culture & operator=(const GameCore::Player::Culture & rhs);
    // XP2 declaration 0x2a75ba0
    bool DoesLockExist(GameCore::PolicyTypes ePolicy) const;
    // XP2 declaration 0x2a75bb0
    bool DoesLockExist(GameCore::GovernmentTypes eGovernment) const;
    // No separate body
    void SetBuiltGovBuilding(GameCore::GovernmentTypes);
    // No separate body
    void SetBuiltGovBuilding();
    // No separate body
    bool HasBuiltGovBuildingInGovernment(GameCore::GovernmentTypes) const;
    // No separate body
    bool HasBuiltGovBuildingInGovernment() const;
    // XP2 declaration 0x2a76420
    const char * GetTypeName(GameCore::PolicyTypes ePolicy);
    // XP2 declaration 0x2a76450
    const char * GetTypeName(GameCore::GovernmentTypes eGovernment);
    // XP2 declaration 0x2a76480
    const char * GetTypeName(GameCore::CivicTypes eCivic);
    // No separate body
    bool GetNumFreeCivicBoostOnNewEra();
    // XP2 declaration 0x2a78050
    bool HasCivicsFor(GameCore::BuildingTypes building) const;
    // XP2 declaration 0x2a78250
    bool HasCivicsFor(GameCore::DistrictTypes district) const;
    // XP2 declaration 0x2a783c0
    GameCore::CivicTypes FindFeatureModifiedUnlock(GameCore::FeatureTypes eFeature) const;
    // XP2 declaration 0x2a78410
    void SetFeatureModifiedUnlock(GameCore::FeatureTypes eFeature, GameCore::CivicTypes eCivic);
    // XP2 declaration 0x2a7b700
    Localization::String GetTouristsFromTooltip(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2a79b40
    bool IsEverAutoThemable(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2a79ed0
    Localization::String GetTourismTooltipAt(int iPlotIndex) const;
    // XP2 declaration 0x2a79f20
    int GetTourismAt(int iPlotIndex, Localization::String * pkDetailsString) const;
    // XP2 declaration 0x2a7bee0
    bool HasGreatWork(GameCore::GreatWorkListIndex iIndex, GameCore::Player::CityID * pCityId, GameCore::BuildingTypes * pBuilding, int * pSlot) const;
    // No separate body
    void SetOtherGovernmentIntoleranceMultiplier(int);
    // No separate body
    void SetOtherGovernmentIntoleranceModifier(int);
#endif // XP2 scaffold
};

}  // namespace c6::civics

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Utilities::Queue<GameCore::CivicTypes, 4>
namespace GameCore::Utilities {
class Queue<GameCore::CivicTypes, 4> {
private:
    /* template argument T = GameCore::CivicTypes */
    /* template argument InlineNodeCount = 4 */
public:
    // XP2 declaration 0x21dffa0
    ~Queue();
    // XP2 declaration 0x2a8a9e0
    GameCore::Utilities::Queue<GameCore::CivicTypes, 4> & operator=(GameCore::Utilities::Queue<GameCore::CivicTypes, 4> &&);
    // XP2 declaration 0x2a98820
    GameCore::Utilities::Queue<GameCore::CivicTypes, 4> & operator=(const GameCore::Utilities::Queue<GameCore::CivicTypes, 4> &);
    // XP2 declaration 0x21dfdf0
    Queue();
    // XP2 declaration 0x2b59710
    Queue(const GameCore::CivicTypes * pkArray, uint uiSize);
private:
    using NodeArray = Types::InlineVector<GameCore::CivicTypes, 4, Platform::c_eMPoolGameCore, 0>;
    using NodeArrayIterator = Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4, 51, 0> >::const_iterator;
public:
    // XP2 declaration 0x2a80500
    const GameCore::CivicTypes * GetAt(uint uiIndex) const;
    // XP2 declaration 0x2a9a1e0
    GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::NodeArrayIterator Find(const GameCore::CivicTypes & cmp) const;
    // XP2 declaration 0x2a80530
    bool Contains(const GameCore::CivicTypes & cmp) const;
    // XP2 declaration 0x2036540
    const GameCore::CivicTypes * Front() const;
    // XP2 declaration 0x21dfe30
    GameCore::CivicTypes * Front();
    // No separate body
    const GameCore::CivicTypes * Back() const;
    // XP2 declaration 0x27cb440
    uint GetSize() const;
    // XP2 declaration 0x21dfe20
    bool IsEmpty() const;
    // XP2 declaration 0x2a8a850
    GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::NodeArrayIterator Begin() const;
    // XP2 declaration 0x2a8a860
    GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::NodeArrayIterator End() const;
    // XP2 declaration 0x2a80190
    void Clear();
    // XP2 declaration 0x21dfe90
    void PopFront();
    // No separate body
    void PopBack();
    // No separate body
    void Remove(const GameCore::CivicTypes *);
    // XP2 declaration 0x203b970
    void PushBack(const GameCore::CivicTypes & kNode);
    // XP2 declaration 0x2a806c0
    void PushBack(const GameCore::Utilities::Queue<GameCore::CivicTypes, 4> & kArray);
    // XP2 declaration 0x2a805b0
    void PushFront(const GameCore::CivicTypes & kNode);
    // XP2 declaration 0x2a807b0
    void PushFront(const GameCore::Utilities::Queue<GameCore::CivicTypes, 4> & kArray);
    // No separate body
    void InsertAt(uint, const GameCore::CivicTypes &);
    // No separate body
    void RemoveAt(uint);
    // No separate body
    bool Swap(uint, uint);
    // No separate body
    bool Move(uint, uint);
    // No separate body
    bool operator==(const GameCore::Utilities::Queue<GameCore::CivicTypes, 4> &) const;
    // XP2 declaration 0x2a80640
    bool operator!=(const GameCore::Utilities::Queue<GameCore::CivicTypes, 4> & rhs) const;
    // XP2 declaration 0x2a8a900
    AutoVariableString toString() const;
protected:
    GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::NodeArray m_kNodes;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>
namespace GameCore::Utilities {
class WeightedVector<GameCore::CivicTypes, 1> {
private:
    /* template argument T = GameCore::CivicTypes */
    /* template argument Nui = 1 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::WeightedElement, 1>;
    using iterator = GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::WeightedElement *;
public:
    // XP2 declaration 0x297ae90
    WeightedVector();
    // XP2 declaration 0x297b030
    ~WeightedVector();
    // XP2 declaration 0x297b010
    const GameCore::CivicTypes & GetElement(unsigned int iIndex) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // XP2 declaration 0x297b020
    void SetWeight(unsigned int iIndex, int iWeight);
    // XP2 declaration 0x2980620  stock weighted
    int GetTotalWeight();
    // XP2 declaration 0x297aec0
    unsigned int push_back(const GameCore::CivicTypes & element, int iWeight);
    // XP2 declaration 0x2c99490
    void clear();
    // No separate body
    void resize(uint);
    // No separate body
    void reserve(uint);
    // XP2 declaration 0x297aea0
    int size() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::const_iterator begin() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::iterator erase(GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    GameCore::CivicTypes ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::CivicTypes ChooseAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::CivicTypes ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::WeightedElement
namespace GameCore::Utilities {
struct WeightedVector<GameCore::CivicTypes, 1>::WeightedElement {
public:
    // XP2 declaration 0x2980280
    WeightedElement();
    // XP2 declaration 0x2980400
    WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::WeightedElement & source);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
    GameCore::CivicTypes m_Element;  // offset 0x0
    int m_iWeight;  // offset 0x4
    // No separate body
    bool operator<(const GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::WeightedElement &) const;
};
}
#endif // XP2 scaffold
