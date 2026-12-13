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
    ReplaceGovernmentSlotType founding_fathers;
    Check(founding_fathers.Initialize({.added = 4, .replaced = 2, .replaces_all = true})
        && founding_fathers.Apply({p, c}), "Founding Fathers slot replacement");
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

void HistoryOrdering() {
    Fixture f;
    f.rules.policies = {{1, 0}, {1, 1}, {1, 2}, {0}, {1, 3}, {1, 41}};
    f.culture.definitions[0].cost = -4;
    f.culture.definitions[1].cost = f.culture.definitions[2].cost = 40;
    f.culture.definitions[3].present = false;
    f.culture.nodes[0].cost_q8 = 99 * 256;
    c6::civics::PlayerCulture player(f.culture);
    c6::research::PlayerTechs techs(f.technologies);
    Context c{f.rules, f.culture, player, f.technologies, techs};
    detail::PreviousGovernmentPolicySort sort{c};
    Check(sort({1, 1}, {1, 0}) && !sort({1, 0}, {1, 1}), "definition costs ignore node costs");
    Check(!sort({1, 1}, {0, 2}) && !sort({0, 2}, {1, 1}), "ties ignore slot types");
    for (int id : {3, 4, 5, 6}) {
        Check(sort({1, 0}, {0, id}) && !sort({0, id}, {1, 0}) && !sort({1, id}, {0, 3})
            && !sort({1, 3}, {0, id}) && sort({1, id}, {}) && !sort({}, {1, id}),
            "missing references group below negative cost but above empty slots");
    }
    Check(!sort({}, {}) && sort({}, {1, -2}), "empty slot uses signed policy comparison");

    std::vector<Slot> rows{{0}, {1, 0}, {2, 1}};
    sort.Med3(rows[0], rows[1], rows[2]);
    Check(rows == std::vector<Slot>{{2, 1}, {1, 0}, {0}}, "median of three swaps all pairs");
    rows.insert(rows.begin(), {3});
    rows.push_back({4, 2});
    sort.InsertionSort(rows);
    Check(rows == std::vector<Slot>{{2, 1}, {4, 2}, {1, 0}, {3}, {0}}, "stable insertions");
    rows = {{0, 0}, {1}, {2, 1}, {3, 0}, {4, 0}, {5, 1}, {6, 0}, {7, 1}, {8, 0}};
    const auto [lo, hi] = sort.Partition(rows);
    Check(lo == 3 && hi == 8 && std::ranges::is_sorted(rows, sort)
        && rows[0].type == 2 && rows[1].type == 5 && rows[2].type == 7,
        "outward scans join pivot ties and shift the tie block right");

    for (const int count : {41, 42}) {
        rows.clear();
        for (int i = 0; i < count; ++i) rows.push_back({i, 0});
        rows[0].policy = rows.back().policy = none;
        sort.Median(rows);
        Check(rows[count / 2].policy == (count == 41 ? none : 0), "nine samples start at 42");
    }
    for (const int count : {32, 33}) {
        PlayerPolicies p(f.rules);
        for (int i = 0; i < count; ++i) p.slots.push_back({i, 0});
        p.slots.front().policy = none;
        p.slots[16].policy = 1;
        const auto original = p.slots;
        p.StorePreviousGovernmentPolicies(c);
        Check(p.slots == original && p.previous.front() == Slot{16, 1}
            && p.previous.back() == Slot{0} && p.previous[16].type == (count == 32 ? 17 : 32),
            "history switches from stable insertion to in-place pivot selection at 33");
        p.slots.clear();
        std::reverse(p.previous.begin(), p.previous.end());
        p.StorePreviousGovernmentPolicies(c);
        Check(p.previous.size() == original.size() && std::ranges::is_sorted(p.previous, sort),
            "store without current slots re-sorts prior records");
    }
    rows.clear();
    for (int i = 0; i < 513; ++i) rows.push_back({i, (i * 31 % 7) - 1});
    auto original = rows;
    sort.Sort(rows);
    Check(std::ranges::is_sorted(rows, sort) && std::ranges::is_permutation(rows, original),
        "recursive partitions preserve every slot");

    // With one high-cost card at the pivot and the first slot empty, the
    // last card moves to the pivot position and takes the last restored slot.
    f.rules.policies.assign(33, Policy{1, 0});
    f.rules.policies[16].civic = 1;
    f.rules.governments[0].slots = {{1, 18}};
    player.SetCivic(f.culture, 0, true);
    player.SetCivic(f.culture, 1, true);
    PlayerPolicies p(f.rules);
    p.current = 0;
    p.slots = {{1}};
    for (int i = 1; i <= 32; ++i) p.slots.push_back({1, i});
    p.StorePreviousGovernmentPolicies(c);
    p.ClearPolicies(none);
    p.BuildSlots(c, 0);
    Check(p.GetSlotPolicy(0) == 16 && p.GetSlotPolicy(16) == 32 && p.GetSlotPolicy(17) == none
        && p.IsPolicyActive(32) && !p.IsPolicyActive(17), "partition tie order determines restored cards");
}

