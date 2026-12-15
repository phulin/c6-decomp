#include "GameCore/XP2/Reporting/Notification/Manager.hpp"
#include "ResearchFixture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "GameCore/Cache/Player/Techs.hpp"
#include "Simulation/TurnEffects.hpp"
#include "GameCore/Cache/Player/Culture.hpp"
#include "GameCore/Cache/PlayerCulture/EventStream/Entry.hpp"
#include "GameCore/Messages/CivicsCommand.hpp"
#include "GameCore/Player/Operations/Manager.hpp"
#include "GameCore/Player/Treasury.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using Q8 = FixedPointT<8>;
using namespace Simulation;
using namespace Simulation::CivicsCommands;
using enum Command;
using Simulation::Civics::Report;
using Policies::Slot;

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
    GameCore::Messages::CivicsCommand empty;
    auto message = GameCore::Messages::CivicsCommand::CreateMessage();
    check(GameCore::Messages::CivicsCommand::GetInstanceName() == "CivicsCommand" && message->GetUnreadiesTurn()
          && empty.assign.empty() && empty.clear.empty() && message->clear.empty(), "message defaults");

    std::ostringstream out;
    WriteCommand(out, Command(-2));
    check(out.str() == words({0xfffffffe}), "signed command");
    std::istringstream kind(out.str());
    ReadCommand(kind, empty.command);
    check(empty.command == Command(-2), "unknown command preserved");

    GameCore::Messages::CivicsCommand single(6, clear_policy_slot, 1, -1);
    check(Messages::Encode(single) == words({0xe57882af, 6, 2, 1, UINT32_MAX, 0, 0}), "scalar fields");
    SlotValuePair pair{0xfedcba98, 5};
    check(pair.policy == 0xfedcba98 && pair.slot == 5, "policy then slot");
    std::vector<Id> clear{1, 3};
    std::vector<SlotValuePair> assign{pair, {7, -2}};
    GameCore::Messages::CivicsCommand batch(63, multi_policy_change, clear, assign);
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
    std::istringstream next(Messages::Encode(single));
    MessageStream::SetFromBuffer(next, Messages::Codec{}, *message);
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
    void Added(Id, const GameCore::Reporting::Notification::Instance&) override {}
    void Dismissed(Id, const GameCore::Reporting::Notification::Instance&) override {}
    void Activated(Id, const GameCore::Reporting::Notification::Instance&, bool) override {}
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
    void BroadcastGameTurnComplete(GameCore::Messages::GameTurnComplete) override {}
    void EndWorldTurn(Id) override {}
    bool TestAutoPlayEndTurn() override { return false; }
    void ProcessPendingDiplomacy() override {}
};

constexpr Hash discipline = 1795855951, urban = 1036612372, autocracy = 1163285806;

