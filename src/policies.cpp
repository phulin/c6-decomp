#include "c6/policies.hpp"
#include "c6/player_events.hpp"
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

// Linux XP2 RVA 0x24238f0
std::int32_t Government::GetOtherGovernmentIntolerance() const {
    return other_government_intolerance;
}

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

PlayerPolicies::PlayerPolicies(const Rules& rules)
    : government_grants(rules.governments.size()), usage(rules.governments.size()),
      by_tier(rules.governments_by_tier.size(), none), grants(rules.policies.size()), purchased(grants.size()),
      enacted(grants.size()), active(grants.size()), banned(grants.size()) {
    if (!rules.governments_by_tier.empty()) return;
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

// Linux XP2 RVA 0x2a812f0
std::int32_t UnlockSpeed::GetCivicUnlockMaxCost() const { return maximum; }

// Linux XP2 RVA 0x2a81300
std::int32_t UnlockSpeed::GetCivicUnlockMinCost() const { return minimum; }

// Linux XP2 RVA 0x2a81310
std::int32_t UnlockSpeed::GetCivicUnlockPerTurnDrop() const { return per_turn_drop; }

// Linux XP2 RVA 0x2a81320
bool UnlockRules::GovernmentUnlockWithFaith() const { return with_faith; }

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
        const auto maximum = scale(speed->GetCivicUnlockMaxCost());
        const auto minimum = scale(speed->GetCivicUnlockMinCost());
        const auto drop = scale(speed->GetCivicUnlockPerTurnDrop());
        const auto elapsed = std::uint32_t(c.turn) - 1u - std::uint32_t(policy_change_turn);
        cost = std::max(minimum, std::int32_t(std::uint32_t(maximum) - elapsed * std::uint32_t(drop)));
    }
    if (rules.GovernmentUnlockWithFaith() && rules.gold_equivalent > 0) cost /= rules.gold_equivalent;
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