void HistoryHeap() {
    Fixture f;
    c6::civics::PlayerCulture player(f.culture);
    c6::research::PlayerTechs techs(f.technologies);
    Context c{f.rules, f.culture, player, f.technologies, techs};
    detail::PreviousGovernmentPolicySort sort{c};
    std::vector<Slot> rows{{0, 0}, {1, 1}, {2, 2}, {3, 3}};
    sort.PushHeap(rows, 3, 1, {4});
    Check(rows == std::vector<Slot>{{0, 0}, {4}, {2, 2}, {1, 1}}, "push stops at subtree root");
    rows[1] = {1, 1};
    sort.AdjustHeap(rows, 0, {3, 3});
    Check(rows[0].type == 2 && rows[2].type == 3, "heap prefers right child on ties");
    rows = {{0, 0}, {1, 1}, {2, 2}, {3}};
    sort.MakeHeap(rows);
    Check(rows == std::vector<Slot>{{3}, {1, 1}, {2, 2}, {0, 0}}, "heap promotes lone child");
    sort.PopHeap(std::span{rows}.first(3), rows[3], rows[3]);
    Check(rows == std::vector<Slot>{{2, 2}, {1, 1}, {0, 0}, {3}}, "pop preserves old tail");
    sort.SortHeap(std::span{rows}.first(3));
    Check(rows == std::vector<Slot>{{0, 0}, {1, 1}, {2, 2}, {3}}, "heap extraction order");
    rows.clear();
    for (int i = 0; i < 33; ++i) rows.push_back({i, 0});
    auto short_rows = rows;
    short_rows.pop_back();
    sort.Sort(short_rows, -1);
    Check(std::ranges::is_sorted(short_rows, {}, &Slot::type), "budget ignored through 32");
    sort.Sort(rows, 0);
    const std::vector<int> order{18, 22, 10, 16, 26, 8, 20, 4, 24, 12, 32, 28, 7, 17, 3, 19, 9,
        21, 1, 23, 11, 25, 5, 27, 13, 31, 29, 15, 0, 2, 6, 14, 30};
    Check(std::ranges::equal(rows, order, {}, &Slot::type), "exhausted budget uses heap for 33 ties");
}

