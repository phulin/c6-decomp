#pragma once

#include "Localization/String.hpp"

#include "GameCore/Definition/CivicPrereq.hpp"
#include "AutoVariableString.hpp"
#include "Types/Vector.hpp"
#include "XP2/Types.hpp"

#include <EASTL/vector.h>

#include "GameCore/Player/Techs.hpp"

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

namespace Simulation { struct WorkerCityID; }
namespace GameCore::Player { struct Districts; }
namespace Simulation { struct ZoningDefinition; }
namespace GameCore::Player { struct Instance; }
namespace Simulation::Relics { struct Culture; }
namespace Simulation::Tourism { struct Rules; struct City; struct Player; }
namespace GameCore::Game { struct NationalParks; }

namespace Simulation::Policies {
struct Rules;
struct PlayerPolicies;
struct Context;
enum class Signal;
}

namespace GameCore::Game { struct Signals; }
namespace Simulation::Initialization { struct Initializer; }

namespace Simulation::Civics {

using CivicId = std::int32_t;
inline constexpr CivicId no_civic = -1;

}

namespace GameCore::Definition {

struct Civic {
    std::int32_t cost;
    std::int32_t era = -1;
    bool repeatable = false;
    bool hidden_until_prereq_complete = false;
    // Definition references and matching random costs in collection order.
    GameCore::Definition::CivicPrereqReferenceCollection prerequisites{};
    bool random_prereqs = false;
    std::vector<std::int32_t> random_costs{};
    bool present = true;
    // Optional ordered Boosts row indices. A negative index is a null reference.
    // Without a collection, derive the references from matching rows.
    std::optional<std::vector<std::int32_t>> boost_refs{};
    std::uint32_t hash = 0;
    std::string type_name{};
    std::int32_t database_row_id = -1;
    std::uint32_t collection_index = 0;
    bool barbarian_free = false;
    bool embark_all = false;
    std::optional<std::string> embark_unit_type{};
    std::string era_type{}, name{};
    std::optional<std::string> advisor_type{}, description{};
    std::optional<std::int32_t> ui_tree_row{};
    std::vector<std::int32_t> buildings{}, districts{}, improvement_tourism{}, units{},
        mandatory_obsolete_units{}, obsolete_units{}, policies{}, governments{}, starting_civics{};

    static Civic Create();
    void SetAdvisorType(const char* value);
    void SetDescription(const char* value);
    void SetName(const char* value);
    void SetUITreeRow(const std::optional<std::int32_t>& value);

