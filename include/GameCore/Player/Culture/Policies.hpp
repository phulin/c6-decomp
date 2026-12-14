#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"

namespace GameCore::Definition { class GameSpeed_Scaling; class GameSpeed_Turn; }

#include "GameCore/Player/Culture.hpp"

#include <array>
#include <cstddef>
#include <functional>
#include <memory>
#include <span>
#include <utility>

namespace Simulation::Policies {

using PolicyId = std::int32_t;
using SlotType = std::int32_t;
using GovernmentId = std::int32_t;
inline constexpr std::int32_t none = -1;

struct Policy {
    SlotType type = none;
    Simulation::Civics::CivicId civic = none;
    Research::TechId tech = none;
    bool explicit_unlock = false;
    bool requires_government_unlock = false;
    std::int32_t minimum_era = none;
    std::int32_t maximum_era = none;
    bool dark = false;
    bool golden = false;
    std::vector<GovernmentId> exclusive_to{};
    std::uint32_t hash = 0;
};

struct ObsoletePolicy {
    PolicyId policy;
    PolicyId replacement = none;
    std::int32_t required_great_person_class = none;
};

struct SlotCount {
    SlotType type;
    std::int32_t count;
};

struct Government {
    std::vector<SlotCount> slots{};
    Simulation::Civics::CivicId civic = none;
    PolicyId policy_to_unlock = none;
    std::int32_t tier = none;
    std::uint32_t hash = 0;
    std::int32_t other_government_intolerance = 0;
    [[nodiscard]] std::int32_t GetOtherGovernmentIntolerance() const;
};

}

namespace GameCore::Definition {

struct GameSpeed {
    std::int32_t maximum = 100, minimum = 20, per_turn_drop = 10;
    std::uint32_t collection_index = 0, hash = 0;
    std::int32_t cost_multiplier = 100;
    using Scaling = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Scaling>;
    using Turns = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Turn>;
    Scaling scaling{};
    Turns turns{};

    // Linux XP2 RVA 0x295bd60
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return collection_index; }
    // Linux XP2 RVA 0x21e4d50
    [[nodiscard]] std::uint32_t GetTypeHash() const { return hash; }
    // Linux XP2 RVA 0x2973f00
    [[nodiscard]] std::int32_t GetCostMultiplier() const { return cost_multiplier; }
    // Linux XP2 RVA 0x2be5990
    [[nodiscard]] const Scaling& GetGameSpeedScalingCollection() const { return scaling; }
    // Linux XP2 RVA 0x2667970
    [[nodiscard]] const Turns& GetGameSpeedTurnCollection() const { return turns; }

    [[nodiscard]] std::int32_t GetCivicUnlockMaxCost() const;
    [[nodiscard]] std::int32_t GetCivicUnlockMinCost() const;
    [[nodiscard]] std::int32_t GetCivicUnlockPerTurnDrop() const;

public:
    const char* GetGameSpeedType() const;
    void SetDescription(const char* value);
    void SetGameSpeedType(const char * gameSpeedType);
    void SetName(const char* value);
    // XP2 declaration 0x22350a0
    static void Construct();
    void SetDatabaseRowId(std::int32_t value);
    void SetCivicUnlockMaxCost(std::int32_t value);
    void SetCivicUnlockMinCost(std::int32_t value);
    void SetCivicUnlockPerTurnDrop(std::int32_t value);
    void SetCostMultiplier(std::int32_t value);
    // XP2 declaration 0x227c100
    // XP2 declaration 0x227c150
    void Destruct();
    std::int32_t GetDatabaseRowId() const;
    void SetGameSpeedScalingCollection(GameCore::Definition::GameSpeed_ScalingReferenceCollection && gameSpeedScalingCollection);
    void SetGameSpeedTurnCollection(GameCore::Definition::GameSpeed_TurnReferenceCollection && gameSpeedTurnCollection);
    void SetCollectionIndex(std::uint32_t value);
    std::string m_GameSpeedType{};
    std::shared_ptr<GameCore::Definition::IProperties> definition_properties{};
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
    const char* GetName() const;

    std::int32_t database_row_id{};
    std::optional<std::string> description{};
    std::optional<std::string> name{};
};

} // namespace GameCore::Definition

namespace Simulation::Policies {

struct UnlockRules {
    std::optional<GameCore::Definition::GameSpeed> speed{GameCore::Definition::GameSpeed{}};
    std::int32_t escalation = 1000, gold_equivalent = 2, purchase_divisor = 5;
    bool with_faith = false;