void SlotEffects() {
    using c6::civics::Report;
    Fixture f;
    c6::civics::PlayerCulture player(f.culture);
    c6::research::PlayerTechs techs(f.technologies);
    Context c{f.rules, f.culture, player, f.technologies, techs, 7};
    player.SetCivic(f.culture, 0, true);
    PlayerPolicies p(f.rules);
    p.SetCurrentGovernment(c, 0);
    p.SlotPolicy(c, 0, 0);
    p.SlotPolicy(c, 2, 1);
    p.SetPolicyChangeMade(true, c.turn);
    std::vector<Signal> signals;
    std::vector<Report> reports;
    SlotTarget target{p, c, [&](const auto& state, Signal signal, int) {
        signals.push_back(signal);
        if (signal == Signal::SlotsBuilt) {
            Check(state.PolicyChangeMade(7) && !player.completed_this_turn,
                "addition rebuild precedes change turn reset and completion");
        }
    }, [&](Report report, int) {
        reports.push_back(report);
        if (report == Report::civic_completion_changed)
            Check(!p.PolicyChangeMade(7) && player.completed_this_turn, "change before completion event");
    }};
    AdjustGovernmentSlotType grant;
    Check(grant.Initialize({.type = 1}) && grant.Apply(target)
        && p.slots == std::vector<Slot>{{1, 0}, {0, 2}, {1}} && p.additions == std::vector<int>{1}
        && signals == std::vector{Signal::PolicyRemoved, Signal::PolicyRemoved, Signal::SlotsBuilt}
        && reports == std::vector{Report::policy_changed, Report::policy_changed,
                                  Report::civic_completion_changed}, "slot addition restores both cards");
    signals.clear();
    reports.clear();
    player.completed_this_turn = false;
    target.observe = [&](const auto&, Signal signal, int) { signals.push_back(signal); };
    Check(grant.Remove(target) && p.additions.empty() && p.slots == std::vector<Slot>{{1}, {0, 2}}
        && !player.completed_this_turn && !p.IsPolicyActive(0)
        && signals == std::vector{Signal::PolicyRemoved, Signal::PolicyRemoved,
            Signal::GovernmentRemoved, Signal::PolicyRemoved, Signal::SlotsBuilt, Signal::GovernmentAdded},
        "removal clears all slots of that type before a same-government switch");
    p.SetModifiedPolicySlot(c, 0, false);
    Check(p.removals == std::vector<int>{0} && p.slots == std::vector<Slot>{{1}},
        "negative modifier removes a base slot");
    p.removals = {0, 1, 0};
    p.RemoveModifiedPolicySlot(c, 0, false);
    Check(p.removals == std::vector<int>{1, 0} && p.slots.empty(), "erase first matching removal");
    p.removals.clear();
    p.RemoveModifiedPolicySlot(c, 4, false);
    Check(p.slots.size() == 2, "absent modifier still triggers rebuild");
    p.RemoveModifiedPolicySlot(c, none, false, [&](const auto&, Signal, int) {
        Check(false, "invalid removal should be silent");
    });

    ReplaceGovernmentSlotType replace;
    p.SlotPolicy(c, 0, 0);
    p.previous = {{0, 3}};
    Check(replace.Initialize({.added = 4, .replaced = 1, .replaces_all = true})
        && replace.Apply(target) && p.slots == std::vector<Slot>{{0, 3}, {4}} && !p.IsPolicyActive(0),
        "replace clears before storing and reuses older history");
    p.SetReplacedPolicySlot(c, 1, 4, false);
    p.SetReplacedPolicySlot(c, 0, 4, true);
    p.RemoveReplacedPolicySlot(c, none, 4);
    p.RemoveReplacedPolicySlot(c, 1, none);
    Check(p.replacements.size() == 3 && p.slots == std::vector<Slot>{{4}, {4}}, "invalid endpoints");
    Check(replace.Remove(target) && p.replacements.size() == 1 && p.replacements[0].from == 0
        && p.slots == std::vector<Slot>{{1}, {4}}, "remove all matching pairs regardless of all flag");
    p.current = none;
    p.SetReplacedPolicySlot(c, 1, 2, true);
    Check(p.slots.empty() && p.replacements.size() == 2, "no government still clears slots");
    p.RemoveReplacedPolicySlot(c, 1, 2);
    Check(p.replacements.size() == 1 && p.slots.empty(), "removal without government");
}

void GovernmentModifiers() {
    Fixture f;
    c6::civics::PlayerCulture player(f.culture);
    c6::research::PlayerTechs techs(f.technologies);
    Context c{f.rules, f.culture, player, f.technologies, techs};
    PlayerPolicies p(f.rules);
    p.SetCurrentGovernment(c, 0);
    p.SetGovernmentTypeSlotModifier(c, 1, 4, false);
    Check(p.modifiers.size() == 1 && p.modifiers[0].delta == -1 && !player.completed_this_turn,
        "inactive government records delta only");
    p.RemoveGovernmentTypeSlotModifier(c, 1, 4, false);
    Check(p.modifiers[0].delta == 0 && !player.completed_this_turn, "reverse negative keeps zero row");
    p.RemoveGovernmentTypeSlotModifier(c, 0, 3, true);
    Check(p.modifiers.size() == 1 && player.completed_this_turn, "absent current modifier rebuilds");
    p.modifiers[0].delta = std::numeric_limits<int>::max();
    p.SetGovernmentTypeSlotModifier(c, 1, 4, true);
    Check(p.modifiers[0].delta == std::numeric_limits<int>::min(), "wrap modifier addition");
    p.RemoveGovernmentTypeSlotModifier(c, 1, 4, true);
    Check(p.modifiers[0].delta == std::numeric_limits<int>::max(), "wrap modifier reversal");
    AdjustGovernmentSlots effect;
    std::vector<int> sizes;
    SlotTarget target{p, c, [&](const auto& state, Signal signal, int) {
        if (signal == Signal::SlotsBuilt) sizes.push_back(state.GetNumPolicySlots());
    }};
    Check(effect.Initialize({.government = 0, .types = {4, 0, 2}, .amounts_q8 = {513, -1, 255}})
        && effect.amounts == std::vector<int>{2, -1, 0}, "Q8 amounts shift to signed whole values");
    Check(effect.Apply(target) && sizes == std::vector<int>{3, 4, 3}
        && p.slots == std::vector<Slot>{{1}, {4}, {4}} && p.modifiers.size() == 3
        && p.modifiers[1].delta == 2 && p.modifiers[2].delta == -1, "one rebuild per signed unit");
    sizes.clear();
    Check(effect.Remove(target) && sizes == std::vector<int>{2, 1, 2}
        && p.modifiers[1].delta == 0 && p.modifiers[2].delta == 0,
        "remove visits rows in original order");
    Check(effect.Initialize({}) && effect.types.empty() && effect.amounts.empty()
        && effect.Apply(target) && effect.Remove(target), "empty reinitialization");
}

