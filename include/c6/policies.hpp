#pragma once

#include "c6/civics.hpp"

#include <array>
#include <functional>
#include <memory>

namespace c6::policies {

using PolicyId = std::int32_t;
using SlotType = std::int32_t;
using GovernmentId = std::int32_t;
inline constexpr std::int32_t none = -1;

struct Policy {
    SlotType type = none;
    civics::CivicId civic = none;
    research::TechId tech = none;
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
    civics::CivicId civic = none;
    PolicyId policy_to_unlock = none;
    std::int32_t tier = none;
    std::uint32_t hash = 0;
};

struct UnlockSpeed {
    std::int32_t maximum = 100, minimum = 20, per_turn_drop = 10;
};

struct UnlockRules {
    std::optional<UnlockSpeed> speed{UnlockSpeed{}};
    std::int32_t escalation = 1000, gold_equivalent = 2, purchase_divisor = 5;
    bool with_faith = false;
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

    [[nodiscard]] bool PolicyRequireCities() const;
    [[nodiscard]] bool GovernmentAllowEmptyPolicySlots() const;

    [[nodiscard]] PolicyId GetPolicyIndex(std::uint32_t value) const;
    [[nodiscard]] GovernmentId GetGovernmentIndex(std::uint32_t value) const;
};

struct Context {
    const Rules& rules;
    const civics::GameCulture& culture;
    civics::PlayerCulture& player;
    const research::GameTechs& technologies;
    const research::PlayerTechs& techs;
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

namespace detail {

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

}  // namespace detail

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

struct PlayerPolicies {
    explicit PlayerPolicies(const Rules& rules);

    GovernmentId current = none;
    GovernmentId pending = none;
    std::int32_t adopted = none;
    std::int32_t anarchy_end = none;
    std::int32_t policy_change_turn = none;
    std::vector<bool> government_grants;
    std::vector<std::int32_t> usage;
    std::vector<GovernmentId> by_tier;
    std::vector<bool> grants, enacted, active, banned;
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
    void ObsoletePolicies(const Context&, const Observer& = {}, const civics::Observer& report = {});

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
                    const civics::Observer& report = {});
    bool ClearPolicySlot(std::int32_t index, const Observer& = {}, const civics::Observer& report = {});
    void ClearPolicies(SlotType type, const Observer& = {}, const civics::Observer& report = {});
    void StorePreviousGovernmentPolicies(const Context&);
    Slot GetAppropriatePreviousGovernmentPolicy(SlotType type);
    void AddPolicySlot(SlotType type);
    void RemovePolicySlot(SlotType type);
    void BuildSlots(const Context&, GovernmentId id, const Observer& = {});

    [[nodiscard]] bool CivicUnlocksGovernment(const Rules&, civics::CivicId) const;
    [[nodiscard]] bool HasGovernment(GovernmentId id) const;
    void UnlockGovernment(const Context&, GovernmentId id);
    [[nodiscard]] bool IsGovernmentUnlocked(const Context&, GovernmentId id) const;
    [[nodiscard]] bool CanChangeGovernment(const Context&, GovernmentId id) const;
    [[nodiscard]] bool CanChangeGovernmentAtAll(const Context&) const;
    [[nodiscard]] bool GovernmentChangeMade(std::int32_t turn) const;
    [[nodiscard]] bool GetGovernmentUsageCount(GovernmentId id) const;
    [[nodiscard]] std::int32_t GetAnarchyTurns(const Rules&, GovernmentId id) const;
    void PlaceInAnarchy(std::int32_t turn, std::int32_t duration);
    // Direct setter. Command eligibility is checked separately.
    bool SetCurrentGovernment(const Context&, GovernmentId id, const Observer& = {},
                              const civics::Observer& report = {});
};

}  // namespace c6::policies