    void SetCivicType(const char* name);
    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t value);
    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    void SetCollectionIndex(std::uint32_t value);
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    [[nodiscard]] const char* GetTypeName() const;
    [[nodiscard]] bool IsBarbarianFree() const;
    void SetIsBarbarianFree(bool value);
    [[nodiscard]] const char* GetCivicType() const;
    [[nodiscard]] std::uint32_t GetCivicTypeHash() const;
    [[nodiscard]] std::int32_t GetCost() const;
    void SetCost(std::int32_t value);
    [[nodiscard]] bool IsEmbarkAll() const;
    void SetIsEmbarkAll(bool value);
    [[nodiscard]] const char* GetEmbarkUnitType() const;
    void SetEmbarkUnitType(const char* value);
    [[nodiscard]] const char* GetEraType() const;
    void SetEraType(const char* value);
    [[nodiscard]] bool IsRepeatable() const;
    void SetIsRepeatable(bool value);
    [[nodiscard]] const std::optional<std::vector<std::int32_t>>& GetBoostCollectionRef() const;
    void SetBoostCollectionRef(std::vector<std::int32_t>&& value);
    [[nodiscard]] std::int32_t GetEraReference() const;
    void SetEraReference(std::int32_t value);
    [[nodiscard]] const GameCore::Definition::CivicPrereqReferenceCollection& GetPrereqCivicCollection() const;
    void SetPrereqCivicCollection(GameCore::Definition::CivicPrereqReferenceCollection&& value);

public:
    // XP2 declaration 0x20363d0
    const GameCore::Definition::GovernmentReferenceCollection & GetGovernmentCollection() const;
    // XP2 declaration 0x2036490
    const GameCore::Definition::PolicyReferenceCollection & GetPolicyCollection() const;
    // XP2 declaration 0x21d55d0
    const GameCore::Definition::UnitReferenceCollection & GetUnitCollection() const;
    // XP2 declaration 0x21d5620
    const GameCore::Definition::BuildingReferenceCollection & GetBuildingCollectionReference() const;
    // XP2 declaration 0x21d5630
    const GameCore::Definition::DistrictReferenceCollection & GetDistrictCollectionReference() const;
    [[nodiscard]] const char* GetName() const;
    // XP2 declaration 0x22799e0
    // XP2 declaration 0x2279ac0
    void Destruct();
    void SetBuildingCollectionReference(GameCore::Definition::BuildingReferenceCollection && buildingCollectionReference);
    void SetDistrictCollectionReference(GameCore::Definition::DistrictReferenceCollection && districtCollectionReference);
    void SetGovernmentCollection(GameCore::Definition::GovernmentReferenceCollection && governmentCollection);
    void SetImprovementTourismCollection(GameCore::Definition::Improvement_TourismReferenceCollection && improvementTourismCollection);
    void SetMandatoryObsoleteCivicCollection(GameCore::Definition::UnitReferenceCollection && mandatoryObsoleteCivicCollection);
    void SetObsoleteCivicCollection(GameCore::Definition::UnitReferenceCollection && obsoleteCivicCollection);
    void SetPolicyCollection(GameCore::Definition::PolicyReferenceCollection && policyCollection);
    void SetStartingCivicCollection(GameCore::Definition::StartingCivicReferenceCollection && startingCivicCollection);
    void SetUnitCollection(GameCore::Definition::UnitReferenceCollection && unitCollection);
    std::shared_ptr<GameCore::Definition::IProperties> definition_properties{};
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Simulation::Civics {

// Borrow the ordered definition slots owned by GameCulture.
struct CivicCollection {
    std::span<const GameCore::Definition::Civic> rows;
    [[nodiscard]] const GameCore::Definition::Civic* At(std::uint32_t index) const;
    [[nodiscard]] const GameCore::Definition::Civic* AtRow(std::int32_t row_id) const;
    [[nodiscard]] std::uint32_t size() const;
    [[nodiscard]] std::uint32_t GetCount() const;
};

}

namespace GameCore::Game {

struct CivicNode {
    Simulation::Civics::CivicId type = Simulation::Civics::no_civic;
    bool active = true;
    std::int32_t cost_q8 = -256;
    std::vector<Simulation::Civics::CivicId> prerequisites{};
    [[nodiscard]] Simulation::Civics::CivicId GetType() const;
    [[nodiscard]] bool IsActive() const;
    [[nodiscard]] std::int32_t GetCost() const;
    [[nodiscard]] const std::vector<Simulation::Civics::CivicId>& GetPrereqs() const;
    void AddPrereq(Simulation::Civics::CivicId id);

public:
    // XP2 declaration 0x29773f0
    static void Construct();
    // XP2 declaration 0x2977420
    static void Construct(GameCore::CivicTypes eType, bool bActive, GameCore::FixedPoint xCost);
    // XP2 declaration 0x2977500
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x297ae50
    void Destruct();
    // XP2 declaration 0x297b730
    GameCore::Game::CivicNode & Assign(const GameCore::Game::CivicNode &);
    // XP2 declaration 0x297b860
    static void Construct(const GameCore::Game::CivicNode &);
    // XP2 declaration 0x297bb80
    static void Construct(GameCore::Game::CivicNode &&);
    // XP2 declaration 0x297bcf0
    GameCore::Game::CivicNode & Assign(GameCore::Game::CivicNode &&);
};

} // namespace GameCore::Game

namespace Simulation::Civics {

struct Era {
    std::int32_t chronology;
    std::vector<CivicId> civics{};
};

using Requirement = Research::BoostRequirement;

struct Boost {
    CivicId civic;
    std::int32_t percent;
    // Resolved prerequisites of the referenced units, building, improvement and district.
    std::vector<Requirement> requirements{};
    Research::TechId boosting_tech = Research::no_tech;
    std::int32_t boost_kind = -1;
    std::int32_t num_items = 0;
};

}

namespace GameCore::Game {

struct Culture final : Simulation::Components::Component {
    explicit Culture(std::int32_t speed_percent = 100);

