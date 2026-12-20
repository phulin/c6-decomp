#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Diplomacy/Statement/Instance.hpp"
#include "GameCore/Diplomacy/Statement/Response.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "Localization/String.hpp"
#include "Simulation/Diplomacy/Deal.hpp"
#include "Simulation/Diplomacy/MeetingEffects.hpp"
#include "Simulation/Diplomacy/MessageRegistry.hpp"
#include "Simulation/Diplomacy/ProposalEffects.hpp"
#include "Simulation/Diplomacy/WarContext.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Diplomacy/Deal/Item/TermSetup.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Reporting/Notification/PlayerNotifications.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Player/Diplomacy/Actions.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

namespace {
using namespace Simulation::Diplomacy;
using GameCore::Diplomacy::Statement::Response;

void Check(bool condition, const char* why) {
    if (!condition) throw std::runtime_error(why);
}

GameCore::Diplomacy::Manager Game() {
    GameCore::Diplomacy::Manager m;
    m.local_player = 0;
    m.players[0].active = true;
    m.players[1].ai = m.players[2].ai = true;
    m.players[3].major = false;
    m.ever_alive = {0, 2, 1, 3};
    return m;
}

void TestRecords() {
    GameCore::Diplomacy::Session::Instance s;
    Check(s.history.empty() && s.pending.empty() && s.queued.empty(), "three empty lists");
    s.SetID(0x87654321);
    s.SetFromPlayer(15);
    s.SetToPlayer(-1);
    Check(s.GetID() == 0x87654321 && s.GetFromPlayer() == 15 && s.GetToPlayer() == -1,
          "session fields independent of packed ID");
    Response empty_statement;
    Check(empty_statement.GetType() == UINT32_MAX && empty_statement.GetSessionID() == UINT32_MAX &&
          empty_statement.GetSubType() == 0xb6fa1284 && empty_statement.to == -1, "blank statement");
    Check(!s.HasQueuedStatement(1, either) && !s.GetQueuedStatementCount(1, either), "empty queue");
    s.pending = {Response{1, 0, 1}, Response{0, 1, 1}, Response{0, 1, 2}};
    s.queued = {Response{1, 0, 1}, Response{1, 0, 2}};
    Check(s.GetPendingStatementCount(0, outgoing) == 2 && s.GetPendingStatementCount(1, -7) == 2 &&
          s.GetPendingStatementCount(0, incoming) == 1 && s.GetPendingStatementCount(8, either) == 3 &&
          !s.GetPendingStatementCount(8, outgoing), "pending direction and all rows");
    Check(s.HasQueuedStatement(1, outgoing) && s.HasQueuedStatement(0, -7) &&
          s.HasQueuedStatement(8, either) && !s.HasQueuedStatement(0, outgoing) &&
          !s.HasQueuedStatement(1, incoming) && s.GetQueuedStatementCount(1, outgoing) == 2 &&
          s.GetQueuedStatementCount(0, incoming) == 2 && !s.GetQueuedStatementCount(2, incoming) &&
          s.GetQueuedStatementCount(8, either) == 2, "queue directions independent of pending");
    Response st{0x80000000u};
    Check(st.GetType() == 0x80000000 && st.GetSubType() == 0xb6fa1284 &&
          st.GetFromPlayer() == -1 && st.GetToPlayer() == -1 && st.GetSessionID() == UINT32_MAX &&
          st.GetInitiator() == -1 && !st.GetResponseType(), "unset statement fields");
    st.SetSessionID(s.GetID());
    st.ProcessResultAction();
    Check(st.GetSessionID() == s.GetID() && st.GetFromPlayer() == -1, "inert base result");

    Simulation::Diplomacy::ActionValue a, b(9), c(8, 7);
    AiStateInformation empty;
    Check(a.GetType() == UINT32_MAX && b.GetType() == 9 && b.GetSubType() == UINT32_MAX &&
          c.GetType() == 8 && c.GetSubType() == 7 && !c.GetFlags() && b.GetFromPlayer() == -1 &&
          b.GetToPlayer() == -1 && a.GetAiState() == empty && empty.state == -1 &&
          empty.reason == UINT32_MAX && empty.auxiliary == UINT32_MAX, "action defaults");
    c.SetSubType(88);
    c.SetFlags(0x80000001);
    c.SetFromPlayer(-1);
    c.SetToPlayer(4);
    c.SetAiState({3, 6, 0xdeadbeef});
    std::vector<Id> fields{1};
    c.Process();
    Check(c.TestProcess(&fields) && fields.size() == 1 && c.GetSubType() == 88 &&
          c.GetFlags() == 0x80000001 && c.GetAiState() == AiStateInformation{3, 6, 0xdeadbeef},
          "base action does not change fields");
    PendingAction pending{8, -1, 4};
    Check(pending == PendingAction(c) && pending.GetType() == 8 && pending.GetFromPlayer() == -1 &&
          pending.GetToPlayer() == 4, "pending action only stores type and endpoints");
    PendingDeal deal{4, -1};
    Check(deal.GetFromPlayer() == 4 && deal.GetToPlayer() == -1, "directed pending deal");
}

void TestQueries() {
    GameCore::Diplomacy::Manager m = Game();
    Check(MakeID(1, 8) == 0x10008 && MakeID(8, 1) == 0x10008 &&
          MakeID(0x20002, -1) == 0xffff0002, "signed order, low 16 bits per player");
    Check(m.players.at(1).GetControlType() == 1 && m.players.at(0).GetControlType() == 0 &&
          m.IsAI(2) && !m.IsAI(5) && !m.IsAI(0), "valid human and AI controls");
    Check(!m.HasPendingSessionStatements() && !m.GetActiveSession(), "initially empty");
    m.open = {{1, 0}, {3, 1}, {0, 2}};
    auto& s = m.open.front();
    Check(m.HasPendingSessionStatements() && !m.HasPendingSessionStatements(1, either),
          "global check reads open list even if no statements");
    Check(m.HasOpenSession(0, -1) && m.HasOpenSession(0, 1) && m.HasOpenSession(s.id) &&
          !m.HasOpenSession(2, 1) && !m.HasOpenSession(5, -1) && !m.HasOpenSession(15),
          "wildcard, pair and id filters");
    Check(m.FindOpenSession(0, 1) == &s && m.FindOpenSession(s.id) == &s &&
          !m.FindOpenSession(99) && !m.FindOpenSession(0, 3), "symmetric lookup");
    Check(m.GetOpenSessionCount(1) == 2 && m.GetOpenSessionCount(2) == 1 &&
          m.GetOpenSessionCount(4) == 0 && m.GetOpenSession(1)->from == 3 &&
          !m.GetOpenSession(3) && !m.GetOpenSession(UINT32_MAX), "open order and bounds");
    m.SetActiveSession(s.id);
    Check(m.GetActiveSession() == &s, "active by id");
    m.SetActiveSession(111);
    Check(!m.GetActiveSession(), "setting unknown id clears active");
    s.pending.push_back(Response{1, 0, 12});
    Check(s.HasPendingStatement(1, outgoing) && s.HasPendingStatement(0, incoming) &&
          s.HasPendingStatement(0, 17) && !s.HasPendingStatement(0, outgoing) &&
          s.HasPendingStatement(7, either), "session direction 2 bypasses player check");
    Check(m.HasPendingSessionStatements(1, outgoing) && !m.HasPendingSessionStatements(3, either) &&
          m.HasPendingSessionStatements(0, 1, incoming) && m.HasPendingSessionStatements(1, 1, outgoing) &&
          !m.HasPendingSessionStatements(1, -1, either) && !m.HasPendingSessionStatements(1, 3, either),
          "pair requires both players in session without wildcard");
    Check(m.HasOpenControlSession(0) && m.HasOpenControlSession(1) && !m.HasOpenControlSession(-1) &&
          m.HasPendingControlStatements(1, outgoing) && m.HasPendingControlStatements(0, incoming) &&
          !m.HasPendingControlStatements(0, outgoing), "control check visits each endpoint");
    m.players.clear();
    Check(!m.HasOpenControlSession(0) && !m.HasPendingControlStatements(1, outgoing) &&
          m.HasPendingControlStatements(-1, outgoing) && m.HasPendingControlStatements(-1, incoming),
          "only pending statement wildcard bypasses validity");
}

void TestValidation() {
    GameCore::Diplomacy::Manager m = Game();
    m.open = {{1, 0}, {1, 2}, {7, 1}, {1, 3}, {1, 4}, {5, 1}};
    m.SetActiveSession(MakeID(1, 2));
    for (auto& s : m.open) s.pending.push_back(Response{s.from, s.to, 1});
    auto& queued = *m.FindOpenSession(1, 3);
    queued.queued.push_back(Response{1, 3, 3});
    auto& retained = *m.FindOpenSession(1, 4);
    retained.pending.push_back(Response{4, 1, 2});
    // A second empty session is abandoned after, never during, validation.
    m.open.push_back({1, 6});
    std::vector<Int> order;
    m.valid = [&](const GameCore::Diplomacy::Statement::Instance& s) {
        Check(m.open.size() == 7, "abandonment deferred until after validation");
        order.push_back(s.to);
        return s.type == 2;
    };
    m.FindOpenSession(5, 1)->Validate(m);
    m.ValidatePending(5);
    Check(order.empty() && m.open.size() == 7, "invalid initiator leaves sessions alone");
    m.ValidatePending(1);
    Check(order == std::vector<Int>{0, 3, 4, 1} && m.open.size() == 5 &&
          !m.HasOpenSession(1, 0) && !m.HasOpenSession(1, 6) && m.closed.empty(),
          "skip active and other initiators, abandon empty sessions");
    Check(queued.pending.empty() && queued.HasQueuedStatements() && m.HasQueuedSession(3) &&
          m.HasQueuedSession(1) && !m.HasQueuedSession(0), "queued statements retained");
    Check(retained.pending.size() == 1 && retained.pending.front()->from == 4 &&
          m.GetActiveSession()->pending.size() == 1, "incoming can keep an inactive session open");
    m.valid = [](const GameCore::Diplomacy::Statement::Instance&) { return false; };
    retained.Validate(m);
    Check(retained.pending.empty(), "session validator erases invalid row");
    Check(!m.AbandonSession(queued.id, 3) && !m.AbandonSession(queued.id, 6) &&
          !m.AbandonSession(99, -1) && m.AbandonSession(queued.id, 0),
          "authority checks for abandonment");
    Check(m.AbandonSession(MakeID(1, 2), 2) && !m.GetActiveSession(),
          "AI can abandon active session");
}

void TestStatements() {
    auto m = Game();
    Check(m.IsDiplomacyAllowed(0) && !m.IsDiplomacyAllowed(4), "diplomacy capability and mask");
    m.diplomacy_enabled = false;
    Check(!m.RequestSession(Response{0, 1, 2}) && m.open.empty(), "disabled sessions");
    m.diplomacy_enabled = true;
    Check(!m.RequestSession(Response{3, 0, 1}), "non-major sender rejected");
    std::vector<Id> processed;
    m.process_statement = [&](const GameCore::Diplomacy::Statement::Instance& t, GameCore::Diplomacy::Session::Instance* session) {
        if (session) {
            Check(&*session->history.back() == &t, "history populated before dispatch");
        } else {
            Check(t.response == 0x7e9d1c4a, "AI default response");
        }
        processed.push_back(t.type);
    };
    Check(m.RequestSession(Response{1, 2, 7}) && processed == std::vector<Id>{7} &&
          m.open.empty(), "AI pair dispatches without a session");
    Id broadcasts = 0;
    m.broadcast_statement = [&](const GameCore::Diplomacy::Statement::Instance& s) {
        ++broadcasts;
        Check(m.FindOpenSession(s.session)->pending.back()->type == s.type,
              "pending before local broadcast");
    };
    Check(m.RequestSession(Response{0, 3, 8}) && !m.RequestSession(Response{0, 3, 9}) &&
          m.open.front().pending.front()->response == 0x7e9d1c4a && broadcasts == 1,
          "non-major receiver allowed, duplicate rejected");
    auto& s = m.open.front();
    Check(m.AddStatement(999, Response{3, 0, 11}) && !m.AddStatement(999, Response{0, 3, 12}) &&
          m.AddStatement(s.id, Response{0, 3, 10}) && broadcasts == 2,
          "remote human ignored, local sender requires session");
    Check(s.Add(Response{3, 0, 13, 42, 3}, m) && s.pending.back()->session == s.id &&
          s.pending.back()->initiator == 3 && s.pending.front()->initiator == 0 && broadcasts == 2,
          "stamp session and initialize missing initiator only");
    Check(!s.RemoveNextPendingStatement(0, -1, either) &&
          !s.RemoveNextPendingStatement(3, 1, outgoing) &&
          s.RemoveNextPendingStatement(3, -1, outgoing)->type == 13,
          "only outgoing, first matching pair");
    s.RemoveMatchingPendingStatement(Response{0, 5, 11});
    Check(s.pending.size() == 1 && s.pending.front()->type == 10,
          "match by sender alone");
    s.Process({}, m);
    s.Process(Response{0, 3, 14}, m);
    Check(s.pending.empty() && processed.back() == 14, "dispatch removes pending echo");
    s.AddToQueue({});
    Check(!s.ProcessQueue(m) && !s.HasQueuedStatements(), "empty queue");
    s.AddToQueue(Response{0, 3, 20});
    s.AddToQueue(Response{0, 3, 21});
    Check(!s.ProcessQueue(m) && processed.back() == 20 && s.queued.size() == 1,
          "one FIFO removal, returns false even on dispatch");
}

void TestProcessing() {
    GameCore::Diplomacy::Manager m = Game();
    std::vector<Id> trace;
    m.process_statement = [&](const GameCore::Diplomacy::Statement::Instance& t, GameCore::Diplomacy::Session::Instance*) {
        m.ever_alive.clear();
        trace.push_back(t.type);
    };
    m.players[2].alive = false;
    m.RequestSession(Response{1, 0, 10});
    m.RequestSession(Response{2, 0, 20});
    m.RequestSession(Response{0, 3, 30});
    Check(!m.ProcessPendingSessionStatement(1, 2, outgoing) &&
          !m.ProcessPendingSessionStatement(1, 0, incoming), "queue selection filters");
    m.ProcessPending();
    Check(trace == std::vector<Id>{20} && m.HasQueuedSession(1) &&
          m.HasPendingSessionStatements(0, outgoing) && !m.HasPendingControlStatements(1, outgoing),
          "snapshot ever-alive order, visit dead AI, leave humans pending");
    Check(m.GetActiveSession()->from == 2 && !m.ProcessStatement({}) &&
          !m.ProcessStatement(Response{2, 3, 33}), "reject null and unrelated local statements");
    Check(m.ProcessStatement(Response{1, 0, 11}) && m.FindOpenSession(1, 0)->queued.size() == 2,
          "queue while another session is active");
    std::vector<Id> reports;
    m.report_closed = [&](Id id) {
        Check(m.FindClosedSession(id) && !m.HasOpenSession(id), "closed before report");
        reports.push_back(id);
    };
    Check(!m.HandleCloseSession(2, 3) && !m.HandleCloseSession(8, -1) &&
          m.HandleCloseSession(2, 0) && trace == std::vector<Id>{20, 10},
          "close promotes first local AI session and processes one");
    m.Process();
    Check(trace.back() == 11 && m.GetActiveSession()->queued.empty(), "active session processes one");
    m.CloseAllOpenSessions();
    Check(m.open.empty() && m.closed.size() == 3 && reports == std::vector<Id>{2, 1, 3} &&
          !m.FindClosedSession(44), "ordered closures");
    Check(m.ProcessStatement(Response{1, 0, 41}) && m.GetActiveSession()->history.back()->type == 41,
          "create session on first local delivery");
    m.OnGameTurnEnded(8);
    m.OnGameTurnEnded(9);
    Check(m.open.empty() && reports.size() == 4 && !m.GetActiveSession(), "round end closes sessions");
    m.open = {{0, 3}, {0, 2}};
    m.local_player = -1;
    m.Process();
    Check(!m.GetActiveSession(), "no local user");
    m.local_player = 0;
    m.Process();
    Check(m.GetActiveSession()->to == 2, "automatic promotion skips humans");
    Check(m.AddStatement(2, Response{2, 0, 55}) && m.ProcessPendingSessionStatement(2, 0, outgoing) &&
          trace.back() == 55, "specific peer delivery");
}

void TestMultiplayer() {
    GameCore::Diplomacy::Manager m = Game();
    m.any_multiplayer = true;
    std::vector<bool> notifications;
    m.notify = [&](const GameCore::Diplomacy::Statement::Instance&, bool deliver) { notifications.push_back(deliver); };
    m.open = {{1, 2}, {1, 0}, {3, 0}};
    Check(!m.ProcessStatement(Response{1, 2, 4}) && !m.HasOpenSession(1, 2),
          "remote pair notifies then abandons");
    Check(m.ProcessStatement(Response{1, 0, 5}) && !m.HasOpenSession(0, 1),
          "mixed incoming requires matching active session");
    Check(m.ProcessStatement(Response{3, 0, 6}) && m.HasOpenSession(0, 3) && !m.GetActiveSession(),
          "remote human lacks abandonment authority");
    Check(m.ProcessStatement(Response{0, 3, 7}) && m.GetActiveSession()->history.size() == 1 &&
          m.ProcessStatement(Response{3, 0, 8}) && m.GetActiveSession()->history.size() == 2,
          "human sender then active human reply");
    Check(m.ProcessStatement(Response{0, 2, 9}) && m.HasQueuedSession(2),
          "local sender mixed delivery behind another session");
    m.SetActiveSession(2);
    Check(m.ProcessStatement(Response{2, 0, 10}) && m.GetActiveSession()->history.size() == 1,
          "active mixed reply");
    m.players.at(0).active = false;
    Check(m.ProcessStatement(Response{2, 0, 11}) && !m.HasOpenSession(0, 2),
          "inactive local turn cannot accept mixed reply");
    Check(notifications == std::vector<bool>{false, false, false, false, true, true, true, false},
          "notification flag in each routing branch");
}

void TestActions() {
    GameCore::Diplomacy::Manager m = Game();
    Simulation::Diplomacy::ActionValue a{0, 1, 111}, b{1, 0, 111}, c{0, 1, 222};
    Check(!m.HasPendingActions(), "empty actions");
    m.actions = {a, c, a};
    Check(m.HasPendingActions() && m.HasPendingAction(1, incoming) &&
          !m.HasPendingAction(0, incoming) && m.HasPendingAction(0, outgoing) &&
          m.HasPendingAction(1, either) && !m.HasPendingAction(2, either) &&
          !m.HasPendingAction(1, 3), "action directions reject invalid modes");
    m.RemovePendingAction(b);
    m.RemovePendingAction(a);
    Check(m.actions == std::vector<PendingAction>{c, a}, "remove first exact action only");
    std::vector<Id> processed, sent;
    m.process_action = [&](Simulation::Diplomacy::ActionValue action) {
        Check(m.actions.size() == 1, "remove action before dispatch");
        processed.push_back(action.type);
    };
    m.broadcast_action = [&](Simulation::Diplomacy::ActionValue, Id flags) { sent.push_back(flags); };
    Check(!m.ProcessAction({}) && m.ProcessAction(a) && processed == std::vector<Id>{111},
          "failed decode leaves pending untouched");
    m.deals_enabled = false;
    Check(m.IsActionAllowed(0x44001a67, 4) && !m.IsActionAllowed(111, 4) &&
          m.IsActionAllowed(0x84e9dc8a, 2) && !m.IsActionAllowed(0x84e9dc8a, 6) &&
          !m.SendAction(Simulation::Diplomacy::ActionValue{0, 1, 0x84e9dc8a}) && !m.SendAction({}), "allow masks");
    m.network = true;
    Check(m.IsActionAllowed(0x84e9dc8a, 0), "network mode");
    m.hotseat = true;
    Check(!m.IsActionAllowed(0x84e9dc8a, 0), "hotseat takes precedence");
    Check(m.SendAction(a) && m.SendAction(b) && m.SendAction(b, 2) &&
          m.SendAction(Simulation::Diplomacy::ActionValue{1, 2, 333}) && m.SendAction(Simulation::Diplomacy::ActionValue{3, 1, 444}) &&
          m.SendAction(Simulation::Diplomacy::ActionValue{3, 0, 555}), "message routing");
    m.synchronous = true;
    Check(m.SendAction(Simulation::Diplomacy::ActionValue{3, 1, 666}) && sent == std::vector<Id>{0, 2, 0, 0} &&
          processed == std::vector<Id>{111, 111, 333} && m.actions.front() == c,
          "reverse flag changes routing, synchronous permits remote human broadcasts");
}

struct Notices : Simulation::NotificationEffects {
    GameCore::Reporting::Notification::PlayerNotifications a{}, b{};
    std::vector<Int> dismissed;
    void Added(Int, const GameCore::Reporting::Notification::Instance&) override {}
    void Activated(Int, const GameCore::Reporting::Notification::Instance&, bool) override {}
    void Dismissed(Int player, const GameCore::Reporting::Notification::Instance&) override { dismissed.push_back(player); }
    void LocalBlockingChanged(Int, Int) override {}
};

void TestNotices() {
    Check(ConvertAIDiplomaticActionID(0x00eb1858) == 0x84e9dc8a &&
          ConvertAIDiplomaticActionID(0x03d12c08) == 0x84e9dc8a &&
          ConvertAIDiplomaticActionID(0x79083542) == 0x44001a67 &&
          ConvertAIDiplomaticActionID(0xe6955567) == 0xc0b4a8bf &&
          ConvertAIDiplomaticActionID(0xf18dfd9a) == 0xb4f9542d &&
          ConvertAIDiplomaticActionID(0xa9b9dcbf) == 0x95fde458 &&
          ConvertAIDiplomaticActionID(0x6932036b) == 0xcae88246 &&
          ConvertAIDiplomaticActionID(0x1ec6b6b0) == 0xc08d3473 &&
          ConvertAIDiplomaticActionID(0xd836ccfc) == 0xe7bac8f1 &&
          ConvertAIDiplomaticActionID(1) == UINT32_MAX, "AI hash translation");
    GameCore::Diplomacy::Manager m = Game();
    Notices n;
    auto& a = m.players.at(0);
    auto& b = m.players.at(1);
    a.notifications = &n.a;
    b.notifications = &n.b;
    m.notification_effects = &n;
    constexpr Id deal = 0x00eb1858;
    Check(!DealRequiresResponse(2) && DealRequiresResponse(3) && DealRequiresResponse(4) &&
          DealRequiresResponse(5) && DealRequiresResponse(6) && DealRequiresResponse(7) &&
          !DealRequiresResponse(8), "deal response proposal range");
    auto& record = n.a.records.emplace_back();
    record.type = 0xe661da67;
    record.id = 4;
    a.notices[4] = {1, 0x84e9dc8a, 5};
    Check(m.HasDirectionalNotification(deal, 0, -1) && !m.HasDirectionalNotification(deal, 0, 2) &&
          m.HasPendingNotificationForAction(deal, 1, 0) && m.HasPendingDeal(0, outgoing) &&
          !m.HasPendingDeal(1, incoming), "wildcard restricted to owner notification list");
    Check(!m.HasPendingNotificationForAction(0x4802dde8, 1, 0) &&
          m.HasPendingNotificationForAction(0xd6c8e272, 0, 1),
          "special actions test absence on both sides");
    a.notices[4].proposal = 3;
    Check(m.HasDirectionalNotification(0x4802dde8, 0, 1) &&
          !m.HasDirectionalNotification(0xd6c8e272, 0, 1), "non-five proposal reverses test");
    b.alive = false;
    Check(m.HasPendingDealBetween(1, 0), "second live player can supply notification");
    a.alive = false;
    Check(!m.HasPendingDealBetween(1, 0), "both dead");
    m.RemoveNotifications(1, 0);
    a.alive = true;
    a.notices[4].expired = true;
    Check(!m.HasPendingDeal(0, either), "expired");
    a.notices[4].expired = false;
    a.notices[4].proposal = 2;
    Check(!m.HasPendingDeal(0, either), "statement no longer pending");
    a.notices[4].proposal = 3;
    record.locks = 1;
    m.RemoveDirectionalNotification(deal, 0, 1, 4);
    Check(!record.dismissed && !m.HasPendingDeal(0, either), "excluded id and locked query");
    m.RemoveDirectionalNotification(deal, 0, 1, {});
    Check(record.dismissed && n.dismissed == std::vector<Int>{0}, "removal can dismiss locked entry");
    n.a.records.push_back({.type = 0xe661da67, .id = 5});
    n.b.records.push_back({.type = 0xe661da67, .id = 6});
    a.notices[5] = {1, 0x44001a67};
    b.notices[6] = {0, 0x44001a67};
    Check(m.HasDirectionalNotification(0x79083542, 0, 1) && !m.HasPendingDeal(0, either),
          "match converted action");
    m.RemovePendingNotificationsForAction(0x79083542, 1, 0);
    Check(n.dismissed == std::vector<Int>{0, 1, 0}, "removal checks both directions");
    for (Id id : {7, 8, 9}) {
        n.a.records.push_back({.type = 0xe661da67, .id = id});
        a.notices[id] = {1, 0x84e9dc8a, 4};
    }
    m.RemoveNotifications(0, 1);
    Check(n.dismissed.size() == 5 && m.HasPendingDeal(0, either), "one removal per action hash");
    m.RemoveNotifications(1, 0);
    Check(n.dismissed.size() == 6 && !m.HasPendingDeal(0, either), "remaining notice removed");
}

void TestDeals() {
    using namespace Simulation::Deals;
    auto m = Game();
    m.pending_deals = {{0, 1}, {0, 2}, {0, 1}};
    Check(m.HasPendingDeal(0, incoming) && !m.HasPendingDeal(1, either) &&
          m.HasPendingDealBetween(0, 2) && !m.HasPendingDealBetween(0, 3),
          "deal direction ignored and sender matched even before alive check");
    m.RemovePendingDeal(1, 0);
    m.RemovePendingDeal(0, 1);
    Check(m.pending_deals.size() == 2 && m.pending_deals.front().second == 2,
          "first directed match only");
    GameCore::Player::Treasury first{0}, second{1};
    Simulation::TreasuryInputs g0, g1;
    GameCore::Player::Resources r0{Simulation::Economic{100}, {}}, r1{Simulation::Economic{100}, {}};
    GameCore::AI::ValueManager definitions{};
    definitions.resources.resize(3);
    Context ctx;
    ctx.definitions = &definitions;
    ctx.players.emplace(0, Player{first, g0, r0});
    ctx.players.emplace(1, Player{second, g1, r1});
    GameCore::Diplomacy::Deal::Manager deals{ctx};
    GameCore::Diplomacy::Deal::Instance proposal{ctx, 0, 1};
    proposal.gift = true;
    auto& gold = DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(proposal, 0, 1, 0, 4);
    gold.parameters[99] = {3, 0xdeadbeef};
    DealTermSetup::AppendResource(proposal, 1, 0, 3, 1, 2).parent_id = gold.id;
    GameCore::Diplomacy::Deal::Instance copied{ctx, 1, 0};
    AssignDeal(copied, proposal);
    Check(&AssignDeal(copied, copied) == &copied && copied.first == 0 && copied.second == 1 &&
          copied.gift && copied.items.front().get() != &gold && copied.items.back()->deal == &copied &&
          copied.items.back()->parent_id == gold.id &&
          dynamic_cast<GameCore::Diplomacy::Deal::Item::Resources&>(*copied.items.back()).resource == 2, "owned proposal copy");
    proposal.enacted = true;
    gold.enacted_turn = 4;
    AssignDeal(copied, proposal);
    Check(copied.gift && copied.items.size() == 2 && copied.enacted &&
          copied.items.front()->enacted_turn == 4 && copied.items.front()->deal == &copied,
          "assignment preserves the active deal and term stamp");
    gold.enacted_turn = -1;
    proposal.enacted = false;
    Check(!SetWorkingDeal(deals, Direction::outgoing, 0, 2, proposal), "unknown player");
    auto* outgoing_deal = SetWorkingDeal(deals, Direction::outgoing, 0, 1, proposal);
    Check(outgoing_deal->items.size() == 2 && outgoing_deal->items.front()->parameters == gold.parameters,
          "working deal retains typed proposal parameters");
    gold.parameters.clear();
    Check(outgoing_deal->items.front()->parameters.at(99).bits == 0xdeadbeef,
          "working deal owns its copy");
    proposal.RemoveItem(1);
    Check(m.ProcessDeal(8, 0, 1, proposal, false, deals) == 8 && m.pending_deals.size() == 1 &&
          outgoing_deal->items.size() == 2, "withdrawal clears pending and leaves working slots");
    m.ai_process_deal = [&](Int action, const GameCore::Diplomacy::Deal::Instance& d, bool flag) {
        Check(action == 2 && flag && &d == &proposal && outgoing_deal->items.size() == 1 &&
              deals.GetWorkingDeal(Direction::incoming, 1, 0)->items.front()->GetAmount() == 4,
              "both slots updated before AI");
        return 17;
    };
    Check(m.ProcessDeal(2, 0, 1, proposal, true, deals) == 17, "AI return");
    m.players.at(1).alive = false;
    Check(m.ProcessDeal(12, 0, 1, proposal, false, deals) == 8, "dead recipient bypasses AI");
    m.players.at(1).alive = true;
    m.players.at(1).ai = false;
    Check(m.ProcessDeal(1, 0, 1, proposal, false, deals) == 8 &&
          deals.next_id == 1000 && outgoing_deal->items.size() == 1 &&
          second.GetGoldBalance() == 0, "failed enactment still returns 8 and retains working slots");
    first.SetGoldBalance(9 * 256);
    Check(m.ProcessDeal(1, 0, 1, proposal, false, deals) == 8 &&
          first.GetGoldBalance() == 5 * 256 && second.GetGoldBalance() == 4 * 256 &&
          deals.next_id == 1001 && !proposal.enacted, "acceptance enacts independent copy");
}

void TestPeaceExclusion() {
    GameCore::AI::TradeItem empty;
    Check(empty.GameTurn == 0 && int(empty.OtherPlayer) == -1 && empty.ItemType == UINT32_MAX &&
          empty.ItemSubType == UINT32_MAX && empty.ItemValue == UINT32_MAX, "default trade item");
    GameCore::Player::Diplomacy player;
    GameCore::AI::Diplomatic ai;
    ai.relations = &player;
    ai.SetExcludedItem(3, 1, 2);
    player.NeverMakePeaceWith(7, ai);
    player.NeverMakePeaceWith(7, ai);
    Check(ai.excludedItems().size() == 3 && int(ai.excludedItems()[0].OtherPlayer) == 3 &&
          ai.excludedItems()[0].ItemType == 1 && ai.excludedItems()[0].ItemSubType == 2 &&
          !player.at_war[7], "append diplomatic exclusions without changing war state");
    for (int i : {1, 2}) {
        const auto& item = ai.excludedItems()[i];
        Check(int(item.OtherPlayer) == 7 && item.ItemType == 0x8bbf84cc &&
              item.ItemSubType == 0x209afa81 && item.GameTurn == 0 && item.ItemValue == UINT32_MAX,
              "repeated peace exclusion preserves constructor defaults");
    }
}

void TestMessages() {
    auto m = Game();
    GameCore::Player::Diplomacy p;
    p.player = 0;
    p.manager = &m;
    std::vector<Message> sent;
    p.sent = [&](Message msg) { sent.push_back(msg); };
    constexpr Id reason = 0xfd477c47;
    Check(GetPromiseType(reason) == 0x9c55a0d8 && GetPromiseType(0xbdc2fdab) == 0xfadf5055 &&
          GetPromiseType(0x7e1dc89c) == 0xef5ea8c1 && GetPromiseType(0x20592d83) == 0xc298a89c &&
          GetPromiseType(0x9ba93cc2) == 0x1347b09f && GetPromiseType(0) == UINT32_MAX,
          "promise type mapping");
    p.promise_costs = {{0x9c55a0d8, 3}, {0, 2}, {0x9c55a0d8, 7}};
    p.favor = 9;
    Check(!p.HasFavorFor(reason) && p.HasFavorFor(7), "sum all matching costs only");
    p.SendWarningTo(1, reason, false);
    p.favor = 10;
    p.at_war[1] = true;
    p.SendKudoTo(1, reason, true);
    p.SendWarningTo(1, reason, false);
    p.at_war[1] = false;
    p.allied[1] = true;
    p.SendWarningTo(1, reason, false);
    Check(sent.empty() && p.messages.empty(), "suppressed messages do not retry");
    p.SendKudoTo(1, reason, true);
    const auto& k = *m.open.front().pending.front();
    Check(k.type == 0x601660d6 && k.ai_state == 3 && k.reason == reason && sent.size() == 1,
          "allied kudo");
    p.SendWarningTo(2, reason, false);
    const auto& w = *m.open.back().pending.front();
    Check(w.type == 0x379ac48b && w.ai_state == 4 && w.reason == reason && sent.size() == 2 &&
          p.favor == 10, "warning on exact favor threshold");
    p.SendKudoTo(2, 8, false);
    p.SendWarningTo(2, 9, true);
    Check(std::ranges::equal(p.messages, std::vector<GameCore::Player::MessageData>{{true, 2, 8, false}, {false, 2, 9, true}}),
          "duplicate session queues both retries");
}

void TestTurn() {
    auto m = Game();
    GameCore::Player::Diplomacy p;
    Check(!p.state && p.player == -1 && p.SubscriptionCount() == 0 && p.messages.empty() &&
          p.blackboard.trackers.empty() && !p.blackboard.player, "diplomacy construction precedes initialization");
    auto& board = p.GetBlackboard();
    board.SetBool(3, 4, 5, true);
    Check(&board == &p.EditBlackboard() && p.blackboard.GetBool(3, 4, 5), "mutable owned blackboard");
    p.player = 0;
    p.manager = &m;
    p.alive_majors = {2, 1, 3};
    p.met[1] = p.met[2] = true;
    p.at_war[2] = true;
    p.weariness[1] = 9;
    p.weariness[2] = 4;
    p.weariness[3] = 12;
    p.decay_war = 3;
    p.decay_peace = 5;
    p.DoWarWearinessDecay();
    Check(p.GetWarWearinessFrom(1) == 4 && p.GetWarWearinessFrom(2) == 1 &&
          p.GetWarWearinessFrom(3) == 12, "war, peace and unmet decay");
    p.ChangeWarWearinessFrom(63, std::numeric_limits<Int>::max());
    p.ChangeWarWearinessFrom(63, 1);
    p.ChangeWarWearinessFrom(-1, 6);
    p.ChangeWarWearinessFrom(64, 6);
    Check(!p.GetWarWearinessFrom(63) && !p.GetWarWearinessFrom(-1) &&
          !p.GetWarWearinessFrom(64), "signed wrap then clamp, range checks");
    p.denounce_limit = 5;
    Check(!p.HasDenounced(1) && p.GetDenouncedTurn(1) == -1, "default denouncement");
    p.denounced_turn[0] = 0;
    p.denounced_turn[1] = 2;
    p.denounced_turn[2] = 0;
    p.denounced_turn[3] = 3;
    p.DoTurn(5);
    Check(p.HasDenounced(2), "nonpositive cutoff");
    p.messages.push_back({true, 1, 10, false});
    p.messages.push_back({false, 1, 11, true});
    p.messages.push_back({true, 2, 12, true});
    std::string trace;
    p.update_blackboard = [&] { trace += 'B'; p.weariness[1] = 8; };
    p.apply_weariness = [&] {
        Check(p.weariness[1] == 3 && !p.weariness[2], "decay between callbacks");
        trace += 'W';
    };
    p.denouncement_expired = [&](Int other) {
        Check(!p.HasDenounced(other), "clear before signal");
        trace += char('0' + other);
    };
    p.sent = [&](Message msg) {
        Check(p.messages.empty(), "original retry vector cleared before dispatch");
        trace += msg.kudo ? 'K' : 'S';
    };
    GameCore::Game::DiplomaticRelations relations{4};
    relations.players[0] = &p;
    GameCore::Player::Diplomacy peers[3];
    for (Int id = 1; id < 4; ++id) {
        peers[id - 1].player = id;
        relations.players[id] = &peers[id - 1];
    }
    relations.SetHasMet(0, 2, 1);
    relations.SetHasMet(0, 1, 1);
    GameCore::Player::Treasury money{0};
    Simulation::TreasuryInputs income;
    GameCore::Player::Resources stock{Simulation::Economic{100}, {}};
    Simulation::Deals::Context game;
    std::array<Int, 4> treaty_alive{0, 1, 2, 3};
    Simulation::Deals::Treaties treaties{relations, {}, {}, treaty_alive};
    game.treaties = &treaties;
    for (Int player : treaty_alive)
        game.players.emplace(player, Simulation::Deals::Player{money, income, stock});
    Simulation::Diplomacy::WarContext wars{game};
    ProposalEffects proposals{wars};
    DiplomaticActions actions{m, proposals};
    actions.Bind();
    const auto validate = wars.action_valid;
    Int action_calls = 0;
    wars.action_valid = [&](Int owner, Int action, Int target, bool first, bool skip_denouncement,
                            bool skip_state, Fields* reasons, bool notifications) {
        if (action_calls == 0) Check(trace == "BW21K", "casus-belli query follows message retries");
        if (action_calls == 18) Check(trace == "BW21KBW3S", "next casus-belli scan still runs last");
        Check(owner == 0 && (target == 1 || target == 2), "casus-belli query uses met majors");
        ++action_calls;
        return validate(owner, action, target, first, skip_denouncement, skip_state, reasons, notifications);
    };
    p.DoTurn(8);
    Check(trace == "BW21K" && action_calls == 18 && p.GetDenouncedTurn(3) == 3 && p.HasDenounced(0) &&
          std::ranges::equal(p.messages, std::vector<GameCore::Player::MessageData>{{false, 1, 11, true}}) &&
          m.open.front().pending.front()->type == 0x3bde59e3,
          "strict cutoff in major order, retry failures survive to next turn");
    m.AbandonSession(1, -1);
    p.DoTurn(9);
    Check(trace == "BW21KBW3S" && action_calls == 36 && p.messages.empty() &&
          m.open.front().pending.front()->type == 0x8e012493, "retry succeeds next activation");
    p.ResetDenouncement(-1);
    Check(p.HasDenounced(0), "reset sentinel ignored");
    p.ResetDenouncement(0);
    Check(!p.HasDenounced(0), "reset valid player");
}

void TestSafeKeyName() {
    Simulation::Diplomacy::MessageRegistry registry;
    registry.RegisterName("OPEN_BORDERS");
    Check(std::string_view(GameCore::Diplomacy::Manager::GetSafeKeyName(
              registry, GameCore::Utilities::MakeHash("OPEN_BORDERS"))) == "OPEN_BORDERS",
          "registered diplomacy key name");
    Check(std::string_view(GameCore::Diplomacy::Manager::GetSafeKeyName(registry, 0xdeadbeefu)) == "Unknown",
          "missing diplomacy key falls back to Unknown");
}

} // namespace

int main() {
    try {
        TestRecords();
        TestQueries();
        TestValidation();
        TestStatements();
        TestProcessing();
        TestMultiplayer();
        TestActions();
        TestNotices();
        TestDeals();
        TestPeaceExclusion();
        TestMessages();
        TestTurn();
        TestSafeKeyName();
    } catch (const std::exception& ex) {
        std::cerr << ex.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2911240 Manager::GetKeyNameOrNumber
// XP2 test 0x2912270 Manager::Log
// XP2 test 0x2912990 Manager::Log
// XP2 test 0x2912fe0 Manager::Log
// XP2 test 0x2914040 Manager::FindTextKey
// XP2 test 0x29143a0 Manager::FindReasonTextKey
// XP2 test 0x2914760 Manager::FindReasonAgendaTextKey

// XP2 test 0x29187a0 Instance::GetDefaultNotificationText
// XP2 test 0x2918960 Instance::GetDefaultNotificationText


// XP2 test 0x2ab8ba0 IncursionData::toString

// XP2 test 0x2ab8b40 PromiseData::toString
