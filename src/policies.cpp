#include "c6/policies.hpp"

#include <algorithm>
#include <limits>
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

}  // namespace

PlayerPolicies::PlayerPolicies(const Rules& rules)
    : government_grants(rules.governments.size()), usage(rules.governments.size()),
      grants(rules.policies.size()), enacted(grants.size()), active(grants.size()), banned(grants.size()) {
    for (const auto& government : rules.governments) {
        if (government.tier >= 0 && !Valid(by_tier, government.tier)) {
            by_tier.resize(static_cast<std::size_t>(government.tier) + 1, none);
        }
    }
}

bool PlayerPolicies::HasPolicy(PolicyId id) const { return Valid(grants, id) && grants[id]; }
void PlayerPolicies::UnlockPolicy(PolicyId id) {
    if (Valid(grants, id)) grants[id] = true;
}
void PlayerPolicies::LockPolicy(PolicyId id) {
    if (HasPolicy(id)) grants[id] = false;
}

bool PlayerPolicies::IsPolicyUnlocked(const Context& c, PolicyId id) const {
    if (!Valid(c.rules.policies, id)) return false;
    if (HasPolicy(id)) return true;
    const auto& p = c.rules.policies[id];
    if (p.explicit_unlock || p.requires_government_unlock) return false;
    if (p.civic != none && !c.player.HasCivic(c.culture, p.civic)) return false;
    if (p.tech != none && !c.techs.HasTech(c.technologies, p.tech)) return false;
    return !(p.dark || p.golden) || c.culture.current_era != c.start_era;
}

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

bool PlayerPolicies::IsPolicyObsolete(const Context& c, PolicyId id) const {
    for (const auto& rule : c.rules.obsolete) {
        if (rule.policy != id) continue;
        if (rule.replacement != none && IsPolicyUnlocked(c, rule.replacement)) return true;
        const auto required = rule.required_great_person_class;
        if (required != none && !c.can_ever_earn_class.at(required)) return true;
    }
    return false;
}

