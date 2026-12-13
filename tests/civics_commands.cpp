#include "c6/civics_commands.hpp"
#include "c6/player_operations.hpp"
#include "c6/treasury.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::civics_commands;
using enum Command;
using civics::Report;
using policies::Slot;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

std::string words(std::initializer_list<Hash> values) {
    std::string result;
    for (auto value : values)
        for (unsigned shift = 0; shift < 32; shift += 8) result += char(value >> shift);
    return result;
}

void streams() {
    Message empty;
    auto message = Message::CreateMessage();
    check(Message::GetInstanceName() == "CivicsCommand" && message->GetUnreadiesTurn()
          && empty.assign.empty() && empty.clear.empty() && message->clear.empty(), "message defaults");

    std::ostringstream out;
    WriteCommand(out, Command(-2));
    check(out.str() == words({0xfffffffe}), "signed command");
    std::istringstream kind(out.str());
    ReadCommand(kind, empty.command);
    check(empty.command == Command(-2), "unknown command preserved");

    Message single(6, clear_policy_slot, 1, -1);
    check(messages::Encode(single) == words({0xe57882af, 6, 2, 1, UINT32_MAX, 0, 0}), "scalar fields");
    SlotValuePair pair{0xfedcba98, 5};
    check(pair.policy == 0xfedcba98 && pair.slot == 5, "policy then slot");
    std::vector<Id> clear{1, 3};
    std::vector<SlotValuePair> assign{pair, {7, -2}};
    Message batch(63, multi_policy_change, clear, assign);
    clear.clear();
    assign.clear();
    std::ostringstream body;
    batch.PutInBufferBody(body);
    check(body.str() == words({63, 3, UINT32_MAX, UINT32_MAX, 2, 1, 3, 2, 0xfedcba98, 5, 7, 0xfffffffe}),
          "owned vectors, counts and sentinels");
    std::istringstream input(body.str());
    message->SetFromBufferBody(input);
    check(message->player == 63 && message->command == multi_policy_change && message->first == -1
          && message->second == -1 && message->clear == batch.clear && message->assign == batch.assign,
          "batch decode");
    std::istringstream next(messages::Encode(single));
    message_stream::SetFromBuffer(next, messages::Codec{}, *message);
    check(message->clear.empty() && message->assign.empty() && message->first == 1, "decoder reuse");
    std::istringstream short_body(body.str().substr(0, body.str().size() - 1));
    bool threw = false;
    try { message->SetFromBufferBody(short_body); } catch (const std::runtime_error&) { threw = true; }
    check(threw && message->assign.size() == 1 && message->assign.front() == pair, "short second pair");
}

struct Effects final : TurnEffects, NotificationEffects {
    Id updates = 0, blocks = 0, local = 0;
    void DoTurn(Id player) override { check(player == 0, "human owner"); ++updates; }
    Id EndTurnBlockingState(Id, bool refresh) override { ++blocks; return refresh ? 23 : 0; }
    void LocalBlockingChanged(Id, Id) override { ++local; }
    void Added(Id, const Notification&) override {}
    void Dismissed(Id, const Notification&) override {}
    void Activated(Id, const Notification&, bool) override {}
    void BeginPlayerTurn(Id) override {}
    void BeginWorldTurn(Id) override {}
    void BeginPhase(Id) override {}
    void DoTurnActivate(Id, bool) override {}
    void DoInactiveAITurn(Id) override { throw std::runtime_error("unexpected inactive turn"); }
    void ReportTurn(TurnReport) override {}
    bool IsDoneTurn(Id) override { return false; }
    void DoSetTurnComplete(Id, Hash) override {}
    bool DoAutomation(Id) override { return false; }
    void DoTurnDeactivate(Id) override {}
    void EndPhase(Id) override {}
    void EndPlayerTurn(Id) override {}
    void StartEndTurnTimer() override {}
    double EndTurnSeconds() const override { return 0; }
    void ReportRound(RoundReport) override {}
    void BroadcastGameTurnComplete(GameTurnComplete) override {}
    void EndWorldTurn(Id) override {}
    bool TestAutoPlayEndTurn() override { return false; }
    void ProcessPendingDiplomacy() override {}
};

