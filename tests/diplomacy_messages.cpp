#include "c6/diplomacy_messages.hpp"
#include "c6/visibility.hpp"
#include "c6/treaty_terms.hpp"
#include "c6/war_declaration.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6::diplomacy;
using c6::messages::DiplomacyAction;
using c6::messages::DiplomacySession;
using c6::messages::DiplomacyStatement;
using c6::messages::Encode;
using c6::PlotCoord;
constexpr Id neutral = 0xd69a0de2, exchange = 0xd6b6fe21, response = 0x07b76848;
constexpr Id delegation = 0xc08d3473;

void Check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

std::string Words(std::initializer_list<Id> words) {
    std::string bytes;
    for (Id word : words)
        for (int i = 0; i < 32; i += 8) bytes += char(word >> i);
    return bytes;
}

template<class T>
void Body(T& decoded, const T& source, const std::string& bytes) {
    std::ostringstream out;
    source.PutInBufferBody(out);
    Check(out.str() == bytes && Encode(source) == Words({T::type}) + bytes, "encoded body");
    std::istringstream in(bytes);
    decoded.SetFromBufferBody(in);
    Check(in.peek() == EOF && Encode(decoded) == Encode(source), "complete body read");
}

void TestStreams() {
    DiplomacyStatement statement;
    auto first = DiplomacyStatement::CreateMessage();
    Check(statement.fields.empty() && !first->GetUnreadiesTurn() &&
          first->GetInstanceName() == "DiplomacyStatement", "statement prototype");
    Fields fields{{9, -1}, {3, 0xf1234567u}, {1, PlotCoord{5, -7}}};
    statement.Init(3, 1, fields);
    fields.clear();
    Body(*first, statement, Words({3, 1, 3, 9, 2, 0, 0, UINT32_MAX, 3, 3, 0, 0, 0xf1234567,
                                 1, 13, 0x01000001, 8, 5, Id(-7)}));
    Check(Encode(DiplomacyStatement{3, 1, first->fields}) == Encode(statement), "copy fields");
    const ActionFields nested{{7, true}, {2, -1}};
    Body(*first, DiplomacyStatement{3, 1, {{0x88916b23, nested}}},
         Words({3, 1, 1, 0x88916b23, 10, 0x05000000, 0, 2, 2, 2, 0, 0, UINT32_MAX, 7, 1, 0, 0, 1}));
    Statement meeting{0, 1, neutral};
    meeting.hospitality_city = {3, 4};
    statement.Init(meeting);
    Check(statement.fields.size() == 15 && statement.from == 0 && statement.to == 1 &&
          DiplomacyStatement(meeting).fields.size() == 12, "instance initialization upserts");
    DiplomacyAction action;
    auto second = DiplomacyAction::CreateMessage();
    Check(action.fields.empty() && second->GetUnreadiesTurn() &&
          second->GetInstanceName() == "DiplomacyAction", "action prototype");
    ActionFields map{{9, true}, {3, Fields{{77, Id(42)}}}};
    action.Init(1, 2, map);
    Body(*second, action, Words({1, 2, 2, 3, 22, 0x41000000, 0, 1, 77, 3, 0, 0, 42,
                                 9, 1, 0, 0, 1}));
    Check(Encode(DiplomacyAction{1, 2, map}) == Encode(action), "ordered action map");
    const auto result = Action::CreateResult(meeting);
    action.Init(result);
    Check(action.fields.size() == 10 && action.from == 0 && action.to == 1 &&
          DiplomacyAction(result).fields.size() == 8, "action instance initialization");

    DiplomacySession session;
    auto third = DiplomacySession::CreateMessage();
    Check(session.actor == -1 && session.command == 0x3dc84696 && !third->GetUnreadiesTurn() &&
          third->GetInstanceName() == "DiplomacySession", "session prototype");
    Body(*third, DiplomacySession{7}, Words({7, 0x3dc84696, UINT32_MAX, 0, 0}));
    session.Init(2, close_command, 0);
    Check(Encode(session) == Encode(DiplomacySession{2, close_command, 0}), "explicit command");
    session.parameters = {{8, false}};
    session.statement = {{7, 1}};
    Body(*third, session, Words({2, close_command, 0, 1, 8, 1, 0, 0, 0, 1, 7, 2, 0, 0, 1}));
    third->Init(restore_command, meeting);
    Check(third->actor == 0 && third->id == 1 && third->statement.size() == 13 &&
          third->parameters.size() == 1 && DiplomacySession(restore_command, meeting).statement.size() == 12,
          "restore fills second map");
    for (auto bytes : {Words({3, 4, 1, 9, 2}), Words({3, 4, UINT32_MAX}),
                       Words({3, 4, 1, 9, 6, 0, 0, 1})}) {
        std::istringstream in(bytes);
        try {
            statement.SetFromBufferBody(in);
        } catch (const std::runtime_error&) { continue; }
        throw std::runtime_error("accepted short or unsupported variant");
    }
}