    static void RegisterComponent(Simulation::Components::Game&, const char* name, Simulation::Components::Factory);
    static const Culture* Get(const Simulation::Components::Game&);
    static Culture* Edit(Simulation::Components::Game&);

    std::uint64_t archive_id;
    std::vector<GameCore::Definition::Civic> definitions;
    // Stable storage for link rows supplied by the SQLite catalog adapter.
    std::vector<std::unique_ptr<GameCore::Definition::CivicPrereq>> prerequisite_rows;
    // One nullable PrereqCivic name per unit or improvement in collection order.
    std::vector<std::optional<std::string>> unit_civics, improvement_civics;
    std::vector<std::int32_t> great_work_object_types;
    std::vector<CivicNode> nodes;
    std::vector<Simulation::Civics::CivicId> iteration;
    std::vector<Simulation::Civics::Boost> boosts;
    std::vector<Simulation::Civics::Era> eras;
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
    Simulation::Relics::Culture* works = nullptr;
    using Lookup = std::function<std::int32_t(std::uint32_t)>;
    Lookup slot_index{}, object_index{};
    void Initialize() override;
    void InitializeNewGame() override;
    void InitializePostLoad() override;
    void Uninitialize() override;
    [[nodiscard]] const GameCore::Definition::Civic* FindCivic(std::uint32_t key) const;
    void ValidateCivics();
    void ClearCivics();
    void Reset();
    void InitializeNewGame(GameCore::Random& gameplay, bool game_present = true);
    void BuildCivics(GameCore::Random& gameplay, bool game_present = true);
    [[nodiscard]] std::int32_t GetNumCivics() const;
    [[nodiscard]] CivicNode* EditCivicNode(Simulation::Civics::CivicId id);
    [[nodiscard]] const CivicNode* GetCivicNode(Simulation::Civics::CivicId id) const;
    [[nodiscard]] std::span<const Simulation::Civics::CivicId> GetCivicPrerequisites(Simulation::Civics::CivicId id) const;
    [[nodiscard]] bool HasCivic(Simulation::Civics::CivicId id) const;
    [[nodiscard]] std::int32_t GetCivicCost(Simulation::Civics::CivicId id, bool base_cost = false) const;
    [[nodiscard]] bool HasBoost(Simulation::Civics::CivicId id) const;
    [[nodiscard]] std::int32_t GetBoostValue(const Simulation::Civics::Boost& boost) const;

private:
    Simulation::Economic economic_;

public:
    // XP2 declaration 0x21dffe0
    // DWARF: eastl::vector<GameCore::CivicTypes, eastl::allocator>::const_iterator begin() const;
    eastl::vector<GameCore::CivicTypes>::const_iterator begin() const;
    // XP2 declaration 0x21dfff0
    // DWARF: eastl::vector<GameCore::CivicTypes, eastl::allocator>::const_iterator end() const;
    eastl::vector<GameCore::CivicTypes>::const_iterator end() const;
    // XP2 declaration 0x27467b0
    const GameCore::Game::CivicList & GetActiveCivics() const;
    // XP2 declaration 0x2977380
    static GameCore::Game::Culture * CreateComponent();
    // XP2 declaration 0x2977850
    // XP2 declaration 0x29778b0
    void Destruct();
};

} // namespace GameCore::Game

namespace Simulation::Civics {

namespace Detail {
[[nodiscard]] bool MatchesCivic(const GameCore::Game::CivicNode&, CivicId);
[[nodiscard]] bool InvalidCivicNode(const GameCore::Game::Culture&, const GameCore::Game::CivicNode&);
[[nodiscard]] bool InvalidIterationCivic(const GameCore::Game::Culture&, CivicId);
[[nodiscard]] bool InvalidCivicPrereq(const GameCore::Game::Culture&, CivicId);
[[nodiscard]] bool UnitCivicMatches(const GameCore::Definition::Civic&, std::uint32_t hash);
[[nodiscard]] bool ImprovementCivicMatches(const GameCore::Definition::Civic&, std::uint32_t hash);
void RemoveByValue(std::vector<CivicId>& queue, CivicId id);
void Remove(std::vector<CivicId>& queue, std::span<const CivicId> other);

struct WeightedElement {
    CivicId id;
    std::int32_t weight;
    bool operator==(const WeightedElement&) const = default;
};
using Pool = std::vector<WeightedElement>;
Pool::iterator Erase(Pool& pool, std::size_t index);
CivicId RemoveAtRandom(Pool& pool, GameCore::Random& gameplay);
}  // namespace Detail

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

}

namespace GameCore::Player { struct Culture; }

namespace Simulation::Civics {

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
    const Tourism::City* live = nullptr; // Supplies both recording and current outputs when bound.
};

struct Major {
    std::int32_t id;
    std::int32_t team;
    GameCore::Player::Culture& culture;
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
    std::int32_t religion_created = -1;
    std::int32_t alliances_q8 = 0;
    std::optional<std::int32_t> monopoly_bonus{}; // Absent when disallowed.
    bool game_present = true;
    bool winning_team = false;
    bool culture_victory_enabled = true;
    GameCore::Game::NationalParks* parks = nullptr;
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
    Policies::PlayerPolicies* policies = nullptr;
    const Policies::Context* context = nullptr;
    std::int32_t turn = 0; // Used with dark and golden when no policy context is provided.
    std::int32_t era_start_turn = -1;
    bool dark = false;
    bool golden = false;
    Observer report{};
    std::function<void(const Policies::PlayerPolicies&, Policies::Signal, std::int32_t)> policy_signal{};
};

struct CultureBombTrigger {
    std::int32_t building = -1, district = -1, improvement = -1;
    bool capture_owned = true;
    bool operator==(const CultureBombTrigger&) const = default;
};

}

