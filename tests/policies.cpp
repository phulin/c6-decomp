#include "c6/policies.hpp"

#include <algorithm>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace {

using namespace c6::policies;

void Check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

struct Fixture {
    Rules rules;
    c6::civics::GameCulture culture;
    c6::research::GameTechs technologies;

    Fixture() {
        culture.definitions.resize(41, {20});
        for (int i = 0; i <= 40; ++i) culture.nodes.push_back({i});
        culture.eras = {{0}, {2}, {1}};
        culture.current_era = 0;
        technologies.definitions = {{40}};
        technologies.nodes = {{0}};
        rules.allows_any = {false, false, false, false, true};
        rules.policies = {{1, 0}, {1, 0}, {0, 0}, {0, 0}};
        rules.governments = {{{{1, 1}, {0, 1}}}, {{{1, 1}, {0, 1}, {2, 1}, {4, 1}}, 8, none, 0}};
    }
};

void ArchivedChoices() {
    Fixture f;
    auto& rules = f.rules;
    rules.governments.resize(10);
    rules.governments[9].civic = 40;
    rules.policies.resize(140);
    rules.policies[53] = {0, 26};
    rules.obsolete = {{3, 53}};
    rules.governments[1].policy_to_unlock = 103;
    c6::civics::PlayerCulture player(f.culture);
    c6::research::PlayerTechs techs(f.technologies);
    Context c{rules, f.culture, player, f.technologies, techs, 1};
    PlayerPolicies p(rules);
    p.replacements = {{2, 4, true}};
    Check(p.SetCurrentGovernment(c, 0) && p.slots == std::vector<Slot>{{1}, {0}}, "Chiefdom");
    c.turn = 4;
    for (int civic : {0, 2, 1, 5, 4, 8}) player.SetCivic(f.culture, civic, true);
    Check(p.CanSlotPolicy(c, 0, 0) && p.SlotPolicy(c, 0, 0), "Discipline legal");
    Check(p.slots == std::vector<Slot>{{1, 0}, {0}} && p.IsPolicyActive(0)
        && p.HasPolicyBeenEnacted(0) && p.GetNumPoliciesEnacted() == 1, "first checkpoint");
    Check(p.CanSlotPolicy(c, 3, 1) && p.SlotPolicy(c, 3, 1), "Urban Planning legal");
    Check(p.slots == std::vector<Slot>{{1, 0}, {0, 3}} && p.IsPolicyActive(3)
        && p.HasPolicyBeenEnacted(3) && p.GetNumPoliciesEnacted() == 2, "second checkpoint");

    auto urban = p;
    Check(!p.GetGovernmentUsageCount(1) && p.CanChangeGovernment(c, 1), "Autocracy first use");
    std::vector<Signal> events;
    Check(p.SetCurrentGovernment(c, 1, [&](const PlayerPolicies& state, Signal event, int id) {
        events.push_back(event);
        if (event == Signal::PolicyRemoved) {
            Check(!state.IsPolicyActive(id) && state.slots == urban.slots, "bulk clear observer");
        }
    }), "change government");
    Check(events == std::vector<Signal>{Signal::GovernmentRemoved, Signal::PolicyRemoved,
        Signal::PolicyRemoved, Signal::SlotsBuilt, Signal::GovernmentAdded}, "government order");
    Check(p.current == 1 && p.GetGovernmentUsageCount(1) && p.by_tier[0] == 1
        && p.GovernmentChangeMade(4) && p.slots == std::vector<Slot>{{1, 0}, {0, 3}, {4}, {4}}
        && p.IsPolicyActive(0) && p.IsPolicyActive(3) && p.GetNumPoliciesEnacted() == 2,
        "Autocracy with diplomatic slots converted to wildcard");
    Check(!p.CanChangeGovernment(c, 9) && !p.CanChangeGovernment(c, 1), "Democracy unavailable");

    // Separate native case, supplying only the relevant civic ownership change.
    Check(!urban.IsPolicyObsolete(c, 3), "Rationalism locked");
    player.SetCivic(f.culture, 26, true);
    Check(urban.IsPolicyObsolete(c, 3), "Rationalism unlocked");
    urban.ObsoletePolicies(c);
    Check(urban.slots == std::vector<Slot>{{1, 0}, {0}} && urban.IsPolicyActive(0)
        && !urban.IsPolicyActive(3) && urban.HasPolicyBeenEnacted(3)
        && urban.GetNumPoliciesEnacted() == 2, "Enlightenment checkpoint");
    Check(urban.CanSlotPolicy(c, 3, 1), "obsolescence separate from direct eligibility");
}