void TestStatementFields() {
    Check(IsValidStatementType(neutral) && IsValidStatementType(response) &&
          !IsValidStatementType(5) && !CreateStatement(5) && !CreateStatement(5, 2, 1), "statement registry");
    Check(CreateStatement(neutral)->session == UINT32_MAX, "unset session");
    auto s = CreateStatement(neutral, 1, 0).value();
    s.session = 1;
    s.hospitality_city = {4, 5};
    s.from_mood = 20;
    s.to_mood = 21;
    s.initiator = 1;
    s.response = initial;
    s.ai_state = 4;
    s.reason = 23;
    Fields fields;
    s.ToVariants(fields);
    Check(fields == Fields{{0xbaef29be, neutral}, {0x1226a98f, 0xb6fa1284u}, {0x381588cb, 1},
                          {0x9c594aff, 1}, {0x18383f56, 0}, {0x7f30e862, 1u}, {0xb387e941, 20u},
                          {0x47ed08aa, 21u}, {0x9bba1fc1, initial}, {0xec12c74a, 4u},
                          {0xaa26a82a, 23u}}, "base statement order, types and values");
    Statement copy{5, 6, 1};
    copy.FromVariants(fields);
    copy.FromVariants({{0x1226a98f, 42u}});
    Check(copy.type == neutral && copy.from == 1 && copy.to == 0 && copy.session == 1 &&
          copy.subtype == 42 && copy.reason == 23 && copy.ai_state == 4, "sparse overlay");
    Session session{1, 0};
    session.history = {{1, 0, 404}, s, {0, 1, 77}};
    Check(session.GetResponseStatement(0)->type == neutral && !session.GetResponseStatement(4) &&
          session.GetStatementCount(0, outgoing) == 1 && session.GetStatementCount(0, incoming) == 2 &&
          session.GetStatementCount(42, either) == 3, "response search and count");
    s.MeetingToVariants(fields, &session);
    Check(fields.size() == 14 && !std::get<bool>(fields[11].second) &&
          std::get<Id>(fields[12].second) == 3 && fields[13].first == 0xa005ae08, "report fields");
    copy.MeetingFromVariants(fields);
    Check(copy.hospitality_city == PlotCoord{4, 5}, "meeting coordinate");
    auto reply = s.MakeResponse(positive);
    Check(reply.type == neutral && reply.from == 0 && reply.to == 1 && reply.initiator == 1 &&
          reply.response == positive && reply.subtype == s.subtype && reply.from_mood == 21 &&
          reply.to_mood == 20 && reply.ai_state == -1 && reply.hospitality_city == s.hospitality_city,
          "reverse endpoints and moods, preserve city");
    Check(s.MakeResponse(1, 12).subtype == 12 && s.MeetingResponse(3, 9, {}).response == 3 &&
          s.MakeResponse(7, 2, Statement{0, 0, 17}).type == 17, "response overloads");
    Statement plain{0, 1, response};
    Check(plain.MakeResponse(12).to == 0 && plain.MakeResponse(13, 99).subtype == 99,
          "base response");
}