namespace GameEffects::Effects {

// Argument processor results. Missing definition references resolve to -1.
// Linux XP2 RVA 0x2430e50
struct AddCultureBombTrigger {
    Simulation::Civics::CultureBombTrigger trigger{};
    bool Initialize(const Simulation::Civics::CultureBombTrigger& arguments = {});
    bool Apply(GameCore::Player::Culture&) const;
    bool Remove(GameCore::Player::Culture&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2468ff0
    static void Construct();
};

// Linux XP2 RVA 0x2438720
struct AllDistrictsCultureBomb {
    bool Initialize();
    bool Apply(GameCore::Player::Culture&, std::span<const Simulation::ZoningDefinition>) const;
    bool Remove(GameCore::Player::Culture&, std::span<const Simulation::ZoningDefinition>) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2616910
    static void Construct();
};

} // namespace GameEffects::Effects

namespace GameCore::Player {

struct GreatWorkObjectTourismModifier {
    GreatWorkObjectTourismModifier();
    std::int32_t type, modifier;
    bool no_tourism;
    bool operator==(const GreatWorkObjectTourismModifier&) const = default;

public:
    // XP2 declaration 0x2a81ca0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

struct Culture {
    using GreatWorkList = ::Types::Vector<GameCore::GreatWorkListIndex, ::Types::LinearAlloc::Default<1, 0>>;

    explicit Culture(Instance* player);
    explicit Culture(const GameCore::Game::Culture& game, Instance* player = nullptr);