constexpr Hash discipline = 1795855951, urban = 1036612372, autocracy = 1163285806;

policies::Rules rules() {
    policies::Rules r;
    r.allows_any = {false, false, false, false, true};
    r.policies = {{1, 0}, {1, 0}, {0, 0}, {0, 0}};
    r.policies[0].hash = discipline;
    r.policies[1].hash = 0xf1234567;
    r.policies[3].hash = urban;
    r.governments = {{{{1, 1}, {0, 1}}}, {{{1, 1}, {0, 1}, {2, 1}, {4, 1}}, 8, -1, 0}};
    r.governments[1].hash = autocracy;
    r.governments.resize(10);
    r.governments[9].civic = 40;
    for (Id i = 2; i < 9; ++i) r.governments[i].civic = 40;
    return r;
}

civics::GameCulture graph() {
    civics::GameCulture g;
    g.definitions.resize(41, {20});
    for (Id i = 0; i <= 40; ++i) g.nodes.push_back({i});
    g.eras = {{0}};
    return g;
}

struct Fixture {
    policies::Rules definitions = rules();
    civics::GameCulture game = graph();
    civics::PlayerCulture culture{game};
    research::GameTechs techs;
    research::PlayerTechs research{techs};
    policies::Context context{definitions, game, culture, techs, research, 1};
    policies::PlayerPolicies state{definitions};
    Processor turns;
    Effects effects;
    Player player{context, state};
    World world{turns, effects};
    messages::Manager queue;
    std::vector<std::string> packets;
    Cache cache{world, {turns, 0, true}, [&](const Message& m) {
        packets.push_back(messages::Encode(m));
        queue.QueueMessage(11, packets.back());
    }};

    Fixture() {
        state.replacements = {{2, 4, true}};
        state.SetCurrentGovernment(context, 0);
        turns.turn = 4;
        turns.players[0].active = turns.players[0].human = true;
        world.players[0] = &player;
        queue.Initialize();
        Bind(queue, world);
    }
};

void eligibility() {
    Fixture f;
    f.cache.turn.active = false;
    f.definitions.obsolete = {{0, 1}};
    check(!f.cache.IsPolicyObsolete(0) && !f.cache.IsPolicyObsolete(discipline) &&
          !f.cache.IsPolicyObsolete(8) && !f.cache.IsPolicyObsolete(0xffffffff), "unknown or current policy");
    f.state.UnlockPolicy(1);
    check(f.cache.IsPolicyObsolete(0) && f.cache.IsPolicyObsolete(discipline) && !f.cache.IsPolicyObsolete(1),
          "successor grant seen by live query");
    check(!f.cache.GetAnarchyTurns(1) && f.cache.GetAnarchyEndTurn() == -1 &&
          f.state.GetAnarchyEndTurn() == -1, "unused government");
    f.state.PlaceInAnarchy(7, f.cache.GetAnarchyTurns(0));
    check(f.cache.GetAnarchyTurns(0) == 3 && f.cache.GetAnarchyEndTurn() == 10 &&
          f.state.GetAnarchyEndTurn() == 10 && f.packets.empty(), "inactive player anarchy queries");
}