void TestActionFields() {
    Check(!CreateAction(55) && !CreateAction(55, 0, 1) && CreateAction(delegation)->to == -1,
          "unregistered and default action");
    auto a = CreateAction(delegation, 0, 1).value();
    a.flags = 3;
    a.ai_state = 4;
    a.reason = 77;
    a.subtype = 42;
    ActionFields fields;
    a.ToVariants(fields);
    Check(fields == ActionFields{{0xecdf8382, delegation}, {0x4d66d1e2, 42u}, {0x9c594aff, 0},
                                 {0x18383f56, 1}, {0x068cc46e, 3u}, {0xec12c74a, 4u},
                                 {0xaa26a82a, 77u}}, "action keys");
    Action copy{-1, -1, 0};
    copy.FromVariants(fields);
    Check(copy == a, "base action");
    a.enabled = true;
    a.DelegationToVariants(fields);
    copy.DelegationFromVariants(fields);
    Check(copy == a && std::get<bool>(fields.at(0x0a653b30)), "delegation flag");
    a.alternate = true;
    a.FriendToVariants(fields);
    copy.FriendFromVariants(fields);
    Check(copy == a && std::get<bool>(fields.at(0xff452b8e)), "friend flags");
    a.parameter = 4;
    a.duration = 8;
    a.PromiseToVariants(fields);
    copy.PromiseFromVariants(fields);
    Check(copy == a && std::get<Int>(fields.at(0x64540af5)) == 1, "promise uses integer");
    const std::vector<Id> wars{0x80123456};
    Check(WarTypeHash(0, wars) == wars.front() && WarTypeHash(1, wars) == UINT32_MAX &&
          WarTypeHash(0x800, wars) == 0x800, "war index and passthrough");
    a.parameter = 0;
    a.WarToVariants(fields);
    copy.WarFromVariants(fields, wars);
    Check(Id(copy.parameter) == wars.front() && copy.alternate, "resolve war definitions");

    Statement s{1, 0, exchange};
    auto result = Action::CreateResult(s);
    fields.clear();
    result.ResultToVariants(fields);
    Action restored{-1, -1, 0};
    restored.ResultFromVariants(fields);
    Check(restored == result && result.type == statement_result &&
          result.result == DiplomacyStatement(s).fields, "owned result payload");
}

struct Game : c6::TurnEffects {
    c6::Processor turns;
    c6::messages::Manager queue;
    Manager game;

    Game() {
        turns.new_game = turns.hotseat = turns.any_multiplayer = false;
        turns.active_count = 1;
        turns.phase = turns.local_player = game.local_player = 0;
        turns.players[0] = {.valid=true, .alive=true, .human=true, .major=true, .active=true};
        turns.players[1] = {.valid=true, .alive=true, .major=true};
        game.players[0].active = true;
        game.players[1].ai = true;
        game.ever_alive = {0, 1};
        queue.Initialize();
        queue.BindTurns(turns, *this);
        c6::messages::BindDiplomacy(queue, game, turns, *this);
    }

    std::vector<Id> approvals{};
    bool ApproveTurnUnready(Int player, Id reason) override {
        Check(player == 0, "unready owner");
        approvals.push_back(reason);
        return true;
    }
    void BeginPlayerTurn(Int) override {}
    void BeginWorldTurn(Int) override {}
    void BeginPhase(Int) override {}
    void DoTurnActivate(Int, bool) override {}
    void DoTurn(Int) override {}
    void DoInactiveAITurn(Int) override {}
    void ReportTurn(c6::TurnReport) override {}
    Int EndTurnBlockingState(Int, bool) override { return 0; }
    bool IsDoneTurn(Int) override { return false; }
    void DoSetTurnComplete(Int, Id) override {}
    bool DoAutomation(Int) override { return false; }
    void DoTurnDeactivate(Int) override {}
    void EndPhase(Int) override {}
    void EndPlayerTurn(Int) override {}
    void StartEndTurnTimer() override {}
    double EndTurnSeconds() const override { return 0; }
    void ReportRound(c6::RoundReport) override {}
    void BroadcastGameTurnComplete(c6::GameTurnComplete) override {}
    void EndWorldTurn(Int) override {}
    bool TestAutoPlayEndTurn() override { return false; }
    void ProcessPendingDiplomacy() override { throw std::logic_error("expected bound manager"); }
};