    std::vector<bool> acquired;
    std::vector<bool> boost_triggered;
    std::vector<std::int32_t> progress_q8;
    std::vector<Simulation::Civics::CivicId> queue;
    std::int32_t overflow_q8 = 0;
    std::int32_t culture_rate_change_q8 = 0;
    bool completed_this_turn = false;
    Simulation::Civics::CivicId completed_civic = Simulation::Civics::no_civic;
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
    std::vector<Simulation::Civics::TourismLocation> locations;
    std::int32_t alliance_culture_q8 = 0;
    std::int32_t auto_themed_building = -1;
    std::vector<Simulation::Civics::CultureBombTrigger> culture_bomb_triggers;
    std::vector<std::pair<std::int32_t, std::int32_t>> tourism_into_favor;
    bool culture_bomb_converts_city = false;
    std::vector<std::pair<std::int32_t, Simulation::Civics::CivicId>> feature_unlocks;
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
    const Simulation::Civics::CivicEffects* effects = nullptr;
    GameCore::Boost::Manager* boost_manager = nullptr;
    std::int32_t owner = -1;
    Simulation::ResourceReveal::Resources* resources = nullptr;
    // When attached, the player's event listener delivers the resource callback.
    GameCore::Game::Signals* game_signals = nullptr;

    Instance* parent = nullptr;
    std::uint64_t archive_id = UINT32_MAX;

    void Initialize(Instance&, const GameCore::Game::Culture&, Simulation::Policies::PlayerPolicies&, const Simulation::Policies::Rules&);
    void Uninitialize();
    [[nodiscard]] const Instance& GetPlayer() const;
    [[nodiscard]] Instance& EditPlayer();
    [[nodiscard]] std::vector<Simulation::Civics::CivicId>& EditCivicQueue();
    void Reset(const GameCore::Game::Culture&, Simulation::Policies::PlayerPolicies&, const Simulation::Policies::Rules&);
    void SetCivicCompletedThisTurn(bool value, const Simulation::Civics::Observer& report = {});
    bool operator==(const Culture&) const = default;
    [[nodiscard]] std::int32_t GetStaycationers() const;
    [[nodiscard]] std::int32_t GetLifetimeCulture() const;
    [[nodiscard]] bool CivicCompletedThisTurn() const;
    [[nodiscard]] Simulation::Civics::CivicId GetCivicCompletedThisTurn() const;
    [[nodiscard]] bool GovernmentChangeConsidered() const;
    void SetGovernmentChangeConsidered(bool value, const std::function<void()>& update_blocking);

    [[nodiscard]] std::int32_t GetCultureRateChange() const;
    void SetCultureRateChange(std::int32_t value_q8, const Simulation::Civics::Observer& = {});
    void ChangeCultureRateChange(std::int32_t delta_q8, const Simulation::Civics::Observer& = {});
    [[nodiscard]] Simulation::GameAttribute CalculateCultureYield(const Simulation::Civics::CultureInputs&) const;
    [[nodiscard]] std::int32_t GetCultureYield(const Simulation::Civics::CultureInputs&) const;
    [[nodiscard]] static bool IsInAnarchy(const Simulation::Policies::PlayerPolicies&);
    static void EndAnarchy(Simulation::Policies::PlayerPolicies&);
    void CheckGovernmentNotifications(const Simulation::Civics::Observer&) const;
    void DoCulture(const GameCore::Game::Culture&, const Simulation::Civics::CultureTurn&);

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
        const Simulation::Policies::Rules&, std::int32_t first, std::int32_t second) const;
    [[nodiscard]] static std::int32_t GetTurnAdopted(const Simulation::Policies::PlayerPolicies&);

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
    [[nodiscard]] std::int32_t GetTourismIntoFavorCalculated(const Simulation::Tourism::Player&) const;
    void SetFavorPerTurnFromBuilding(std::int32_t building, std::int32_t value);
    [[nodiscard]] std::int32_t GetFavorPerTurnFromBuilding(std::int32_t building) const;
    [[nodiscard]] std::int32_t CalcFavorPerTurnFromCurrentBuildings(
        const Simulation::Tourism::Player&, std::int32_t building_count) const;