void archived() {
    Fixture f;
    auto& cache = f.cache;
    auto& p = f.state;
    const auto& r = f.definitions;
    check(r.GetPolicyIndex(3) == 3 && r.GetPolicyIndex(urban) == 3 && r.GetPolicyIndex(0x7ff) == -1
          && r.GetPolicyIndex(0xf1234567) == 1, "policy index or hash");
    check(r.GetGovernmentIndex(0) == 0 && r.GetGovernmentIndex(autocracy) == 1
          && r.GetGovernmentIndex(0x7ff) == -1 && r.GetGovernmentIndex(urban) == -1, "government lookup");
    check(!cache.CanSlotPolicy(discipline, 0) && !cache.CanChangeGovernmentAtAll(), "locked at start");
    for (Id id : {0, 2, 1, 5, 4, 8}) f.culture.SetCivic(f.game, id, true);
    check(cache.CanChangeGovernmentAtAll() && cache.CanChangeGovernment(autocracy)
          && !cache.CanChangeGovernment(9) && !cache.CanChangeGovernment(urban), "government choices");
    check(cache.CanSlotPolicy(discipline, 0) && !cache.CanSlotPolicy(urban, 0)
          && !cache.CanSlotPolicy(autocracy, 0), "policy choices");
    std::vector<std::pair<Report, Id>> reports;
    f.player.report = [&](Report event, Id value) {
        check(f.queue.IsExecutingMessage(), "queued delivery");
        reports.emplace_back(event, value);
    };
    check(cache.RequestEnactPolicy(discipline, 0) && cache.RequestEnactPolicy(urban, 1)
          && cache.RequestChangeGovernment(autocracy), "three original choices");
    check(p.GetNumPolicySlotsOpen() == 2 && f.effects.updates == 0, "no eager edits");
    // native-small-city-government-1/action, government-*/nativecommand.bin.
    check(f.packets == std::vector{words({0xe57882af, 0, 0, 0, 0, 0, 0}),
                                   words({0xe57882af, 0, 0, 3, 1, 0, 0}),
                                   words({0xe57882af, 0, 1, 1, UINT32_MAX, 0, 0})}, "archived packets");
    std::vector<std::vector<Slot>> snapshots;
    f.queue.signal = [&](Hash) { snapshots.push_back(p.slots); };
    f.queue.ProcessMessages();
    check(snapshots == decltype(snapshots){{{1, 0}, {0}}, {{1, 0}, {0, 3}},
                                          {{1, 0}, {0, 3}, {4}, {4}}}, "ordered Chiefdom and Autocracy states");
    check(p.current == 1 && p.usage[1] == 1 && p.by_tier[0] == 1 && p.adopted == 4
          && p.IsPolicyActive(0) && p.IsPolicyActive(3) && p.GetNumPoliciesEnacted() == 2,
          "archived government and cards");
    check(cache.GovernmentChangeMade() && !cache.PolicyChangeMade()
          && f.turns.players[0].turn_updates == 3 && f.effects.updates == 3, "human updates");
    check(reports == decltype(reports){{Report::policy_changed, 0}, {Report::policy_changed, 3},
        {Report::policy_changed, 0}, {Report::policy_changed, 3}, {Report::government_changed, 1},
        {Report::consider_government, -1}, {Report::fill_civic_slot, -1}}, "reports before player updates");
}

void requests() {
    Fixture f;
    auto& cache = f.cache;
    cache.turn.active = false;
    check(!cache.RequestEnactPolicy(0, 0) && !cache.RequestClearSlot(0) && !cache.RequestPolicyChanges({}, {})
          && !cache.RequestChangeGovernment(1) && !f.queue.HasPendingMessages(), "cached inactive");
    cache.turn.active = true;
    check(!cache.RequestEnactPolicy(autocracy, 0) && !cache.RequestChangeGovernment(urban)
          && !f.queue.HasPendingMessages(), "unknown definitions");
    check(cache.RequestEnactPolicy(discipline, 0), "known locked policy broadcast");
    f.queue.ProcessMessages();
    check(cache.PolicyChangeMade() && f.state.GetSlotPolicy(0) == -1, "failed enact marks turn");
    ++f.turns.turn;
    check(!cache.PolicyChangeMade() && cache.RequestClearSlot(1), "clear empty");
    f.queue.ProcessMessages();
    check(cache.PolicyChangeMade() && f.packets.back() == words({0xe57882af, 0, 2, 1, UINT32_MAX, 0, 0}),
          "empty clear still marks turn");
    check(!cache.CanChangeGovernment(autocracy) && cache.RequestChangeGovernment(autocracy),
          "admission separate from government eligibility");
    f.queue.ProcessMessages();
    check(f.state.current == 1 && !cache.PolicyChangeMade() && cache.GovernmentChangeMade(), "direct setter");
    Message(-1, change_government, 0, 0).Execute(f.world);
    Message(64, change_government, 0, 0).Execute(f.world);
    check(f.effects.updates == 3 && f.state.current == 1, "invalid owners ignored");
    Message(0, Command(4), 0, 0).Execute(f.world);
    check(f.effects.updates == 4 && !cache.PolicyChangeMade(), "unknown kind still updates human");
    f.world.players[63] = &f.player;
    Message(63, clear_policy_slot, 0, -1).Execute(f.world);
    check(f.effects.updates == 4 && cache.PolicyChangeMade(), "last player index, nonhuman");
}