    [[nodiscard]] bool GovernmentUnlockWithFaith() const;
};

struct PolicyBuilding {
    std::optional<bool> unlocks_government_policy{};
    std::int32_t tier = none;
};

struct Rules {
    std::vector<Policy> policies;
    std::vector<Government> governments;
    std::vector<bool> allows_any;
    std::vector<ObsoletePolicy> obsolete;
    std::int32_t base_anarchy_turns = 2;
    UnlockRules unlock{};
    bool policy_require_cities = true;
    bool government_allow_empty_policy_slots = false;
    std::vector<PolicyBuilding> buildings{};
    // Ordered government references, one row per tier including unused tiers.
    std::vector<std::vector<GovernmentId>> governments_by_tier{};

    [[nodiscard]] bool PolicyRequireCities() const;
    [[nodiscard]] bool GovernmentAllowEmptyPolicySlots() const;

    [[nodiscard]] PolicyId GetPolicyIndex(std::uint32_t value) const;
    [[nodiscard]] GovernmentId GetGovernmentIndex(std::uint32_t value) const;
};

struct Context {
    const Rules& rules;
    const GameCore::Game::Culture& culture;
    GameCore::Player::Culture& player;
    const GameCore::Game::Techs& technologies;
    const GameCore::Player::Techs& techs;
    std::int32_t turn = 0;
    std::int32_t start_era = 0;
    std::int32_t player_game_era = 0;
    bool dark = false;
    bool golden = false;
    bool allow_dark_policies = false;
    std::vector<bool> can_ever_earn_class{};
    std::function<void(GovernmentId target, GovernmentId previous, std::int32_t turns)> anarchy_signal{};
};

struct Slot {
    SlotType type = none;
    PolicyId policy = none;
    bool operator==(const Slot&) const = default;
};

namespace Detail {

// ASL sort specialized for government history. Tied cards can be restored
// in different slots depending on their positions after partitioning.
struct PreviousGovernmentPolicySort {
    const Context& context;
    using Rows = std::span<Slot>;

    bool operator()(const Slot& left, const Slot& right) const;
    void Med3(Slot& first, Slot& middle, Slot& last) const;
    void Median(Rows rows) const;
    std::pair<std::size_t, std::size_t> Partition(Rows rows) const;
    void InsertionSort(Rows rows) const;
    void PushHeap(Rows rows, std::size_t hole, std::size_t top, Slot saved) const;
    void AdjustHeap(Rows rows, std::size_t top, Slot saved) const;
    void MakeHeap(Rows rows) const;
    void PopHeap(Rows remaining, Slot& out, Slot saved) const;
    void SortHeap(Rows rows) const;
    void Sort(Rows rows, std::ptrdiff_t budget) const;
    void Sort(Rows rows) const;
};

// Temporary counts in slot definition order. The game keeps six entries inline.
struct SlotFillInfo {
    SlotType type;
    bool wildcard;
    std::int32_t needed;
    std::int32_t available;
    bool operator==(const SlotFillInfo&) const = default;
};

using Fill = SlotFillInfo;
void MoveBackwardImpl(Fill* first, Fill* last, Fill* end);
void MoveBackwardChooser(Fill* first, Fill* last, Fill* end);
void MoveBackwardGeneric(Fill* first, Fill* last, Fill* end);
void MoveBackward(Fill* first, Fill* last, Fill* end);
Fill* UninitializedMoveImpl(Fill* first, Fill* last, Fill* out);
Fill* UninitializedMoveStart(Fill* first, Fill* last, Fill* out);
Fill* UninitializedMovePtr(Fill* first, Fill* last, Fill* out);

class SlotFillBuffer {
    std::array<Fill, 6> local_{};
    std::unique_ptr<Fill[]> heap_;
    std::uint32_t size_ = 0;
    std::uint32_t capacity_ = 6;

public:
    SlotFillBuffer();
    SlotFillBuffer(const SlotFillBuffer&) = delete;
    SlotFillBuffer& operator=(const SlotFillBuffer&) = delete;
    Fill* begin();
    Fill* end();
    static std::uint32_t GetNewCapacity(std::uint32_t current);
    void DoInsertValue(Fill* position, const Fill& value);
    void PushBack(const Fill& value);
};

}  // namespace Detail

struct SlotReplacement {
    SlotType from;
    SlotType to;
    bool all;
};

struct SlotModifier {
    GovernmentId government;
    SlotType type;
    std::int32_t delta;
};

enum class Signal {
    PolicyAdded, PolicyRemoved, PolicyObsoleted, SlotsBuilt,
    GovernmentRemoved, GovernmentAdded, Anarchy
};

struct PlayerPolicies;
// Read-only, synchronous observer. ID is a policy, government, or none for SlotsBuilt.
using Observer = std::function<void(const PlayerPolicies&, Signal, std::int32_t)>;

// The effect argument processor supplies resolved indexes and signed Q8 values.
struct SlotArguments {
    SlotType type = none, added = none, replaced = none;
    bool replaces_all = false;
    GovernmentId government = none;
    std::vector<SlotType> types{};
    std::vector<std::int32_t> amounts_q8{};
};

struct SlotTarget {
    PlayerPolicies& policies;
    const Context& context;
    Observer observe{};
    Simulation::Civics::Observer report{};
};

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2431dc0
struct AdjustGovernmentSlotType {
    Simulation::Policies::SlotType type = Simulation::Policies::none;
    bool Initialize(const Simulation::Policies::SlotArguments&);
    bool Apply(const Simulation::Policies::SlotTarget&) const;
    bool Remove(const Simulation::Policies::SlotTarget&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x248dae0
    static void Construct();
};

// Linux XP2 RVA 0x2436e30
struct ReplaceGovernmentSlotType {
    Simulation::Policies::SlotReplacement change{Simulation::Policies::none, Simulation::Policies::none, false};
    bool Initialize(const Simulation::Policies::SlotArguments&);
    bool Apply(const Simulation::Policies::SlotTarget&) const;
    bool Remove(const Simulation::Policies::SlotTarget&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25a2a30
    static void Construct();
};

// Linux XP2 RVA 0x2437990 0x24379c0
struct AdjustGovernmentSlots {
    Simulation::Policies::GovernmentId government = Simulation::Policies::none;
    std::vector<Simulation::Policies::SlotType> types;
    std::vector<std::int32_t> amounts;
    bool Initialize(const Simulation::Policies::SlotArguments&);
    bool Apply(const Simulation::Policies::SlotTarget&) const;
    bool Remove(const Simulation::Policies::SlotTarget&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25f3b80
    static void Construct();
};

} // namespace GameEffects::Effects

namespace Simulation::Policies {

struct PlayerPolicies {
    explicit PlayerPolicies(const Rules& rules);