namespace detail {

// Linux XP2 RVA 0x2a9aed0
bool PreviousGovernmentPolicySort::operator()(const Slot& left, const Slot& right) const {
    if (left.policy == none || right.policy == none) return left.policy > right.policy;
    const auto prerequisite = [&](PolicyId id) -> const civics::Civic* {
        const auto& policies = context.rules.policies;
        if (!Valid(policies, id)) return nullptr;
        const auto civic = policies[id].civic;
        const auto& definitions = context.culture.definitions;
        return Valid(definitions, civic) && definitions[civic].present ? &definitions[civic] : nullptr;
    };
    const auto* a = prerequisite(left.policy);
    const auto* b = prerequisite(right.policy);
    if (!a || !b) return a && !b;
    return a->cost > b->cost;
}

// Linux XP2 RVA 0x2a9af80
void PreviousGovernmentPolicySort::Med3(Slot& first, Slot& middle, Slot& last) const {
    if ((*this)(middle, first)) std::swap(first, middle);
    if ((*this)(last, middle)) std::swap(middle, last);
    if ((*this)(middle, first)) std::swap(first, middle);
}

// Linux XP2 RVA 0x2a9ae30
void PreviousGovernmentPolicySort::Median(Rows rows) const {
    const auto mid = rows.size() / 2, last = rows.size() - 1;
    if (last > 40) {
        const auto step = rows.size() / 8;
        Med3(rows[0], rows[step], rows[2 * step]);
        Med3(rows[mid - step], rows[mid], rows[mid + step]);
        Med3(rows[last - 2 * step], rows[last - step], rows[last]);
        Med3(rows[step], rows[mid], rows[last - step]);
    } else {
        Med3(rows[0], rows[mid], rows[last]);
    }
}

// Linux XP2 RVA 0x2a9aa50
std::pair<std::size_t, std::size_t> PreviousGovernmentPolicySort::Partition(Rows rows) const {
    Median(rows);
    const auto& less = *this;
    auto lo = rows.size() / 2, hi = lo + 1;
    while (lo && !less(rows[lo - 1], rows[lo]) && !less(rows[lo], rows[lo - 1])) --lo;
    while (hi < rows.size() && !less(rows[hi], rows[lo]) && !less(rows[lo], rows[hi])) ++hi;

    // Grow the contiguous block of pivot ties [lo, hi) from both sides.
    auto left = lo, right = hi;
    for (;;) {
        while (right < rows.size()) {
            if (!less(rows[lo], rows[right])) {
                if (less(rows[right], rows[lo])) break;
                std::swap(rows[hi++], rows[right]);
            }
            ++right;
        }
        while (left) {
            if (!less(rows[left - 1], rows[lo])) {
                if (less(rows[lo], rows[left - 1])) break;
                std::swap(rows[--lo], rows[left - 1]);
            }
            --left;
        }
        if (!left && right == rows.size()) return {lo, hi};
        if (!left) {
            if (right != hi) std::swap(rows[lo], rows[hi]);
            ++hi;
            std::swap(rows[lo++], rows[right++]);
        } else if (right == rows.size()) {
            --lo;
            if (--left != lo) std::swap(rows[left], rows[lo]);
            std::swap(rows[lo], rows[--hi]);
        } else {
            std::swap(rows[--left], rows[right++]);
        }
    }
}

// Linux XP2 RVA 0x2a9ad40
void PreviousGovernmentPolicySort::InsertionSort(Rows rows) const {
    for (std::size_t i = 1; i < rows.size(); ++i) {
        auto pos = i;
        if ((*this)(rows[i], rows[0])) pos = 0;
        else while (pos && (*this)(rows[i], rows[pos - 1])) --pos;
        std::rotate(rows.begin() + pos, rows.begin() + i, rows.begin() + i + 1);
    }
}

// Linux XP2 RVA 0x2a9b130
void PreviousGovernmentPolicySort::PushHeap(Rows rows, std::size_t hole, std::size_t top, Slot saved) const {
    while (hole > top) {
        const auto parent = (hole - 1) / 2;
        if (!(*this)(rows[parent], saved)) break;
        rows[hole] = rows[parent];
        hole = parent;
    }
    rows[hole] = saved;
}

// Linux XP2 RVA 0x2a9b080
void PreviousGovernmentPolicySort::AdjustHeap(Rows rows, std::size_t top, Slot saved) const {
    auto hole = top;
    while (hole < rows.size() / 2) {
        auto child = hole * 2 + 1;
        if (child + 1 < rows.size() && !(*this)(rows[child + 1], rows[child])) ++child;
        rows[hole] = rows[child];
        hole = child;
    }
    PushHeap(rows, hole, top, saved);
}

// Linux XP2 RVA 0x2a9b000
void PreviousGovernmentPolicySort::MakeHeap(Rows rows) const {
    for (auto i = rows.size() / 2; i; --i) AdjustHeap(rows, i - 1, rows[i - 1]);
}

// Linux XP2 RVA 0x2a9b290
void PreviousGovernmentPolicySort::PopHeap(Rows remaining, Slot& out, Slot saved) const {
    out = remaining.front();
    AdjustHeap(remaining, 0, saved);
}

// Linux XP2 RVA 0x2a9b1c0
void PreviousGovernmentPolicySort::SortHeap(Rows rows) const {
    while (rows.size() > 1) {
        auto& out = rows.back();
        rows = rows.first(rows.size() - 1);
        PopHeap(rows, out, out);
    }
}

// Linux XP2 RVA 0x2a9a940
void PreviousGovernmentPolicySort::Sort(Rows rows, std::ptrdiff_t budget) const {
    while (rows.size() > 32 && budget > 0) {
        const auto [lo, hi] = Partition(rows);
        budget = budget / 2 + budget / 4;
        auto left = rows.first(lo), right = rows.subspan(hi);
        if (left.size() < right.size()) {
            Sort(left, budget);
            rows = right;
        } else {
            Sort(right, budget);
            rows = left;
        }
    }
    if (rows.size() > 32) {
        MakeHeap(rows);
        SortHeap(rows);
    } else if (rows.size() > 1) {
        InsertionSort(rows);
    }
}

// Linux XP2 RVA 0x2a81080
void PreviousGovernmentPolicySort::Sort(Rows rows) const {
    Sort(rows, std::ssize(rows));
}

}  // namespace detail