void batch() {
    Fixture f;
    f.culture.SetCivic(f.game, 0, true);
    auto& p = f.state;
    check(p.SlotPolicy(f.context, 0, 0) && p.SlotPolicy(f.context, 3, 1), "initial cards");
    std::vector<Id> trace;
    f.player.block = [&](Hash event, bool begin) {
        check(event == 0xd559f80d, "batch block type");
        trace.push_back(begin ? -10 : -20);
    };
    f.player.report = [&](Report event, Id id) {
        check(!f.cache.PolicyChangeMade(), "change turn written after report");
        if (event == Report::policies_changed) trace.push_back(-30);
        else {
            check(event == Report::policy_changed, "single card event");
            trace.push_back(id);
        }
    };
    check(f.cache.RequestPolicyChanges({1, 0, 0}, {{0xf1234567, 0}, {urban, 1}, {urban, 1}}),
          "batch request");
    f.queue.ProcessMessages();
    check(p.slots == std::vector<Slot>{{1, 1}, {0, 3}} && trace == std::vector<Id>{-10, 3, 0, 1, 3, -20, -30}
          && f.cache.PolicyChangeMade(), "clear all then assign in packet order");
    ++f.turns.turn;
    trace.clear();
    check(f.cache.RequestPolicyChanges({}, {{discipline, 1}}) && f.cache.RequestPolicyChanges({}, {}),
          "cache accepts failed placement and empty vectors");
    f.queue.ProcessMessages();
    check(!f.cache.PolicyChangeMade() && trace == std::vector<Id>{-10, -20, -30, -10, -20, -30},
          "unchanged batches still report");
    trace.clear();
    check(f.cache.RequestPolicyChanges({}, {{discipline, 0}, {discipline, 0}, {2, 1}}), "assignment only");
    f.queue.ProcessMessages();
    check(trace == std::vector<Id>{-10, 0, 2, -20, -30} && f.cache.PolicyChangeMade()
          && p.GetSlotPolicy(1) == 2, "replace and continue after failed duplicate");
    ++f.turns.turn;
    trace.clear();
    check(f.cache.RequestPolicyChanges({7}, {}), "clear only");
    f.queue.ProcessMessages();
    check(trace == std::vector<Id>{-10, -20, -30} && f.cache.PolicyChangeMade(), "invalid clear marks batch");
}