void TestRequests() {
    Game f;
    auto& m = f.game;
    Check(GetPlayer1FromID(0xffff0007) == 7 && GetPlayer2FromID(0xfffe0003) == 65534 &&
          m.GetSessionMemberType(1) == 1 && m.GetSessionMemberType(2) == -1 &&
          m.GetSessionMemberType(0) == 2 && m.GetSessionMemberType(0x10001) == 0, "packed players");
    Check(!m.RequestSession(0, 1, 4) && !m.AddStatement(1, 0, neutral) &&
          !m.AddResponse(1, 0, positive) && !m.AddCommand(1, 0, 0) && !m.CloseSession(1) &&
          !m.ProcessSession(1, 0, 0, {}), "missing type or session");
    m.players[1].alive = false;
    Check(!m.RequestSession(0, 1, neutral), "dead target");
    m.players[1].alive = true;
    m.players[1].major = false;
    Check(!m.RequestSession(0, 1, neutral), "minor target");
    m.players[1].major = true;
    Fields fields{{0x1226a98f, 99u}, {0x9bba1fc1, 8u}};
    Check(m.RequestSession(0, 1, neutral, &fields) && !m.RequestSession(1, 0, response), "request once");
    auto& s = m.open.front();
    Check(s.pending.front().response == 8 && s.pending.front().subtype == 99 &&
          s.pending.front().session == 1 && s.pending.front().initiator == 0 &&
          f.queue.HasPendingMessages(), "payload applied before adding to session");
    f.queue.ProcessMessages();
    Check(s.history.size() == 1 && s.pending.empty() && s.history.front().response == 8,
          "queued request reaches history");
    Check(s.AddStatement(1, response, &fields, m) && s.pending.back().to == 0 &&
          m.AddStatement(1, 0, response) && s.pending.back().to == 1, "choose other participant");
    f.queue.ProcessMessages();
    Check(s.history.size() == 3 && s.pending.empty(), "statement execution drains outgoing");
    Check(s.AddResponse(0, positive, &fields, m) && s.pending.back().response == positive &&
          s.pending.back().subtype == 99, "response uses history");
    Session empty{0, 1};
    Check(empty.AddResponse(1, 17, &fields, m) && empty.pending.back().type == response &&
          empty.pending.back().to == 0 && empty.pending.back().response == 17, "fallback response");
    s.Process(99, 0, fields);
    Check(m.ProcessSession(1, 99, 0, fields) && s.pending.size() == 1, "other commands no-op");
    Check(s.AddCommand(11, 0, &fields, m) && m.AddCommand(1, 12, 1) && s.Close(0, m) &&
          m.CloseSession(1) && !m.open.empty(), "commands wait for delivery");
    f.queue.ProcessMessages();
    Check(m.open.empty() && m.closed.size() == 1, "duplicate close");
    m.players[2].ai = true;
    Check(m.RequestSession(1, 2, response) && !m.open.front().pending.empty(),
          "typed request still queues between AI-controlled participants");
}