Policies::Rules rules() {
    Policies::Rules r;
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

std::unique_ptr<GameCore::Game::Culture> graph() {
    auto g = GameCore::Game::Culture::CreateComponent();
    g->definitions.resize(41, {20});
    for (Id i = 0; i <= 40; ++i) g->nodes.emplace_back(GameCore::CivicTypes{i}, true, -1);
    g->eras = {{0}};
    return g;
}

struct Fixture {
    Policies::Rules definitions = rules();
    std::unique_ptr<GameCore::Game::Culture> game_owner = graph();
    GameCore::Game::Culture& game = *game_owner;
    GameCore::Player::Culture culture{game};
    GameCore::Game::Techs techs;
    GameCore::Player::Techs research{techs};
    Policies::Context context{definitions, game, culture, techs, research, 1};
    Policies::PlayerPolicies state{definitions};
    GameCore::Phase::Processor turns;
    Effects effects;
    Player player{context, state};
    CivicsCommands::World world{turns, effects};
    Messages::Manager queue;
    std::vector<std::string> packets;
    Cache cache{world, {turns, 0, true}, [&](const GameCore::Messages::CivicsCommand& m) {
        packets.push_back(Messages::Encode(m));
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
    f.cache.turn.SetTurnActive(false);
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
    cache.turn.SetTurnActive(false);
    check(!cache.RequestEnactPolicy(0, 0) && !cache.RequestClearSlot(0) && !cache.RequestPolicyChanges({}, {})
          && !cache.RequestChangeGovernment(1) && !f.queue.HasPendingMessages(), "cached inactive");
    cache.turn.SetTurnActive(true);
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
    GameCore::Messages::CivicsCommand(-1, change_government, 0, 0).Execute(f.world);
    GameCore::Messages::CivicsCommand(64, change_government, 0, 0).Execute(f.world);
    check(f.effects.updates == 3 && f.state.current == 1, "invalid owners ignored");
    GameCore::Messages::CivicsCommand(0, Command(4), 0, 0).Execute(f.world);
    check(f.effects.updates == 4 && !cache.PolicyChangeMade(), "unknown kind still updates human");
    f.world.players[63] = &f.player;
    GameCore::Messages::CivicsCommand(63, clear_policy_slot, 0, -1).Execute(f.world);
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
    namespace ops = PlayerOperations;
    struct Operations final : ops::Effects {
        void ReportOperation(Id, Hash) override {}
        void UpdateEndTurnBlockingState(Id) override {}
    } effects;
    GameCore::Player::Operations::Manager registry;
    registry.Initialize();
    ops::Manager manager{registry, effects, 0, true, true, true, false};
    manager.culture.emplace(f.game, f.culture);
    GameCore::Player::Operations::Request select;
    check(manager.MakeRequest(ops::Operation::progress_civic, {{ops::Key::civic, 0u}}, select),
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
    GameCore::Player::Treasury treasury(0);
    treasury.SetGoldBalance(1200 * 256);
    ops::Unlock unlock{cache.GetCostToUnlockPolicies(), f.definitions.unlock.with_faith, &treasury,
        [&](Id id) { check(id == 0 && cache.CivicCompletedThisTurn(), "unlock callback"); }};
    manager.unlock = &unlock;
    GameCore::Player::Operations::Request buy;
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
    GameCore::XP2::Reporting::Notification::Manager notifications;
    notifications.Initialize(nullptr);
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
    Simulation::Test::SetResearchNodes(f.techs, {{0}, {1}});
    f.techs.iteration = {GameCore::TechTypes{0}, GameCore::TechTypes{1}};
    f.research = GameCore::Player::Techs(f.techs);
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
    f.game.iteration = {GameCore::CivicTypes{0}};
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

void cache_lifetime() {
    GameCore::Phase::Processor turns;
    GameCore::Cache::Player::Instance parent{turns, 0, true};
    GameCore::Cache::Player::Techs techs(&parent);
    check(techs.GetResearchQueue().size() == 0 && techs.GetResearchingTech() == GameCore::TechTypes(-1)
          && techs.GetTurnsLeft() == 0, "initial research queue and reflection fields");
    GameCore::Cache::Player::Culture cache(&parent);
    GameCore::Cache::PlayerCulture::EventStream::Entry event;
    const auto& queue = cache.GetResearchQueue();
    check(queue.empty(), "initial civic queue");
    for (int index : {-1, 0, 1}) {
        const auto civic = GameCore::CivicTypes(index);
        check(!cache.HasCivic(civic) && !cache.IsCivicRevealed(civic)
              && !cache.HasBoostBeenTriggered(GameCore::TechTypes(index)) && !cache.CanTriggerBoost(civic),
              "empty cached civic flags");
        check(cache.GetCulturalProgress(civic).raw == -256 && cache.GetTurnsLeft(civic) == -1,
              "absent civic returns negative one in the proper units");
        check(cache.DoesLockExist(GameCore::PolicyTypes(index))
              && cache.DoesLockExist(GameCore::GovernmentTypes(index)), "cached locks");
    }
    check(cache.GetCultureYield().raw == 0 && cache.GetLifetimeCulture().raw == 0, "initial culture yield");
    auto& values = event.m_kValues;
    const bool flags[]{false, true};
    const bool other[]{true, false};
    const Q8 progress[]{Q8::FromRaw(-21), Q8::FromRaw(1001)};
    values.m_abHasCivic.push_back(flags, 2);
    values.m_abCivicRevealed.push_back(other, 2);
    values.m_abBoostTriggered.push_back(other, 2);
    values.m_abCanTriggerBoost.push_back(flags, 2);
    values.m_axCulturalProgress.push_back(progress, 2);
    values.m_CultureYield = ::GameAttribute(true, Q8{2}, Q8{25});
    values.m_CultureYield.Base().AddStep(::TrackedValue(false, Q8{1}), 7, 2, {});
    const auto civic = GameCore::CivicTypes(1);
    values.m_kCivicsQueue.push_back(civic);
    event.m_TurnsLeftForCivic = {17, 18};
    auto& reflection = values.m_Variants;
    reflection.m_xLifetimeCulture.raw = -42;
    reflection.m_iStaycationers = 1;
    reflection.m_iTouristsTo = 2;
    reflection.m_iCurrentGovernment = 3;
    reflection.m_bAnarchy = true;
    reflection.m_iNumPolicySlots = 5;
    reflection.m_iNumPolicySlotsOpen = 6;
    reflection.m_iNumPoliciesUnlocked = 7;
    reflection.m_iProgressingCivic = GameCore::CivicTypes(8);
    reflection.m_iTurnsLeft = 9;
    reflection.m_iExtraTradeRouteTourismModifier = -10;
    cache.Update(event, true);
    check(cache.HasCivic(civic) && !cache.IsCivicRevealed(civic) && cache.CanTriggerBoost(civic)
          && cache.HasBoostBeenTriggered(GameCore::TechTypes(0)) && cache.GetCulturalProgress(civic).raw == 1001,
          "event flags and fixed-point progress");
    check(cache.GetStaycationers() == 1 && cache.GetTouristsTo() == 2 && cache.GetCurrentGovernment() == 3
          && cache.IsInAnarchy() && cache.GetNumPolicySlots() == 5 && cache.GetNumPolicySlotsOpen() == 6
          && cache.GetNumPoliciesUnlocked() == 7 && cache.GetProgressingCivic() == 8
          && cache.GetTurnsLeft() == 9 && cache.GetExtraTradeRouteTourismModifier() == -10,
          "event reflection fields");
    values.m_kCivicsQueue.clear();
    event.m_TurnsLeftForCivic.clear();
    reflection.m_xLifetimeCulture.raw = 89;
    values.m_CultureYield = ::GameAttribute(false, Q8::FromRaw(-10), {});
    check(cache.GetCultureYield().raw == 960 && cache.GetLifetimeCulture().raw == -42
          && cache.GetTurnsLeft(civic) == 18 && queue.size() == 1 && queue[0] == civic,
          "event data copied independently");
    const auto capacity = queue.capacity();
    cache.Uninitialize();
    check(queue.empty() && queue.capacity() == capacity, "clear retains the queue allocation");
    cache.Update(event, false);
    check(cache.GetCultureYield().raw == -10 && cache.GetLifetimeCulture().raw == 89
          && cache.GetTurnsLeft(civic) == -1 && queue.empty(), "replace from second event");
}

} // namespace

int main() {
    try {
        cache_lifetime();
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

// XP2 test 0x203baa0 CivicsCommand::~CivicsCommand
// XP2 test 0x2d220f0 CivicsCommand::~CivicsCommand
// XP2 test 0x2d21f50 CivicsCommand::DebugPrintBody