void culture_queries() {
    Fixture f;
    auto& cache = f.cache;
    check(!cache.CanProgress(-1) && cache.CanProgress(0) && !cache.CivicCompletedThisTurn()
          && cache.GetCivicCompletedThisTurn() == -1, "initial civic");
    check(f.state.CivicUnlocksGovernment(f.definitions, 8) && !f.state.CivicUnlocksGovernment(f.definitions, -1)
          && cache.CivicUnlocksGovernment(8) && !cache.CivicUnlocksGovernment(0), "prerequisite query");
    namespace ops = player_operations;
    struct Operations final : ops::Effects {
        void ReportOperation(Id, Hash) override {}
        void UpdateEndTurnBlockingState(Id) override {}
    } effects;
    ops::Registry registry;
    registry.Initialize();
    ops::Manager manager{registry, effects, 0, true, true, true, false};
    manager.culture.emplace(f.game, f.culture);
    ops::Request select;
    check(manager.MakeRequest(ops::Operation::progress_civic, {{ops::key::civic, 0u}}, select),
          "external civic selection");
    manager.Process(select);
    check(f.culture.GetProgressingCivic() == 0, "operation targets shared culture");
    f.culture.ChangeCulturalProgress(f.game, 0, f.culture.GetCultureCost(f.game, 0) * 256);
    check(!cache.CanProgress(0) && cache.CivicCompletedThisTurn() && cache.GetCivicCompletedThisTurn() == 0
          && cache.CanSlotPolicy(urban, 1), "completion unlocks policies in live cache");
    check(cache.RequestPolicyChanges({}, {{discipline, 0}, {urban, 1}}), "fill after civic choice");
    f.queue.ProcessMessages();
    check(cache.GetCostToUnlockPolicies() == 0, "free while completed");
    f.culture.DoEndTurn();
    ++f.turns.turn;
    Treasury treasury(0);
    treasury.SetGoldBalance(1200 * 256);
    ops::Unlock unlock{cache.GetCostToUnlockPolicies(), f.definitions.unlock.with_faith, &treasury,
        [&](Id id) { check(id == 0 && cache.CivicCompletedThisTurn(), "unlock callback"); }};
    manager.unlock = &unlock;
    ops::Request buy;
    check(unlock.cost == 1000 && manager.MakeRequest(ops::Operation::unlock_policies, {}, buy), "paid unlock");
    manager.Process(buy);
    check(treasury.GetGoldBalance() == 200 * 256 && cache.GetCostToUnlockPolicies() == 0,
          "operation pays computed cost and restores free changes");
    f.effects.blocks = f.effects.updates = 0;
    int calls = 0;
    const auto refresh = [&] { ++calls; check(cache.GovernmentChangeConsidered(), "stored before update"); };
    f.culture.SetGovernmentChangeConsidered(true, refresh);
    f.culture.SetGovernmentChangeConsidered(true, refresh);
    f.culture.SetGovernmentChangeConsidered(false, refresh);
    check(calls == 1 && !cache.GovernmentChangeConsidered(), "rising edge only");
    cache.SetGovernmentChangeConsidered(true);
    cache.SetGovernmentChangeConsidered(false);
    check(f.effects.blocks == 1 && f.effects.updates == 0 && f.turns.players[0].blocking_state == 23,
          "blocking refresh without turn update");
    NotificationManager notifications;
    TurnNotifications binding{notifications, f.effects};
    f.effects.notifications[0] = &binding;
    f.turns.local_player = 0;
    cache.SetGovernmentChangeConsidered(true);
    check(f.effects.local == 1 && f.turns.players[0].blocking_state == 0 && f.effects.blocks == 1,
          "live notification refresh");
}

void cost() {
    Fixture f;
    auto& p = f.state;
    auto& context = f.context;
    auto& unlock = f.definitions.unlock;
    check(p.GetCostToUnlockPolicies(context) == 0, "open slot");
    f.culture.SetCivic(f.game, 0, true);
    p.SlotPolicy(context, 0, 0);
    p.SlotPolicy(context, 3, 1);
    p.SetPolicyChangeMade(true, 3);
    f.techs.definitions.resize(2, {20});
    f.techs.nodes = {{0}, {1}};
    f.techs.iteration = {0, 1};
    f.research = research::PlayerTechs(f.techs);
    context.turn = 3;
    check(p.GetCostToUnlockPolicies(context) == 110 && f.cache.GetCostToUnlockPolicies() == 100,
          "same turn and next turn, live turn overrides old context");
    f.research.acquired[0] = true;
    check(f.cache.GetCostToUnlockPolicies() == 550, "tech percentage drives escalation");
    f.turns.turn = 6;
    check(f.cache.GetCostToUnlockPolicies() == 440, "two scaled drops");
    f.turns.turn = 30;
    check(f.cache.GetCostToUnlockPolicies() == 110, "scaled floor");
    f.research.acquired[0] = false;
    f.game.iteration = {0};
    f.turns.turn = 4;
    check(f.cache.GetCostToUnlockPolicies() == 115, "two percent civic progress, purchase rounding");
    unlock.with_faith = true;
    check(f.cache.GetCostToUnlockPolicies() == 55, "faith divides before rounding");
    unlock.gold_equivalent = 0;
    check(f.cache.GetCostToUnlockPolicies() == 115, "nonpositive exchange disabled");
    unlock.speed.reset();
    check(f.cache.GetCostToUnlockPolicies() == 100, "unknown speed fallback");
    unlock.purchase_divisor = 0;
    bool rejected = false;
    try { (void)f.cache.GetCostToUnlockPolicies(); } catch (const std::invalid_argument&) { rejected = true; }
    f.culture.completed_this_turn = true;
    check(rejected && f.cache.GetCostToUnlockPolicies() == 0, "local zero divisor guard and completion bypass");
}

