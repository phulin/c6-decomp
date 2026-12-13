#include "c6/blocking.hpp"
#include "c6/policies.hpp"

#include <array>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

using namespace c6;

void expect(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

struct Events final : NotificationEffects {
    std::vector<std::string> trace;
    const std::int32_t* observed_state = nullptr;

    void Added(std::int32_t player, const Notification& record) override {
        trace.push_back("add " + std::to_string(player) + "/" + std::to_string(record.id));
    }
    void Activated(std::int32_t player, const Notification& record, bool activation_flag) override {
        expect(record.activated, "activated before event");
        trace.push_back(std::string(activation_flag ? "activate(true) " : "activate(false) ") +
                        std::to_string(player) + "/" + std::to_string(record.id));
    }
    void Dismissed(std::int32_t player, const Notification& record) override {
        expect(record.dismissed, "dismissed before event");
        trace.push_back("dismiss " + std::to_string(player) + "/" + std::to_string(record.id));
    }
    void LocalBlockingChanged(std::int32_t previous, std::int32_t current) override {
        expect(observed_state && *observed_state == current, "state written before local event");
        trace.push_back("change " + std::to_string(previous) + "/" + std::to_string(current));
    }
};

void test_unit_counts() {
    const std::array units{
        UnitDecision{.processed_turn = true, .can_move = true, .ready_to_move = true},
        UnitDecision{.delayed_death = true, .needs_attention = true, .can_move = true},
        UnitDecision{.needs_attention = true},
        UnitDecision{.needs_attention = true, .can_move = true, .can_cycle_past = true},
        UnitDecision{.can_move = true},
        UnitDecision{.can_move = true, .ready_to_move = true, .automated = true, .ai_type = 0},
        UnitDecision{.can_move = true, .ready_to_move = true, .automated = true},
        UnitDecision{.can_move = true, .ready_to_move = true, .formation_moved = true},
        UnitDecision{.needs_attention = true, .can_move = true, .ready_to_move = true,
                     .formation_moved = true},
    };
    UnitCounts counts;
    GetUnitCounts(units, true, counts);
    expect(counts == UnitCounts{9, 6, 3, 3}, "human accumulator");
    GetUnitCounts(units, false, counts);
    expect(counts == UnitCounts{18, 11, 6, 6}, "NPC skips processed units after counting total");
    counts = {UINT32_MAX, UINT32_MAX, 0, 0};
    GetUnitCounts(std::span(units).first(1), true, counts);
    expect(counts == UnitCounts{}, "counter wrap");

    PlayerDecisions player{.player = 1, .human = true, .units = units};
    expect(player.CommandUnitCount() == 3, "movable minus excluded");
    Notification command;
    command.InitializeDecision(DecisionType::CommandUnits, player);
    expect(command.count == 3 && command.type == 0xfe4d413d && command.blocking == 0x0169297f &&
           !command.IsExpired(player) && !command.IsValidForPhase(player), "command initialization");
    player.tactical_commands = true;
    player.units = player.units.subspan(1);
    expect(command.IsExpired(player) && command.IsValidForPhase(player), "command count changed");
    player.human = false;
    expect(player.CommandUnitCount() == 0, "NPC command count is empty");
    command.InitializeDecision(DecisionType::CommandUnits, player);
    expect(command.IsExpired(player), "zero even when count matches");
    player.human = true;
    player.player = -1;
    expect(player.CommandUnitCount() == 0, "no owner");
}

void test_decisions() {
    std::array cities{CityDecision{70, false, false}, CityDecision{71, false, true}};
    PlayerDecisions player{.player = 1, .human = true, .more_to_research = true, .more_civics = true};
    Notification city, tech, civic;
    city.target.id = 71;
    city.InitializeDecision(DecisionType::ChooseCityProduction, player);
    tech.InitializeDecision(DecisionType::ChooseTech, player);
    civic.InitializeDecision(DecisionType::ChooseCivic, player);
    expect(city.type == 0x40fb81ed && static_cast<std::uint32_t>(city.blocking) == 0xe162694f &&
           tech.type == 0x592df4c8 && static_cast<std::uint32_t>(tech.blocking) == 0xeef11bf9 &&
           civic.type == 0xe1d3d3ac && static_cast<std::uint32_t>(civic.blocking) == 0x86bfebd1,
           "decision types and distinct blocking hashes");
    for (const auto& record : {city, tech, civic}) {
        expect(!record.can_user_dismiss && !record.IsNeeded(player) && record.IsExpired(player) &&
               !record.IsValidForPhase(player), "no cities and no strategic commands");
    }
    player.cities = cities;
    player.strategic_commands = true;
    player.can_research_current = player.can_progress_current = true;
    for (const auto& record : {city, tech, civic}) {
        expect(record.IsNeeded(player) && !record.IsExpired(player) && record.IsValidForPhase(player),
               "unselected decisions");
    }
    cities[1].delayed_death = true;
    expect(city.IsExpired(player), "city dying");
    city.target.id = 70;
    expect(city.IsExpired(player), "queued production");
    player.researching_tech = 0;
    player.progressing_civic = 7;
    expect(tech.IsExpired(player) && civic.IsExpired(player), "legal selections");
    player.can_research_current = player.can_progress_current = false;
    expect(!tech.IsExpired(player) && !civic.IsExpired(player), "illegal selections");
    player.human = false;
    expect(tech.IsExpired(player) && !civic.IsExpired(player), "only tech checks human");
    player.human = true;
    player.more_to_research = player.more_civics = false;
    expect(tech.IsExpired(player) && civic.IsExpired(player), "no remaining choices");

    const auto saved = tech;
    bool rejected = false;
    try {
        tech.InitializeDecision(static_cast<DecisionType>(0), player);
    } catch (const std::invalid_argument&) {
        rejected = true;
    }
    expect(rejected && tech == saved, "unknown decision rejected before mutation");

    Notification base{.blocking = -5, .added_turn = 10, .expire_delta = 2};
    player.turn = 11;
    expect(base.GetEndTurnBlocking(player) == -5, "before deadline");
    player.turn = 12;
    expect(base.GetEndTurnBlocking(player) == 0 && base.IsNeeded(player), "inclusive expiry");
    base.expire_delta = -1;
    expect(!base.IsExpired(player), "nonpositive expiry disabled");
    base.added_turn = INT32_MAX;
    base.expire_delta = 1;
    expect(base.IsExpired(player), "signed comparison after deadline wrap");
}

void test_fill_civic_slot() {
    policies::Rules rules;
    rules.governments = {{{{1, 1}, {0, 1}}}};
    rules.allows_any = {false, false, false, false, true};
    rules.policies = {{1}, {0}};
    policies::PlayerPolicies state(rules);
    civics::GameCulture game;
    civics::PlayerCulture culture(game);
    research::GameTechs technologies;
    research::PlayerTechs techs(technologies);
    policies::Context context{rules, game, culture, technologies, techs};
    const PolicyDecision decision{state, context};
    PlayerDecisions player{.player = 0};
    Notification record{.severity = 2, .expire_delta = 7};
    FillCivicSlot::Initialize(record);
    expect(record.type == static_cast<std::uint32_t>(civics::Report::fill_civic_slot)
        && static_cast<std::uint32_t>(record.blocking) == 0xa0064eea && record.severity == 2
        && !record.can_user_dismiss && record.check_expiry_on_add && record.expire_delta == 0,
        "fill civic slot overrides");
    bool rejected = false;
    try {
        (void)record.IsExpired(player);
    } catch (const std::invalid_argument&) {
        rejected = true;
    }
    expect(rejected, "missing policy binding is explicit");
    player.policies = &decision;
    expect(state.SetCurrentGovernment(context, 0), "assign government");
    expect(rules.PolicyRequireCities() && !rules.GovernmentAllowEmptyPolicySlots()
        && player.CityCount() == 0 && FillCivicSlot::IsExpired(player) && !record.IsNeeded(player),
        "stock rules require a city");
    rules.policy_require_cities = false;
    expect(!rules.PolicyRequireCities() && !FillCivicSlot::IsExpired(player), "optional city gate");
    rules.policy_require_cities = true;
    const std::array cities{CityDecision{5, true, false}};
    player.cities = cities;
    expect(player.CityCount() == 1 && record.IsNeeded(player) && !FillCivicSlot::IsValidForPhase(player),
        "roster size includes delayed death and phase is separate");
    state.anarchy_end = 0;
    expect(FillCivicSlot::IsExpired(player), "anarchy through turn zero");
    culture.EndAnarchy(state);
    rules.policies[0].explicit_unlock = true;
    expect(FillCivicSlot::IsExpired(player), "cannot fill required type");
    state.UnlockPolicy(0);
    expect(!record.IsExpired(player), "explicit unlock restores availability");

    NotificationManager manager;
    Events events;
    const std::array automatic{AutoDecision{DecisionType::FillCivicSlot, 2, false}};
    const NotificationUpdate update{.automatic = automatic, .configured_human = true};
    manager.Update(player, update, events);
    expect(manager.GetEndTurnBlocking(player) == 0 && events.trace == std::vector<std::string>{"add 0/0"},
        "inactive strategic phase still adds notification");
    player.strategic_commands = true;
    expect(FillCivicSlot::IsValidForPhase(player) && manager.GetEndTurnBlocking(player) == record.blocking,
        "strategic phase blocks regardless of player instance human flag");
    expect(state.SlotPolicy(context, 0, 0) && !record.IsExpired(player), "one open slot still blocks");
    expect(state.SlotPolicy(context, 1, 1) && record.IsExpired(player)
        && manager.GetEndTurnBlocking(player) == 0, "full government stops blocking before cleanup");
    expect(state.ClearPolicySlot(1) && manager.GetEndTurnBlocking(player) == record.blocking,
        "reopening a slot restores the existing blocker");
    rules.government_allow_empty_policy_slots = true;
    expect(rules.GovernmentAllowEmptyPolicySlots() && record.IsExpired(player),
        "optional slots expire after the first card");
    manager.Update(player, update, events);
    expect(manager.players[0].records.empty() &&
        events.trace == std::vector<std::string>{"add 0/0", "dismiss 0/0"}, "live expiry and cleanup");
    expect(state.ClearPolicySlot(0) && !record.IsExpired(player), "all slots empty despite optional rule");
    state.slots.clear();
    expect(!record.IsExpired(player), "optional rule compares zero open with zero total");
    rules.government_allow_empty_policy_slots = false;
    expect(record.IsExpired(player), "ordinary rule requires positive openings");
}

void test_queries() {
    NotificationManager manager;
    PlayerDecisions player{.player = 63, .human = true, .more_to_research = true};
    auto& owner = manager.players[63];
    expect(manager.GetEndTurnBlocking(player) == 0 && !owner.Find(0), "empty owner");
    const std::array cities{CityDecision{4, false, true}};
    player.cities = cities;
    Notification tech{.severity = UINT32_MAX};
    tech.InitializeDecision(DecisionType::ChooseTech, player);
    owner.records = {tech, Notification{.type = 3, .severity = 3, .blocking = 1, .id = 4},
                     Notification{.type = 3, .severity = 3, .blocking = 2, .id = 5},
                     Notification{.severity = 5, .blocking = 1, .dismissed = true, .id = 6},
                     Notification{.severity = 6, .blocking = 0, .id = 7}};
    const auto saved = owner;
    expect(owner.GetEndTurnBlocking(player) == 1, "phase, dismissal, zero and first tied severity");
    expect(manager.FindType(3, 63) == owner.Find(4) && owner.FindType(99) == nullptr, "type lookup");
    expect(manager.FindEndTurnBlocking(1, player) == owner.Find(4) &&
           manager.HasEndTurnBlocking(tech.blocking, player) &&
           owner.FindEndTurnBlocking(tech.blocking, player) == &owner.records.front(),
           "find and has bypass phase");
    expect(owner.HasEndTurnBlocking(0, player) && manager.FindEndTurnBlocking(0, player) == owner.Find(6),
           "zero lookup includes dismissed");
    player.strategic_commands = true;
    expect(manager.GetEndTurnBlocking(player) == tech.blocking && owner == saved, "unsigned severity");
    player.player = 0;
    expect(!manager.HasEndTurnBlocking(1, player) && !manager.FindType(3, 0), "owner isolation");
    player.player = -1;
    expect(!manager.HasEndTurnBlocking(1, player) && !manager.FindEndTurnBlocking(0, player) &&
           !manager.FindType(3, -1), "sentinel owner");
    bool rejected = false;
    try {
        (void)manager.GetEndTurnBlocking(player);
    } catch (const std::out_of_range&) {
        rejected = true;
    }
    expect(rejected && owner == saved, "direct invalid index rejected without mutation");
}

void test_records() {
    PlayerNotifications owner;
    Events events;
    PlayerDecisions player{.player = 1, .turn = 4};
    Notification candidate{.type = 8, .duplicate_key = 3};
    owner.next_id = UINT32_MAX;
    owner.Add(candidate, player, events);
    const auto& first = owner.records.front();
    expect(first.added_turn == 4 && first.id == UINT32_MAX && owner.next_id == 0 &&
           owner.IsRedundant(candidate, player), "add, ID rollover and duplicate");
    candidate.allow_duplicates = true;
    expect(!candidate.IsDuplicate(first) && first.IsDuplicate(candidate), "asymmetric opt out");
    candidate.allow_duplicates = false;
    candidate.duplicate_key.reset();
    expect(!candidate.IsDuplicate(first), "absent key differs from present");
    candidate.duplicate_key = 2;
    expect(!candidate.IsDuplicate(first), "different key");
    candidate.duplicate_key = 3;
    candidate.target.owner = 2;
    expect(!candidate.IsDuplicate(first), "target equality");
    candidate.target.owner = -1;
    candidate.location.x = 3;
    expect(!candidate.IsDuplicate(first), "location equality");
    candidate.location.x = -1;
    candidate.added_turn = 2;
    owner.Add(candidate, player, events);
    expect(owner.Find(0)->added_turn == 2, "preserved added turn");
    expect(!owner.Activate(1, 1, true, events) && !owner.Dismiss(1, 1, events), "missing ID");
    expect(owner.Activate(1, 0, true, events) && owner.Dismiss(1, 0, events) &&
           owner.Dismiss(1, 0, events) && owner.Activate(1, 0, false, events), "found ID");
    expect(events.trace == std::vector<std::string>{"add 1/4294967295", "add 1/0",
                                                     "activate(true) 1/0", "dismiss 1/0"}, "event order");
    owner.Cleanup();
    expect(owner.records.size() == 1 && !owner.Find(0), "remove dismissed");
    owner.Dismiss(1, UINT32_MAX, events);
    expect(!owner.IsRedundant(candidate, player), "dismissed duplicate ignored");

    candidate.InitializeDecision(DecisionType::CommandUnits, player);
    auto other = candidate;
    ++other.count;
    expect(!candidate.IsDuplicate(other) && owner.IsRedundant(candidate, player),
           "unit count part of key and unneeded candidate rejected");
}

void test_set_blocker() {
    Events events;
    std::int32_t state = 42;
    events.observed_state = &state;
    NotificationManager::SetEndTurnBlockingState(state, 42, true, events);
    NotificationManager::SetEndTurnBlockingState(state, 17, false, events);
    NotificationManager::SetEndTurnBlockingState(state, -1, true, events);
    expect(state == -1 && events.trace == std::vector<std::string>{"change 17/-1"},
           "only changed local values send the previous and new state");
}

void test_refresh() {
    NotificationManager manager;
    Events events;
    std::int32_t state = -1;
    events.observed_state = &state;
    const std::array units{UnitDecision{.can_move = true, .ready_to_move = true}};
    PlayerDecisions player{.player = 2, .turn = 10, .human = true, .tactical_commands = true,
                           .units = units};
    const std::array definitions{AutoDecision{DecisionType::CommandUnits, 1, true},
                                 AutoDecision{DecisionType::CommandUnits, 1, true}};
    NotificationUpdate update{.automatic = definitions, .configured_human = true,
                              .turn_active = true, .local_player = 2};
    auto& owner = manager.players[2];
    owner.records.push_back(Notification{.blocking = 33, .added_turn = 9, .expire_delta = 1,
                                         .auto_activate = true, .id = 8});
    const auto saved = owner;
    expect(manager.UpdateEndTurnBlockingState(state, false, player, update, events) == 0 &&
           owner == saved && events.trace == std::vector<std::string>{"change -1/0"},
           "complete turn queries without refresh");
    events.trace.clear();
    expect(manager.UpdateEndTurnBlockingState(state, true, player, update, events) == 0x0169297f,
           "refresh returns post-update state");
    expect(events.trace == std::vector<std::string>{"add 2/0", "activate(false) 2/8", "activate(false) 2/0",
                                                    "dismiss 2/8", "change 0/" + std::to_string(state)} &&
           owner.records.size() == 1 && owner.next_id == 1, "ordered refresh");
    events.trace.clear();
    manager.UpdateEndTurnBlockingState(state, true, player, update, events);
    expect(events.trace.empty(), "unchanged local blocker and deduplicated candidate");
    const std::array two_units{units[0], units[0]};
    player.units = two_units;
    manager.UpdateEndTurnBlockingState(state, true, player, update, events);
    expect(events.trace == std::vector<std::string>{"add 2/1", "activate(false) 2/1", "dismiss 2/0"} &&
           owner.records.size() == 1 && owner.Find(1) && owner.Find(1)->count == 2,
           "changed count replaces command record before dismissing stale one");
    events.trace.clear();
    update.local_player = 1;
    update.configured_human = false;
    player.units = {};
    manager.UpdateEndTurnBlockingState(state, true, player, update, events);
    expect(state == 0 && events.trace == std::vector<std::string>{"dismiss 2/1"} &&
           owner.records.empty(), "nonlocal update still dismisses and cleans");
}

void test_component_ids() {
    NotificationManager manager;
    Events events;
    auto& owner = manager.players[1];
    owner.records = {Notification{.type = 5, .can_user_dismiss = false, .id = 2},
                     Notification{.type = 6, .id = 2}, Notification{.type = 7, .id = 3}};
    const auto saved = owner;
    for (const auto invalid : {NotificationTarget{-1, 0x26, 2}, NotificationTarget{1, 0x27, 2},
                               NotificationTarget{1, 0x26, UINT32_MAX}, NotificationTarget{0, 0x26, 2}}) {
        expect(!manager.Find(invalid) && !manager.Activate(invalid, events) &&
               !manager.Dismiss(invalid, events), "component checks before lookup");
    }
    expect(saved == owner && events.trace.empty(), "rejected requests leave owner unchanged");
    const NotificationTarget target{1, 0x26, 2};
    expect(manager.Find(target) == &owner.records.front() && !owner.CanUserDismiss(2) &&
           owner.CanUserDismiss(3) && !owner.CanUserDismiss(4), "first matching record");
    expect(manager.Activate(target, events) && manager.Dismiss(target, events) &&
           manager.Find(target)->dismissed && !owner.FindType(6)->dismissed &&
           events.trace == std::vector<std::string>{"activate(false) 1/2", "dismiss 1/2"},
           "manager activation flag false and dismissal independent of user predicate");
}

void test_auto_activate() {
    Notification forced{.force_offline_activation = true};
    expect(forced.IsAutoActivate(false) && !forced.IsAutoActivate(true), "offline definition override");
    forced.activated = true;
    expect(forced.IsAutoActivate(true), "already activated remains eligible");
    NotificationManager manager;
    Events events;
    auto& owner = manager.players[0];
    owner.records = {Notification{.severity = 3, .auto_activate = true, .id = 1},
                     Notification{.severity = 4, .locks = 1, .activated = true, .id = 2}};
    expect(owner.FindAutoActivate(3, true) == &owner.records.back(), "activated lock preempts earlier match");
    PlayerDecisions player{.player = 0};
    NotificationUpdate update{.configured_human = true, .turn_active = true, .network = true};
    manager.Update(player, update, events);
    expect(events.trace.empty(), "lock stops activation");
    owner.records.back().locks = -1;
    owner.records.push_back(Notification{.severity = UINT32_MAX, .auto_activate = true, .id = 3});
    owner.records.push_back(Notification{.auto_activate = true, .bypass_severity = true, .id = 4});
    update.play_by_cloud = true;
    manager.Update(player, update, events);
    expect(events.trace.empty(), "remote cloud player");
    update.local_player = 0;
    update.turn_active = false;
    manager.Update(player, update, events);
    expect(events.trace.empty(), "inactive player");
    update.turn_active = true;
    manager.Update(player, update, events);
    expect(events.trace == std::vector<std::string>{"activate(false) 0/1", "activate(false) 0/4"} &&
           !owner.FindAutoActivate(0, true), "signed threshold and override");
}

} // namespace

int main() {
    try {
        test_unit_counts();
        test_decisions();
        test_fill_civic_slot();
        test_queries();
        test_records();
        test_set_blocker();
        test_refresh();
        test_component_ids();
        test_auto_activate();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