    [[nodiscard]] std::int32_t GetTouristsAt(std::int32_t plot) const;
    void ChangeTourismNationalParksModifier(std::int32_t change);
    [[nodiscard]] std::int32_t GetTourismNationalParksModifier() const;
    // DWARF: bool IsEverAutoThemable(GameCore::BuildingTypes eBuilding) const;
    [[nodiscard]] bool IsEverAutoThemable(GameCore::BuildingTypes building, const Simulation::Tourism::Player&) const;
    // DWARF: bool HasGreatWork(GameCore::GreatWorkListIndex iIndex, GameCore::Player::CityID * pCityId, GameCore::BuildingTypes * pBuilding, int * pSlot) const;
    [[nodiscard]] bool HasGreatWork(std::int32_t work, const Simulation::Tourism::Player&, Simulation::WorkerCityID* city = nullptr,
        std::int32_t* building = nullptr, std::int32_t* slot = nullptr) const;
    // DWARF: int GetTourismAt(int iPlotIndex, Localization::String * pkDetailsString) const;
    [[nodiscard]] std::int32_t GetTourismAt(std::int32_t plot, const Simulation::Tourism::Rules&,
        std::span<const Simulation::Tourism::City> cities) const;
    void AddTourismAtPlot(std::int32_t plot, std::int32_t amount);
    void RecordTourism(const Simulation::Civics::TourismWorld&);
    [[nodiscard]] std::int32_t ComputeTourismOn(const GameCore::Game::Culture&, const Simulation::Civics::TourismWorld&,
        const Simulation::Civics::Major& other) const;
    [[nodiscard]] std::int32_t GetTourismOn(std::int32_t player) const;
    void ChangeTourismOn(std::int32_t player, std::int32_t delta_q8);
    [[nodiscard]] std::int32_t GetTouristsFrom(std::int32_t player) const;
    [[nodiscard]] std::int32_t GetTheoreticalTouristsFrom(const GameCore::Game::Culture&, const Simulation::Civics::TourismWorld&,
        const Simulation::Civics::Major& origin) const;
    [[nodiscard]] std::int32_t ComputeTouristsFrom(const GameCore::Game::Culture&, const Simulation::Civics::TourismWorld&,
        const Simulation::Civics::Major& origin) const;
    [[nodiscard]] std::int32_t GetTotalTouristsFromMyCiv(const GameCore::Game::Culture&, const Simulation::Civics::TourismWorld&) const;
    void RecomputeTourismOn(const GameCore::Game::Culture&, const Simulation::Civics::TourismWorld&, const Simulation::Civics::Major& other);
    void ApplyTourism(const GameCore::Game::Culture&, const Simulation::Civics::TourismWorld&);
    void DistributeTourists(const Simulation::Civics::TourismWorld&);
    [[nodiscard]] std::int32_t GetTouristsTo(const Simulation::Civics::TourismWorld&) const;
    [[nodiscard]] bool IsDominantOver(std::int32_t player) const;
    void SetDominantOver(std::int32_t player, bool value);
    [[nodiscard]] std::int32_t GetTurnsUntilDominant(std::int32_t player) const;
    void SetTurnsUntilDominant(std::int32_t player, std::int32_t turns);
    [[nodiscard]] std::int32_t ComputeTurnsUntilDominant(const Simulation::Civics::TourismWorld&, const Simulation::Civics::Major&) const;
    [[nodiscard]] std::int32_t GetTurnsUntilVictory(const Simulation::Civics::TourismWorld&) const;
    void CheckForDominance(const Simulation::Civics::TourismWorld&, const Simulation::Civics::Observer& = {});

    void ChangeFreeCivicBoostWonderEra(std::int32_t delta);
    [[nodiscard]] std::int32_t GetFreeCivicBoostWonderEra() const;
    [[nodiscard]] bool HasCivicsForUnit(const GameCore::Game::Culture&, std::int32_t unit) const;
    [[nodiscard]] bool HasCivicsForImprovement(const GameCore::Game::Culture&, std::int32_t improvement) const;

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
    [[nodiscard]] bool IsDistrictCultureBombTrigger(const Districts&,
        std::int32_t type, bool* capture_owned = nullptr) const;