void PlayerPolicies::ObsoletePolicies(const Context& c, const Observer& observe) {
    for (auto& slot : slots) {
        const auto id = slot.policy;
        if (id == none) continue;
        const auto remove = [&] {
            SetPolicyActive(id, false);
            slot.policy = none;
            if (observe) observe(*this, Signal::PolicyObsoleted, id);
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

bool PlayerPolicies::IsPolicyActive(PolicyId id) const { return Valid(active, id) && active[id]; }
void PlayerPolicies::SetPolicyActive(PolicyId id, bool value) {
    if (Valid(active, id)) active[id] = value;
}
bool PlayerPolicies::HasPolicyBeenEnacted(PolicyId id) const {
    return Valid(enacted, id) && enacted[id];
}
void PlayerPolicies::SetPolicyEnacted(PolicyId id) {
    if (Valid(enacted, id)) enacted[id] = true;
}
bool PlayerPolicies::IsPolicyBanned(PolicyId id) const { return Valid(banned, id) && banned[id]; }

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

bool PlayerPolicies::PolicyChangeMade(std::int32_t turn) const { return policy_change_turn == turn; }
void PlayerPolicies::SetPolicyChangeMade(bool value, std::int32_t turn) {
    policy_change_turn = value ? turn : none;
}
std::int32_t PlayerPolicies::GetEnactPolicyCost(PolicyId) const { return 0; }

std::int32_t PlayerPolicies::GetNumPoliciesEnacted() const {
    return std::count(enacted.begin(), enacted.end(), true);
}
std::int32_t PlayerPolicies::GetNumPoliciesEnactedSpecificType(const Rules& rules, SlotType type) const {
    return std::ranges::count_if(slots, [&](Slot s) {
        return Valid(rules.policies, s.policy) && rules.policies[s.policy].type == type;
    });
}
std::int32_t PlayerPolicies::GetNumPolicySlots() const {
    return current == none ? 0 : static_cast<std::int32_t>(slots.size());
}
std::int32_t PlayerPolicies::GetNumPolicySlotsOpen() const {
    return GetNumPolicySlots() ? std::ranges::count(slots, none, &Slot::policy) : 0;
}
std::int32_t PlayerPolicies::GetNumPolicySlotsSpecificType(SlotType type) const {
    return current == none ? 0 : std::ranges::count(slots, type, &Slot::type);
}
std::int32_t PlayerPolicies::GetNumPoliciesUnlocked(const Context& c) const {
    std::int32_t count = 0;
    for (PolicyId i = 0; Valid(c.rules.policies, i); ++i) count += IsPolicyUnlocked(c, i);
    return count;
}
std::int32_t PlayerPolicies::GetNumPoliciesUnlockedOfType(const Context& c, SlotType type) const {
    std::int32_t count = 0;
    for (PolicyId i = 0; Valid(c.rules.policies, i); ++i) {
        if (IsPolicyUnlocked(c, i) && type != none && c.rules.policies[i].type == type) ++count;
    }
    return count;
}
bool PlayerPolicies::CanFillAllPolicySlots(const Context& c) const {
    struct Pool {
        bool wildcard;
        std::int32_t needed;
        std::int32_t available;
    };
    std::vector<Pool> pools;
    for (SlotType type = 0; Valid(c.rules.allows_any, type); ++type) {
        pools.push_back({c.rules.allows_any[type], GetNumPolicySlotsSpecificType(type),
            GetNumPoliciesUnlockedOfType(c, type)});
    }
    auto fill = [](Pool& target, Pool& source) {
        const auto count = std::min(target.needed, source.available);
        target.needed -= count;
        source.available -= count;
    };
    for (auto& pool : pools) {
        if (!pool.wildcard) fill(pool, pool);
    }
    for (auto& pool : pools) {
        if (!pool.wildcard) continue;
        for (auto& source : pools) {
            if (!pool.needed) break;
            fill(pool, source);
        }
    }
    return std::ranges::none_of(pools, [](Pool pool) { return pool.needed > 0; });
}

PolicyId PlayerPolicies::GetSlotPolicy(std::int32_t index) const {
    return Valid(slots, index) ? slots[index].policy : none;
}
SlotType PlayerPolicies::GetSlotType(std::int32_t index) const {
    return Valid(slots, index) ? slots[index].type : none;
}
bool PlayerPolicies::CanSlotPolicy(const Context& c, PolicyId id, std::int32_t index) const {
    if (!Valid(c.rules.policies, id) || IsPolicyBanned(id) || IsPolicyActive(id)
        || !CanPolicyBeSlotted(c, id, current)) return false;
    const auto type = GetSlotType(index);
    return Valid(c.rules.allows_any, type)
        && (type == c.rules.policies[id].type || c.rules.allows_any[type]);
}

bool PlayerPolicies::SlotPolicy(const Context& c, PolicyId id, std::int32_t index, const Observer& observe) {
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
    return true;
}

bool PlayerPolicies::ClearPolicySlot(std::int32_t index, const Observer& observe) {
    const auto old = GetSlotPolicy(index);
    if (old == none) return false;
    SetPolicyActive(old, false);
    slots[index].policy = none;
    if (observe) observe(*this, Signal::PolicyRemoved, old);
    return true;
}

void PlayerPolicies::ClearPolicies(SlotType type, const Observer& observe) {
    for (auto& slot : slots) {
        if (type == none ? slot.policy == none : slot.type != type) continue;
        SetPolicyActive(slot.policy, false);
        if (observe) observe(*this, Signal::PolicyRemoved, slot.policy);
        if (type != none) slot.policy = none;
    }
    if (type == none) slots.clear();
}

void PlayerPolicies::StorePreviousGovernmentPolicies(const Context& c) {
    if (!slots.empty()) previous = slots;
    std::stable_sort(previous.begin(), previous.end(), [&](Slot a, Slot b) {
        if (a.policy == none || b.policy == none) return a.policy > b.policy;
        const auto left = c.rules.policies.at(a.policy).civic;
        const auto right = c.rules.policies.at(b.policy).civic;
        if (left == none || right == none) return left != none;
        return c.culture.definitions.at(left).cost > c.culture.definitions.at(right).cost;
    });
}

Slot PlayerPolicies::GetAppropriatePreviousGovernmentPolicy(SlotType type) {
    for (auto& slot : previous) {
        if (slot.type == type && Valid(active, slot.policy)) {
            SetPolicyActive(slot.policy, true);
            return std::exchange(slot, Slot{});
        }
    }
    return {type};
}

void PlayerPolicies::BuildSlots(const Context& c, GovernmentId id, const Observer& observe) {
    if (id == none) return;
    auto add = [&](SlotType type) {
        if (type != none) slots.push_back({type});
    };
    auto remove = [&](SlotType type) {
        if (type == none) return;
        auto first = std::ranges::find(slots, type, &Slot::type);
        if (first != slots.end()) slots.erase(first);
    };
    for (auto [type, count] : c.rules.governments.at(id).slots) {
        for (int i = 0; i < count; ++i) add(type);
    }
    for (auto type : additions) add(type);
    for (auto type : removals) remove(type);
    for (auto [government, type, delta] : modifiers) {
        if (government != current || delta == std::numeric_limits<std::int32_t>::min()) continue;
        for (; delta > 0; --delta) add(type);
        for (; delta < 0; ++delta) remove(type);
    }
    for (auto [from, to, all] : replacements) {
        for (auto i = slots.size(); i > 0; --i) {
            if (slots[i - 1].type != from) continue;
            slots.erase(slots.begin() + (i - 1));
            add(to);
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

bool PlayerPolicies::HasGovernment(GovernmentId id) const {
    return Valid(government_grants, id) && government_grants[id];
}
void PlayerPolicies::UnlockGovernment(const Context& c, GovernmentId id) {
    if (Valid(government_grants, id) && !IsGovernmentUnlocked(c, id)) government_grants[id] = true;
}
bool PlayerPolicies::IsGovernmentUnlocked(const Context& c, GovernmentId id) const {
    if (!Valid(c.rules.governments, id)) return false;
    const auto civic = c.rules.governments[id].civic;
    return HasGovernment(id) || civic == none || c.player.HasCivic(c.culture, civic);
}
bool PlayerPolicies::CanChangeGovernment(const Context& c, GovernmentId id) const {
    return id != current && IsGovernmentUnlocked(c, id);
}
bool PlayerPolicies::CanChangeGovernmentAtAll(const Context& c) const {
    bool any = false;
    for (GovernmentId i = 0; Valid(c.rules.governments, i); ++i) any |= CanChangeGovernment(c, i);
    return any;
}
bool PlayerPolicies::GovernmentChangeMade(std::int32_t turn) const { return adopted == turn; }
bool PlayerPolicies::GetGovernmentUsageCount(GovernmentId id) const { return usage.at(id) != 0; }
std::int32_t PlayerPolicies::GetAnarchyTurns(const Rules& rules, GovernmentId id) const {
    return GetGovernmentUsageCount(id) ? static_cast<std::int32_t>(rules.base_anarchy_turns + 1LL) : 0;
}
void PlayerPolicies::PlaceInAnarchy(std::int32_t turn, std::int32_t duration) {
    anarchy_end = static_cast<std::int32_t>(std::int64_t{turn} + duration);
}
bool PlayerPolicies::SetCurrentGovernment(const Context& c, GovernmentId id, const Observer& observe) {
    if (!Valid(c.rules.governments, id)) return false;
    if (current != none && observe) observe(*this, Signal::GovernmentRemoved, current);
    StorePreviousGovernmentPolicies(c);
    ClearPolicies(none, observe);
    SetPolicyChangeMade(false, c.turn);
    const auto tier = c.rules.governments[id].tier;
    if (tier != none) by_tier.at(tier) = id;
    std::int32_t duration = 0;
    if (current != id) {
        if (current != none) duration = GetAnarchyTurns(c.rules, id);
        if (duration > 0) {
            current = none;
            pending = id;
            PlaceInAnarchy(c.turn, duration);
            if (observe) observe(*this, Signal::Anarchy, id);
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
    return true;
}

}  // namespace c6::policies