void Eligibility() {
    Fixture f;
    auto& r = f.rules;
    r.policies[0].tech = 0;
    r.policies[1].explicit_unlock = true;
    r.policies[2].requires_government_unlock = true;
    auto& age = r.policies[3];
    age.dark = true;
    age.minimum_era = 1;
    age.maximum_era = 2;
    age.exclusive_to = {1, 0};
    c6::civics::PlayerCulture player(f.culture);
    c6::research::PlayerTechs techs(f.technologies);
    Context c{r, f.culture, player, f.technologies, techs};
    PlayerPolicies p(r);
    p.current = 0;
    Check(!p.CanChangeGovernmentAtAll(c) && p.IsGovernmentUnlocked(c, 0), "single choice");
    p.UnlockGovernment(c, 0);
    p.UnlockGovernment(c, 1);
    Check(!p.HasGovernment(0) && p.HasGovernment(1) && p.CanChangeGovernmentAtAll(c), "grants");
    Check(!p.IsPolicyUnlocked(c, 0), "civic missing");
    player.SetCivic(f.culture, 0, true);
    Check(!p.IsPolicyUnlocked(c, 0), "tech missing");
    techs.acquired[0] = true;
    Check(p.GetNumPoliciesUnlocked(c) == 1 && !p.HasPolicy(0), "automatic unlock");
    p.UnlockPolicy(1);
    Check(p.HasPolicy(1) && p.IsPolicyUnlocked(c, 1) && !p.IsPolicyUnlocked(c, 2), "explicit");
    p.LockPolicy(1);
    Check(!p.IsPolicyUnlocked(c, 1) && !p.IsPolicyUnlocked(c, 3), "lock and start era");
    f.culture.current_era = 1;
    Check(p.IsPolicyUnlocked(c, 3) && !p.CanPolicyBeSlotted(c, 3), "minimum era");
    c.player_game_era = 1;
    Check(!p.CanPolicyBeSlotted(c, 3), "dark required");
    c.allow_dark_policies = true;
    Check(p.CanPolicyBeSlotted(c, 3) && !p.CanPolicyBeSlotted(c, 3, 2), "property and exclusivity");
    c.player_game_era = 3;
    Check(!p.CanPolicyBeSlotted(c, 3), "maximum era");
    c.player_game_era = 2;
    age.golden = true;
    Check(!p.CanPolicyBeSlotted(c, 3), "golden required");
    c.golden = true;
    Check(p.CanPolicyBeSlotted(c, 3, 1), "inclusive maximum");
    r.governments[0].policy_to_unlock = 3;
    Check(!p.CanPolicyBeSlotted(c, 3, 1), "legacy restriction uses current government");
    r.obsolete = {{3, none, 0}};
    c.can_ever_earn_class = {true};
    Check(!p.IsPolicyObsolete(c, 3), "class available");
    c.can_ever_earn_class[0] = false;
    c.golden = false;
    p.slots = {{0, 3}};
    p.SetPolicyActive(3, true);
    int count = 0, reports = 0;
    p.ObsoletePolicies(c, [&](const PlayerPolicies& state, Signal signal, int id) {
        Check(signal == Signal::PolicyObsoleted && id == 3 && !state.IsPolicyActive(3)
            && state.GetSlotPolicy(0) == none, "obsolete signal state");
        Check(count == reports, "previous report sent before next removal");
        ++count;
    }, [&](c6::civics::Report event, int id) {
        Check(count == reports + 1 && static_cast<std::uint32_t>(event) == 0xd127ff37 && id == 3,
            "original policy reported after signal");
        ++reports;
    });
    Check(reports == 3, "class, age and chronology independently dispatch");
}