void TestDelivery() {
    Game f;
    auto& m = f.game;
    Statement s{1, 0, neutral};
    m.diplomacy_enabled = false;
    Check(!m.ProcessStatement(0, 1, DiplomacyStatement{s}.fields), "disabled statement rejected");
    m.diplomacy_enabled = true;
    Check(!m.ProcessStatement(1, 0, {}) && m.ProcessStatement(8, 9, DiplomacyStatement{s}.fields) &&
          m.open.front().history.back().from == 1, "embedded endpoints win");
    m.open.front().pending.push_back(s);
    DiplomacyStatement{}.Execute(m);
    Check(m.open.front().history.size() == 2 && !f.turns.players[0].turn_updates,
          "even rejected statement drains queue without turn update");
    std::vector<Action> actions;
    m.process_action = [&](Action a) { actions.push_back(a); };
    Action incoming{1, 0, delegation};
    incoming.enabled = true;
    incoming.flags = 4;
    m.actions = {{1, 0, delegation}, {0, 1, delegation}, incoming};
    Check(!m.ProcessAction(1, 0, {}) && !m.SendAction(1, 0, 7) &&
          m.ProcessAction(8, 9, DiplomacyAction{incoming}.fields) &&
          actions == std::vector{incoming} && m.actions.size() == 2 && m.actions.back() == incoming,
          "decoded action removes first key match irrespective of flags");
    Check(m.ProcessAction(1, 0, {{0xecdf8382, delegation}}) && actions.back().from == 1 &&
          actions.back().to == 0, "action falls back to outer endpoints");
    ActionFields parameters{{0x0a653b30, true}};
    Check(m.SendAction(0, 1, delegation, &parameters) && m.SendActionFrom(0, incoming, 1) &&
          !m.SendAction({}, 1) && m.SendAction(incoming, 1) && actions.back().flags == 5,
          "broadcast, sender override and immediate execution");
    f.queue.ProcessMessages();
    Check(actions.size() == 5 && actions[3].from == 0 && actions[3].enabled &&
          actions.back().from == 1 && actions.back().flags == 7 && f.turns.players[0].turn_updates == 2,
          "authority bit preserves gameplay endpoints");
    DiplomacyAction{}.Execute(m, f.turns, f);
    Check(f.turns.players[0].turn_updates == 3, "action rejection still runs game update");
    DiplomacySession{1, close_command, 0}.Execute(m, f.turns, f);
    Check(f.turns.players[0].turn_updates == 3 && m.closed.size() == 1, "active human skips update");

    Game simultaneous;
    simultaneous.turns.phases.front().mode = c6::TurnPhase::simultaneous;
    simultaneous.turns.players[0].active = false;
    simultaneous.turns.players[0].turn_complete = true;
    simultaneous.turns.active_count = 0;
    bool delivered = false;
    simultaneous.game.process_action = [&](const Action&) {
        delivered = simultaneous.turns.players[0].active && !simultaneous.turns.players[0].turn_complete;
    };
    Check(simultaneous.game.SendAction(0, 1, delegation), "inactive human action send");
    simultaneous.queue.ProcessMessages();
    Check(delivered && simultaneous.approvals == std::vector<Id>{0xd60b7e54, 0x0a99df6c},
          "unready broadcast and execution precede action");
    Game close;
    close.turns.players[0].active = false;
    close.turns.players[1].active = true;
    close.turns.needs_update = true;
    DiplomacySession{0, close_command, 0}.Execute(close.game, close.turns, close);
    Check(close.turns.needs_update, "two human members skip update");
    close.game.open.push_back({1, 0});
    close.game.open.front().pending.push_back(s);
    DiplomacySession{99, close_command, 0}.Execute(close.game, close.turns, close);
    Check(!close.turns.needs_update && close.turns.players[1].turn_updates == 1 &&
          close.game.open.front().history.size() == 1, "even missing session can advance game");
}

