#include "GameCore/Game/Instance/ComponentEntry.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "Simulation/Diplomacy/MessageRegistry.hpp"
#include "GameCore/XP2/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Reporting/Notification/Decisions.hpp"
#include "GameCore/Reporting/Notification/DiplomacySession.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "Simulation/NotificationPools.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "Simulation/PlayerDecisions.hpp"
#include "ConstructionFixture.hpp"
#include "GameCore/Reporting/Notification.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Player/Culture/Policies.hpp"

#include <array>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

void notification_ids();

namespace {

using namespace Simulation;

void expect(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

struct Events final : NotificationEffects {
    std::vector<std::string> trace;
    std::function<void(const GameCore::Reporting::Notification::Instance&, bool)> on_activated{};
    std::function<void(const GameCore::Reporting::Notification::Instance&)> on_added{};
    const std::int32_t* observed_state = nullptr;

    void Added(std::int32_t player, const GameCore::Reporting::Notification::Instance& record) override {
        if (on_added) on_added(record);
        trace.push_back("add " + std::to_string(player) + "/" + std::to_string(record.id));
    }
    void Activated(std::int32_t player, const GameCore::Reporting::Notification::Instance& record, bool activation_flag) override {
        if (on_activated) on_activated(record, activation_flag);
        expect(record.activated, "activated before event");
        trace.push_back(std::string(activation_flag ? "activate(true) " : "activate(false) ") +
                        std::to_string(player) + "/" + std::to_string(record.id));
    }
    void Dismissed(std::int32_t player, const GameCore::Reporting::Notification::Instance& record) override {
        expect(record.dismissed, "dismissed before event");
        trace.push_back("dismiss " + std::to_string(player) + "/" + std::to_string(record.id));
    }
    void LocalBlockingChanged(std::int32_t previous, std::int32_t current) override {
        expect(observed_state && *observed_state == current, "state written before local event");
        trace.push_back("change " + std::to_string(previous) + "/" + std::to_string(current));
    }
};

void test_initialization() {
    const std::uint32_t hashes[]{0xfbd0c5d4, 0x28f649bb, 0x386ff61e, 0xba9f3062, 0x6e897878};
    for (std::uint32_t i = 0; i < 5; ++i) {
        expect(GameCore::Reporting::Notification::Instance::GetSeverityTypeFromHash(hashes[i]) == i &&
               GameCore::Reporting::Notification::Instance::GetSeverityTypeFromHash(i) == i, "severity mapping");
    }
    expect(GameCore::Reporting::Notification::Instance::GetSeverityTypeFromHash(5) == UINT32_MAX, "unknown severity");
    auto record = GameCore::Reporting::Notification::Instance::Construct(17);
    expect(record.type == 17 && record.count == -1 && record.group == 0xb6fa1284 &&
           record.GetID() == ComponentID{PlayerTypes(-1), UINT32_MAX, ComponentID::PLAYER_NOTIFICATION} &&
           record.target.GetType() == 0 && !record.location.IsValid(), "fresh construction");
    record.component_type = 39;
    record.SetID(2, 7);
    record.SetPlayerID(3);
    expect(record.GetID() == ComponentID{PlayerTypes(3), 7, ComponentID::PLAYER_NOTIFICATION_LIST}, "preserved component type");
    record.target = {PlayerTypes(4), 2, ComponentID::MAP_INSTANCE};
    record.locks = 1;
    record.dismissed = record.activated = true;
    PlayerDecisions player{.player = -1, .turn = 11, .previously_active_this_turn = true};
    record.Initialize(18, player, false, nullptr);
    expect(record.type == 18 && record.count == 1 && record.GetID() == ComponentID{PlayerTypes(3), 7, ComponentID::PLAYER_NOTIFICATION_LIST}
           && record.target == ComponentID{PlayerTypes(-1), UINT32_MAX, ComponentID::MAP_INSTANCE} && !record.IsDismissed() &&
           !record.HasBeenActivated() && !record.IsLocked() && !record.automatic, "reused instance");
    player.player = 1;
    AutoDecision def{DecisionType::ChooseTech, 2, true};
    def.expires_this_turn = def.expires_next_turn = true;
    NotificationParameters p{.location = NotificationParameters::Coordinates{3, {}},
                             .auto_activate = false, .bypass_severity = true, .group = 9,
                             .severity = 17, .check_expiry_on_add = true, .expire_delta = -1};
    record.Initialize(18, player, true, &def, p);
    expect(record.owner == 1 && record.id == 7 && record.group == 9 && record.severity == 2 &&
           !record.location.IsValid() && record.automatic && !record.auto_activate && record.bypass_severity &&
           record.check_expiry_on_add && record.expire_delta == 2, "definition and parameter precedence");
    p.location = NotificationParameters::Coordinates{3, 6};
    p.target = ComponentID{PlayerTypes(2), 4, ComponentID::DISTRICT};
    p.severity = hashes[4];
    p.auto_activate.reset();
    p.expire_delta = 9;
    p.expires_this_turn = p.expires_next_turn = true;
    p.can_user_dismiss = false;
    p.allow_duplicates = true;
    p.duplicate_key = 0;
    record.Initialize(18, player, false, nullptr, p);
    expect(record.auto_activate && record.severity == 4 && record.expire_delta == 3 &&
           record.location == PlotCoord{3, 6} && record.target == *p.target && !record.can_user_dismiss &&
           record.allow_duplicates && record.duplicate_key == 0, "converted parameters and next-turn override");
    p.location = PlotCoord{-9999, 8};
    p.expires_this_turn = p.expires_next_turn = false;
    p.expire_delta = INT32_MAX;
    record.Initialize(18, player, false, nullptr, p);
    expect(record.expire_delta == INT32_MIN && record.location.y == 8, "wrapped delta, typed location");
    p.location = 5;
    const Simulation::Map::LiveCityMap map(4, 4, false, false);
    record.Initialize(18, player, false, nullptr, p, &map);
    record.SetAddedTurn(player);
    expect(record.location == PlotCoord{1, 1} && record.added_turn == 11, "map location and turn");
    Events events;
    record.Activate(1, true, events);
    record.Dismiss(1, events);
    record.Dismiss(1, events);
    expect(record.IsDismissed() && events.trace == std::vector<std::string>{
        "activate(true) 1/7", "dismiss 1/7", "dismiss 1/7"}, "direct instance events are unconditional");
}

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
    expect(player.CommandUnitCounts() == UnitCounts{9, 6, 3, 3}, "four command counters");
    expect(player.CommandUnitCount() == 3, "movable minus excluded");
    GameCore::Reporting::Notification::Instance command;
    command.InitializeDecision(DecisionType::CommandUnits, player);
    expect(command.count == 3 && command.type == 0xfe4d413d && command.blocking == 0x0169297f &&
           !command.IsExpired(player) && !command.IsValidForPhase(player), "command initialization");
    player.tactical_commands = true;
    player.units = player.units.subspan(1);
    expect(command.IsExpired(player) && command.IsValidForPhase(player), "command count changed");
    player.human = false;
    expect(player.CommandUnitCounts() == UnitCounts{} && player.CommandUnitCount() == 0, "NPC command count is empty");
    command.InitializeDecision(DecisionType::CommandUnits, player);
    expect(command.IsExpired(player), "zero even when count matches");
    player.human = true;
    player.player = -1;
    expect(player.CommandUnitCount() == 0, "no owner");
}

void test_decisions() {
    std::array cities{CityDecision{70, false, false}, CityDecision{71, false, true}};
    PlayerDecisions player{.player = 1, .human = true, .more_to_research = true, .more_civics = true};
    GameCore::Reporting::Notification::Instance city, tech, civic;
    city.target.SetID(71);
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
    auto same = city;
    expect(same.IsDuplicate(city), "production compares the base fields");
    same.target.SetID(70);
    expect(!same.IsDuplicate(city), "different production target");
    cities[1].delayed_death = true;
    expect(city.IsExpired(player), "city dying");
    city.target.SetID(70);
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

    GameCore::Reporting::Notification::Instance base{.blocking = -5, .added_turn = 10, .expire_delta = 2};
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
    Policies::Rules rules;
    rules.governments = {{{{1, 1}, {0, 1}}}};
    rules.allows_any = {false, false, false, false, true};
    rules.policies = {{1}, {0}};
    Policies::PlayerPolicies state(rules);
    GameCore::Game::Culture game;
    GameCore::Player::Culture culture(game);
    GameCore::Game::Techs technologies;
    GameCore::Player::Techs techs(technologies);
    Policies::Context context{rules, game, culture, technologies, techs};
    const PolicyDecision decision{state, context};
    PlayerDecisions player{.player = 0};
    GameCore::Reporting::Notification::Instance record{.severity = 2, .expire_delta = 7};
    GameCore::Reporting::Notification::FillCivicSlot::Initialize(record);
    expect(record.type == static_cast<std::uint32_t>(Simulation::Civics::Report::fill_civic_slot)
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
        && player.CityCount() == 0 && GameCore::Reporting::Notification::FillCivicSlot::IsExpired(player) && !record.IsNeeded(player),
        "stock rules require a city");
    rules.policy_require_cities = false;
    expect(!rules.PolicyRequireCities() && !GameCore::Reporting::Notification::FillCivicSlot::IsExpired(player), "optional city gate");
    rules.policy_require_cities = true;
    const std::array cities{CityDecision{5, true, false}};
    player.cities = cities;
    expect(player.CityCount() == 1 && record.IsNeeded(player) && !GameCore::Reporting::Notification::FillCivicSlot::IsValidForPhase(player),
        "roster size includes delayed death and phase is separate");
    state.anarchy_end = 0;
    expect(GameCore::Reporting::Notification::FillCivicSlot::IsExpired(player), "anarchy through turn zero");
    culture.EndAnarchy(state);
    rules.policies[0].explicit_unlock = true;
    expect(GameCore::Reporting::Notification::FillCivicSlot::IsExpired(player), "cannot fill required type");
    state.UnlockPolicy(0);
    expect(!record.IsExpired(player), "explicit unlock restores availability");

    GameCore::XP2::Reporting::Notification::Manager manager;
    manager.Initialize(nullptr);
    Events events;
    const std::array automatic{AutoDecision{DecisionType::FillCivicSlot, 2, false}};
    const NotificationUpdate update{.automatic = automatic, .configured_human = true};
    manager.Update(player, update, events);
    expect(manager.GetEndTurnBlocking(player) == 0 && events.trace == std::vector<std::string>{"add 0/0"},
        "inactive strategic phase still adds notification");
    player.strategic_commands = true;
    expect(GameCore::Reporting::Notification::FillCivicSlot::IsValidForPhase(player) && manager.GetEndTurnBlocking(player) == record.blocking,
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

void test_government() {
    Policies::Rules rules;
    rules.governments = {{{}, 5}};
    Policies::PlayerPolicies state(rules);
    GameCore::Game::Culture game;
    GameCore::Player::Culture culture(game);
    GameCore::Game::Techs technologies;
    GameCore::Player::Techs techs(technologies);
    Policies::Context context{rules, game, culture, technologies, techs};
    const PolicyDecision decision{state, context};
    const std::array cities{CityDecision{6, false, false}};
    const bool changes[]{false, true};
    PlayerDecisions player{.player = 0, .turn = 2, .human = true, .policies = &decision,
                           .start_turn = 1, .has_era = true, .starting_government_changes = changes};
    GameCore::Reporting::Notification::Instance record;
    GameCore::Reporting::Notification::ConsiderGovernmentChange::Initialize(record);
    expect(record.type == 0xb6bfb191 && record.blocking == 0x57bcfe42 && !record.can_user_dismiss &&
           record.check_expiry_on_add && !player.GetStartingGovernmentNotification(), "missing start era");
    player.has_start_era = true;
    expect(player.GetStartingGovernmentNotification() && GameCore::Reporting::Notification::ConsiderGovernmentChange::IsExpired(player),
           "starting government still requires city");
    player.cities = cities;
    expect(!record.IsNeeded(player), "must complete a civic even for starting change");
    culture.completed_this_turn = true;
    expect(record.IsNeeded(player) && !GameCore::Reporting::Notification::ConsiderGovernmentChange::IsValidForPhase(player),
           "early change with no unlock");
    ++player.turn;
    expect(!player.GetStartingGovernmentNotification() && !record.IsNeeded(player), "past second turn");
    culture.completed_civic = 5;
    player.strategic_commands = true;
    expect(record.IsNeeded(player) && GameCore::Reporting::Notification::ConsiderGovernmentChange::IsValidForPhase(player),
           "unlock in strategic phase");
    using GameCore::Utilities::MakeHash;
    const AutoDecision stock[]{{DecisionType::ChooseTech, MakeHash("HIGH"), false},
                               {DecisionType::CommandUnits, MakeHash("LOW"), false},
                               {DecisionType::CityRangeAttack, MakeHash("LOW"), false},
                               {DecisionType::ConsiderGovernmentChange, MakeHash("MID"), false},
                               {DecisionType::FillCivicSlot, MakeHash("MID"), false},
                               {DecisionType::ChooseCivic, MakeHash("HIGH"), false}};
    const UnitDecision units[]{{.can_move = true, .ready_to_move = true}};
    player.units = units;
    player.more_civics = player.more_to_research = player.tactical_commands = true;
    GameCore::XP2::Reporting::Notification::Manager manager;
    manager.Initialize(nullptr);
    Events events;
    const NotificationUpdate update{.automatic = stock, .configured_human = true};
    manager.Update(player, update, events);
    auto& owner = manager.players[0];
    expect(owner.records.size() == 4 && owner.Find(0)->type == 0x592df4c8 &&
           owner.Find(1)->type == 0xfe4d413d && owner.Find(2)->type == 0xb6bfb191 &&
           owner.Find(3)->type == 0xe1d3d3ac && owner.Find(2)->severity > owner.Find(1)->severity &&
           manager.GetEndTurnBlocking(player) == owner.Find(0)->blocking, "stock order and high tie");
    player.more_civics = player.more_to_research = false;
    manager.Update(player, update, events);
    expect(manager.GetEndTurnBlocking(player) == record.blocking, "government overtakes unit orders");
    culture.government_change_considered = true;
    manager.Update(player, update, events);
    expect(owner.records.size() == 1 && manager.GetEndTurnBlocking(player) == 0x0169297f,
           "only unit orders remain");
    expect(record.IsExpired(player), "considered change");
    player.turn = INT32_MIN;
    player.start_turn = INT32_MAX;
    expect(player.GetStartingGovernmentNotification(), "elapsed turn wraps");
    player.human = false;
    expect(!player.GetStartingGovernmentNotification(), "requires human");
}

void test_queries() {
    GameCore::XP2::Reporting::Notification::Manager manager;
    manager.Initialize(nullptr);
    PlayerDecisions player{.player = 63, .human = true, .more_to_research = true};
    auto& owner = manager.players[63];
    expect(manager.GetEndTurnBlocking(player) == 0 && !owner.Find(0), "empty owner");
    const std::array cities{CityDecision{4, false, true}};
    player.cities = cities;
    GameCore::Reporting::Notification::Instance tech{.severity = UINT32_MAX};
    expect(tech.GetSeverity() == UINT32_MAX && GameCore::Reporting::Notification::Instance{}.GetSeverity() == 0, "raw severity");
    tech.InitializeDecision(DecisionType::ChooseTech, player);
    owner.records = {tech, GameCore::Reporting::Notification::Instance{.type = 3, .severity = 3, .blocking = 1, .id = 4},
                     GameCore::Reporting::Notification::Instance{.type = 3, .severity = 3, .blocking = 2, .id = 5},
                     GameCore::Reporting::Notification::Instance{.severity = 5, .blocking = 1, .dismissed = true, .id = 6},
                     GameCore::Reporting::Notification::Instance{.severity = 6, .blocking = 0, .id = 7}};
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
    GameCore::Reporting::Notification::PlayerNotifications owner;
    Events events;
    PlayerDecisions player{.player = 1, .turn = 4};
    GameCore::Reporting::Notification::Instance candidate{.type = 8, .duplicate_key = 3};
    owner.Initialize(1);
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
    candidate.target.SetOwner(GameCore::PlayerTypes(2));
    expect(!candidate.IsDuplicate(first), "target equality");
    candidate.target.SetOwner(GameCore::PlayerTypes(-1));
    candidate.location.x = 3;
    expect(!candidate.IsDuplicate(first), "location equality");
    candidate.location = PlotCoord::Default();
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
    GameCore::Reporting::Notification::Manager::SetEndTurnBlockingState(state, 42, true, events);
    GameCore::Reporting::Notification::Manager::SetEndTurnBlockingState(state, 17, false, events);
    GameCore::Reporting::Notification::Manager::SetEndTurnBlockingState(state, -1, true, events);
    expect(state == -1 && events.trace == std::vector<std::string>{"change 17/-1"},
           "only changed local values send the previous and new state");
}

void test_refresh() {
    GameCore::XP2::Reporting::Notification::Manager manager;
    manager.Initialize(nullptr);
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
    owner.records.push_back(GameCore::Reporting::Notification::Instance{.blocking = 33, .added_turn = 9, .expire_delta = 1,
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

void test_component_fields() {
    notification_ids();
    ComponentID key;
    expect(key.IsInvalid() && !key.IsValid() && key.GetType() == ComponentID::UNDEFINED, "empty component");
    key.SetOwner(PlayerTypes(0x18001));
    expect(key.GetOwner() == PlayerTypes(-32767) && key.GetPlayer() == PlayerTypes(-32767) &&
           !key.IsValid() && !key.IsInvalid(), "signed owner with missing ID");
    key.SetID(0x81234567);
    key.SetType(ComponentID::Type(0x1abcd));
    expect(key.IsValid() && !key.IsInvalid() && key.GetID() == 0x81234567 &&
           key.GetBits() == 0x81234567abcd8001ULL, "independent ID and type stores");
    key.SetPlayer(PlayerTypes(0xffff));
    expect(key.GetOwner() == PlayerTypes(-1) && !key.IsInvalid() && !key.IsValid() &&
           key.GetBits() == 0x81234567abcdffffULL, "player alias with missing owner");
    key.Set(PlayerTypes(0x10002), 0);
    expect(key.GetBits() == 0x00000000abcd0002ULL && key.IsValid(),
           "two-field write preserves type");
    key.Set(PlayerTypes(0x20003), 0xfee1dead, ComponentID::Type(0x10026));
    expect(key.GetBits() == 0xfee1dead00260003ULL, "three-field write replaces type");
    key.Reset();
    expect(key.GetType() == ComponentID::PLAYER_NOTIFICATION && key.GetBits() == 0xffffffff0026ffffULL && key.IsInvalid(),
           "reset clears owner and ID only");
}

void test_component_ids() {
    GameCore::XP2::Reporting::Notification::Manager manager;
    manager.Initialize(nullptr);
    Events events;
    auto& owner = manager.players[1];
    owner.records = {GameCore::Reporting::Notification::Instance{.type = 5, .can_user_dismiss = false, .id = 2},
                     GameCore::Reporting::Notification::Instance{.type = 6, .id = 2}, GameCore::Reporting::Notification::Instance{.type = 7, .id = 3}};
    const auto saved = owner;
    for (const auto& invalid : {ComponentID{PlayerTypes(-1), 2, ComponentID::PLAYER_NOTIFICATION}, ComponentID{PlayerTypes(1), 2, ComponentID::PLAYER_NOTIFICATION_LIST},
                               ComponentID{PlayerTypes(1), UINT32_MAX, ComponentID::PLAYER_NOTIFICATION}, ComponentID{PlayerTypes(0), 2, ComponentID::PLAYER_NOTIFICATION}}) {
        expect(!manager.Find(invalid) && !manager.Activate(invalid, events) &&
               !manager.Dismiss(invalid, events), "component checks before lookup");
    }
    expect(saved == owner && events.trace.empty(), "rejected requests leave owner unchanged");
    const ComponentID target{PlayerTypes(1), 2, ComponentID::PLAYER_NOTIFICATION};
    expect(manager.Find(GameCore::Player::ComponentID{target.GetBits()}) == &owner.records.front() && !owner.CanUserDismiss(2) &&
           owner.CanUserDismiss(3) && !owner.CanUserDismiss(4), "first matching record");
    expect(manager.Activate(target, events) && manager.Dismiss(target, events) &&
           manager.Find(target)->dismissed && !owner.FindType(6)->dismissed &&
           events.trace == std::vector<std::string>{"activate(false) 1/2", "dismiss 1/2"},
           "manager activation flag false and dismissal independent of user predicate");
}

void test_pools() {
    GameCore::Reporting::Notification::PoolType pool;
    const auto verify = [&](void (*release)(GameCore::Reporting::Notification::PoolType&)) {
        pool.available.resize(2);
        release(pool);
        expect(pool.available.empty(), "release pooled notifications");
        release(pool);
    };
    verify(GameCore::Reporting::Notification::Instance::UnregisterDefault);
    verify(NotificationPools::ChooseArtifactPlayer::Unregister);
    verify(NotificationPools::ChooseBelief::Unregister);
    verify(NotificationPools::ChooseCivic::Unregister);
    verify(NotificationPools::ChooseDragnetPriority::Unregister);
    verify(NotificationPools::ChooseEscapeRoute::Unregister);
    verify(NotificationPools::ChooseCityProduction::Unregister);
    verify(NotificationPools::ChoosePantheon::Unregister);
    verify(NotificationPools::ChooseReligion::Unregister);
    verify(NotificationPools::ChooseTech::Unregister);
    verify(NotificationPools::ClaimGreatPerson::Unregister);
    verify(NotificationPools::ConsiderGovernmentChange::Unregister);
    verify(NotificationPools::ConsiderRazeCity::Unregister);
    verify(NotificationPools::CommandUnits::Unregister);
    verify(NotificationPools::CityRangeAttack::Unregister);
    verify(NotificationPools::FillCivicSlot::Unregister);
    verify(NotificationPools::GiveInfluenceToken::Unregister);
    verify(NotificationPools::PromoteUnit::Unregister);
    verify(NotificationPools::DiplomacySession::Unregister);
    verify(NotificationPools::PlayerDefeated::Unregister);
    verify(NotificationPools::ReciprocalPlayer::Unregister);
    verify(NotificationPools::BoostCivic::Unregister);
    verify(NotificationPools::BoostTech::Unregister);
    verify(NotificationPools::CivicDiscovered::Unregister);
    verify(NotificationPools::TechDiscovered::Unregister);
    verify(NotificationPools::PrideMomentRecorded::Unregister);
    verify(NotificationPools::GovernorAppointment::Unregister);
    verify(NotificationPools::GovernorOpportunity::Unregister);
    verify(NotificationPools::GovernorPromotionNotification::Unregister);
    verify(NotificationPools::GovernorIdleNotification::Unregister);
    verify(NotificationPools::ConsiderDisloyalCity::Unregister);
    verify(NotificationPools::AcknowledgeEmergency::Unregister);
    verify(NotificationPools::EmergencyHappenings::Unregister);
    verify(NotificationPools::DedicationQuest::Unregister);
    verify(GameCore::Reporting::Notification::ForeignCityBecameFreeCity::Unregister);
    verify(NotificationPools::ConsiderCongress::Unregister);
    verify(NotificationPools::CongressInSession::Unregister);
    verify(NotificationPools::CongressResults::Unregister);
    pool.available.resize(1);
    pool.Clear();
    expect(pool.available.empty(), "clear pool");
    GameCore::XP2::Reporting::Notification::Manager manager;
    manager.Initialize(nullptr);
    manager.base_pool->available.resize(1);
    using Base = GameCore::Reporting::Notification::Manager;
    manager.Base::UnregisterNotifications();
    expect(manager.base_pool->available.empty(), "base pool");
    for (auto& [kind, owned] : manager.pools) owned->available.resize(1);
    manager.UnregisterNotifications();
    for (auto& [kind, owned] : manager.pools) expect(owned->available.empty(), "XP2 shutdown");
}

void test_manager_order() {
    using Base = GameCore::XP2::Reporting::Notification::Manager;
    struct Probe final : Base {
        std::string order;
        GameCore::Reporting::Notification::PlayerNotifications CreatePlayerNotification() override {
            expect(parent && !base_pool && players.size() == order.size(), "parent before allocation");
            if (!players.empty()) expect(players.back().owner == 0, "allocate all owners before initialization");
            order += 'C';
            return Base::CreatePlayerNotification();
        }
        void RegisterNotifications() override {
            expect(players.size() == 64 && players.back().owner == 63, "initialize owners before registration");
            order += 'R';
            Base::RegisterNotifications();
        }
        void RegisterParameters() override {
            expect(base_pool && creators.contains(DecisionType::ChooseTech), "stock registration before aliases");
            order += 'P';
            Base::RegisterParameters();
        }
        void UnregisterNotifications() override {
            expect(!IsInitialized() && players.empty() && base_pool, "release owners before pools");
            order += 'U';
            Base::UnregisterNotifications();
        }
    };
    Components::Context context;
    Components::Game game(context, {});
    Probe probe;
    GameCore::Game::Component::IInstance& component = probe;
    component.Initialize(&game);
    component.Uninitialize();
    expect(probe.order == std::string(64, 'C') + "RPU" && probe.parent == &game &&
           !probe.base_pool && probe.pools.empty() && probe.creators.empty(), "notification lifecycle order");
}

void test_forwarding() {
    test_pools();
    Components::Context context;
    Components::Game game(context, {});
    expect(!GameCore::Reporting::Notification::Manager::Get(game) && !GameCore::Reporting::Notification::Manager::Edit(game), "unbound notifications");
    GameCore::Reporting::Notification::Manager::RegisterComponent(game, "Notifications", [] { return GameCore::Reporting::Notification::Manager::CreateComponent().release(); });
    expect(game.notifications_index == 0 && game.notifications_hash == GameCore::Utilities::MakeHash("Notifications"),
           "registry index and hash");
    game.AddComponent(game.m_kComponentRegistry.front().m_kCreator(), "Notifications");
    auto* manager = GameCore::Reporting::Notification::Manager::Edit(game);
    expect(manager && GameCore::Reporting::Notification::Manager::Get(game) == manager, "manager slot");
    expect(!manager->IsInitialized() && !manager->parent && !manager->base_pool, "factory defers initialization");
    manager->Initialize(&game);
    manager->Reset();
    expect(manager->parent == &game && manager->base_pool && manager->creators.empty(), "base registration");
    GameCore::Reporting::Notification::Instance original;
    original.type = 0x12345678;
    original.SetID(2, 100);
    original.added_turn = 8;
    original.expire_delta = 10;
    original.location = {2, 3};
    original.target = {PlayerTypes(1), 5, ComponentID::GAME};
    original.integers.emplace(6, 9);
    original.group = 55;
    original.count = 7;
    original.locks = 2;
    original.message = "text";
    original.summary = "summary";
    original.severity = 3;
    original.auto_activate = original.activated = original.automatic = true;
    original.blocks_turn_advancement = original.expired = true;
    expect(&original.GetParameters() == &original.integers && &original.GetLocation() == &original.location &&
           original.GetPlayerID() == 2 && original.GetAddedTurn() == 8 && original.GetCount() == 7, "views");
    Test::ConstructionFixture fixture;
    fixture.game.turn_state(2).valid = true;
    expect(original.GetPlayer(fixture.game) == &fixture.game.players[2], "owner slot");
    GameCore::Reporting::Notification::Instance copy;
    expect(&copy.Assign(original) == &copy && copy.GetID() == original.GetID() &&
           copy.expired && copy.blocks_turn_advancement && copy.auto_activate && copy.activated &&
           copy.severity == 3 && copy.summary == "summary" && copy.expire_delta == 10 &&
           !copy.automatic && !copy.locks && copy.count == 1 && copy.integers.empty(), "partial field copy");
    Events events;
    PlayerDecisions player{.player = 4, .turn = 12};
    const AutoDecision def{static_cast<DecisionType>(original.type), 0, false};
    NotificationUpdate update{};
    auto send = [&] { return manager->Send(original, {&def, 1}, player, update, events); };
    expect(send().IsInvalid(), "nonhuman recipient");
    update.configured_human = true;
    expect(manager->Send(original, std::span<const AutoDecision>{}, player, update, events).IsInvalid(), "missing definition");
    update.game_uninitializing = true;
    expect(send().IsInvalid(), "teardown");
    update.game_uninitializing = false;
    const auto id = send();
    const auto& recipient = manager->GetPlayerNotifications(4);
    expect(id == ComponentID{PlayerTypes(4), 0, ComponentID::PLAYER_NOTIFICATION} && &recipient.GetList() == &recipient.records &&
           recipient.GetList().size() == 1 && original.GetPlayerID() == 2, "forward to new owner");
    const auto& stored = recipient.GetList().front();
    expect(stored.pool == manager->base_pool && stored.target == original.target && stored.added_turn == 8 &&
           stored.message == "text" && stored.group == def.group && stored.location == original.location &&
           stored.integers.empty() && stored.count == 1 && stored.locks == 0, "recipient retains local fields");
    expect(send().IsInvalid() && recipient.GetList().size() == 1, "duplicate forwarding");
    manager->Uninitialize();
    expect(send().IsInvalid(), "inactive manager");
}

void test_manager() {
    test_forwarding();
    GameCore::XP2::Reporting::Notification::Manager manager;
    manager.Initialize(nullptr);
    Events events;
    const PlayerDecisions player{.player = 5, .turn = 8};
    const AutoDecision def{DecisionType::ChooseTech, 2, true};
    NotificationUpdate update{.configured_human = true, .turn_active = true, .play_by_cloud = true,
                              .local_player = 5};
    expect(manager.IsInitialized() && manager.AcceptsNotifications(update), "default registration");
    for (int i = 0; i < 64; ++i)
        expect(manager.GetPlayerNotifications(i).owner == i &&
               !manager.EditPlayerNotifications(i).next_id, "initialized owner and counter");
    auto& first_owner = manager.EditPlayerNotifications(5);
    first_owner.Add(GameCore::Reporting::Notification::Instance{}, player, events);
    first_owner.Initialize(7);
    expect(!first_owner.next_id && first_owner.records.size() == 1, "owner initialization leaves records");
    expect(first_owner.Add({}, player, events) == ComponentID{PlayerTypes(7), 0, ComponentID::PLAYER_NOTIFICATION}, "collection owns the ID");
    first_owner.Uninitialize();
    expect(first_owner.records.empty() && first_owner.owner == 7 && first_owner.next_id == 1, "release without resetting ID");
    manager.Uninitialize();
    expect(!manager.IsInitialized() && !manager.AcceptsNotifications(update) &&
           !manager.Create(def, player, update), "uninitialized guards");
    manager.Initialize(nullptr);
    auto& owner = manager.EditPlayerNotifications(5);
    expect(owner.owner == 5 && !owner.next_id && !manager.parent, "fresh owner array without game");
    update.game_uninitializing = true;
    expect(!manager.AcceptsNotifications(update) && !manager.Create(def, player, update), "game teardown");
    update.game_uninitializing = false;
    update.configured_human = false;
    expect(!manager.AcceptsNotifications(update) && manager.Create(def, player, update)->blocking,
           "creation alone does not require configured human");
    update.configured_human = true;
    const NotificationRequest request{.automatic = false, .parameters = {
        .target = ComponentID{PlayerTypes(5), 6, ComponentID::CITY}, .auto_activate = false, .expire_delta = 7}};
    const auto manual = manager.Create(def, player, update, request);
    expect(!manual->automatic && manual->auto_activate && manual->target.IsInvalid() &&
           !manual->expire_delta && manual->blocking == std::bit_cast<int>(0xeef11bf9u),
           "ChooseTech passes null parameters and retains definition activation and class blocker");
    manager.creators[def.kind] = [](const auto&, const auto&, const auto&) -> std::optional<GameCore::Reporting::Notification::Instance> { return {}; };
    auto generic = GameCore::Reporting::Notification::Instance::Create(manager.base_pool, def, player, true, request);
    expect(generic.expire_delta == 7 && !generic.automatic && !generic.auto_activate,
           "manual base keeps the supplied deadline");
    auto fallback = manager.Create(def, player, update);
    expect(fallback && fallback->base_only && !fallback->blocking && !fallback->IsExpired(player) &&
           fallback->IsValidForPhase(player), "null subclass goes through base");
    manager.creators.erase(def.kind);
    expect(manager.Create(def, player, update)->base_only, "missing registration falls back");
    events.trace.clear();
    expect(!manager.Send({}, true, player, update, events).IsValid() &&
           !manager.Send(std::move(fallback), false, player, update, events).IsValid() &&
           manager.base_pool->available.size() == 1, "send rejects missing record and missing definition");
    auto automatic = std::array{def, def, def};
    automatic[0].auto_notify = false;
    update.automatic = automatic;
    int attempts = 0;
    update.create = [&](const AutoDecision& d, const PlayerDecisions& p) -> std::optional<GameCore::Reporting::Notification::Instance> {
        if (++attempts == 1) return {};
        return manager.Create(d, p, update);
    };
    manager.SendAutoNotify(player, update, events);
    expect(attempts == 2 && owner.next_id == 1 && owner.Find(0)->automatic, "skip unflagged and null");
    update.create = {};
    manager.Update(player, update, events);
    expect(events.trace == std::vector<std::string>{"add 5/0"} && owner.records.size() == 1 &&
           manager.base_pool->available.size() == 1, "cloud without attached game skips activation");
    manager.ProcessAutoActivate(5, update, events);
    expect(owner.Find(0)->activated && events.trace.back() == "activate(false) 5/0", "direct activation");
    GameCore::Reporting::Notification::Instance base{.type = 6, .added_turn = 4, .expire_delta = 1};
    expect(manager.Send(base, true, player, update, events) == ComponentID{PlayerTypes(5), 1, ComponentID::PLAYER_NOTIFICATION} &&
           !manager.Send(base, true, player, update, events).IsValid(), "manual send and duplicate");
    owner.records.push_back({.type = static_cast<std::uint32_t>(DecisionType::FillCivicSlot),
                             .dismissed = true, .id = 88});
    owner.records.push_back({.added_turn = 8, .expire_delta = 1, .id = 89});
    events.trace.clear();
    owner.DismissExpired(player, events);
    manager.DismissExpired(player, events);
    expect(events.trace == std::vector<std::string>{"dismiss 5/1"} && owner.records.size() == 4 &&
           !owner.Find(89)->dismissed, "dismissal skips already dismissed before expiry check");
    manager.Cleanup(5);
    expect(owner.records.size() == 2 && !owner.Find(88) && !owner.Find(1), "cleanup dispatch");
    owner.Find(89)->added_turn = 7;
    update.game_uninitializing = true;
    manager.Update(player, update, events);
    expect(!owner.Find(89) && events.trace.back() == "dismiss 5/89", "teardown still performs upkeep");
}

void test_pool() {
    auto pool = std::make_shared<GameCore::Reporting::Notification::PoolType>();
    const AutoDecision def{DecisionType::CommandUnits, 1, false};
    const PlayerDecisions player{.player = 1};
    auto a = GameCore::Reporting::Notification::Instance::Create(pool, def, player, false);
    auto b = GameCore::Reporting::Notification::Instance::Create(pool, def, player, false);
    a.id = 2;
    b.id = 3;
    b.target.SetType(GameCore::Player::ComponentID::MAP_INSTANCE);
    a.Release();
    b.Release();
    expect(pool->available.size() == 2 && !pool->available.back().pool && !a.pool && !b.pool,
           "pool clears backlinks");
    auto recycled = GameCore::Reporting::Notification::Instance::Create(pool, def, player, false);
    expect(recycled.id == 3 && recycled.target.GetType() == 16 && recycled.count == 0 &&
           recycled.pool == pool && pool->available.front().id == 2, "last in first out and overrides");
    GameCore::Reporting::Notification::PlayerNotifications owner;
    owner.records.push_back(std::move(recycled));
    owner.Uninitialize();
    expect(pool->available.size() == 2 && owner.records.empty(), "uninitialization releases live records");
}

void test_supersession() {
    using D = GameCore::Reporting::Notification::DiplomacySession;
    expect(D::IsStatementTypeInGroup(0x07ad627c, 0x054a5044) &&
           D::IsStatementTypeInGroup(0x07ad627c, 0x01be2108) &&
           D::IsStatementTypeInGroup(0x134ca13e, 0x2a94d35d) &&
           D::IsStatementTypeInGroup(0x9ba93cc2, 0x80f49d23) &&
           D::IsStatementTypeInGroup(0x7e1dc89c, 0x8aafc584) &&
           !D::IsStatementTypeInGroup(0x07ad627c, 0), "statement groups");
    GameCore::XP2::Reporting::Notification::Manager manager;
    manager.Initialize(nullptr);
    Events events;
    GameCore::Diplomacy::Manager game;
    Messages::Manager queue;
    Deals::Context deals;
    auto& owner = manager.players[0];
    auto& recipient = game.players[0];
    recipient.notifications = &owner;
    game.players[1].notifications = &manager.players[1];
    game.notification_effects = &events;
    PlayerDecisions player{.player = 0, .turn = 8};
    std::optional<std::int32_t> war;
    const auto changed = [&](int, int) { return war; };
    auto& fields = recipient.notice_statements[0];
    fields = {{0x9c594aff, 1}, {0x18383f56, 0}, {0xbaef29be, 0x07ad627cu}};
    auto& first = recipient.notices[0];
    D old{game, first, fields, queue, deals, changed};
    auto& incoming = recipient.notice_statements[1];
    auto& second = recipient.notices[1];
    D next{game, second, incoming, queue, deals, changed};
    expect(next.GetStatementType() == UINT32_MAX, "missing statement type");
    incoming = fields;
    auto created = manager.Create({DecisionType::DiplomacySession, 0, false}, player, {},
                                  {.automatic = false, .diplomacy = &old});
    expect(created && created->diplomacy == &old && !created->base_only &&
           created->pool == manager.pools.at(DecisionType::DiplomacySession), "registered statement creator");
    auto a = std::move(*created);
    a.added_turn = 8;
    GameCore::Reporting::Notification::Instance b{.added_turn = 8, .owner = 0};
    next.Initialize(b);
    expect(a.target == ComponentID{PlayerTypes(1), 0, ComponentID::PLAYER} && !a.IsDuplicate(b) && !a.can_user_dismiss &&
           !a.IsValidForPhase(player) && old.IsNeeded() && !old.IsExpired(a), "session initialization");
    player.strategic_commands = true;
    expect(a.IsValidForPhase(player), "session strategic phase");
    old.ExpireIfSupersededBy(a, b);
    expect(!first.expired, "protected group survives same turn");
    b.added_turn = 9;
    incoming.front().second = 2;
    a.ExpireIfSupersededBy(b);
    expect(!first.expired, "different sender retained");
    incoming.front().second = 1;
    owner.Add(a, player, events);
    events.on_added = [&](const GameCore::Reporting::Notification::Instance& r) {
        expect(r.id == 1 && owner.Find(1) == &r && !first.expired, "report before supersession");
    };
    owner.Add(b, player, events);
    events.on_added = {};
    expect(first.expired && !second.expired && !owner.Find(0)->dismissed, "later protected notice wins");
    manager.DismissExpired(player, events);
    expect(events.trace.back() == "dismiss 0/0", "deferred dismissal");
    first.expired = false;
    incoming.back().second = 0xd69a0de2u;
    owner.Find(1)->added_turn = 7;
    owner.ExpireAllSupersededBy(*owner.Find(1));
    expect(first.expired && !second.expired, "dismissed receiver visited, same object skipped");
    war = 7;
    expect(next.IsExpired(*owner.Find(1)), "war invalidates same-turn unprotected statement");
    war = 8;
    first.expired = false;
    expect(!old.IsExpired(a), "protected at war change");
    war = 9;
    expect(old.IsExpired(a), "war postdates notice");
    war.reset();
    game.players[1].alive = false;
    expect(!old.IsExpired(a) && next.IsExpired(b), "sender death exception");
    recipient.alive = false;
    expect(old.IsExpired(a), "both dead");
    recipient.alive = game.players[1].alive = recipient.active = true;
    expect(manager.Activate({PlayerTypes(0), 1, ComponentID::PLAYER_NOTIFICATION}, events) && second.expired && !owner.Find(1)->activated &&
           queue.HasPendingMessages(), "session activation restores via queue");
    owner.Find(1)->auto_activate = true;
    bool stalled = false;
    try {
        manager.ProcessAutoActivate(0, {.configured_human = true, .turn_active = true}, events);
    } catch (const std::logic_error&) {
        stalled = true;
    }
    expect(stalled, "unsupported non-progressing activation loop is explicit");
    GameCore::Reporting::Notification::Instance base;
    base.OnAdd();
    base.ExpireIfSupersededBy(b);
    expect(base == GameCore::Reporting::Notification::Instance{}, "base hooks have no effects");
}

void test_deal_notice() {
    GameCore::Diplomacy::Manager game;
    Messages::Manager queue;
    Deals::Context deals;
    GameCore::XP2::Reporting::Notification::Manager manager;
    manager.Initialize(nullptr);
    Events events;
    game.notification_effects = &events;
    for (int i : {0, 1}) game.players[i].notifications = &manager.players[i];
    auto& recipient = game.players[0];
    auto& fields = recipient.notice_statements[4];
    auto& info = recipient.notices[4];
    info = {1, DealMessages::make_deal, 5};
    GameCore::Reporting::Notification::DiplomacySession binding{game, info, fields, queue, deals, [](int, int) { return std::nullopt; }};
    GameCore::Diplomacy::Statement::MakeDeal statement{1, 0, DealMessages::make_deal};
    statement.DealToVariants(fields);
    GameCore::Reporting::Notification::Instance record{.id = 4, .owner = 0};
    binding.Initialize(record);
    expect(!binding.IsNeeded() && !GameCore::Reporting::Notification::DiplomacySession::HasDealItems(statement), "empty offer");
    GameCore::Diplomacy::Deal::Instance offer{deals, 1, 0};
    DealMessages::SetDeal(statement, offer);
    statement.DealToVariants(fields);
    expect(binding.IsNeeded() && GameCore::Reporting::Notification::DiplomacySession::HasDealItems(statement), "serialized offer");
    bool locked = false;
    deals.reject = [&](Deals::Reason) { locked = record.IsLocked(); };
    expect(binding.IsExpired(record) && locked && !record.IsLocked(), "invalid offer under temporary lock");
    manager.players[0].records.push_back(record);
    manager.players[1].records.push_back({.type = 0xe661da67, .id = 4});
    game.players[1].notices[4] = {0, DealMessages::make_deal, 5};
    binding.RemoveOlderPendingNotificationsForAction(0x00eb1858, 1, 0, record.GetID());
    expect(!manager.players[0].Find(4)->dismissed && manager.players[1].Find(4)->dismissed,
           "exclusion belongs to only one owner");
    game.pending_deals = {{1, 0}, {0, 1}};
    binding.OnNotificationAdded(nullptr);
    expect(game.pending_deals.size() == 2, "null notification");
    binding.OnNotificationAdded(&record);
    expect(game.pending_deals.size() == 1 && game.pending_deals.front().first == 0,
           "removed directed pending deal");
    game.pending_deals.push_back({1, 0});
    statement.type = DealMessages::make_demand;
    statement.DealToVariants(fields);
    expect(!binding.IsExpired(record), "demands do not run offer validity");
    record.OnAdd();
    expect(game.pending_deals.size() == 1, "session add dispatch");
}

void test_auto_activate() {
    GameCore::Reporting::Notification::Instance lock;
    expect(!lock.IsLocked() && lock.ReleaseLock() == 0 && lock.GetLock() == 1 &&
           lock.IsLocked() && lock.GetLock() == 2 && lock.ReleaseLock() == 1, "nested locks");
    lock.locks = INT32_MAX;
    expect(lock.GetLock() == INT32_MIN && !lock.IsLocked() && lock.ReleaseLock() == 0,
           "signed lock rollover and clamp");
    GameCore::Reporting::Notification::Instance forced{.force_offline_activation = true};
    expect(forced.IsAutoActivate(false) && !forced.IsAutoActivate(true), "offline definition override");
    expect(!forced.HasBeenActivated(), "definition does not mark activation");
    forced.activated = true;
    expect(forced.HasBeenActivated() && forced.IsAutoActivate(true), "already activated remains eligible");
    GameCore::XP2::Reporting::Notification::Manager rescan;
    rescan.Initialize(nullptr);
    Events changed;
    auto& records = rescan.players[1].records;
    records = {{.dismissed = true, .auto_activate = true, .id = 6}, {.auto_activate = true, .id = 7}};
    changed.on_activated = [&](const GameCore::Reporting::Notification::Instance&, bool) { records.back().GetLock(); };
    rescan.ProcessAutoActivate(1, {.configured_human = true, .turn_active = true}, changed);
    expect(records.front().HasBeenActivated() && !records.back().HasBeenActivated() &&
           records.back().IsLocked(), "dismissed candidate activated and synchronous lock seen on rescan");
    GameCore::XP2::Reporting::Notification::Manager manager;
    Components::Context context;
    Components::Game game(context, {});
    manager.Initialize(&game);
    Events events;
    auto& owner = manager.players[0];
    owner.records = {GameCore::Reporting::Notification::Instance{.severity = 3, .auto_activate = true, .id = 1},
                     GameCore::Reporting::Notification::Instance{.severity = 4, .locks = 1, .activated = true, .id = 2}};
    GameCore::Reporting::Notification::Instance* entries[]{nullptr, &owner.records.front(), nullptr, &owner.records.back()};
    expect(GameCore::Reporting::Notification::PlayerNotifications::FindAutoActivate(entries, 3, true) == entries[3],
           "nulls skipped before and after the first candidate");
    expect(owner.FindAutoActivate(3, true) == &owner.records.back(), "activated lock preempts earlier match");
    PlayerDecisions player{.player = 0};
    NotificationUpdate update{.configured_human = true, .turn_active = true, .network = true};
    manager.Update(player, update, events);
    expect(events.trace.empty(), "lock stops activation");
    owner.records.back().locks = -1;
    owner.records.push_back(GameCore::Reporting::Notification::Instance{.severity = UINT32_MAX, .auto_activate = true, .id = 3});
    owner.records.push_back(GameCore::Reporting::Notification::Instance{.auto_activate = true, .bypass_severity = true, .id = 4});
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

void test_restore_visual_state_player() {
    GameCore::XP2::Reporting::Notification::Manager manager;
    manager.Initialize(nullptr);
    GameCore::Configuration::Game::Instance config;
    Events events;
    int visual_calls = 0;
    const auto restore_visual = [&](GameCore::Reporting::Notification::PlayerNotifications&) { ++visual_calls; };

    auto& owner = manager.EditPlayerNotifications(0);
    GameCore::Reporting::Notification::Instance notice;
    notice.id = 0;
    notice.type = 9001;
    notice.auto_activate = true;
    notice.activated = false;
    owner.records.push_back(notice);

    NotificationUpdate update{.configured_human = true, .turn_active = true, .local_player = 0};
    manager.RestoreVisualState(-1, config, update, events, restore_visual);
    expect(visual_calls == 0 && events.trace.empty(), "invalid player skipped in RestoreVisualState");

    manager.RestoreVisualState(0, config, update, events, restore_visual);
    expect(visual_calls == 1 && events.trace.empty(), "non-PlayByCloud skips ProcessAutoActivate");

    config.game_mode = 0x10ff95a6u;
    manager.RestoreVisualState(0, config, update, events, restore_visual);
    expect(visual_calls == 2 && events.trace.empty(), "PlayByCloud without parent skips ProcessAutoActivate");

    GameCore::Game::Instance dummy_game;
    manager.parent = &dummy_game;
    update.local_player = 1;
    manager.RestoreVisualState(0, config, update, events, restore_visual);
    expect(visual_calls == 3 && events.trace.empty(), "PlayByCloud non-local player skips ProcessAutoActivate");

    update.local_player = 0;
    manager.RestoreVisualState(0, config, update, events, restore_visual);
    expect(visual_calls == 4 && events.trace == std::vector<std::string>{"activate(false) 0/0"},
           "local PlayByCloud player triggers ProcessAutoActivate");
}

void captured() {
    GameCore::XP2::Reporting::Notification::Manager manager;
    manager.Initialize(nullptr);
    std::int32_t player, threshold;
    bool network;
    std::uint32_t next;
    if (!(std::cin >> player >> next >> network >> threshold)) throw std::runtime_error("missing gates");
    auto& owner = manager.EditPlayerNotifications(player);
    owner.next_id = next;
    std::map<std::string, std::shared_ptr<GameCore::Reporting::Notification::PoolType>> pools;
    std::uint64_t bits;
    while (std::cin >> bits) {
        auto& n = owner.records.emplace_back();
        n.SetID(static_cast<std::int16_t>(bits), bits >> 32);
        n.component_type = static_cast<std::int16_t>(bits >> 16);
        std::string pool;
        if (!(std::cin >> n.type >> n.severity >> n.blocking >> n.locks >> n.dismissed >>
              n.auto_activate >> n.activated >> n.force_offline_activation >> n.bypass_severity >> pool))
            throw std::runtime_error("incomplete capture");
        if (!pools[pool]) pools[pool] = std::make_shared<GameCore::Reporting::Notification::PoolType>();
        n.pool = pools.at(pool);
    }
    const auto write = [](const GameCore::Reporting::Notification::Instance& n) {
        std::cout << n.GetID().GetBits() << ' ' << n.type << ' ' << n.GetSeverity() << ' '
                  << n.blocking << ' ' << n.locks << ' ' << n.IsDismissed() << ' ' << n.auto_activate
                  << ' ' << n.HasBeenActivated();
    };
    const auto initial = owner;
    Events events;
    events.on_activated = [](const GameCore::Reporting::Notification::Instance& record, bool flag) {
        std::cout << "activate " << record.GetID().GetBits() << ' ' << flag << '\n';
    };
    for (;;) {
        for (const auto& n : owner.records) {
            std::cout << "read ";
            write(n);
            std::cout << ' ' << n.IsAutoActivate(network) << '\n';
        }
        auto* selected = owner.FindAutoActivate(threshold, network);
        const auto id = selected ? selected->GetID().GetBits() : 0;
        std::cout << "selected " << id << '\n';
        if (!selected || selected->IsLocked()) break;
        selected->Activate(player, false, events);
    }
    const auto activated = owner;
    owner = initial;
    Events manager_events;
    manager.ProcessAutoActivate(player, {.configured_human = true, .turn_active = true, .network = network},
                                manager_events);
    expect(owner == activated && manager_events.trace == events.trace,
           "activation manager matches the individual scans");
    owner.Cleanup();
    std::cout << "next " << owner.next_id << '\n';
    for (const auto& n : owner.records) {
        std::cout << "live ";
        write(n);
        std::cout << '\n';
    }
    for (const auto& [name, pool] : pools) {
        for (const auto& n : pool->available) {
            std::cout << "pool " << name << ' ';
            write(n);
            std::cout << ' ' << bool(n.pool) << '\n';
        }
    }
}

} // namespace

int main(int argc, char** argv) {
    try {
        if (argc == 2 && std::string_view(argv[1]) == "--captured") {
            captured();
            return 0;
        }
        test_initialization();
        test_unit_counts();
        test_decisions();
        test_fill_civic_slot();
        test_government();
        test_queries();
        test_records();
        test_set_blocker();
        test_refresh();
        test_component_fields();
        test_component_ids();
        test_manager_order();
        test_manager();
        test_pool();
        test_supersession();
        test_deal_notice();
        test_auto_activate();
        test_restore_visual_state_player();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2d2f650 Manager::RestoreVisualState