void BuildingLegacy() {
    using c6::civics::Report;
    Fixture f;
    auto& r = f.rules;
    r.governments[0].policy_to_unlock = 0;
    r.governments[1].policy_to_unlock = 1;
    r.governments.push_back({{}, none, 2, 0});
    r.governments_by_tier = {{none, 2, 1, 1}, {}};
    r.buildings = {{}, {false, 0}, {true, 0}, {true, 1}, {true, none}};
    c6::civics::PlayerCulture player(f.culture);
    player.owner = 2;
    c6::research::PlayerTechs techs(f.technologies);
    Context c{r, f.culture, player, f.technologies, techs, 8};
    PlayerPolicies p(r);
    Check(p.GetPolicyToUnlock(r, 2) == none, "no government or prior tier");
    p.SetCurrentGovernment(c, 1);
    p.SetCurrentGovernment(c, 0);
    Check(p.GetPolicyToUnlock(r, -1) == none && p.GetPolicyToUnlock(r, 0) == none
        && p.GetPolicyToUnlock(r, 1) == none && p.GetPolicyToUnlock(r, 2) == 1
        && p.GetPolicyToUnlock(r, 3) == 0 && p.GetPolicyToUnlock(r, 4) == 0,
        "tier history preferred, current used with absent history or tier");
    p.UnlockPolicy(1);
    p.UnlockPolicy(2);
    Check(p.GetPolicyToUnlock(r, 2) == none && p.SlotPolicy(c, 1, 0), "explicit grant already owned");
    p.policy_change_turn = 8;
    p.OnPlayerBuildingDestroyed(c, 1, 2);
    for (auto id : {-1, 0, 1, 3, 4}) p.OnPlayerBuildingDestroyed(c, 2, id);
    Check(p.HasPolicy(1) && p.HasPolicy(2), "foreign, absent, disabled or untiered building");
    std::vector<std::pair<Report, int>> events;
    p.OnPlayerBuildingDestroyed(c, 2, 2, {}, [&](Report report, int id) {
        events.emplace_back(report, id);
        Check(p.PolicyChangeMade(8) && p.HasPolicy(id) == (report == Report::policy_locked),
            "lock reported before grant removal, clear reported before change reset");
    });
    Check(events == decltype(events){{Report::policy_locked, 2}, {Report::policy_locked, 1},
            {Report::policy_changed, 1}} && !p.HasPolicy(2) && !p.HasPolicy(1)
        && !p.IsPolicyActive(1) && p.GetSlotPolicy(0) == none && !p.PolicyChangeMade(8),
        "destruction revokes all granted policies in tier reference order");
    p.UnlockPolicy(1);
    p.SetPolicyActive(1, true);
    p.policy_change_turn = 8;
    p.OnPlayerBuildingDestroyed(c, 2, 2);
    Check(!p.HasPolicy(1) && p.IsPolicyActive(1) && p.PolicyChangeMade(8),
        "orphan active bit survives destruction");
}