void TestQueuedPeace() {
    using namespace c6::deals;
    for (auto [reply, elapsed] : {std::pair{positive, 10}, std::pair{positive, 9},
                                 std::pair{0x164480cdu, 10}, std::pair{0x8fb405fdu, 10}}) {
        Game f;
        auto& m = f.game;
        f.turns.players[1].human = true;
        m.players[1].ai = false;
        c6::Treasury money{0};
        c6::TreasuryInputs gold;
        c6::PlayerResources stock{c6::Economic{100}, {}};
        PlayerDiplomacy players[2];
        DiplomaticRelations relations{2};
        const Int alive[]{0, 1};
        Treaties treaties{relations, {}, {}, alive};
        Context context;
        context.treaties = &treaties;
        c6::deals::Manager deals{context};
        m.deal_manager = &deals;
        WarContext world{context};
        world.Bind(m);
        for (Int id : alive) {
            players[id].player = id;
            relations.players[id] = &players[id];
            context.players.emplace(id, Player{money, gold, stock});
        }
        context.turn = 4;
        players[1].DeclareWarOn(0, war::surprise, false, false, false, world);
        players[1].weariness[0] = 2150;
        players[0].weariness[1] = 600;
        context.turn += elapsed;
        // Exercise the initiating host's own action, statement and close messages.
        Check(m.SendAction(SetWarState::Create(0, 1, war::peace, false)) && m.open.empty(),
              "local request starts with a queued action");
        f.queue.ProcessMessages();
        Check(m.open.empty() && m.closed.size() == 1 && m.closed.front().history.size() == 1 &&
              m.closed.front().history.front().proposed_action ==
                  SetWarState::Create(0, 1, war::peace, false) && context.AtWar(0, 1),
              "local sender closes after broadcasting without making peace");

        const auto peace = SetWarState::Create(1, 0, war::peace, false);
        f.queue.QueueMessage(1, Encode(DiplomacyAction{peace}));
        Check(m.open.empty() && context.AtWar(0, 1), "queued peace request");
        f.queue.ProcessMessages();
        auto& session = m.open.front();
        const auto& proposal = session.pending.front();
        Check(proposal.type == MakePeace::statement_type && proposal.proposed_action == peace &&
              proposal.initiator == 1 && session.history.empty() && context.AtWar(0, 1),
              "request creates a directed pending proposal before the sender's statement arrives");

        Int reports = 0;
        world.report_statement = [&](Id event, const Fields& fields) {
            Check(event == 0xfc731e25 && CreateNoticeStatement(fields)->proposed_action == peace,
                  "local recipient sees the original proposal");
            ++reports;
        };
        f.queue.QueueMessage(1, Encode(DiplomacyStatement{proposal}));
        f.queue.ProcessMessages();
        Check(reports == 1 && session.history.size() == 1 && session.pending.empty() &&
              context.AtWar(0, 1), "proposal waits for external human choice");
        std::string events;
        const auto deliver = m.broadcast_action;
        m.broadcast_action = [&](const auto& action, Id flags) {
            Check(flags == 3 && action.from == 1 && action.to == 0 && action.parameter == -1 &&
                  context.AtWar(0, 1), "recipient sends in original direction before settlement");
            events += 'a';
            deliver(action, flags);
        };
        relations.effects.signal = [&](RelationSignal type, Int from, Int to, Int) {
            Check(type == RelationSignal::peace && from == 1 && to == 0 && !context.AtWar(0, 1) &&
                  m.HasOpenSession(0, 1), "action precedes queued close");
            events += 'p';
        };
        m.report_closed = [&](Id id) { Check(id == 1, "closed pair"); events += 'c'; };
        Check(m.AddResponse(session.id, 0, reply) && !session.pending.front().proposed_action &&
              events.empty() && context.AtWar(0, 1), "reply awaits decode without a nested action");
        f.queue.ProcessMessages();
        const bool accepted = reply == positive, settled = accepted && elapsed == 10;
        Check(events == (settled ? "apc" : accepted ? "ac" : "c") && m.open.empty() &&
              m.closed.size() == 2 && session.history.size() == 2 &&
              session.history.back().proposed_action.has_value() == !accepted &&
              session.history.front().proposed_action == peace, "history owns only the unsent actions");
        Check(context.AtWar(1, 0) == !settled && players[0].at_war[1] == !settled &&
              relations.GetWarChangedTurn(0, 1) == (settled ? context.turn : 4) &&
              players[1].weariness[0] == (settled ? 150 : 2150) &&
              players[0].weariness[1] == (settled ? 0 : 600) &&
              !Agreements::Find(deals, 0, 1, Agreements::peace),
              "only legal acceptance changes war and weariness, with no invented deal item");
    }
}

