#include "c6/diplomacy.hpp"
#include "c6/contact.hpp"
#include "c6/diplomacy_messages.hpp"
#include "c6/deal_messages.hpp"
#include "c6/war_declaration.hpp"

#include <algorithm>
#include <iterator>
#include <stdexcept>

namespace c6::diplomacy {
namespace {

bool Includes(const Session& session, Int player) {
    return session.GetFromPlayer() == player || session.GetToPlayer() == player;
}

bool Alive(const Manager& manager, Int player) {
    auto it = manager.players.find(player);
    return it != manager.players.end() && it->second.alive;
}

bool CanClose(const Manager& manager, Int actor) {
    return actor == -1 || actor == manager.local_player || manager.IsAI(actor);
}

// Keep the host-provided expiry, but derive proposal metadata from the
// statement itself when available, just as the two notification scans do.
Notice ResolveNotice(const Manager& manager, Int owner, Id id, const Notice& metadata) {
    const auto& payloads = manager.players.at(owner).notice_statements;
    auto it = payloads.find(id);
    if (it == payloads.end() || metadata.expired) return metadata;
    const auto s = CreateNoticeStatement(it->second, manager.war_types);
    if (!s) return metadata;
    const auto other = NoticeOtherPlayer(it->second, owner);
    if (deal_messages::IsDeal(s->type))
        return {other, deal_messages::MakeDeal::GetActionType(), Int(s->deal_action)};
    if (s->type == Defeat::statement_type)
        return {other, Defeat::GetActionType(), 0, Defeat::ActionRequiresResponse()};
    if (s->type == Denounce::statement_type)
        return {other, Denounce::GetActionType(), 0, Denounce::ActionRequiresResponse()};
    if (s->type == Greeting::statement_type)
        return {other, Greeting::GetActionType(), 0, Greeting::ActionRequiresResponse()};
    if (s->type == GenericResponse::statement_type)
        return {other, GenericResponse::GetActionType(), 0, GenericResponse::ActionRequiresResponse()};
    if (Warning::Registered(s->type))
        return {other, Warning::GetActionType(s->type), 0, Warning::ActionRequiresResponse()};
    if (DeclareWar::Registered(s->type))
        return {other, DeclareWar::GetActionType(), 0, DeclareWar::ActionRequiresResponse()};
    if (IsMeeting(s->type))
        return {other, MeetingStatement::GetActionType(), 0, MeetingStatement::ActionRequiresResponse()};
    return {other, ProposeAction::GetActionType(*s), 0,
            ProposeAction::ActionRequiresResponse(*s)};
}

Id ResolveMode(const Manager& manager, Id mode) {
    if (mode) return mode;
    return manager.hotseat ? 8 : manager.network ? 2 : 0;
}

} // namespace

// Linux XP2 RVA 0x208ea80
AiStateInformation::AiStateInformation() = default;

// Linux XP2 RVA 0x290e120
Action::Action() : from(-1), to(-1), type(UINT32_MAX) {}

// Linux XP2 RVA 0x290e150
Action::Action(Id kind) : from(-1), to(-1), type(kind) {}

// Linux XP2 RVA 0x290e180
Action::Action(Id kind, Id sub) : from(-1), to(-1), type(kind), subtype(sub) {}

// Linux XP2 RVA 0x290e1d0
void Action::Process() const {}

// Linux XP2 RVA 0x290e1e0
bool Action::TestProcess(std::vector<Id>*) const { return true; }

// Linux XP2 RVA 0x290f370
AiStateInformation Action::GetAiState() const { return {ai_state, reason, ai_auxiliary}; }

// Linux XP2 RVA 0x290f380
void Action::SetAiState(const AiStateInformation& info) {
    ai_auxiliary = info.auxiliary;
    ai_state = info.state;
    reason = info.reason;
}

// Linux XP2 RVA 0x2918080
Statement Statement::Construct() { return {-1, -1, UINT32_MAX, UINT32_MAX}; }

// Linux XP2 RVA 0x29180d0
Statement Statement::Construct(Id kind) { return {-1, -1, kind, UINT32_MAX}; }

// Linux XP2 RVA 0x2918620
void Statement::ProcessResultAction() const {}

// Native construction initializes the lists. Use sentinels until the three setters run.
// Linux XP2 RVA 0x2916d10
Session::Session() : from(-1), to(-1), id(UINT32_MAX) {}

// Linux XP2 RVA 0x29151b0
PendingAction::PendingAction(Id kind, Int sender, Int recipient)
    : type(kind), from(sender), to(recipient) {}

// Linux XP2 RVA 0x2c760d0
PendingDeal::PendingDeal(Int from, Int to) : first(from), second(to) {}

// Linux XP2 RVA 0x206f8f0
Id Action::GetType() const { return type; }

// Linux XP2 RVA 0x206f920
Id Action::GetSubType() const { return subtype; }

// Linux XP2 RVA 0x2910570
void Action::SetSubType(Id value) { subtype = value; }

// Linux XP2 RVA 0x206f930
Int Action::GetFromPlayer() const { return from; }

// Linux XP2 RVA 0x290e8c0
void Action::SetFromPlayer(Int value) { from = value; }

// Linux XP2 RVA 0x290e8a0
Int Action::GetToPlayer() const { return to; }

// Linux XP2 RVA 0x290e8d0
void Action::SetToPlayer(Int value) { to = value; }

// Linux XP2 RVA 0x29155a0
Id Action::GetFlags() const { return flags; }

// Linux XP2 RVA 0x29155e0
void Action::SetFlags(Id value) { flags = value; }

// Linux XP2 RVA 0x29156d0
Id Statement::GetType() const { return type; }

// Linux XP2 RVA 0x29156e0
Id Statement::GetSubType() const { return subtype; }

// Linux XP2 RVA 0x29110a0
Int Statement::GetFromPlayer() const { return from; }

// Linux XP2 RVA 0x29110b0
Int Statement::GetToPlayer() const { return to; }

// Linux XP2 RVA 0x29151a0
Id Statement::GetSessionID() const { return session; }

// Linux XP2 RVA 0x2917d00
void Statement::SetSessionID(Id value) { session = value; }

// Linux XP2 RVA 0x2722f70
Id Session::GetID() const { return id; }

// Linux XP2 RVA 0x2915110
void Session::SetID(Id value) { id = value; }

// Linux XP2 RVA 0x27814b0
Int Session::GetFromPlayer() const { return from; }

// Linux XP2 RVA 0x2915120
void Session::SetFromPlayer(Int value) { from = value; }

// Linux XP2 RVA 0x27814c0
Int Session::GetToPlayer() const { return to; }

// Linux XP2 RVA 0x2915130
void Session::SetToPlayer(Int value) { to = value; }

// Linux XP2 RVA 0x29151e0
Id PendingAction::GetType() const { return type; }

// Linux XP2 RVA 0x29151f0
Int PendingAction::GetFromPlayer() const { return from; }

// Linux XP2 RVA 0x2915200
Int PendingAction::GetToPlayer() const { return to; }

// Linux XP2 RVA 0x2c760b0
Int PendingDeal::GetFromPlayer() const { return first; }

// Linux XP2 RVA 0x2c760c0
Int PendingDeal::GetToPlayer() const { return second; }

// Linux XP2 RVA 0x2917b40
Id MakeID(Int first, Int second) {
    return (static_cast<Id>(std::min(first, second)) << 16) |
           static_cast<std::uint16_t>(std::max(first, second));
}

// Linux XP2 RVA 0x2b31580
Int Participant::GetControlType() const {
    return ai ? 1 : 0;
}

// Linux XP2 RVA 0x2b52900
bool Manager::IsAI(Int player) const {
    auto it = players.find(player);
    return it != players.end() && it->second.ai;
}

// Linux XP2 RVA 0x2912200
bool Manager::IsDiplomacyAllowed(Id mode) const {
    return diplomacy_enabled && !(ResolveMode(*this, mode) & 4);
}

// Linux XP2 RVA 0x2913d30
bool Manager::IsActionAllowed(Id action, Id mode) const {
    mode = ResolveMode(*this, mode);
    if (action == 0x44001a67) return true;
    if (mode & 4) return false;
    return action != 0x84e9dc8a || deals_enabled || (mode & 2);
}

// Linux XP2 RVA 0x2911670
bool Manager::HasOpenSession(Int player, Int other) const {
    if (other != -1) return HasOpenSession(MakeID(player, other));
    return std::ranges::any_of(open, [=](const Session& s) { return Includes(s, player); });
}

// Linux XP2 RVA 0x29116f0
Session* Manager::FindOpenSession(Id id) {
    auto it = std::ranges::find(open, id, &Session::GetID);
    return it == open.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x2911740
bool Manager::HasOpenControlSession(Int control) const {
    for (const auto& s : open)
        for (Int player : {s.from, s.to}) {
            auto it = players.find(player);
            if (it != players.end() && it->second.GetControlType() == control) return true;
        }
    return false;
}

// Linux XP2 RVA 0x29117f0
bool Manager::HasOpenSession(Id id) const {
    return std::ranges::find(open, id, &Session::GetID) != open.end();
}

// Linux XP2 RVA 0x2911800
Session* Manager::FindOpenSession(Int first, Int second) {
    return FindOpenSession(MakeID(first, second));
}

// Linux XP2 RVA 0x2911810
Id Manager::GetOpenSessionCount(Int player) const {
    return std::ranges::count_if(open, [=](const Session& s) { return Includes(s, player); });
}

// Linux XP2 RVA 0x2911870
Session* Manager::GetOpenSession(Id index) {
    return index < open.size() ? &*std::next(open.begin(), index) : nullptr;
}

// Linux XP2 RVA 0x29118b0
Session* Manager::FindClosedSession(Id id) {
    auto it = std::ranges::find(closed, id, &Session::GetID);
    return it == closed.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x2912c20
Session* Manager::GetActiveSession() {
    return active_ ? FindOpenSession(*active_) : nullptr;
}

// Linux XP2 RVA 0x2912d00
void Manager::SetActiveSession(Id id) {
    if (FindOpenSession(id)) active_ = id;
    else active_.reset();
}

// Linux XP2 RVA 0x2917030
bool Session::HasPendingStatement(Int player, Int direction) const {
    if (direction == either) return !pending.empty();
    for (const auto& statement : pending)
        if ((direction == outgoing ? statement.from : statement.to) == player) return true;
    return false;
}

// Linux XP2 RVA 0x2913f90
bool Manager::HasPendingSessionStatements() const {
    return !open.empty();
}

// Linux XP2 RVA 0x2911d60
bool Manager::HasPendingSessionStatements(Int player, Int direction) const {
    for (const auto& s : open)
        if (Includes(s, player) && s.HasPendingStatement(player, direction)) return true;
    return false;
}

// Linux XP2 RVA 0x2911dd0
bool Manager::HasPendingSessionStatements(Int player, Int other, Int direction) const {
    for (const auto& s : open)
        if (Includes(s, player) && Includes(s, other) && s.HasPendingStatement(player, direction))
            return true;
    return false;
}

// Linux XP2 RVA 0x2911e60
bool Manager::HasPendingControlStatements(Int control, Int direction) const {
    for (const auto& s : open)
        for (Int player : {s.from, s.to}) {
            if (control != -1) {
                auto it = players.find(player);
                if (it == players.end() || it->second.GetControlType() != control) continue;
            }
            if (s.HasPendingStatement(player, direction)) return true;
        }
    return false;
}

// Linux XP2 RVA 0x2917140
Id Session::GetPendingStatementCount(Int player, Int direction) const {
    if (direction == either) return pending.size();
    return std::ranges::count(pending, player, direction == outgoing ? &Statement::from : &Statement::to);
}

// Linux XP2 RVA 0x2917490
bool Session::HasQueuedStatement(Int player, Int direction) const {
    if (direction == either) return !queued.empty();
    for (const auto& s : queued)
        if ((direction == outgoing ? s.GetFromPlayer() : s.GetToPlayer()) == player) return true;
    return false;
}

// Linux XP2 RVA 0x29175a0
Id Session::GetQueuedStatementCount(Int player, Int direction) const {
    if (direction == either) return queued.size();
    return std::ranges::count(queued, player, direction == outgoing ? &Statement::from : &Statement::to);
}

// Linux XP2 RVA 0x2917470
bool Session::HasQueuedStatements() const {
    return !queued.empty();
}

// Linux XP2 RVA 0x2912eb0
bool Manager::HasQueuedSession(Int player) const {
    for (const auto& s : open)
        if (s.HasQueuedStatements() && Includes(s, player)) return true;
    return false;
}

// Linux XP2 RVA 0x29176d0
bool Session::Add(Statement statement, Manager& manager) {
    statement.SetSessionID(GetID());
    if (statement.GetInitiator() == -1) statement.SetInitiator(from);
    pending.push_back(statement);
    if (statement.from == manager.local_player && manager.broadcast_statement)
        manager.broadcast_statement(statement);
    return true;
}

// Linux XP2 RVA 0x2911fa0
bool Manager::RequestSession(Statement statement) {
    // The major check names the sender at both native call sites.
    if (!IsDiplomacyAllowed(0) || !players.at(statement.from).major) return false;
    if (!statement.response) statement.response = 0x7e9d1c4a;
    if (players.at(statement.from).ai && players.at(statement.to).ai) {
        Dispatch(statement, nullptr);
        return true;
    }
    if (FindOpenSession(statement.from, statement.to)) return false;
    open.push_back({statement.from, statement.to});
    return open.back().Add(statement, *this);
}

// Linux XP2 RVA 0x2912a20
bool Manager::AddStatement(Id id, Statement statement) {
    if (statement.from != local_player && !players.at(statement.from).ai) return true;
    auto* s = FindOpenSession(id);
    return s && s->Add(statement, *this);
}

// Linux XP2 RVA 0x2912c30
bool Manager::AbandonSession(Id id, Int actor) {
    auto it = std::ranges::find(open, id, &Session::GetID);
    if (it == open.end() || !CanClose(*this, actor)) return false;
    if (active_ == id) active_.reset();
    open.erase(it);
    return true;
}

// Linux XP2 RVA 0x2912d70
bool Manager::HandleCloseSession(Id id, Int actor) {
    auto it = std::ranges::find(open, id, &Session::GetID);
    if (it == open.end() || !CanClose(*this, actor)) return false;
    if (active_ == id) active_.reset();
    closed.splice(closed.end(), open, it);
    if (report_closed) report_closed(id);
    Process();
    return true;
}

// Linux XP2 RVA 0x2913300
void Manager::CloseAllOpenSessions() {
    std::vector<Id> ids;
    for (const auto& s : open) ids.push_back(s.id);
    for (Id id : ids) HandleCloseSession(id, -1);
}

// Linux XP2 RVA 0x2914bd0
void Manager::OnGameTurnEnded(Id) {
    if (!open.empty()) CloseAllOpenSessions();
}

// Linux XP2 RVA 0x2917360
void Session::Validate(const Manager& manager) {
    if (!manager.players.contains(from)) return;
    for (auto it = pending.begin(); it != pending.end();) {
        bool valid;
        if (manager.wars && DeclareWar::Registered(it->type)) valid = DeclareWar::IsValid();
        else if (IsProposal(it->type) && (it->type == MakePeace::statement_type
                                          ? manager.wars != nullptr : manager.proposals != nullptr))
            valid = ProposeAction::IsValid(*it, manager);
        else if (it->type == Defeat::statement_type) valid = Defeat::IsValid();
        else if (it->type == Denounce::statement_type) valid = Denounce::IsValid();
        else if (it->type == Greeting::statement_type) valid = Greeting::IsValid();
        else if (it->type == GenericResponse::statement_type) valid = GenericResponse::IsValid();
        else if (Warning::Registered(it->type)) valid = Warning::IsValid();
        else if (deal_messages::IsDeal(it->type)) valid = deal_messages::MakeDeal::IsValid();
        else if (IsMeeting(it->type)) valid = MeetingStatement::IsValid();
        else valid = !manager.valid || manager.valid(*it);
        if (!valid) it = pending.erase(it);
        else ++it;
    }
}

// Linux XP2 RVA 0x2914aa0
void Manager::ValidatePending(Int player) {
    if (!players.contains(player)) return;
    std::vector<Id> abandoned;
    for (auto& s : open) {
        if (&s == GetActiveSession() || s.from != player) continue;
        s.Validate(*this);
        if (!s.HasQueuedStatements() && !s.HasPendingStatement(player, either))
            abandoned.push_back(s.id);
    }
    for (Id id : abandoned) AbandonSession(id, -1);
}

// Linux XP2 RVA 0x2917270
std::optional<Statement> Session::RemoveNextPendingStatement(Int player, Int other, Int direction) {
    if (direction != outgoing) return {};
    for (auto it = pending.begin(); it != pending.end(); ++it) {
        if (it->from != player || (other != -1 && it->to != other)) continue;
        Statement result = *it;
        pending.erase(it);
        return result;
    }
    return {};
}

// Linux XP2 RVA 0x29179c0
void Session::RemoveMatchingPendingStatement(const Statement& statement) {
    auto it = std::ranges::find(pending, statement.from, &Statement::from);
    if (it != pending.end()) pending.erase(it);
}

// Linux XP2 RVA 0x2917970
void Session::Process(std::optional<Statement> statement, Manager& manager) {
    if (!statement) return;
    history.push_back(*statement);
    RemoveMatchingPendingStatement(*statement);
    manager.Dispatch(history.back(), this);
}

// Linux XP2 RVA 0x2917b10
void Session::AddToQueue(std::optional<Statement> statement) {
    if (statement) queued.push_back(*statement);
}

// Linux XP2 RVA 0x2917ac0
bool Session::ProcessQueue(Manager& manager) {
    if (!queued.empty()) {
        Statement statement = queued.front();
        queued.pop_front();
        Process(statement, manager);
    }
    return false;
}

// Linux XP2 RVA 0x29119b0
bool Manager::ProcessStatement(std::optional<Statement> statement) {
    if (!statement) return false;
    const auto& s = *statement;
    const auto send = [&](bool delivered) {
        if (deal_messages::IsDeal(s.type)) deal_messages::MakeDeal::SendNotification(s, nullptr, delivered, *this);
        else s.SendNotification(nullptr, delivered, *this);
        if (notify) notify(s, delivered);
    };
    if (local_player != s.from && local_player != s.to) {
        if (any_multiplayer) {
            send(false);
            AbandonSession(s.session, -1);
        }
        return false;
    }
    if (any_multiplayer) {
        const auto& to = players.at(s.to);
        const auto& from = players.at(s.from);
        const bool mixed = from.ai != to.ai;
        const bool same_session = active_ == s.session;
        const bool deliver = mixed ? players.at(local_player).active &&
                                        (s.from == local_player || same_session)
                                   : s.to != local_player || same_session;
        send(deliver && (mixed || s.to == local_player));
        if (!deliver) {
            AbandonSession(s.session, s.from);
            return true;
        }
    }
    auto* session = FindOpenSession(s.session);
    if (!session) {
        open.push_back({s.from, s.to, s.session});
        session = &open.back();
    }
    if (!GetActiveSession()) SetActiveSession(session->id);
    if (GetActiveSession() == session) session->Process(s, *this);
    else session->AddToQueue(s);
    return true;
}

// Linux XP2 RVA 0x2911900
bool Manager::ProcessPendingSessionStatement(Int player, Int other, Int direction) {
    if (direction != outgoing) return false;
    for (auto& s : open) {
        if (!Includes(s, player) || (other != -1 && !Includes(s, other))) continue;
        if (auto statement = s.RemoveNextPendingStatement(player, other, direction)) {
            ProcessStatement(statement);
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2913510
void Manager::ProcessPending() {
    const auto order = ever_alive;
    for (Int player : order)
        if (players.at(player).ai)
            while (ProcessPendingSessionStatement(player, -1, outgoing)) {}
}

// Linux XP2 RVA 0x2913420
void Manager::Process() {
    if (!GetActiveSession() && local_player != -1) {
        for (const auto& s : open) {
            if ((s.from == local_player && players.at(s.to).ai) ||
                (s.to == local_player && players.at(s.from).ai)) {
                SetActiveSession(s.id);
                break;
            }
        }
    }
    if (auto* s = GetActiveSession(); s && s->HasQueuedStatements()) s->ProcessQueue(*this);
}

// Linux XP2 RVA 0x2913fa0
bool Manager::HasPendingActions() const {
    return !actions.empty();
}

// Linux XP2 RVA 0x2913ef0
bool Manager::HasPendingAction(Int player, Int direction) const {
    for (const auto& a : actions) {
        if ((direction == incoming || direction == either) && a.GetToPlayer() == player) return true;
        if ((direction == outgoing || direction == either) && a.GetFromPlayer() == player) return true;
    }
    return false;
}

// Linux XP2 RVA 0x29131c0
void Manager::RemovePendingAction(PendingAction action) {
    auto it = std::ranges::find(actions, action);
    if (it != actions.end()) actions.erase(it);
}

bool Manager::ProcessAction(std::optional<Action> decoded) {
    if (!decoded) return false;
    RemovePendingAction(*decoded);
    Dispatch(*decoded);
    return true;
}

// Linux XP2 RVA 0x2913b70
bool Manager::SendAction(std::optional<Action> action) {
    if (!action || !IsActionAllowed(action->type, 0)) return false;
    const Id flags = action->GetFlags();
    const Int sender = (flags & 2) ? action->to : action->from;
    const Int recipient = (flags & 2) ? action->from : action->to;
    const auto human = [&](Int player) { return players.contains(player) && !IsAI(player); };
    if (!human(sender)) {
        Dispatch(*action);
    } else if (local_player == sender || (human(recipient) && local_player == recipient) || synchronous) {
        if (broadcast_action) broadcast_action(*action, flags);
    }
    return true;
}

// Linux XP2 RVA 0x2aa8b60
Id ConvertAIDiplomaticActionID(Id action) {
    switch (action) {
    case 0x49ec28f1: case 0x209afa81: case 0x01d50f1c: case 0x82c56017:
    case 0x8ae1da02: case 0x15b9a4db: case 0x1b4d9d8f: case 0x64219cd1:
    case 0xb79338fa: case 0x254de4ea: case 0x3d16f838: case 0x1379da9e:
    case 0x79083542: return 0x44001a67;
    case 0x580f9d64: case 0xaf21f087: case 0xb4f62da2: case 0x236dda8a:
    case 0x00eb1858: case 0x653f02a1: case 0x607fb415: case 0x03d12c08:
    case 0x6a6803f9: return 0x84e9dc8a;
    case 0x6932036b: return 0xcae88246;
    case 0xa9b9dcbf: return 0x95fde458;
    case 0x1ec6b6b0: return 0xc08d3473;
    case 0xd836ccfc: return 0xe7bac8f1;
    case 0xe6955567: return 0xc0b4a8bf;
    case 0xf18dfd9a: return 0xb4f9542d;
    default: return UINT32_MAX;
    }
}

// Linux XP2 RVA 0x291af20
bool DealRequiresResponse(Int proposal) {
    return proposal >= 3 && proposal <= 7;
}

bool Notice::RequiresResponse() const {
    return action == 0x84e9dc8a ? DealRequiresResponse(proposal) : requires_response;
}

// Linux XP2 RVA 0x2aa8e00
bool Manager::HasDirectionalNotification(Id action, Int player, Int other) const {
    const Id converted = ConvertAIDiplomaticActionID(action);
    bool proposal_five = false, other_proposal = false;
    auto it = players.find(player);
    if (it != players.end() && it->second.notifications) {
        const auto& p = it->second;
        for (const auto& record : p.notifications->records) {
            if (record.type != 0xe661da67 || record.locks > 0 || record.dismissed) continue;
            auto payload = p.notices.find(record.id);
            if (payload == p.notices.end()) continue;
            const auto n = ResolveNotice(*this, player, record.id, payload->second);
            if (n.expired || (other != -1 && n.other != other) || !n.RequiresResponse()) continue;
            if (n.action == 0x84e9dc8a) {
                if (action != 0xd6c8e272 && action != 0x4802dde8) return true;
                if (n.proposal == 5) proposal_five = true;
                else other_proposal = true;
            }
            if (n.action == converted) return true;
        }
    }
    if (action == 0x4802dde8) return !proposal_five;
    if (action == 0xd6c8e272) return !other_proposal;
    return false;
}

// Linux XP2 RVA 0x2aa8d50
bool Manager::HasPendingNotificationForAction(Id action, Int player, Int other) const {
    const bool first = HasDirectionalNotification(action, player, other);
    if (action == 0x4802dde8 || action == 0xd6c8e272)
        return first && HasDirectionalNotification(action, other, player);
    return first || HasDirectionalNotification(action, other, player);
}

// Linux XP2 RVA 0x2aa9090
void Manager::RemoveDirectionalNotification(Id action, Int player, Int other, std::optional<Id> except) {
    auto it = players.find(player);
    if (it == players.end() || !it->second.notifications) return;
    auto& p = it->second;
    const Id converted = ConvertAIDiplomaticActionID(action);
    for (auto& record : p.notifications->records) {
        if (record.id == except || record.type != 0xe661da67 || record.dismissed) continue;
        auto payload = p.notices.find(record.id);
        if (payload == p.notices.end()) continue;
        const auto n = ResolveNotice(*this, player, record.id, payload->second);
        if (n.expired || n.other != other || n.action != converted || !n.RequiresResponse()) continue;
        if (notification_effects) p.notifications->Dismiss(player, record.id, *notification_effects);
        else record.dismissed = true;
        return;
    }
}

// Linux XP2 RVA 0x2aa9280
void Manager::RemovePendingNotificationsForAction(Id action, Int player, Int other) {
    RemoveDirectionalNotification(action, player, other, {});
    RemoveDirectionalNotification(action, other, player, {});
}

// Linux XP2 RVA 0x2c757c0
bool Manager::HasPendingDealBetween(Int from, Int to) const {
    for (const auto& pair : pending_deals)
        if (pair.GetFromPlayer() == from && (to == -1 || pair.GetToPlayer() == to)) return true;
    if (!Alive(*this, from)) {
        if (!Alive(*this, to)) return false;
        std::swap(from, to);
    }
    return HasPendingNotificationForAction(0x00eb1858, from, to) ||
           HasPendingNotificationForAction(0x03d12c08, from, to);
}

// Linux XP2 RVA 0x2913290
bool Manager::HasPendingDeal(Int player, Int) const {
    return HasPendingDealBetween(player, -1);
}

// Linux XP2 RVA 0x2c75160
void Manager::RemovePendingDeal(Int from, Int to) {
    auto it = std::ranges::find(pending_deals, PendingDeal{from, to});
    if (it != pending_deals.end()) pending_deals.erase(it);
}

// Linux XP2 RVA 0x2c750a0
void Manager::RemoveNotifications(Int from, Int to) {
    if (!Alive(*this, to)) {
        if (!Alive(*this, from)) return;
        std::swap(from, to);
    }
    RemovePendingNotificationsForAction(0x00eb1858, to, from);
    RemovePendingNotificationsForAction(0x03d12c08, to, from);
}

deals::Instance& AssignDeal(deals::Instance& target, const deals::Instance& source) {
    return target.Assign(source);
}

// Linux XP2 RVA 0x2c74700
deals::Instance* SetWorkingDeal(deals::Manager& deals, deals::Direction direction, Int first,
                                Int second, const deals::Instance& source) {
    auto* target = deals.GetWorkingDeal(direction, first, second);
    if (target) AssignDeal(*target, source);
    return target;
}

// Linux XP2 RVA 0x2c74fb0
Int Manager::ProcessDeal(Int action, Int from, Int to, const deals::Instance& proposal,
                         bool flag, deals::Manager& deals) {
    RemovePendingDeal(from, to);
    if (action == 8 || action == 1 || action == 2 || action == 12) RemoveNotifications(from, to);
    if (action == 8) return 8;
    SetWorkingDeal(deals, deals::Direction::outgoing, from, to, proposal);
    SetWorkingDeal(deals, deals::Direction::incoming, to, from, proposal);
    if (Alive(*this, to)) {
        if (IsAI(to)) {
            if (!ai_process_deal) throw std::logic_error("missing diplomatic AI deal handler");
            return ai_process_deal(action, proposal, flag);
        }
        if (action == 1) deals.EnactWorkingDeal(from, to);
    }
    return 8;
}

// Linux XP2 RVA 0x2aac1a0
Int PlayerDiplomacy::GetLastTurnOfferedDeal(Int other) const {
    return Id(other) < last_deal_turn.size() ? last_deal_turn[other] : 0;
}

// Linux XP2 RVA 0x2aac1c0
void PlayerDiplomacy::SetLastTurnOfferedDeal(Int other, Int turn) {
    if (Id(other) < last_deal_turn.size()) last_deal_turn[other] = turn;
}

// Linux XP2 RVA 0x2aabdc0
void PlayerDiplomacy::CheckForEarlyResearchAgreementTrigger(Int tech, const DiplomaticRelations& game) const {
    for (Int other : alive_majors) {
        if (GetResearchAgreementTech(other, game) != tech) continue;
        const auto& source = game.sources.at(other);
        if (!game.technologies || !source.techs) throw std::logic_error("missing agreement research");
        if (!source.techs->HasBoostBeenTriggered(*game.technologies, tech))
            source.techs->TriggerBoost(*game.technologies, tech, 5, source.research_effects);
    }
}

// Linux XP2 RVA 0x2aa1af0
void PlayerDiplomacy::StartTradeRouteFrom(WorkerCityID origin, WorkerCityID destination,
                                          const contact::Manager& contacts) {
    if (origin.owner == player) RecheckVisibilityOn(destination.owner, contacts);
}

// Linux XP2 RVA 0x2aa1b40
void PlayerDiplomacy::EndTradeRouteFrom(Int origin, Int destination, const contact::Manager& contacts) {
    if (origin == player) RecheckVisibilityOn(destination, contacts);
}

// Linux XP2 RVA 0x2aa7290
bool PlayerDiplomacy::HasDenounced(Int other) const {
    return denounced_turn.at(other) >= 0;
}

// Linux XP2 RVA 0x2aaae60
Int PlayerDiplomacy::GetDenouncedTurn(Int other) const {
    return denounced_turn.at(other);
}

// Linux XP2 RVA 0x2aaae30
void PlayerDiplomacy::ResetDenouncement(Int other) {
    if (other != -1) denounced_turn.at(other) = -1;
}

// Linux XP2 RVA 0x2aac1f0
Int PlayerDiplomacy::GetWarWearinessFrom(Int other) const {
    return static_cast<Id>(other) < weariness.size() ? weariness[other] : 0;
}

// Linux XP2 RVA 0x2aa6e90
void PlayerDiplomacy::ChangeWarWearinessFrom(Int other, Int delta) {
    if (static_cast<Id>(other) >= weariness.size()) return;
    auto& value = weariness[other];
    value = std::max(Int{0}, static_cast<Int>(std::int64_t{value} + delta));
}

// Linux XP2 RVA 0x2aa2e80
void PlayerDiplomacy::DoWarWearinessDecay() {
    for (Int other : alive_majors) {
        if (!met.at(other) || GetWarWearinessFrom(other) <= 0) continue;
        const Int rate = at_war.at(other) ? decay_war : decay_peace;
        ChangeWarWearinessFrom(other, static_cast<Int>(-std::int64_t{rate}));
    }
}

// Linux XP2 RVA 0x291c220
Id GetPromiseType(Id reason) {
    switch (reason) {
    case 0xfd477c47: return 0x9c55a0d8;
    case 0xbdc2fdab: return 0xfadf5055;
    case 0x7e1dc89c: return 0xef5ea8c1;
    case 0x20592d83: return 0xc298a89c;
    case 0x9ba93cc2: return 0x1347b09f;
    default: return UINT32_MAX;
    }
}

// Linux XP2 RVA 0x2aaeab0
bool PlayerDiplomacy::HasFavorFor(Id reason) const {
    const Id promise = GetPromiseType(reason);
    if (promise == UINT32_MAX) return true;
    Int cost = 0;
    for (auto [type, amount] : promise_costs)
        if (type == promise) cost = static_cast<Int>(std::int64_t{cost} + amount);
    return favor >= cost;
}

static void RequestMessage(PlayerDiplomacy& p, Message message, Id type) {
    if (!p.manager) throw std::logic_error("missing diplomacy manager for warning or kudo");
    const AiStateInformation info{message.kudo ? 3 : 4, message.reason};
    auto statement = Warning::Create(type, p.player, message.other, &info);
    if (!p.manager->RequestSession(statement)) p.messages.push_back(message);
    else if (p.sent) p.sent(message);
}

// Linux XP2 RVA 0x2aa39f0
void PlayerDiplomacy::SendKudoTo(Int other, Id reason, bool alternate) {
    if (at_war.at(other)) return;
    RequestMessage(*this, {true, other, reason, alternate}, alternate ? 0x601660d6 : 0x3bde59e3);
}

// Linux XP2 RVA 0x2aa3ae0
void PlayerDiplomacy::SendWarningTo(Int other, Id reason, bool alternate) {
    if (allied.at(other) || at_war.at(other) || !HasFavorFor(reason)) return;
    RequestMessage(*this, {false, other, reason, alternate}, alternate ? 0x8e012493 : 0x379ac48b);
}

// Linux XP2 RVA 0x2aa2c70
void PlayerDiplomacy::DoTurn(Int turn) {
    EditBlackboard().Update();
    if (update_blackboard) update_blackboard();
    DoWarWearinessDecay();
    if (apply_weariness) apply_weariness();
    if (turn > denounce_limit) {
        const Int cutoff = static_cast<Int>(std::int64_t{turn} - denounce_limit);
        for (Int other : alive_majors) {
            auto& stamp = denounced_turn.at(other);
            if (stamp < 0 || stamp >= cutoff) continue;
            stamp = -1;
            if (denouncement_expired) denouncement_expired(other);
        }
    }
    std::vector<Message> retry;
    retry.swap(messages);
    for (auto m : retry) {
        if (m.kudo) SendKudoTo(m.other, m.reason, m.alternate);
        else SendWarningTo(m.other, m.reason, m.alternate);
    }
    if (update_casus_belli) update_casus_belli();
}

// Linux XP2 RVA 0x2aa4c10
bool PlayerDiplomacy::IsAtWarWithHumans(std::span<const Int> alive, const Manager& game) const {
    for (auto id : alive) {
        if (id != player && !game.players.at(id).ai && at_war.at(id)) return true;
    }
    return false;
}

} // namespace c6::diplomacy

#if 0 // XP2 scaffold
// GameCore::Diplomacy::Action::Instance
// XP2 pending 0x290e1b0
c6::diplomacy::Action::~Action() {
    throw "TODO: reconstruct 0x290e1b0";
}
// XP2 pending 0x290e1c0
c6::diplomacy::Action::~Action() {
    throw "TODO: reconstruct 0x290e1c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Diplomacy::Manager
// XP2 pending 0x2912270
void c6::diplomacy::Manager::Log(const GameCore::Diplomacy::Statement::Instance * pkStatement, const char * szMessage) {
    throw "TODO: reconstruct 0x2912270";
}
// XP2 pending 0x2912990
void c6::diplomacy::Manager::Log(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, const char * szMessage) {
    throw "TODO: reconstruct 0x2912990";
}
// XP2 pending 0x2912fe0
void c6::diplomacy::Manager::Log(const GameCore::Diplomacy::Action::Instance * pkAction, const char * szMessage) {
    throw "TODO: reconstruct 0x2912fe0";
}
// XP2 pending 0x2911220
const char * c6::diplomacy::Manager::GetSafeKeyName(uint uiKey) {
    throw "TODO: reconstruct 0x2911220";
}
// XP2 pending 0x2911240
const char * c6::diplomacy::Manager::GetKeyNameOrNumber(uint uiKey, char * pszBuffer, uint uiBufferSize) {
    throw "TODO: reconstruct 0x2911240";
}
// XP2 pending 0x2914040
bool c6::diplomacy::Manager::FindTextKey(char * pszOutputBuffer, uint uiOutputLength, const char * pszKey, GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::MoodTypes::Type eMood, GameCore::PlayerTypes toPlayer) {
    throw "TODO: reconstruct 0x2914040";
}
// XP2 pending 0x29143a0
bool c6::diplomacy::Manager::FindReasonTextKey(char * pszOutputBuffer, uint uiOutputLength, const char * pszKey, GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::AI::AiReasonTypes::Type eReason, GameCore::IDType eSubReason) {
    throw "TODO: reconstruct 0x29143a0";
}
// XP2 pending 0x2914760
Localization::String c6::diplomacy::Manager::FindReasonAgendaTextKey(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::AI::AiReasonTypes::Type eReason, GameCore::IDType eSubReason) {
    throw "TODO: reconstruct 0x2914760";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Diplomacy::Session::Instance
// XP2 pending 0x2916d70
c6::diplomacy::Session::~Session() {
    throw "TODO: reconstruct 0x2916d70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Diplomacy::Statement::Instance
// XP2 pending 0x2918110
c6::diplomacy::Statement::~Statement() {
    throw "TODO: reconstruct 0x2918110";
}
// XP2 pending 0x2918120
c6::diplomacy::Statement::~Statement() {
    throw "TODO: reconstruct 0x2918120";
}
// XP2 pending 0x29187a0
bool c6::diplomacy::Statement::GetDefaultNotificationText(const char * szKey, Localization::String & kMessage, Localization::String & kSummary) const {
    throw "TODO: reconstruct 0x29187a0";
}
// XP2 pending 0x2918960
bool c6::diplomacy::Statement::GetDefaultNotificationText(const char * szKey, const char * szSuffix, Localization::String & kMessage, Localization::String & kSummary) const {
    throw "TODO: reconstruct 0x2918960";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Diplomacy
// XP2 pending 0x2a9eae0
c6::diplomacy::PlayerDiplomacy::PlayerDiplomacy() {
    throw "TODO: reconstruct 0x2a9eae0";
}
// XP2 pending 0x2aa0a90
c6::diplomacy::PlayerDiplomacy::~PlayerDiplomacy() {
    throw "TODO: reconstruct 0x2aa0a90";
}
// XP2 pending 0x2aa7920
void c6::diplomacy::PlayerDiplomacy::NeverMakePeaceWith(GameCore::PlayerTypes eRecipient) {
    throw "TODO: reconstruct 0x2aa7920";
}
// XP2 pending 0x206df80
int c6::diplomacy::PlayerDiplomacy::NukesUsedAgainstMe(GameCore::PlayerTypes ePlayer) const {
    throw "TODO: reconstruct 0x206df80";
}
// XP2 pending 0x2421780
void c6::diplomacy::PlayerDiplomacy::SetNoOccupationPenalties(bool bNewValue) {
    throw "TODO: reconstruct 0x2421780";
}
// XP2 pending 0x2910560
GameCore::Player::DiplomacyBlackboard & c6::diplomacy::PlayerDiplomacy::GetBlackboard() {
    throw "TODO: reconstruct 0x2910560";
}
// XP2 pending 0x2aaec30
GameCore::AI::DiplomaticStates c6::diplomacy::PlayerDiplomacy::GetDiplomaticState(GameCore::PlayerTypes eOtherPlayer) const {
    throw "TODO: reconstruct 0x2aaec30";
}
// XP2 pending 0x2429330
int c6::diplomacy::PlayerDiplomacy::GetTurnLastWarInitiated() const {
    throw "TODO: reconstruct 0x2429330";
}
// XP2 pending 0x2429340
int c6::diplomacy::PlayerDiplomacy::GetTurnLastWarReceived() const {
    throw "TODO: reconstruct 0x2429340";
}
// XP2 pending 0x2423680
int c6::diplomacy::PlayerDiplomacy::GetTurnLastSurpriseWarInitiated() const {
    throw "TODO: reconstruct 0x2423680";
}
// XP2 pending 0x2429320
int c6::diplomacy::PlayerDiplomacy::GetNumWarsDeclared() const {
    throw "TODO: reconstruct 0x2429320";
}
// XP2 pending 0x2423670
int c6::diplomacy::PlayerDiplomacy::GetNumSurpriseWarsDeclared() const {
    throw "TODO: reconstruct 0x2423670";
}
// XP2 pending 0x2aa2070
void c6::diplomacy::PlayerDiplomacy::OnNukeUsed(const GameCore::Player::Instance * aggressor, const GameCore::PlotCoord & target, const GameCore::WMDTypes eWMD) {
    throw "TODO: reconstruct 0x2aa2070";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::IncursionData
// XP2 pending 0x2ab8ba0
AutoVariableString c6::diplomacy::IncursionData::toString() const {
    throw "TODO: reconstruct 0x2ab8ba0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::PromiseData
// XP2 pending 0x2ab8b40
AutoVariableString c6::diplomacy::PromiseData::toString() const {
    throw "TODO: reconstruct 0x2ab8b40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold: outside stock definitions
// XP2 pending 0x2be2670
// DWARF Rules_Diplomacy.cpp:38
GameCore::Rules::Diplomacy::Instance & GameCore::Rules::Diplomacy::Get() {
    throw "TODO: reconstruct 0x2be2670";
}
#endif // XP2 scaffold: outside stock definitions