// Linux XP2 RVA 0x2a745e0
void PlayerPolicies::StorePreviousGovernmentPolicies(const Context& c) {
    if (!slots.empty()) previous = slots;
    detail::PreviousGovernmentPolicySort{c}.Sort(previous);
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

namespace {

void RebuildForSlotChange(PlayerPolicies& p, const Context& c, const Observer& observe,
                          const civics::Observer& report) {
    p.StorePreviousGovernmentPolicies(c);
    p.ClearPolicies(none, observe, report);
    p.BuildSlots(c, p.current, observe);
    p.SetPolicyChangeMade(false, c.turn);
    c.player.SetCivicCompletedThisTurn(true, report);
}

auto FindModifier(PlayerPolicies& p, GovernmentId government, SlotType type) {
    return std::ranges::find_if(p.modifiers, [&](const SlotModifier& row) {
        return row.government == government && row.type == type;
    });
}

}  // namespace

// Linux XP2 RVA 0x2a751b0
void PlayerPolicies::SetModifiedPolicySlot(const Context& c, SlotType type, bool add,
                                            const Observer& observe, const civics::Observer& report) {
    (add ? additions : removals).push_back(type);
    RebuildForSlotChange(*this, c, observe, report);
}

// Linux XP2 RVA 0x2a75290
void PlayerPolicies::RemoveModifiedPolicySlot(const Context& c, SlotType type, bool add,
                                               const Observer& observe, const civics::Observer& report) {
    if (type == none) return;
    auto& changes = add ? additions : removals;
    const auto found = std::ranges::find(changes, type);
    if (found != changes.end()) changes.erase(found);
    ClearPolicies(type, observe, report);
    SetCurrentGovernment(c, current, observe, report);
}

// Linux XP2 RVA 0x2a75370
void PlayerPolicies::SetReplacedPolicySlot(const Context& c, SlotType from, SlotType to, bool all,
                                            const Observer& observe, const civics::Observer& report) {
    replacements.push_back({from, to, all});
    ClearPolicies(none, observe, report);
    if (current != none) SetCurrentGovernment(c, current, observe, report);
}

// Linux XP2 RVA 0x2a753e0
void PlayerPolicies::RemoveReplacedPolicySlot(const Context& c, SlotType from, SlotType to,
                                               const Observer& observe, const civics::Observer& report) {
    if (from == none || to == none) return;
    ClearPolicies(none, observe, report);
    std::erase_if(replacements, [&](const SlotReplacement& row) {
        return row.from == from && row.to == to;
    });
    if (current != none) SetCurrentGovernment(c, current, observe, report);
}

// Linux XP2 RVA 0x2a757f0
void PlayerPolicies::SetGovernmentTypeSlotModifier(const Context& c, GovernmentId government,
    SlotType type, bool add, const Observer& observe, const civics::Observer& report) {
    const auto row = FindModifier(*this, government, type);
    const auto delta = add ? 1 : -1;
    if (row == modifiers.end()) modifiers.push_back({government, type, delta});
    else row->delta = static_cast<std::int32_t>(std::int64_t{row->delta} + delta);
    if (current == government) RebuildForSlotChange(*this, c, observe, report);
}

// Linux XP2 RVA 0x2a758f0
void PlayerPolicies::RemoveGovernmentTypeSlotModifier(const Context& c, GovernmentId government,
    SlotType type, bool add, const Observer& observe, const civics::Observer& report) {
    const auto row = FindModifier(*this, government, type);
    if (row != modifiers.end()) {
        row->delta = static_cast<std::int32_t>(std::int64_t{row->delta} + (add ? -1 : 1));
    }
    if (current == government) RebuildForSlotChange(*this, c, observe, report);
}

// Linux XP2 RVA 0x234cec0
bool AdjustGovernmentSlotType::Initialize(const SlotArguments& args) {
    type = args.type;
    return true;
}

// Linux XP2 RVA 0x234cf30
bool AdjustGovernmentSlotType::Apply(const SlotTarget& t) const {
    t.policies.SetModifiedPolicySlot(t.context, type, true, t.observe, t.report);
    return true;
}

// Linux XP2 RVA 0x234cf50
bool AdjustGovernmentSlotType::Remove(const SlotTarget& t) const {
    t.policies.RemoveModifiedPolicySlot(t.context, type, true, t.observe, t.report);
    return true;
}

// Linux XP2 RVA 0x23aee10
bool ReplaceGovernmentSlotType::Initialize(const SlotArguments& args) {
    change = {args.replaced, args.added, args.replaces_all};
    return true;
}

// Linux XP2 RVA 0x23aeef0
bool ReplaceGovernmentSlotType::Apply(const SlotTarget& t) const {
    t.policies.SetReplacedPolicySlot(t.context, change.from, change.to, change.all, t.observe, t.report);
    return true;
}

// Linux XP2 RVA 0x23aef20
bool ReplaceGovernmentSlotType::Remove(const SlotTarget& t) const {
    t.policies.RemoveReplacedPolicySlot(t.context, change.from, change.to, t.observe, t.report);
    return true;
}

// Linux XP2 RVA 0x23d0a50
bool AdjustGovernmentSlots::Initialize(const SlotArguments& args) {
    government = args.government;
    types = args.types;
    amounts.clear();
    for (auto q8 : args.amounts_q8) amounts.push_back(q8 >> 8);
    return true;
}

namespace {

template<class Change>
void ForEachSlotChange(const AdjustGovernmentSlots& effect, Change change) {
    for (std::size_t i = 0; i < effect.types.size(); ++i) {
        const auto amount = effect.amounts.at(i);
        if (amount == std::numeric_limits<std::int32_t>::min()) continue;
        for (auto count = amount > 0 ? amount : -amount; count > 0; --count) {
            change(effect.types[i], amount > 0);
        }
    }
}

}  // namespace

// Linux XP2 RVA 0x23d0bf0
bool AdjustGovernmentSlots::Apply(const SlotTarget& t) const {
    ForEachSlotChange(*this, [&](SlotType type, bool add) {
        t.policies.SetGovernmentTypeSlotModifier(t.context, government, type, add, t.observe, t.report);
    });
    return true;
}

// Linux XP2 RVA 0x23d0cb0
bool AdjustGovernmentSlots::Remove(const SlotTarget& t) const {
    ForEachSlotChange(*this, [&](SlotType type, bool add) {
        t.policies.RemoveGovernmentTypeSlotModifier(t.context, government, type, add, t.observe, t.report);
    });
    return true;
}

// Linux XP2 RVA 0x2a75cb0
PolicyId PlayerPolicies::GetPolicyToUnlock(const Rules& rules, std::int32_t building) const {
    if (!Valid(rules.buildings, building)) return none;
    const auto& row = rules.buildings[building];
    if (!row.unlocks_government_policy.value_or(false)) return none;
    auto government = Valid(by_tier, row.tier) ? by_tier[row.tier] : none;
    if (government == none) government = current;
    if (!Valid(rules.governments, government)) return none;
    const auto policy = rules.governments[government].policy_to_unlock;
    return Valid(rules.policies, policy) && !HasPolicy(policy) ? policy : none;
}

// Linux XP2 RVA 0x2a79760
void PlayerPolicies::OnPlayerBuildingDestroyed(const Context& c, std::int32_t city_owner,
    std::int32_t building, const Observer& observe, const civics::Observer& report) {
    if (city_owner != c.player.owner || !Valid(c.rules.buildings, building)) return;
    const auto& row = c.rules.buildings[building];
    if (!row.unlocks_government_policy.value_or(false) || row.tier == none) return;
    const auto revoke = [&](GovernmentId government) {
        if (!Valid(c.rules.governments, government)) return;
        const auto policy = c.rules.governments[government].policy_to_unlock;
        if (!HasPolicy(policy)) return;
        if (report) report(civics::Report::policy_locked, policy);
        LockPolicy(policy);
        if (!IsPolicyActive(policy)) return;
        const auto slot = std::ranges::find(slots, policy, &Slot::policy);
        if (slot == slots.end()) return;
        ClearPolicySlot(slot - slots.begin(), observe, report);
        SetPolicyChangeMade(false, c.turn);
    };
    if (!c.rules.governments_by_tier.empty()) {
        for (auto government : c.rules.governments_by_tier.at(row.tier)) revoke(government);
    } else {
        for (GovernmentId id = 0; Valid(c.rules.governments, id); ++id) {
            if (c.rules.governments[id].tier == row.tier) revoke(id);
        }
    }
}

// Linux XP2 RVA 0x2a7c890
void PlayerPolicies::SetFavorPerTurnFromPolicy(PolicyId id, std::int32_t amount) {
    if (id == none) return;
    for (auto& [policy, value] : policy_favor) {
        if (policy == id) {
            value = amount;
            return;
        }
    }
    policy_favor.emplace_back(id, amount);
}

// Linux XP2 RVA 0x2a7c930
std::int32_t PlayerPolicies::GetFavorPerTurnFromPolicy(PolicyId id) const {
    if (id == none) return 0;
    for (auto [policy, value] : policy_favor) {
        if (policy == id) return value;
    }
    return 0;
}

// Linux XP2 RVA 0x2a7c9a0
std::int32_t PlayerPolicies::CalcFavorPerTurnFromCurrentPolicies() const {
    std::uint32_t total = 0;
    for (auto slot : slots) total += GetFavorPerTurnFromPolicy(slot.policy);
    return static_cast<std::int32_t>(total);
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

// Linux XP2 RVA 0x27cb5a0
std::int32_t PlayerPolicies::GetAnarchyEndTurn() const { return anarchy_end; }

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
    if (current != none && c.player.game_signals)
        c.player.game_signals->government_retracted.Emit(c.player.owner, current);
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
        if (c.player.game_signals) c.player.game_signals->government_enacted.Emit(c.player.owner, current);
        if (observe) observe(*this, Signal::GovernmentAdded, current);
    }
    if (report) report(civics::Report::government_changed, current);
    c.player.CheckGovernmentNotifications(report);
    return true;
}

}  // namespace c6::policies