void TestRestore() {
    Game f;
    auto& m = f.game;
    Statement s{1, 0, neutral};
    Statement other = s;
    other.subtype = 5;
    c6::PlayerNotifications notices[2];
    for (Int i : {0, 1}) {
        auto& p = m.players[i];
        p.notifications = &notices[i];
        for (Id id : {2, 3, 4}) {
            notices[i].records.push_back({.type=0xe661da67, .locks=1, .id=id});
            p.notice_statements[id] = DiplomacyStatement{id == 3 ? other : s}.fields;
        }
    }
    m.DismissMatching(0, other);
    Check(notices[0].Find(3)->dismissed && !notices[1].Find(3)->dismissed, "one owner");
    m.DismissMatching(other);
    Check(notices[1].Find(3)->dismissed && !notices[0].Find(2)->dismissed, "two owners");
    DiplomacySession malformed{1, restore_command, 0};
    malformed.Execute(m, f.turns, f);
    Check(m.open.empty() && !notices[0].Find(2)->dismissed, "no embedded type");
    auto payload = DiplomacyStatement{s}.fields;
    Check(NoticeRecipient(payload) == 0 && NoticeRecipient({}) == -1 &&
          CreateNoticeStatement(payload)->type == neutral && !CreateNoticeStatement({}),
          "restore lookup");
    ActivateStatement({}, f.queue, 0);
    Notice notice{1, 0};
    ActivateNotice(notice, payload, m, f.queue, true);
    Check(!f.queue.HasPendingMessages() && !notice.expired, "paused human or missing type");
    m.players[0].active = false;
    ActivateNotice(notice, payload, m, f.queue, false);
    Check(!notice.expired && !f.queue.HasPendingMessages(), "inactive recipient");
    m.players[0].active = true;
    m.local_player = 1;
    DiplomacySession restore{restore_command, s};
    restore.Execute(m, f.turns, f);
    Check(notices[0].Find(2)->dismissed && notices[0].Find(4)->dismissed &&
          notices[1].Find(2)->dismissed && m.open.empty(), "dismiss before checking recipient");
    m.local_player = 0;
    ActivateNotice(notice, payload, m, f.queue, false);
    Check(notice.expired && f.queue.HasPendingMessages() && m.open.empty(), "expire before delivery");
    f.queue.ProcessMessages();
    Check(m.GetActiveSession() && m.open.front().history.size() == 1 && m.RestoreSession(s) &&
          m.open.front().history.size() == 2, "restore and process, then reuse session");
    m.players[1].major = false;
    m.open.front().queued.push_back(s);
    restore.Execute(m, f.turns, f);
    Check(m.open.front().history.size() == 3, "process still runs after failed restore");
    m.players[1].major = true;
    m.players[0].ai = true;
    Check(!m.RestoreSession(s), "no human participant");
}

namespace init = c6::initialization;