void FillStorage() {
    using namespace c6::policies::detail;
    constexpr Fill a{0, false, 1, 2}, b{5, true, 3, 7}, c{2, false, 2, 0}, d{3, true, 0, 0};
    for (auto move : {MoveBackwardImpl, MoveBackwardChooser, MoveBackwardGeneric, MoveBackward}) {
        std::array entries{a, b, c, d};
        auto* start = entries.data();
        move(start, start, start + 4);
        Check(entries == std::array{a, b, c, d}, "empty backward range");
        move(start, start + 3, start + 4);
        Check(entries == std::array{a, a, b, c}, "right shift preserves overlapping input");
    }
    for (auto move : {UninitializedMoveImpl, UninitializedMoveStart, UninitializedMovePtr}) {
        std::array entries{a, b, c};
        std::array destination{d, d, d, d};
        auto* start = entries.data();
        auto* out = destination.data() + 1;
        Check(move(start, start, out) == out && destination[1] == d, "empty forward range");
        Check(move(start, start + 3, out) == out + 3 && destination == std::array{d, a, b, c}
            && entries == std::array{a, b, c}, "forward move returns destination end");
    }
    SlotFillBuffer pools;
    Check(pools.GetNewCapacity(0) == 1 && pools.GetNewCapacity(6) == 12
        && pools.GetNewCapacity(0x80000000u) == 0, "unsigned capacity growth");
    auto* local = pools.begin();
    Check(local == pools.end(), "empty inline storage");
    for (auto entry : {a, b, c}) pools.PushBack(entry);
    pools.DoInsertValue(local + 1, local[2]);
    pools.DoInsertValue(local + 3, local[0]);
    pools.PushBack(d);
    Check(local == pools.begin() && std::ranges::equal(pools, std::array{a, c, b, a, c, d}),
        "inline insertion rebases only shifted sources");
    pools.DoInsertValue(local + 2, local[5]);
    Check(local != pools.begin() && std::ranges::equal(pools, std::array{a, c, d, b, a, c, d}),
        "growing insertion retains prefix, aliased value and suffix");
    for (int i = 0; i < 6; ++i) pools.PushBack(pools.begin()[2]);
    Check(pools.end() - pools.begin() == 13 && pools.begin()[12] == d && pools.begin()[3] == b,
        "second growth appends from existing storage");
}

void SlotTypes() {
    Fixture f;
    f.rules.allows_any = std::vector<bool>(13);
    f.rules.allows_any[4] = true;
    f.rules.policies.push_back({12});
    c6::civics::PlayerCulture player(f.culture);
    c6::research::PlayerTechs techs(f.technologies);
    Context c{f.rules, f.culture, player, f.technologies, techs};
    PlayerPolicies p(f.rules);
    p.current = 0;
    p.slots = {{12, 4}, {4}};
    p.AddPolicySlot(none);
    p.AddPolicySlot(12);
    Check(p.slots == std::vector<Slot>{{12, 4}, {4}, {12}}, "append valid empty slot");
    p.RemovePolicySlot(none);
    p.RemovePolicySlot(5);
    p.RemovePolicySlot(12);
    Check(p.slots == std::vector<Slot>{{4}, {12}}, "only first match removed");
    Check(!p.CanFillAllPolicySlots(c), "last specific type consumes its only card first");
    p.UnlockPolicy(0);
    Check(p.CanFillAllPolicySlots(c), "earlier type supplies wildcard after growth");
}

void Assignments() {
    Fixture f;
    c6::civics::PlayerCulture player(f.culture);
    c6::research::PlayerTechs techs(f.technologies);
    Context c{f.rules, f.culture, player, f.technologies, techs};
    player.SetCivic(f.culture, 0, true);
    PlayerPolicies p(f.rules);
    p.current = 0;
    p.slots = {{1}, {4}, {4}, {4}};
    Check(p.GetNumPolicySlots() == 4 && p.GetNumPolicySlotsOpen() == 4
        && p.GetNumPolicySlotsSpecificType(4) == 3 && p.GetNumPoliciesUnlockedOfType(c, 0) == 2
        && p.CanFillAllPolicySlots(c), "specific then wildcard");
    p.slots[1].type = p.slots[2].type = 1;
    Check(!p.CanFillAllPolicySlots(c), "specific shortage");
    p.slots[1].type = p.slots[2].type = 4;
    p.SetPolicyBanned(2, true);
    Check(p.CanFillAllPolicySlots(c) && !p.CanSlotPolicy(c, 2, 1), "fill estimate ignores bans");
    p.SetPolicyBanned(2, false);
    Check(p.GetEnactPolicyCost(2) == 0 && p.SlotPolicy(c, 2, 1)
        && p.GetNumPoliciesEnactedSpecificType(f.rules, 0) == 1, "card type in wildcard");
    int calls = 0;
    Observer observer = [&](const PlayerPolicies& state, Signal signal, int id) {
        ++calls;
        Check(state.IsPolicyActive(3) && state.HasPolicyBeenEnacted(3), "new active first");
        if (calls == 1) {
            Check(signal == Signal::PolicyRemoved && id == 2 && state.GetSlotPolicy(1) == 2
                && state.IsPolicyActive(2), "old still active during replacement");
        } else {
            Check(signal == Signal::PolicyAdded && id == 3 && state.GetSlotPolicy(1) == 3
                && !state.IsPolicyActive(2), "new slot visible");
        }
    };
    Check(!p.SlotPolicy(c, 2, 2, observer) && !p.SlotPolicy(c, 3, 0, observer)
        && !p.SlotPolicy(c, -1, 0, observer) && !p.SlotPolicy(c, 3, 4, observer)
        && calls == 0 && p.GetNumPoliciesEnacted() == 1 && !p.IsPolicyActive(3), "rejection");
    Check(p.SlotPolicy(c, 3, 1, observer) && calls == 2, "replacement order");
    p.SetPolicyChangeMade(true, 7);
    p.SetPolicyBanned(3, true, [&](const PlayerPolicies& state, Signal event, int id) {
        ++calls;
        Check(state.IsPolicyBanned(id) && event == Signal::PolicyRemoved && state.PolicyChangeMade(7)
            && !state.IsPolicyActive(id) && state.GetSlotPolicy(1) == none, "ban clear order");
    });
    Check(calls == 3 && !p.PolicyChangeMade(7) && p.HasPolicyBeenEnacted(3)
        && !p.ClearPolicySlot(1) && p.GetSlotType(4) == none, "ban resets change turn");
    Check(p.SlotPolicy(c, 0, 0) && p.ClearPolicySlot(0), "single clear");
    p.ClearPolicies(4, [&](const PlayerPolicies&, Signal, int id) {
        Check(id == none, "typed clear signals empty slots");
        ++calls;
    });
    Check(calls == 6 && p.slots.size() == 4, "typed clear retains slots");
    p.SetPolicyActive(-1, true);
    p.SetPolicyEnacted(4);
    Check(!p.IsPolicyActive(-1) && !p.HasPolicyBeenEnacted(4), "bounds");
}