void PolicyFavor() {
    Fixture f;
    PlayerPolicies p(f.rules);
    p.SetFavorPerTurnFromPolicy(none, 9);
    p.SetFavorPerTurnFromPolicy(0, 3);
    p.SetFavorPerTurnFromPolicy(1, 7);
    p.SetFavorPerTurnFromPolicy(0, -2);
    Check(p.GetFavorPerTurnFromPolicy(none) == 0 && p.GetFavorPerTurnFromPolicy(2) == 0
        && p.GetFavorPerTurnFromPolicy(0) == -2 && p.policy_favor.size() == 2
        && p.CalcFavorPerTurnFromCurrentPolicies() == 0, "favor updates replace in place");
    p.slots = {{0, 0}, {}, {1, 1}, {2, 0}};
    Check(p.CalcFavorPerTurnFromCurrentPolicies() == 3, "raw slots count independently of flags");
    p.SetFavorPerTurnFromPolicy(0, std::numeric_limits<int>::max());
    Check(p.CalcFavorPerTurnFromCurrentPolicies() == 5, "favor wraps on addition");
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
        HistoryOrdering();
        HistoryHeap();
        SlotEffects();
        GovernmentModifiers();
        BuildingLegacy();
        PolicyFavor();
        Rebuilding();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::Definition::GameSpeed
// XP2 test 0x22350a0
void test_0x22350a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22350a0";
}
// XP2 test 0x227c100
void test_0x227c100() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x227c100";
}
// XP2 test 0x227c150
void test_0x227c150() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x227c150";
}
// XP2 test 0x2293a80
void test_0x2293a80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2293a80";
}
// XP2 test 0x2235130
void test_0x2235130() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2235130";
}
// XP2 test 0x295bd60
void test_0x295bd60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x295bd60";
}
// XP2 test 0x22cddc0
void test_0x22cddc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22cddc0";
}
// XP2 test 0x21e4d50
void test_0x21e4d50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21e4d50";
}
// XP2 test 0x231c110
void test_0x231c110() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231c110";
}
// XP2 test 0x2235140
void test_0x2235140() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2235140";
}
// XP2 test 0x2235150
void test_0x2235150() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2235150";
}
// XP2 test 0x2235160
void test_0x2235160() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2235160";
}
// XP2 test 0x2973f00
void test_0x2973f00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2973f00";
}
// XP2 test 0x2235170
void test_0x2235170() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2235170";
}
// XP2 test 0x21f9a50
void test_0x21f9a50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21f9a50";
}
// XP2 test 0x21e3cd0
void test_0x21e3cd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21e3cd0";
}
// XP2 test 0x21f9ab0
void test_0x21f9ab0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21f9ab0";
}
// XP2 test 0x295bd70
void test_0x295bd70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x295bd70";
}
// XP2 test 0x21f9af0
void test_0x21f9af0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21f9af0";
}
// XP2 test 0x2be5990
void test_0x2be5990() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be5990";
}
// XP2 test 0x2293d60
void test_0x2293d60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2293d60";
}
// XP2 test 0x2667970
void test_0x2667970() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2667970";
}
// XP2 test 0x22940e0
void test_0x22940e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22940e0";
}
// XP2 test 0x231c0e0
void test_0x231c0e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231c0e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGovernmentSlotType
// XP2 test 0x2431dc0
void test_0x2431dc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431dc0";
}
// XP2 test 0x248dae0
void test_0x248dae0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x248dae0";
}
// XP2 test 0x234cea0
void test_0x234cea0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234cea0";
}
// XP2 test 0x234ceb0
void test_0x234ceb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234ceb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGovernmentSlots
// XP2 test 0x2437990
void test_0x2437990() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437990";
}
// XP2 test 0x24379c0
void test_0x24379c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24379c0";
}
// XP2 test 0x25f3b80
void test_0x25f3b80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25f3b80";
}
// XP2 test 0x23d0a30
void test_0x23d0a30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d0a30";
}
// XP2 test 0x23d0a40
void test_0x23d0a40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d0a40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::ReplaceGovernmentSlotType
// XP2 test 0x2436e30
void test_0x2436e30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436e30";
}
// XP2 test 0x25a2a30
void test_0x25a2a30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25a2a30";
}
// XP2 test 0x23aeda0
void test_0x23aeda0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23aeda0";
}
// XP2 test 0x23aedb0
void test_0x23aedb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23aedb0";
}
#endif // XP2 scaffold