struct MapSetup : init::Effects {
    void Run(init::Step, Int, Int) override {}
    bool AIActive() const override { return false; }
    Id ComponentCount() const override { return 0; }
    Int EngineLocalPlayer() const override { return 0; }
    Int HistoricalAgenda(Int) const override { return -1; }
    void SelectRandomAgendas(const init::RandomAgenda&, Int) override {}
    init::Script ResolveScriptPath() override { return init::Script::lua; }
    bool GenerateRandomMap() override { return false; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(init::Error, Id) override { throw std::runtime_error("unexpected map setup"); }
};

void TestMeetings() {
    Game f;
    auto& m = f.game;
    MapSetup setup;
    init::Configuration config;
    c6::Random random, terrain;
    c6::Map grid(7, 5, false, false);
    init::Initializer game{config, f.turns, random, terrain, setup, &grid};
    game.lists.ever_alive = game.lists.alive = game.allocation = {0, 1};
    c6::visibility::Manager sight(game);
    sight.Initialize(7, 5, false, false);
    PlayerDiplomacy a, b;
    std::vector<Int> lookups;
    std::vector<Id> reports;
    MeetingEffects meetings{grid, sight, {{0, &a}, {1, &b}}, [&](Int id) -> std::optional<Int> {
        Check(a.HadFriendlyMeeting(1) && b.HadFriendlyMeeting(0), "both flags before capitals");
        lookups.push_back(id);
        return id ? 26 : 8;
    }};
    m.meetings = &meetings;
    meetings.report = [&](Id event, const Fields& fields) {
        Check(event == 0xfc731e25 && !std::get<bool>(fields[11].second), "report after history");
        reports.push_back(std::get<Id>(fields[12].second));
    };
    Check(m.RequestSession({1, 0, neutral}), "opening contact");
    m.ProcessPending();
    Check(reports == std::vector<Id>{1} && m.AddResponse(1, 0, positive), "first choice");
    f.queue.ProcessMessages();
    auto* session = m.GetActiveSession();
    Check(session && session->history.size() == 3 && session->history.back().type == exchange &&
          !session->history.back().response && reports == std::vector<Id>{1, 3} &&
          !a.HadFriendlyMeeting(1), "exchange awaits caller");
    Check(m.AddResponse(1, 0, positive), "second choice");
    std::vector<Id> updates;
    f.queue.signal = [&](Id) { updates.push_back(f.turns.players[0].turn_updates); };
    m.report_closed = [&](Id) { Check(lookups.size() == 2, "result before close"); };
    f.queue.ProcessMessages();
    Check(m.closed.size() == 1 && m.closed.front().history.size() == 4 &&
          lookups == std::vector<Int>{0, 1} && updates == std::vector<Id>{0, 1, 1},
          "statement, result plus game update, close");
    Check(sight.GetVisibility(0).IsRevealed(26) && !sight.GetVisibility(0).IsVisible(26) &&
          sight.GetVisibility(1).IsRevealed(8) && !random.calls && !terrain.calls,
          "mutual radius reveal without current sight or RNG");
    a.SetHadFriendlyMeeting(1, false);
    b.SetHadFriendlyMeeting(0, false);
    Statement s{0, 1, 0x6622681e};
    s.hospitality_city = {0, 4};
    meetings.ProcessMeetingResult(s);
    Check(!a.HadFriendlyMeeting(1), "nonpositive has no gameplay result");
    s.response = positive;
    meetings.ProcessResult(Action::CreateResult(s));
    Check(a.HadFriendlyMeeting(1) && !b.HadFriendlyMeeting(0) && sight.GetVisibility(0).IsRevealed(28),
          "visit benefits sender");
    s.type = 0x411e77e0;
    s.hospitality_city = {6, 4};
    meetings.ProcessMeetingResult(s);
    Check(b.HadFriendlyMeeting(0) && sight.GetVisibility(1).IsRevealed(34), "hospitality benefits recipient");
    auto& open = m.open.emplace_back(Session{1, 0});
    std::vector<Id> sent;
    m.broadcast_action = [&](Action a, Id) { sent.push_back(a.type); };
    meetings.SendResultAction(s, m);
    meetings.ProcessMeeting(s, &open, m);
    Check(sent == std::vector<Id>{statement_result, statement_result} &&
          open.pending.back().subtype == positive, "result and positive acknowledgement");
    s.type = 0x6c01793e;
    meetings.ProcessMeeting(s, &open, m);
    Check(open.pending.back().type == 0x6622681e && open.pending.back().hospitality_city == s.hospitality_city,
          "invitation response copies hospitality");
    m.players[1].ai = false;
    s.response = initial;
    ProcessBase(s, &open, m, meetings.report);
    Check(f.queue.HasPendingMessages(), "initial local statement to human queues close");
}
} // namespace

int main() {
    try {
        TestStreams();
        TestStatementFields();
        TestActionFields();
        TestRequests();
        TestDelivery();
        TestQueuedPeace();
        TestRestore();
        TestMeetings();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