void Rebuilding() {
    Fixture f;
    f.culture.definitions[1].cost = 50;
    f.rules.policies[1].civic = 1;
    f.rules.policies[2].civic = none;
    f.rules.policies[3].exclusive_to = {1};
    c6::civics::PlayerCulture player(f.culture);
    c6::research::PlayerTechs techs(f.technologies);
    Context c{f.rules, f.culture, player, f.technologies, techs};
    player.SetCivic(f.culture, 0, true);
    player.SetCivic(f.culture, 1, true);
    PlayerPolicies p(f.rules);
    p.current = 0;
    p.slots = {{1, 0}, {0, 2}, {1}, {1, 1}, {0, 3}};
    p.StorePreviousGovernmentPolicies(c);
    Check(p.previous == std::vector<Slot>{{1, 1}, {1, 0}, {0, 3}, {0, 2}, {1}}, "sort by civic");
    p.ClearPolicies(none);
    p.StorePreviousGovernmentPolicies(c);
    p.BuildSlots(c, 0);
    Check(p.slots == std::vector<Slot>{{1, 1}, {0}} && p.previous.front() == Slot{}
        && !p.IsPolicyActive(3), "consume prior but leave one slot free");
    Check(p.GetAppropriatePreviousGovernmentPolicy(1) == Slot{1, 0} && p.IsPolicyActive(0),
        "matching prior consumed");
    p.ClearPolicies(none);
    p.additions = {1, 1, 4};
    p.removals = {1};
    p.modifiers = {{0, 2, 2}, {0, 4, -1}, {1, 4, 1}};
    p.replacements = {{1, 4, false}, {2, 1, true}};
    p.BuildSlots(c, 0);
    Check(p.slots == std::vector<Slot>{{0}, {1}, {4}, {1}, {1}} && p.IsPolicyActive(3),
        "remove first, replace last, consume and activate even on failed eligibility");
    p.usage[1] = 7;
    c.turn = 10;
    Check(p.GetAnarchyTurns(f.rules, 1) == 3 && !p.SetCurrentGovernment(c, 99), "usage is boolean");
    Check(p.SetCurrentGovernment(c, 1) && p.current == none && p.pending == 1
        && p.anarchy_end == 13 && p.slots.empty(), "anarchy defers build");
    p.PlaceInAnarchy(13, 2);
    Check(p.anarchy_end == 15, "absolute end turn");
    p.PlaceInAnarchy(std::numeric_limits<std::int32_t>::max(), 1);
    Check(p.anarchy_end == std::numeric_limits<std::int32_t>::min(), "wrapped end turn");
    p.slots = {{1}};
    Check(!p.GetNumPolicySlots() && !p.GetNumPolicySlotsOpen()
        && !p.GetNumPolicySlotsSpecificType(1), "no-government counts");
}

}  // namespace

int main() {
    try {
        ArchivedChoices();
        Eligibility();
        FillStorage();
        SlotTypes();
        Assignments();
        Rebuilding();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
