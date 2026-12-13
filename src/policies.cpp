#include "c6/policies.hpp"
#include "c6/production.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <utility>

namespace c6::policies {
namespace {

template<class T>
bool Valid(const std::vector<T>& values, std::int32_t index) {
    return index >= 0 && static_cast<std::size_t>(index) < values.size();
}

bool MeetsAge(const Context& c, const Policy& policy) {
    return (!policy.dark || c.dark || c.allow_dark_policies) && (!policy.golden || c.golden);
}

template<class Definition>
std::int32_t FindIndex(const std::vector<Definition>& definitions, std::uint32_t value) {
    if (value < definitions.size()) return static_cast<std::int32_t>(value);
    if (value <= 0x7ff) return none;
    const auto found = std::ranges::find(definitions, value, &Definition::hash);
    return found == definitions.end() ? none : static_cast<std::int32_t>(found - definitions.begin());
}

}  // namespace

// Linux XP2 RVA 0x2d2cae0
bool Rules::PolicyRequireCities() const {
    return policy_require_cities;
}

// Linux XP2 RVA 0x2d2caf0
bool Rules::GovernmentAllowEmptyPolicySlots() const {
    return government_allow_empty_policy_slots;
}

// Linux XP2 RVA 0x2954c70
PolicyId Rules::GetPolicyIndex(std::uint32_t value) const {
    return FindIndex(policies, value);
}

// Linux XP2 RVA 0x29558b0
GovernmentId Rules::GetGovernmentIndex(std::uint32_t value) const {
    return FindIndex(governments, value);
}

// Linux XP2 RVA 0x2a6f5e0 (partial, fresh player)
PlayerPolicies::PlayerPolicies(const Rules& rules)
    : government_grants(rules.governments.size()), usage(rules.governments.size()),
      grants(rules.policies.size()), enacted(grants.size()), active(grants.size()), banned(grants.size()) {
    for (const auto& government : rules.governments) {
        if (government.tier >= 0 && !Valid(by_tier, government.tier)) {
            by_tier.resize(static_cast<std::size_t>(government.tier) + 1, none);
        }
    }
}

// Linux XP2 RVA 0x2a75b20
bool PlayerPolicies::HasPolicy(PolicyId id) const { return Valid(grants, id) && grants[id]; }

// Linux XP2 RVA 0x2a75bc0
void PlayerPolicies::UnlockPolicy(PolicyId id) {
    if (Valid(grants, id)) grants[id] = true;
}

// Linux XP2 RVA 0x2a75c10
void PlayerPolicies::LockPolicy(PolicyId id) {
    if (HasPolicy(id)) grants[id] = false;
}

// Linux XP2 RVA 0x2a759d0
bool PlayerPolicies::IsPolicyUnlocked(const Context& c, PolicyId id) const {
    if (!Valid(c.rules.policies, id)) return false;
    if (HasPolicy(id)) return true;
    const auto& p = c.rules.policies[id];
    if (p.explicit_unlock || p.requires_government_unlock) return false;
    if (p.civic != none && !c.player.HasCivic(c.culture, p.civic)) return false;
    if (p.tech != none && !c.techs.HasTech(c.technologies, p.tech)) return false;
    return !(p.dark || p.golden) || c.culture.current_era != c.start_era;
}

// Linux XP2 RVA 0x2a74e40
bool PlayerPolicies::CanPolicyBeSlotted(const Context& c, PolicyId id, GovernmentId government) const {
    if (!IsPolicyUnlocked(c, id)) return false;
    const auto& p = c.rules.policies[id];
    if (p.minimum_era != none && c.player_game_era < p.minimum_era) return false;
    if (p.maximum_era != none && c.player_game_era > p.maximum_era) return false;
    if (!MeetsAge(c, p)) return false;
    if (Valid(c.rules.governments, current) && c.rules.governments[current].policy_to_unlock == id)
        return false;
    if (government == none) government = current;
    return p.exclusive_to.empty() || (Valid(c.rules.governments, government)
        && std::ranges::find(p.exclusive_to, government) != p.exclusive_to.end());
}

// Linux XP2 RVA 0x2a73570
bool PlayerPolicies::IsPolicyObsolete(const Context& c, PolicyId id) const {
    for (const auto& rule : c.rules.obsolete) {
        if (rule.policy != id) continue;
        if (rule.replacement != none && IsPolicyUnlocked(c, rule.replacement)) return true;
        const auto required = rule.required_great_person_class;
        if (required != none && !c.can_ever_earn_class.at(required)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a73140
void PlayerPolicies::ObsoletePolicies(const Context& c, const Observer& observe,
                                      const civics::Observer& report) {
    for (auto& slot : slots) {
        const auto id = slot.policy;
        if (id == none) continue;
        const auto remove = [&] {
            SetPolicyActive(id, false);
            slot.policy = none;
            if (observe) observe(*this, Signal::PolicyObsoleted, id);
            if (report) report(civics::Report::policy_obsoleted, id);
        };
        // Three independent checks on the original ID, even after removal.
        if (IsPolicyActive(id) && IsPolicyObsolete(c, id)) remove();
        const auto& p = c.rules.policies.at(id);
        if (!MeetsAge(c, p)) remove();
        const auto& eras = c.culture.eras;
        if (p.maximum_era != none && Valid(eras, c.culture.current_era)
            && eras.at(p.maximum_era).chronology < eras[c.culture.current_era].chronology) remove();
    }
}

// Linux XP2 RVA 0x2a73530
bool PlayerPolicies::IsPolicyActive(PolicyId id) const { return Valid(active, id) && active[id]; }

// Linux XP2 RVA 0x2a73680
void PlayerPolicies::SetPolicyActive(PolicyId id, bool value) {
    if (Valid(active, id)) active[id] = value;
}

// Linux XP2 RVA 0x2a76320
bool PlayerPolicies::HasPolicyBeenEnacted(PolicyId id) const {
    return Valid(enacted, id) && enacted[id];
}

// Linux XP2 RVA 0x2a761f0
void PlayerPolicies::SetPolicyEnacted(PolicyId id) {
    if (Valid(enacted, id)) enacted[id] = true;
}

// Linux XP2 RVA 0x2a76080
bool PlayerPolicies::IsPolicyBanned(PolicyId id) const { return Valid(banned, id) && banned[id]; }

// Linux XP2 RVA 0x2a76360
void PlayerPolicies::SetPolicyBanned(PolicyId id, bool value, const Observer& observe) {
    if (!Valid(banned, id)) return;
    banned[id] = value;
    if (!value || !IsPolicyActive(id)) return;
    const auto found = std::ranges::find(slots, id, &Slot::policy);
    if (found != slots.end()) {
        ClearPolicySlot(found - slots.begin(), observe);
        SetPolicyChangeMade(false, none);
    }
}

// Linux XP2 RVA 0x2a784d0
bool PlayerPolicies::PolicyChangeMade(std::int32_t turn) const { return policy_change_turn == turn; }

// Linux XP2 RVA 0x2a74880
void PlayerPolicies::SetPolicyChangeMade(bool value, std::int32_t turn) {
    policy_change_turn = value ? turn : none;
}

// Linux XP2 RVA 0x2a75f10
std::int32_t PlayerPolicies::GetEnactPolicyCost(PolicyId) const { return 0; }

// Linux XP2 RVA 0x2a78520
std::int32_t PlayerPolicies::GetCostToUnlockPolicies(const Context& c) const {
    if (c.player.CivicCompletedThisTurn() || GetNumPolicySlotsOpen() > 0) return 0;
    const auto& rules = c.rules.unlock;
    std::int32_t cost = 100;
    if (const auto& speed = rules.speed) {
        const auto tech = c.techs.GetPercentCompleteAllTechs(c.technologies);
        const auto civic = c.player.GetPercentCompleteAllCivics(c.culture);
        const auto scale = [&](std::int32_t base) {
            return ProductionCosts{}.ComputeCostEscalation(1, base, rules.escalation, std::max(tech, civic));
        };
        const auto maximum = scale(speed->maximum);
        const auto minimum = scale(speed->minimum);
        const auto drop = scale(speed->per_turn_drop);
        const auto elapsed = std::uint32_t(c.turn) - 1u - std::uint32_t(policy_change_turn);
        cost = std::max(minimum, std::int32_t(std::uint32_t(maximum) - elapsed * std::uint32_t(drop)));
    }
    if (rules.with_faith && rules.gold_equivalent > 0) cost /= rules.gold_equivalent;
    if (!rules.purchase_divisor) throw std::invalid_argument("zero purchase divisor");
    return cost - std::int64_t{cost} % rules.purchase_divisor;
}

// Linux XP2 RVA 0x2a75e30
std::int32_t PlayerPolicies::GetNumPoliciesEnacted() const {
    return std::count(enacted.begin(), enacted.end(), true);
}

// Linux XP2 RVA 0x2a75e80
std::int32_t PlayerPolicies::GetNumPoliciesEnactedSpecificType(const Rules& rules, SlotType type) const {
    return std::ranges::count_if(slots, [&](Slot s) {
        return Valid(rules.policies, s.policy) && rules.policies[s.policy].type == type;
    });
}

// Linux XP2 RVA 0x2a75120
std::int32_t PlayerPolicies::GetNumPolicySlots() const {
    return current == none ? 0 : static_cast<std::int32_t>(slots.size());
}

// Linux XP2 RVA 0x2a74de0
std::int32_t PlayerPolicies::GetNumPolicySlotsOpen() const {
    return GetNumPolicySlots() ? std::ranges::count(slots, none, &Slot::policy) : 0;
}

// Linux XP2 RVA 0x2a75150
std::int32_t PlayerPolicies::GetNumPolicySlotsSpecificType(SlotType type) const {
    return current == none ? 0 : std::ranges::count(slots, type, &Slot::type);
}

// Linux XP2 RVA 0x2a75dd0
std::int32_t PlayerPolicies::GetNumPoliciesUnlocked(const Context& c) const {
    std::int32_t count = 0;
    for (PolicyId i = 0; Valid(c.rules.policies, i); ++i) count += IsPolicyUnlocked(c, i);
    return count;
}

// Linux XP2 RVA 0x2a756f0
std::int32_t PlayerPolicies::GetNumPoliciesUnlockedOfType(const Context& c, SlotType type) const {
    std::int32_t count = 0;
    for (PolicyId i = 0; Valid(c.rules.policies, i); ++i) {
        if (IsPolicyUnlocked(c, i) && type != none && c.rules.policies[i].type == type) ++count;
    }
    return count;
}

namespace detail {

// The three jumps specialize the reverse move for this record. The sole
// caller uses the writes only. No destination pointer survives in rax.
// Linux XP2 RVA 0x2a7d3f0
void MoveBackwardImpl(Fill* first, Fill* last, Fill* end) {
    while (last != first) *--end = *--last;
}

// Linux XP2 RVA 0x2a7d3e0
void MoveBackwardChooser(Fill* first, Fill* last, Fill* end) {
    MoveBackwardImpl(first, last, end);
}

// Linux XP2 RVA 0x2a7d3d0
void MoveBackwardGeneric(Fill* first, Fill* last, Fill* end) {
    MoveBackwardChooser(first, last, end);
}

// Linux XP2 RVA 0x2a7d2f0
void MoveBackward(Fill* first, Fill* last, Fill* end) {
    MoveBackwardGeneric(first, last, end);
}

// Linux XP2 RVA 0x2a7d460
Fill* UninitializedMoveImpl(Fill* first, Fill* last, Fill* out) {
    while (first != last) {
        std::construct_at(out, *first);
        ++first;
        ++out;
    }
    return out;
}

// Linux XP2 RVA 0x2a7d430
Fill* UninitializedMoveStart(Fill* first, Fill* last, Fill* out) {
    return UninitializedMoveImpl(first, last, out);
}

// Linux XP2 RVA 0x2a7d340
Fill* UninitializedMovePtr(Fill* first, Fill* last, Fill* out) {
    return UninitializedMoveStart(first, last, out);
}

// Linux XP2 RVA 0x2a756a0
SlotFillBuffer::SlotFillBuffer() = default;

// Linux XP2 RVA 0x2a757c0
Fill* SlotFillBuffer::begin() {
    return heap_ ? heap_.get() : local_.data();
}

// Linux XP2 RVA 0x2a757d0
Fill* SlotFillBuffer::end() {
    return begin() + size_;
}

// Linux XP2 RVA 0x2a7d300
std::uint32_t SlotFillBuffer::GetNewCapacity(std::uint32_t current) {
    return current ? 2u * current : 1u;
}

// Linux XP2 RVA 0x2a7d210
void SlotFillBuffer::DoInsertValue(Fill* position, const Fill& value) {
    auto* last = end();
    if (size_ < capacity_) {
        if (position == last) return PushBack(value);
        // Mid-range insertion may refer to a record about to shift right.
        auto* source = &value;
        if (std::less_equal<const Fill*>{}(position, source) && std::less<const Fill*>{}(source, last))
            ++source;
        *last = last[-1];
        MoveBackward(position, last - 1, last);
        *position = *source;
    } else {
        const auto capacity = GetNewCapacity(size_);
        if (capacity <= size_) throw std::length_error("too many policy slot types");
        auto storage = std::make_unique_for_overwrite<Fill[]>(capacity);
        auto* next = UninitializedMovePtr(begin(), position, storage.get());
        *next = value;
        UninitializedMovePtr(position, last, next + 1);
        heap_ = std::move(storage);
        capacity_ = capacity;
    }
    ++size_;
}

// Linux XP2 RVA 0x2a75790
void SlotFillBuffer::PushBack(const Fill& value) {
    if (size_ < capacity_) {
        begin()[size_++] = value;
    } else {
        DoInsertValue(end(), value);
    }
}

}  // namespace detail

// Linux XP2 RVA 0x2a754b0
bool PlayerPolicies::CanFillAllPolicySlots(const Context& c) const {
    using Pool = detail::SlotFillInfo;
    detail::SlotFillBuffer pools;
    for (SlotType type = 0; Valid(c.rules.allows_any, type); ++type) {
        pools.PushBack({type, c.rules.allows_any[type], GetNumPolicySlotsSpecificType(type),
            GetNumPoliciesUnlockedOfType(c, type)});
    }
    auto fill = [](Pool& target, Pool& source) {
        const auto count = std::min(target.needed, source.available);
        target.needed -= count;
        source.available -= count;
    };
    for (auto& pool : pools) {
        if (!pool.wildcard && pool.needed > 0) fill(pool, pool);
    }
    for (auto& pool : pools) {
        if (!pool.wildcard || pool.needed <= 0) continue;
        for (auto& source : pools) {
            if (!pool.needed) break;
            fill(pool, source);
        }
    }
    return std::ranges::none_of(pools, [](Pool pool) { return pool.needed > 0; });
}

// Linux XP2 RVA 0x2a75f20
PolicyId PlayerPolicies::GetSlotPolicy(std::int32_t index) const {
    return Valid(slots, index) ? slots[index].policy : none;
}

// Linux XP2 RVA 0x2a75f60
SlotType PlayerPolicies::GetSlotType(std::int32_t index) const {
    return Valid(slots, index) ? slots[index].type : none;
}

// Linux XP2 RVA 0x2a75fa0
bool PlayerPolicies::CanSlotPolicy(const Context& c, PolicyId id, std::int32_t index) const {
    id = c.rules.GetPolicyIndex(id);
    if (!Valid(c.rules.policies, id) || IsPolicyBanned(id) || IsPolicyActive(id)
        || !CanPolicyBeSlotted(c, id, current)) return false;
    const auto type = GetSlotType(index);
    return Valid(c.rules.allows_any, type)
        && (type == c.rules.policies[id].type || c.rules.allows_any[type]);
}

// Linux XP2 RVA 0x2a760c0
bool PlayerPolicies::SlotPolicy(const Context& c, PolicyId id, std::int32_t index, const Observer& observe,
                                const civics::Observer& report) {
    id = c.rules.GetPolicyIndex(id);
    if (!CanSlotPolicy(c, id, index)) return false;
    SetPolicyEnacted(id);
    SetPolicyActive(id, true);
    const auto old = slots[index].policy;
    if (old != none) {
        if (observe) observe(*this, Signal::PolicyRemoved, old);
        SetPolicyActive(old, false);
    }
    slots[index].policy = id;
    if (observe) observe(*this, Signal::PolicyAdded, id);
    if (report) report(civics::Report::policy_changed, id);
    return true;
}

// Linux XP2 RVA 0x2a76230
bool PlayerPolicies::ClearPolicySlot(std::int32_t index, const Observer& observe,
                                     const civics::Observer& report) {
    const auto old = GetSlotPolicy(index);
    if (old == none) return false;
    SetPolicyActive(old, false);
    slots[index].policy = none;
    if (observe) observe(*this, Signal::PolicyRemoved, old);
    if (report) report(civics::Report::policy_changed, old);
    return true;
}

// Linux XP2 RVA 0x2a746a0
void PlayerPolicies::ClearPolicies(SlotType type, const Observer& observe, const civics::Observer& report) {
    for (auto& slot : slots) {
        if (type == none ? slot.policy == none : slot.type != type) continue;
        SetPolicyActive(slot.policy, false);
        if (observe) observe(*this, Signal::PolicyRemoved, slot.policy);
        if (report) report(civics::Report::policy_changed, slot.policy);
        if (type != none) slot.policy = none;
    }
    if (type == none) slots.clear();
}

// Linux XP2 RVA 0x2a745e0
void PlayerPolicies::StorePreviousGovernmentPolicies(const Context& c) {
    if (!slots.empty()) previous = slots;
    // Linux XP2 RVA 0x2a9aed0 (comparator)
    std::stable_sort(previous.begin(), previous.end(), [&](Slot a, Slot b) {
        if (a.policy == none || b.policy == none) return a.policy > b.policy;
        const auto left = c.rules.policies.at(a.policy).civic;
        const auto right = c.rules.policies.at(b.policy).civic;
        if (left == none || right == none) return left != none;
        return c.culture.definitions.at(left).cost > c.culture.definitions.at(right).cost;
    });
}

// Linux XP2 RVA 0x2a74500
Slot PlayerPolicies::GetAppropriatePreviousGovernmentPolicy(SlotType type) {
    for (auto& slot : previous) {
        if (slot.type == type && Valid(active, slot.policy)) {
            SetPolicyActive(slot.policy, true);
            return std::exchange(slot, Slot{});
        }
    }
    return {type};
}

// Linux XP2 RVA 0x2a74d40
void PlayerPolicies::AddPolicySlot(SlotType type) {
    if (type != none) slots.push_back({type});
}

// Linux XP2 RVA 0x2a74d70
void PlayerPolicies::RemovePolicySlot(SlotType type) {
    if (type == none) return;
    auto first = std::ranges::find(slots, type, &Slot::type);
    if (first != slots.end()) slots.erase(first);
}

// Linux XP2 RVA 0x2a74960
void PlayerPolicies::BuildSlots(const Context& c, GovernmentId id, const Observer& observe) {
    if (id == none) return;
    for (auto [type, count] : c.rules.governments.at(id).slots) {
        for (int i = 0; i < count; ++i) AddPolicySlot(type);
    }
    for (auto type : additions) AddPolicySlot(type);
    for (auto type : removals) RemovePolicySlot(type);
    for (auto [government, type, delta] : modifiers) {
        if (government != current || delta == std::numeric_limits<std::int32_t>::min()) continue;
        for (; delta > 0; --delta) AddPolicySlot(type);
        for (; delta < 0; ++delta) RemovePolicySlot(type);
    }
    for (auto [from, to, all] : replacements) {
        for (auto i = slots.size(); i > 0; --i) {
            if (slots[i - 1].type != from) continue;
            slots.erase(slots.begin() + (i - 1));
            AddPolicySlot(to);
            if (!all) break;
        }
    }
    for (auto& slot : slots) {
        if (GetNumPolicySlotsOpen() < 2) break;
        auto prior = GetAppropriatePreviousGovernmentPolicy(slot.type);
        if (prior.policy == none || CanPolicyBeSlotted(c, prior.policy, id)) slot.policy = prior.policy;
    }
    if (observe) observe(*this, Signal::SlotsBuilt, none);
}

// Linux XP2 RVA 0x2a78460
bool PlayerPolicies::CivicUnlocksGovernment(const Rules& rules, civics::CivicId id) const {
    for (const auto& government : rules.governments) {
        if (government.civic != none && government.civic == id) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a75b60
bool PlayerPolicies::HasGovernment(GovernmentId id) const {
    return Valid(government_grants, id) && government_grants[id];
}

// Linux XP2 RVA 0x2a75c60
void PlayerPolicies::UnlockGovernment(const Context& c, GovernmentId id) {
    if (Valid(government_grants, id) && !IsGovernmentUnlocked(c, id)) government_grants[id] = true;
}

// Linux XP2 RVA 0x2a74440
bool PlayerPolicies::IsGovernmentUnlocked(const Context& c, GovernmentId id) const {
    if (!Valid(c.rules.governments, id)) return false;
    const auto civic = c.rules.governments[id].civic;
    return HasGovernment(id) || civic == none || c.player.HasCivic(c.culture, civic);
}

// Linux XP2 RVA 0x2a743f0
bool PlayerPolicies::CanChangeGovernment(const Context& c, GovernmentId id) const {
    return id != current && IsGovernmentUnlocked(c, id);
}

// Linux XP2 RVA 0x2a74490
bool PlayerPolicies::CanChangeGovernmentAtAll(const Context& c) const {
    bool any = false;
    for (GovernmentId i = 0; Valid(c.rules.governments, i); ++i) any |= CanChangeGovernment(c, i);
    return any;
}

// Linux XP2 RVA 0x2a784f0
bool PlayerPolicies::GovernmentChangeMade(std::int32_t turn) const { return adopted == turn; }

// Linux XP2 RVA 0x21d5ae0
bool PlayerPolicies::GetGovernmentUsageCount(GovernmentId id) const { return usage.at(id) != 0; }

// Linux XP2 RVA 0x2a748d0
std::int32_t PlayerPolicies::GetAnarchyTurns(const Rules& rules, GovernmentId id) const {
    return GetGovernmentUsageCount(id) ? static_cast<std::int32_t>(rules.base_anarchy_turns + 1LL) : 0;
}

// Linux XP2 RVA 0x2a74900
void PlayerPolicies::PlaceInAnarchy(std::int32_t turn, std::int32_t duration) {
    anarchy_end = static_cast<std::int32_t>(std::int64_t{turn} + duration);
}

// Linux XP2 RVA 0x2a72100
bool PlayerPolicies::SetCurrentGovernment(const Context& c, GovernmentId id, const Observer& observe,
                                          const civics::Observer& report) {
    if (!Valid(c.rules.governments, id)) return false;
    const auto original = current;
    if (current != none && observe) observe(*this, Signal::GovernmentRemoved, current);
    StorePreviousGovernmentPolicies(c);
    ClearPolicies(none, observe, report);
    SetPolicyChangeMade(false, c.turn);
    const auto tier = c.rules.governments[id].tier;
    if (tier != none) by_tier.at(tier) = id;
    std::int32_t duration = 0;
    if (current != id) {
        if (original != none) duration = GetAnarchyTurns(c.rules, id);
        if (duration > 0) {
            current = none;
            pending = id;
            PlaceInAnarchy(c.turn, duration);
            if (observe) observe(*this, Signal::Anarchy, id);
            if (c.anarchy_signal) c.anarchy_signal(id, original, duration);
            if (report) report(civics::Report::anarchy_started, none);
        } else {
            current = id;
            usage[id] = 1;
        }
        adopted = c.turn;
    }
    if (duration == 0) {
        BuildSlots(c, id, observe);
        if (observe) observe(*this, Signal::GovernmentAdded, current);
    }
    if (report) report(civics::Report::government_changed, current);
    c.player.CheckGovernmentNotifications(report);
    return true;
}

}  // namespace c6::policies