    [[nodiscard]] bool HasCivic(const GameCore::Game::Culture& game, Simulation::Civics::CivicId id) const;
    [[nodiscard]] bool HasBoostBeenTriggered(const GameCore::Game::Culture& game, Simulation::Civics::CivicId id) const;
    [[nodiscard]] std::int32_t GetCulturalProgress(const GameCore::Game::Culture& game, Simulation::Civics::CivicId id) const;
    [[nodiscard]] std::int32_t GetCultureCost(const GameCore::Game::Culture& game, Simulation::Civics::CivicId id) const;
    [[nodiscard]] std::int32_t GetTurnsLeft(
        const GameCore::Game::Culture& game, Simulation::Civics::CivicId id, std::int32_t yield_q8) const;
    [[nodiscard]] std::int32_t GetTurnsLeft(
        const GameCore::Game::Culture& game, Simulation::Civics::CivicId id, const Simulation::Civics::CultureInputs& input) const;
    [[nodiscard]] std::int32_t GetTurnsLeftOnCurrentCivic(
        const GameCore::Game::Culture& game, const Simulation::Civics::CultureInputs& input) const;
    [[nodiscard]] std::int32_t EstimateTurnsTo(
        const GameCore::Game::Culture& game, Simulation::Civics::CivicId id, std::int32_t yield_q8) const;
    [[nodiscard]] std::int32_t GetNumCivicsCompleted(const GameCore::Game::Culture& game, bool repeats) const;
    [[nodiscard]] std::int32_t GetPercentCompleteAllCivics(const GameCore::Game::Culture& game) const;
    [[nodiscard]] bool IsRemainingCivic(const GameCore::Game::Culture& game, Simulation::Civics::CivicId id) const;
    [[nodiscard]] bool MoreCivics(const GameCore::Game::Culture& game) const;
    [[nodiscard]] bool CanProgress(const GameCore::Game::Culture& game, Simulation::Civics::CivicId id) const;
    [[nodiscard]] bool IsCivicRevealed(const GameCore::Game::Culture& game, Simulation::Civics::CivicId id) const;

    [[nodiscard]] const std::vector<Simulation::Civics::CivicId>& GetCivicQueue() const noexcept;
    [[nodiscard]] Simulation::Civics::CivicId GetProgressingCivic() const;
    [[nodiscard]] bool IsProgressingCivic(Simulation::Civics::CivicId id) const;
    void SetProgressingCivic(const GameCore::Game::Culture& game, Simulation::Civics::CivicId id, Simulation::Civics::InsertMode mode, const Simulation::Civics::Observer& = {});
    void SetProgressingCivic(std::vector<Simulation::Civics::CivicId> incoming, Simulation::Civics::InsertMode mode, const Simulation::Civics::Observer& = {});

    // Progress setters report completion. Cross-player signals are separate.
    void SetCivic(const GameCore::Game::Culture& game, Simulation::Civics::CivicId id, bool value);
    bool SetCulturalProgress(const GameCore::Game::Culture& game, Simulation::Civics::CivicId id, std::int32_t value_q8,
        const Simulation::Civics::TourismWorld* tourism = nullptr, const Simulation::Civics::Observer& = {});
    bool ChangeCulturalProgress(const GameCore::Game::Culture& game, Simulation::Civics::CivicId id, std::int32_t delta_q8,
        const Simulation::Civics::TourismWorld* tourism = nullptr, const Simulation::Civics::Observer& = {});
    bool ChangeCurrentCulturalProgress(const GameCore::Game::Culture& game, std::int32_t delta_q8);
    // Civic portion only. Supply the final yield and resolved age/anarchy transitions.
    void DoCulture(const GameCore::Game::Culture& game, std::int32_t yield_q8,
        bool anarchy_ended = false, bool dark_or_golden_age_started = false);
    void DoEndTurn();
    void OnPlayerCivicCulturevated(const GameCore::Game::Culture& game, Simulation::Civics::CivicId id, Simulation::Civics::PlayerKind source,
        Simulation::Civics::PlayerKind recipient, std::span<const Culture> alive_majors,
        const Simulation::Initialization::Initializer* live = nullptr);