    GovernmentId current = none;
    GovernmentId pending = none;
    std::int32_t adopted = 0;
    std::int32_t anarchy_end = none;
    std::int32_t policy_change_turn = none;
    std::vector<bool> government_grants;
    std::vector<std::int32_t> usage;
    std::vector<GovernmentId> by_tier;
    std::vector<bool> grants, purchased, enacted, active, banned;
    std::vector<std::pair<PolicyId, std::int32_t>> policy_favor;
    std::vector<Slot> slots, previous;
    std::vector<SlotType> additions, removals;
    std::vector<SlotModifier> modifiers;
    std::vector<SlotReplacement> replacements;

    [[nodiscard]] bool HasPolicy(PolicyId id) const;
    void UnlockPolicy(PolicyId id);
    void LockPolicy(PolicyId id);
    [[nodiscard]] bool IsPolicyUnlocked(const Context&, PolicyId id) const;
    [[nodiscard]] bool CanPolicyBeSlotted(const Context&, PolicyId id, GovernmentId government = none) const;
    [[nodiscard]] bool IsPolicyObsolete(const Context&, PolicyId id) const;
    void ObsoletePolicies(const Context&, const Observer& = {}, const Simulation::Civics::Observer& report = {});

    [[nodiscard]] bool IsPolicyActive(PolicyId id) const;
    void SetPolicyActive(PolicyId id, bool value);
    [[nodiscard]] bool HasPolicyBeenEnacted(PolicyId id) const;
    void SetPolicyEnacted(PolicyId id);
    [[nodiscard]] bool IsPolicyBanned(PolicyId id) const;
    void SetPolicyBanned(PolicyId id, bool value, const Observer& = {});
    [[nodiscard]] bool PolicyChangeMade(std::int32_t turn) const;
    void SetPolicyChangeMade(bool value, std::int32_t turn);
    [[nodiscard]] std::int32_t GetEnactPolicyCost(PolicyId id) const;
    [[nodiscard]] std::int32_t GetCostToUnlockPolicies(const Context&) const;