void reports() {
    Fixture f;
    auto& p = f.state;
    auto& c = f.context;
    f.culture.SetCivic(f.game, 0, true);
    std::vector<std::pair<Report, Id>> trace;
    const auto report = [&](Report event, Id id) { trace.emplace_back(event, id); };
    p.SetPolicyEnacted(2);
    check(p.HasPolicyBeenEnacted(2) && p.GetSlotType(0) == 1, "history and valid slot lookup");
    check(p.CanSlotPolicy(c, Id(0xf1234567), 0) && p.SlotPolicy(c, Id(0xf1234567), 0, {}, report),
          "signed hash accepted");
    check(p.ClearPolicySlot(0, {}, report) && !p.ClearPolicySlot(0, {}, report), "only actual clear reports");
    p.ClearPolicies(0, {}, report);
    check(trace == decltype(trace){{Report::policy_changed, 1}, {Report::policy_changed, 1},
          {Report::policy_changed, -1}}, "typed empty bulk removal");
    trace.clear();
    check(p.SetCurrentGovernment(c, 1), "first use");
    c.turn = 3;
    int signals = 0;
    c.anarchy_signal = [&](Id target, Id previous, Id turns) {
        ++signals;
        check(target == 0 && previous == 1 && turns == 3 && p.adopted == 1 && p.anarchy_end == 6
              && p.current == -1 && p.pending == target && trace.empty(), "anarchy signal order");
    };
    check(p.SetCurrentGovernment(c, 0, {}, report), "reuse government");
    check(signals == 1 && p.adopted == 3 && p.current == -1 && p.pending == 0 && trace == decltype(trace){
          {Report::anarchy_started, -1}, {Report::government_changed, -1},
          {Report::consider_government, -1}, {Report::fill_civic_slot, -1}}, "anarchy reporting");
}

} // namespace