    [[nodiscard]] bool CanTriggerBoost(const GameCore::Game::Culture& game, Simulation::Civics::CivicId id,
        const GameCore::Game::Techs& techs, const Techs& player_techs,
        std::int32_t unique_districts_available) const;
    void SetFeatureModifiedUnlock(std::int32_t feature, Simulation::Civics::CivicId civic);
    [[nodiscard]] std::int32_t GetModifiedBoost() const;
    void ChangeModifiedBoost(std::int32_t change);
    [[nodiscard]] bool CanTriggerThisBoost(const GameCore::Game::Culture& game, const Simulation::Civics::Boost& boost,
        const GameCore::Game::Techs& techs, const Techs& player_techs,
        std::int32_t unique_districts_available) const;
    void TriggerBoost(const GameCore::Game::Culture& game, Simulation::Civics::CivicId id, std::int32_t source = 0);
    void ReverseBoost(const GameCore::Game::Culture& game, Simulation::Civics::CivicId id);
    void GrantRandomBoostsByEra(const GameCore::Game::Culture& game, std::int32_t count,
        std::int32_t first, std::int32_t last, GameCore::Random& gameplay);
    void GrantRandomBoostGoodyHut(const GameCore::Game::Culture& game, std::int32_t count, GameCore::Random& gameplay,
        std::int32_t source = 1);
    void GrantRandomCivics(const GameCore::Game::Culture& game, std::int32_t count, GameCore::Random& gameplay,
        const Simulation::Civics::CultureTurn& input = {});
    void SetNumFreeCivicBoostOnNewEra(const GameCore::Game::Culture& game, std::int32_t change,
        bool immediate, std::int32_t player_era, GameCore::Random& gameplay);

private:
    [[nodiscard]] Simulation::Civics::Detail::Pool BoostCandidates(const GameCore::Game::Culture& game,
        std::int32_t first, std::int32_t last) const;
    void CheckStorage(const GameCore::Game::Culture& game) const;
    void CheckContext(const GameCore::Game::Culture&, const Simulation::Civics::CultureTurn&) const;

public:
    // XP2 declaration 0x2a71590
    void Destruct();
    // XP2 declaration 0x2a718a0
    GameCore::Player::Culture & Assign(const GameCore::Player::Culture & rhs);
    bool DoesLockExist(GameCore::PolicyTypes ePolicy) const;
    bool DoesLockExist(GameCore::GovernmentTypes eGovernment) const;
    // XP2 declaration 0x2a76420
    const char * GetTypeName(GameCore::PolicyTypes ePolicy);
    // XP2 declaration 0x2a76450
    const char * GetTypeName(GameCore::GovernmentTypes eGovernment);
    // XP2 declaration 0x2a76480
    const char * GetTypeName(GameCore::CivicTypes eCivic);
    bool HasCivicsFor(GameCore::BuildingTypes building) const;
    bool HasCivicsFor(GameCore::DistrictTypes district) const;
    GameCore::CivicTypes FindFeatureModifiedUnlock(GameCore::FeatureTypes eFeature) const;
    // XP2 declaration 0x2a79ed0
    // DWARF: Localization::String GetTourismTooltipAt(int iPlotIndex) const;
    Localization::String GetTourismTooltipAt(int iPlotIndex) const;
    // XP2 declaration 0x2a7b700
    // DWARF: Localization::String GetTouristsFromTooltip(GameCore::PlayerTypes ePlayer) const;
    Localization::String GetTouristsFromTooltip(GameCore::PlayerTypes ePlayer) const;
};

} // namespace GameCore::Player