    [[nodiscard]] std::int32_t GetNumPoliciesEnacted() const;
    [[nodiscard]] std::int32_t GetNumPoliciesEnactedSpecificType(const Rules&, SlotType type) const;
    [[nodiscard]] std::int32_t GetNumPolicySlots() const;
    [[nodiscard]] std::int32_t GetNumPolicySlotsOpen() const;
    [[nodiscard]] std::int32_t GetNumPolicySlotsSpecificType(SlotType type) const;
    [[nodiscard]] std::int32_t GetNumPoliciesUnlocked(const Context&) const;
    [[nodiscard]] std::int32_t GetNumPoliciesUnlockedOfType(const Context&, SlotType type) const;
    [[nodiscard]] bool CanFillAllPolicySlots(const Context&) const;

    [[nodiscard]] PolicyId GetSlotPolicy(std::int32_t index) const;
    [[nodiscard]] SlotType GetSlotType(std::int32_t index) const;
    [[nodiscard]] bool CanSlotPolicy(const Context&, PolicyId id, std::int32_t index) const;
    bool SlotPolicy(const Context&, PolicyId id, std::int32_t index, const Observer& = {},
                    const Simulation::Civics::Observer& report = {});
    bool ClearPolicySlot(std::int32_t index, const Observer& = {}, const Simulation::Civics::Observer& report = {});
    void ClearPolicies(SlotType type, const Observer& = {}, const Simulation::Civics::Observer& report = {});
    void StorePreviousGovernmentPolicies(const Context&);
    Slot GetAppropriatePreviousGovernmentPolicy(SlotType type);
    void AddPolicySlot(SlotType type);
    void RemovePolicySlot(SlotType type);
    void BuildSlots(const Context&, GovernmentId id, const Observer& = {});

    void SetModifiedPolicySlot(const Context&, SlotType, bool add, const Observer& = {},
                               const Simulation::Civics::Observer& report = {});
    void RemoveModifiedPolicySlot(const Context&, SlotType, bool add, const Observer& = {},
                                  const Simulation::Civics::Observer& report = {});
    void SetReplacedPolicySlot(const Context&, SlotType from, SlotType to, bool all,
                               const Observer& = {}, const Simulation::Civics::Observer& report = {});
    void RemoveReplacedPolicySlot(const Context&, SlotType from, SlotType to,
                                  const Observer& = {}, const Simulation::Civics::Observer& report = {});
    void SetGovernmentTypeSlotModifier(const Context&, GovernmentId, SlotType, bool add,
                                       const Observer& = {}, const Simulation::Civics::Observer& report = {});
    void RemoveGovernmentTypeSlotModifier(const Context&, GovernmentId, SlotType, bool add,
                                          const Observer& = {}, const Simulation::Civics::Observer& report = {});
    [[nodiscard]] PolicyId GetPolicyToUnlock(const Rules&, std::int32_t building) const;
    void OnPlayerBuildingDestroyed(const Context&, std::int32_t city_owner, std::int32_t building,
                                   const Observer& = {}, const Simulation::Civics::Observer& report = {});
    void SetFavorPerTurnFromPolicy(PolicyId, std::int32_t amount);
    [[nodiscard]] std::int32_t GetFavorPerTurnFromPolicy(PolicyId) const;
    [[nodiscard]] std::int32_t CalcFavorPerTurnFromCurrentPolicies() const;

    [[nodiscard]] bool CivicUnlocksGovernment(const Rules&, Simulation::Civics::CivicId) const;
    [[nodiscard]] bool HasGovernment(GovernmentId id) const;
    void UnlockGovernment(const Context&, GovernmentId id);
    [[nodiscard]] bool IsGovernmentUnlocked(const Context&, GovernmentId id) const;
    [[nodiscard]] bool CanChangeGovernment(const Context&, GovernmentId id) const;
    [[nodiscard]] bool CanChangeGovernmentAtAll(const Context&) const;
    [[nodiscard]] bool GovernmentChangeMade(std::int32_t turn) const;
    [[nodiscard]] bool GetGovernmentUsageCount(GovernmentId id) const;
    [[nodiscard]] std::int32_t GetAnarchyEndTurn() const;
    [[nodiscard]] std::int32_t GetAnarchyTurns(const Rules&, GovernmentId id) const;
    void PlaceInAnarchy(std::int32_t turn, std::int32_t duration);
    // Direct setter. Command eligibility is checked separately.
    bool SetCurrentGovernment(const Context&, GovernmentId id, const Observer& = {},
                              const Simulation::Civics::Observer& report = {});
};

}  // namespace Simulation::Policies