int main() {
    try {
        streams();
        eligibility();
        archived();
        requests();
        batch();
        culture_queries();
        cost();
        reports();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
    return 0;
}

#if 0 // XP2 scaffold
// GameCore::Cache::Player::Culture
// XP2 test 0x27ca080
void test_0x27ca080() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27ca080";
}
// XP2 test 0x27ca0b0
void test_0x27ca0b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27ca0b0";
}
// XP2 test 0x27ca0d0
void test_0x27ca0d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27ca0d0";
}
// XP2 test 0x27ca140
void test_0x27ca140() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27ca140";
}
// XP2 test 0x27ca0e0
void test_0x27ca0e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27ca0e0";
}
// XP2 test 0x27ca470
void test_0x27ca470() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27ca470";
}
// XP2 test 0x27ca580
void test_0x27ca580() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27ca580";
}
// XP2 test 0x27ca5a0
void test_0x27ca5a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27ca5a0";
}
// XP2 test 0x27ca5c0
void test_0x27ca5c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27ca5c0";
}
// XP2 test 0x27ca5e0
void test_0x27ca5e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27ca5e0";
}
// XP2 test 0x27ca5f0
void test_0x27ca5f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27ca5f0";
}
// XP2 test 0x27ca600
void test_0x27ca600() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27ca600";
}
// XP2 test 0x27ca630
void test_0x27ca630() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27ca630";
}
// XP2 test 0x27ca670
void test_0x27ca670() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27ca670";
}
// XP2 test 0x27ca6a0
void test_0x27ca6a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27ca6a0";
}
// XP2 test 0x27ca6d0
void test_0x27ca6d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27ca6d0";
}
// XP2 test 0x27ca6e0
void test_0x27ca6e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27ca6e0";
}
// XP2 test 0x27ca6f0
void test_0x27ca6f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27ca6f0";
}
// XP2 test 0x27ca700
void test_0x27ca700() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27ca700";
}
// XP2 test 0x27ca710
void test_0x27ca710() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27ca710";
}
// XP2 test 0x27ca8e0
void test_0x27ca8e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27ca8e0";
}
// XP2 test 0x27ca920
void test_0x27ca920() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27ca920";
}
// XP2 test 0x27ca720
void test_0x27ca720() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27ca720";
}
// XP2 test 0x27ca780
void test_0x27ca780() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27ca780";
}
// XP2 test 0x27ca840
void test_0x27ca840() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27ca840";
}
// XP2 test 0x27ca890
void test_0x27ca890() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27ca890";
}
// XP2 test 0x27caaf0
void test_0x27caaf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27caaf0";
}
// XP2 test 0x27cab90
void test_0x27cab90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27cab90";
}
// XP2 test 0x27cac50
void test_0x27cac50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27cac50";
}
// XP2 test 0x27cada0
void test_0x27cada0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27cada0";
}
// XP2 test 0x27a1050
void test_0x27a1050() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27a1050";
}
// XP2 test 0x27cadb0
void test_0x27cadb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27cadb0";
}
// XP2 test 0x27a1470
void test_0x27a1470() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27a1470";
}
// XP2 test 0x27a1070
void test_0x27a1070() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27a1070";
}
// XP2 test 0x27a18b0
void test_0x27a18b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27a18b0";
}
// XP2 test 0x27cade0
void test_0x27cade0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27cade0";
}
// XP2 test 0x27a1530
void test_0x27a1530() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27a1530";
}
// XP2 test 0x27a15e0
void test_0x27a15e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27a15e0";
}
// XP2 test 0x27cafd0
void test_0x27cafd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27cafd0";
}
// XP2 test 0x27caff0
void test_0x27caff0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27caff0";
}
// XP2 test 0x27cb000
void test_0x27cb000() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27cb000";
}
// XP2 test 0x27cb010
void test_0x27cb010() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27cb010";
}
// XP2 test 0x27cb020
void test_0x27cb020() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27cb020";
}
// XP2 test 0x27a12e0
void test_0x27a12e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27a12e0";
}
// XP2 test 0x27cb030
void test_0x27cb030() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27cb030";
}
// XP2 test 0x27cb040
void test_0x27cb040() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27cb040";
}
// XP2 test 0x27cb050
void test_0x27cb050() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27cb050";
}
// XP2 test 0x27cb080
void test_0x27cb080() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27cb080";
}
// XP2 test 0x27cb0c0
void test_0x27cb0c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27cb0c0";
}
// XP2 test 0x27cb0f0
void test_0x27cb0f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27cb0f0";
}
// XP2 test 0x27cb120
void test_0x27cb120() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27cb120";
}
// XP2 test 0x27cb150
void test_0x27cb150() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27cb150";
}
// XP2 test 0x27a10b0
void test_0x27a10b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27a10b0";
}
// XP2 test 0x27cb180
void test_0x27cb180() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27cb180";
}
// XP2 test 0x27ca4d0
void test_0x27ca4d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27ca4d0";
}
// XP2 test 0x27ca1f0
void test_0x27ca1f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27ca1f0";
}
// XP2 test 0x27ca150
void test_0x27ca150() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27ca150";
}
// XP2 test 0x27ca3f0
void test_0x27ca3f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27ca3f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Player::Culture::Values
// XP2 test 0x27cb1c0
void test_0x27cb1c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27cb1c0";
}
// XP2 test 0x27cb300
void test_0x27cb300() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27cb300";
}
// XP2 test 0x27cb360
void test_0x27cb360() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27cb360";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::CivicsCommand
// XP2 test 0x203baa0
void test_0x203baa0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x203baa0";
}
// XP2 test 0x2d220f0
void test_0x2d220f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d220f0";
}
// XP2 test 0x2d21f50
void test_0x2d21f50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d21f50";
}
#endif // XP2 scaffold