#if 0 // XP2 scaffold
// GameCore::Definition::GameSpeed
// XP2 pending 0x22350a0
c6::policies::UnlockSpeed::UnlockSpeed() {
    throw "TODO: reconstruct 0x22350a0";
}
// XP2 pending 0x227c100
c6::policies::UnlockSpeed::~UnlockSpeed() {
    throw "TODO: reconstruct 0x227c100";
}
// XP2 pending 0x227c150
c6::policies::UnlockSpeed::~UnlockSpeed() {
    throw "TODO: reconstruct 0x227c150";
}
// XP2 pending 0x2293a80
int32 c6::policies::UnlockSpeed::GetDatabaseRowId() const {
    throw "TODO: reconstruct 0x2293a80";
}
// XP2 pending 0x2235130
void c6::policies::UnlockSpeed::SetDatabaseRowId(int32 rowId) {
    throw "TODO: reconstruct 0x2235130";
}
// XP2 pending 0x295bd60
uint32 c6::policies::UnlockSpeed::GetCollectionIndex() const {
    throw "TODO: reconstruct 0x295bd60";
}
// XP2 pending 0x22cddc0
void c6::policies::UnlockSpeed::SetCollectionIndex(uint32 index) {
    throw "TODO: reconstruct 0x22cddc0";
}
// XP2 pending 0x21e4d50
uint32 c6::policies::UnlockSpeed::GetTypeHash() const {
    throw "TODO: reconstruct 0x21e4d50";
}
// XP2 pending 0x231c110
const char * c6::policies::UnlockSpeed::GetTypeName() const {
    throw "TODO: reconstruct 0x231c110";
}
// XP2 pending 0x2235140
void c6::policies::UnlockSpeed::SetCivicUnlockMaxCost(int32 civicUnlockMaxCost) {
    throw "TODO: reconstruct 0x2235140";
}
// XP2 pending 0x2235150
void c6::policies::UnlockSpeed::SetCivicUnlockMinCost(int32 civicUnlockMinCost) {
    throw "TODO: reconstruct 0x2235150";
}
// XP2 pending 0x2235160
void c6::policies::UnlockSpeed::SetCivicUnlockPerTurnDrop(int32 civicUnlockPerTurnDrop) {
    throw "TODO: reconstruct 0x2235160";
}
// XP2 pending 0x2973f00
int32 c6::policies::UnlockSpeed::GetCostMultiplier() const {
    throw "TODO: reconstruct 0x2973f00";
}
// XP2 pending 0x2235170
void c6::policies::UnlockSpeed::SetCostMultiplier(int32 costMultiplier) {
    throw "TODO: reconstruct 0x2235170";
}
// XP2 pending 0x21f9a50
void c6::policies::UnlockSpeed::SetDescription(const char * description) {
    throw "TODO: reconstruct 0x21f9a50";
}
// XP2 pending 0x21e3cd0
const char * c6::policies::UnlockSpeed::GetGameSpeedType() const {
    throw "TODO: reconstruct 0x21e3cd0";
}
// XP2 pending 0x21f9ab0
void c6::policies::UnlockSpeed::SetGameSpeedType(const char * gameSpeedType) {
    throw "TODO: reconstruct 0x21f9ab0";
}
// XP2 pending 0x295bd70
const char * c6::policies::UnlockSpeed::GetName() const {
    throw "TODO: reconstruct 0x295bd70";
}
// XP2 pending 0x21f9af0
void c6::policies::UnlockSpeed::SetName(const char * name) {
    throw "TODO: reconstruct 0x21f9af0";
}
// XP2 pending 0x2be5990
const GameCore::Definition::GameSpeed_ScalingReferenceCollection & c6::policies::UnlockSpeed::GetGameSpeedScalingCollection() const {
    throw "TODO: reconstruct 0x2be5990";
}
// XP2 pending 0x2293d60
void c6::policies::UnlockSpeed::SetGameSpeedScalingCollection(GameCore::Definition::GameSpeed_ScalingReferenceCollection && gameSpeedScalingCollection) {
    throw "TODO: reconstruct 0x2293d60";
}
// XP2 pending 0x2667970
const GameCore::Definition::GameSpeed_TurnReferenceCollection & c6::policies::UnlockSpeed::GetGameSpeedTurnCollection() const {
    throw "TODO: reconstruct 0x2667970";
}
// XP2 pending 0x22940e0
void c6::policies::UnlockSpeed::SetGameSpeedTurnCollection(GameCore::Definition::GameSpeed_TurnReferenceCollection && gameSpeedTurnCollection) {
    throw "TODO: reconstruct 0x22940e0";
}
// XP2 pending 0x231c0e0
void c6::policies::UnlockSpeed::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    throw "TODO: reconstruct 0x231c0e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGovernmentSlotType
// XP2 pending 0x2431dc0
c6::policies::AdjustGovernmentSlotType::~AdjustGovernmentSlotType() {
    throw "TODO: reconstruct 0x2431dc0";
}
// XP2 pending 0x248dae0
c6::policies::AdjustGovernmentSlotType::AdjustGovernmentSlotType() {
    throw "TODO: reconstruct 0x248dae0";
}
// XP2 pending 0x234cea0
const char * c6::policies::AdjustGovernmentSlotType::GetTypeName() {
    throw "TODO: reconstruct 0x234cea0";
}
// XP2 pending 0x234ceb0
void c6::policies::AdjustGovernmentSlotType::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234ceb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGovernmentSlots
// XP2 pending 0x2437990
c6::policies::AdjustGovernmentSlots::~AdjustGovernmentSlots() {
    throw "TODO: reconstruct 0x2437990";
}
// XP2 pending 0x24379c0
c6::policies::AdjustGovernmentSlots::~AdjustGovernmentSlots() {
    throw "TODO: reconstruct 0x24379c0";
}
// XP2 pending 0x25f3b80
c6::policies::AdjustGovernmentSlots::AdjustGovernmentSlots() {
    throw "TODO: reconstruct 0x25f3b80";
}
// XP2 pending 0x23d0a30
const char * c6::policies::AdjustGovernmentSlots::GetTypeName() {
    throw "TODO: reconstruct 0x23d0a30";
}
// XP2 pending 0x23d0a40
void c6::policies::AdjustGovernmentSlots::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d0a40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::ReplaceGovernmentSlotType
// XP2 pending 0x2436e30
c6::policies::ReplaceGovernmentSlotType::~ReplaceGovernmentSlotType() {
    throw "TODO: reconstruct 0x2436e30";
}
// XP2 pending 0x25a2a30
c6::policies::ReplaceGovernmentSlotType::ReplaceGovernmentSlotType() {
    throw "TODO: reconstruct 0x25a2a30";
}
// XP2 pending 0x23aeda0
const char * c6::policies::ReplaceGovernmentSlotType::GetTypeName() {
    throw "TODO: reconstruct 0x23aeda0";
}
// XP2 pending 0x23aedb0
void c6::policies::ReplaceGovernmentSlotType::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23aedb0";
}
#endif // XP2 scaffold
