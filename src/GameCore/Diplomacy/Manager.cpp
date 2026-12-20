#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Context/Globals.hpp"
#include "Serialization/GameStream.hpp"
#include "GameCore/Reporting/Notification/PlayerNotifications.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "GameCore/Diplomacy/Statement/Instance.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Diplomacy/Statement/DeclareWar.hpp"

#include <algorithm>
#include <iterator>
#include <stdexcept>

namespace GameCore::Player {

// Linux XP2 RVA 0x2a9eae0
Diplomacy::Diplomacy() = default;

} // namespace GameCore::Player

namespace Simulation::Diplomacy {

namespace {

bool Includes(const GameCore::Diplomacy::Session::Instance& session, Int player) {
    return session.GetFromPlayer() == player || session.GetToPlayer() == player;
}

bool Alive(const GameCore::Diplomacy::Manager& manager, Int player) {
    auto it = manager.players.find(player);
    return it != manager.players.end() && it->second.alive;
}

bool CanClose(const GameCore::Diplomacy::Manager& manager, Int actor) {
    return actor == -1 || actor == manager.local_player || manager.IsAI(actor);
}

// Keep the host-provided expiry, but derive proposal metadata from the
// statement itself when available, just as the two notification scans do.
Notice ResolveNotice(const GameCore::Diplomacy::Manager& manager, Int owner, Id id, const Notice& metadata) {
    const auto& payloads = manager.players.at(owner).notice_statements;
    auto it = payloads.find(id);
    if (it == payloads.end() || metadata.expired) return metadata;
    const auto s = CreateNoticeStatement(it->second, manager.war_types);
    if (!s) return metadata;
    const auto other = NoticeOtherPlayer(it->second, owner);
    if (DealMessages::IsDeal(s->type))
        return {other, GameCore::Diplomacy::Statement::MakeDeal::GetActionType(), Int(s->deal_action)};
    if (s->type == GameCore::Diplomacy::Statement::Defeat::statement_type)
        return {other, GameCore::Diplomacy::Statement::Defeat::GetActionType(), 0, GameCore::Diplomacy::Statement::Defeat::ActionRequiresResponse()};
    if (s->type == GameCore::Diplomacy::Statement::Denounce::statement_type)
        return {other, GameCore::Diplomacy::Statement::Denounce::GetActionType(), 0, GameCore::Diplomacy::Statement::Denounce::ActionRequiresResponse()};
    if (s->type == GameCore::Diplomacy::Statement::Greeting::statement_type)
        return {other, GameCore::Diplomacy::Statement::Greeting::GetActionType(), 0, GameCore::Diplomacy::Statement::Greeting::ActionRequiresResponse()};
    if (s->type == GameCore::Diplomacy::Statement::Response::statement_type)
        return {other, GameCore::Diplomacy::Statement::Response::GetActionType(), 0, GameCore::Diplomacy::Statement::Response::ActionRequiresResponse()};
    if (GameCore::Diplomacy::Statement::Warning::Registered(s->type))
        return {other, GameCore::Diplomacy::Statement::Warning::GetActionType(s->type), 0, GameCore::Diplomacy::Statement::Warning::ActionRequiresResponse()};
    if (GameCore::Diplomacy::Statement::DeclareWar::Registered(s->type))
        return {other, GameCore::Diplomacy::Statement::DeclareWar::GetActionType(), 0, GameCore::Diplomacy::Statement::DeclareWar::ActionRequiresResponse()};
    if (IsMeeting(s->type))
        return {other, GameCore::Diplomacy::Statement::FirstMeeting::GetActionType(), 0, GameCore::Diplomacy::Statement::FirstMeeting::ActionRequiresResponse()};
    return {other, GameCore::Diplomacy::Statement::ProposeAction::GetActionType(*s), 0,
            GameCore::Diplomacy::Statement::ProposeAction::ActionRequiresResponse(*s)};
}

Id ResolveMode(const GameCore::Diplomacy::Manager& manager, Id mode) {
    if (mode) return mode;
    return manager.hotseat ? 8 : manager.network ? 2 : 0;
}

} // namespace

// Linux XP2 RVA 0x208ea80
AiStateInformation::AiStateInformation() = default;

}

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x290e120
Instance::Instance() : type(UINT32_MAX), from(-1), to(-1) {}

// Linux XP2 RVA 0x290e150
Instance::Instance(Simulation::Diplomacy::Id kind) : type(kind), from(-1), to(-1) {}

// Linux XP2 RVA 0x290e180
Instance::Instance(Simulation::Diplomacy::Id kind, Simulation::Diplomacy::Id sub) : type(kind), subtype(sub), from(-1), to(-1) {}

// Linux XP2 RVA 0x290e1d0
void Instance::Process() const {}

// Linux XP2 RVA 0x290e1e0
bool Instance::TestProcess(std::vector<Simulation::Diplomacy::Id>*) const { return true; }

// Linux XP2 RVA 0x290f370
Simulation::Diplomacy::AiStateInformation Instance::GetAiState() const { return {ai_state, reason, ai_auxiliary}; }

// Linux XP2 RVA 0x290f380
void Instance::SetAiState(const Simulation::Diplomacy::AiStateInformation& info) {
    ai_auxiliary = info.auxiliary;
    ai_state = info.state;
    reason = info.reason;
}

} // namespace GameCore::Diplomacy::Action

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x2918080
Instance::Instance() : Instance(-1, -1, UINT32_MAX, UINT32_MAX) {}

// Linux XP2 RVA 0x29180d0
Instance::Instance(Simulation::Diplomacy::Id kind) : Instance(-1, -1, kind, UINT32_MAX) {}

// Linux XP2 RVA 0x2918620
void Instance::ProcessResultAction() const {}

} // namespace GameCore::Diplomacy::Statement

namespace GameCore::Diplomacy::Session {

// Native construction initializes the lists. Use sentinels until the three setters run.
// Linux XP2 RVA 0x2916d10
Instance::Instance() : from(-1), to(-1), id(UINT32_MAX) {}

} // namespace GameCore::Diplomacy::Session

namespace Simulation::Diplomacy {

// Linux XP2 RVA 0x29151b0
PendingAction::PendingAction(Id kind, Int sender, Int recipient)
    : type(kind), from(sender), to(recipient) {}

// Linux XP2 RVA 0x2c760d0
PendingDeal::PendingDeal(Int from, Int to) : first(from), second(to) {}

}

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x206f8f0
Simulation::Diplomacy::Id Instance::GetType() const { return type; }

// Linux XP2 RVA 0x206f920
Simulation::Diplomacy::Id Instance::GetSubType() const { return subtype; }

// Linux XP2 RVA 0x2910570
void Instance::SetSubType(Simulation::Diplomacy::Id value) { subtype = value; }

// Linux XP2 RVA 0x206f930
Simulation::Diplomacy::Int Instance::GetFromPlayer() const { return from; }

// Linux XP2 RVA 0x290e8c0
void Instance::SetFromPlayer(Simulation::Diplomacy::Int value) { from = value; }

// Linux XP2 RVA 0x290e8a0
Simulation::Diplomacy::Int Instance::GetToPlayer() const { return to; }

// Linux XP2 RVA 0x290e8d0
void Instance::SetToPlayer(Simulation::Diplomacy::Int value) { to = value; }

// Linux XP2 RVA 0x29155a0
Simulation::Diplomacy::Id Instance::GetFlags() const { return flags; }

// Linux XP2 RVA 0x29155e0
void Instance::SetFlags(Simulation::Diplomacy::Id value) { flags = value; }

} // namespace GameCore::Diplomacy::Action

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x29156d0
Simulation::Diplomacy::Id Instance::GetType() const { return type; }

// Linux XP2 RVA 0x29156e0
Simulation::Diplomacy::Id Instance::GetSubType() const { return subtype; }

// Linux XP2 RVA 0x29110a0
Simulation::Diplomacy::Int Instance::GetFromPlayer() const { return from; }

// Linux XP2 RVA 0x29110b0
Simulation::Diplomacy::Int Instance::GetToPlayer() const { return to; }

// Linux XP2 RVA 0x29151a0
Simulation::Diplomacy::Id Instance::GetSessionID() const { return session; }

// Linux XP2 RVA 0x2917d00
void Instance::SetSessionID(Simulation::Diplomacy::Id value) { session = value; }

} // namespace GameCore::Diplomacy::Statement

namespace GameCore::Diplomacy::Session {

// Linux XP2 RVA 0x2722f70
Simulation::Diplomacy::Id Instance::GetID() const { return id; }

// Linux XP2 RVA 0x2915110
void Instance::SetID(Simulation::Diplomacy::Id value) { id = value; }

// Linux XP2 RVA 0x27814b0
Simulation::Diplomacy::Int Instance::GetFromPlayer() const { return from; }

// Linux XP2 RVA 0x2915120
void Instance::SetFromPlayer(Simulation::Diplomacy::Int value) { from = value; }

// Linux XP2 RVA 0x27814c0
Simulation::Diplomacy::Int Instance::GetToPlayer() const { return to; }

// Linux XP2 RVA 0x2915130
void Instance::SetToPlayer(Simulation::Diplomacy::Int value) { to = value; }

} // namespace GameCore::Diplomacy::Session

namespace Simulation::Diplomacy {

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

}

namespace GameCore::Diplomacy {

// Linux XP2 RVA 0x2b52900
bool Manager::IsAI(Simulation::Diplomacy::Int player) const {
    auto it = players.find(player);
    return it != players.end() && it->second.ai;
}

// Linux XP2 RVA 0x2912200
bool Manager::IsDiplomacyAllowed(Simulation::Diplomacy::Id mode) const {
    return diplomacy_enabled && !(Simulation::Diplomacy::ResolveMode(*this, mode) & 4);
}

// Linux XP2 RVA 0x2913d30
bool Manager::IsActionAllowed(Simulation::Diplomacy::Id action, Simulation::Diplomacy::Id mode) const {
    mode = Simulation::Diplomacy::ResolveMode(*this, mode);
    if (action == 0x44001a67) return true;
    if (mode & 4) return false;
    return action != 0x84e9dc8a || deals_enabled || (mode & 2);
}

// Linux XP2 RVA 0x2911670
bool Manager::HasOpenSession(Simulation::Diplomacy::Int player, Simulation::Diplomacy::Int other) const {
    if (other != -1) return HasOpenSession(Simulation::Diplomacy::MakeID(player, other));
    return std::ranges::any_of(open, [=](const GameCore::Diplomacy::Session::Instance& s) { return Simulation::Diplomacy::Includes(s, player); });
}

// Linux XP2 RVA 0x29116f0
GameCore::Diplomacy::Session::Instance* Manager::FindOpenSession(Simulation::Diplomacy::Id id) {
    auto it = std::ranges::find(open, id, &GameCore::Diplomacy::Session::Instance::GetID);
    return it == open.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x2911740
bool Manager::HasOpenControlSession(Simulation::Diplomacy::Int control) const {
    for (const auto& s : open)
        for (Simulation::Diplomacy::Int player : {s.from, s.to}) {
            auto it = players.find(player);
            if (it != players.end() && it->second.GetControlType() == control) return true;
        }
    return false;
}

// Linux XP2 RVA 0x29117f0
bool Manager::HasOpenSession(Simulation::Diplomacy::Id id) const {
    return std::ranges::find(open, id, &GameCore::Diplomacy::Session::Instance::GetID) != open.end();
}

// Linux XP2 RVA 0x2911800
GameCore::Diplomacy::Session::Instance* Manager::FindOpenSession(Simulation::Diplomacy::Int first, Simulation::Diplomacy::Int second) {
    return FindOpenSession(Simulation::Diplomacy::MakeID(first, second));
}

// Linux XP2 RVA 0x2911810
Simulation::Diplomacy::Id Manager::GetOpenSessionCount(Simulation::Diplomacy::Int player) const {
    return std::ranges::count_if(open, [=](const GameCore::Diplomacy::Session::Instance& s) { return Simulation::Diplomacy::Includes(s, player); });
}

// Linux XP2 RVA 0x2911870
GameCore::Diplomacy::Session::Instance* Manager::GetOpenSession(Simulation::Diplomacy::Id index) {
    return index < open.size() ? &*std::next(open.begin(), index) : nullptr;
}

// Linux XP2 RVA 0x29118b0
GameCore::Diplomacy::Session::Instance* Manager::FindClosedSession(Simulation::Diplomacy::Id id) {
    auto it = std::ranges::find(closed, id, &GameCore::Diplomacy::Session::Instance::GetID);
    return it == closed.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x2912c20
GameCore::Diplomacy::Session::Instance* Manager::GetActiveSession() {
    return active_ ? FindOpenSession(*active_) : nullptr;
}

// Linux XP2 RVA 0x2912d00
void Manager::SetActiveSession(Simulation::Diplomacy::Id id) {
    if (FindOpenSession(id)) active_ = id;
    else active_.reset();
}

} // namespace GameCore::Diplomacy

namespace GameCore::Diplomacy::Session {

// Linux XP2 RVA 0x2917030
bool Instance::HasPendingStatement(Simulation::Diplomacy::Int player, Simulation::Diplomacy::Int direction) const {
    if (direction == Simulation::Diplomacy::either) return !pending.empty();
    for (const auto& statement : pending)
        if ((direction == Simulation::Diplomacy::outgoing ? statement.from : statement.to) == player) return true;
    return false;
}

} // namespace GameCore::Diplomacy::Session

namespace GameCore::Diplomacy {

// Linux XP2 RVA 0x2913f90
bool Manager::HasPendingSessionStatements() const {
    return !open.empty();
}

// Linux XP2 RVA 0x2911d60
bool Manager::HasPendingSessionStatements(Simulation::Diplomacy::Int player, Simulation::Diplomacy::Int direction) const {
    for (const auto& s : open)
        if (Simulation::Diplomacy::Includes(s, player) && s.HasPendingStatement(player, direction)) return true;
    return false;
}

// Linux XP2 RVA 0x2911dd0
bool Manager::HasPendingSessionStatements(Simulation::Diplomacy::Int player, Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int direction) const {
    for (const auto& s : open)
        if (Simulation::Diplomacy::Includes(s, player) && Simulation::Diplomacy::Includes(s, other) && s.HasPendingStatement(player, direction))
            return true;
    return false;
}

// Linux XP2 RVA 0x2911e60
bool Manager::HasPendingControlStatements(Simulation::Diplomacy::Int control, Simulation::Diplomacy::Int direction) const {
    for (const auto& s : open)
        for (Simulation::Diplomacy::Int player : {s.from, s.to}) {
            if (control != -1) {
                auto it = players.find(player);
                if (it == players.end() || it->second.GetControlType() != control) continue;
            }
            if (s.HasPendingStatement(player, direction)) return true;
        }
    return false;
}

} // namespace GameCore::Diplomacy

namespace GameCore::Diplomacy::Session {

// Linux XP2 RVA 0x2917140
Simulation::Diplomacy::Id Instance::GetPendingStatementCount(Simulation::Diplomacy::Int player, Simulation::Diplomacy::Int direction) const {
    if (direction == Simulation::Diplomacy::either) return pending.size();
    return std::ranges::count(pending, player, direction == Simulation::Diplomacy::outgoing ? &GameCore::Diplomacy::Statement::Instance::from : &GameCore::Diplomacy::Statement::Instance::to);
}

// Linux XP2 RVA 0x2917490
bool Instance::HasQueuedStatement(Simulation::Diplomacy::Int player, Simulation::Diplomacy::Int direction) const {
    if (direction == Simulation::Diplomacy::either) return !queued.empty();
    for (const auto& s : queued)
        if ((direction == Simulation::Diplomacy::outgoing ? s.GetFromPlayer() : s.GetToPlayer()) == player) return true;
    return false;
}

// Linux XP2 RVA 0x29175a0
Simulation::Diplomacy::Id Instance::GetQueuedStatementCount(Simulation::Diplomacy::Int player, Simulation::Diplomacy::Int direction) const {
    if (direction == Simulation::Diplomacy::either) return queued.size();
    return std::ranges::count(queued, player, direction == Simulation::Diplomacy::outgoing ? &GameCore::Diplomacy::Statement::Instance::from : &GameCore::Diplomacy::Statement::Instance::to);
}

// Linux XP2 RVA 0x2917470
bool Instance::HasQueuedStatements() const {
    return !queued.empty();
}

} // namespace GameCore::Diplomacy::Session

namespace GameCore::Diplomacy {

// Linux XP2 RVA 0x2912eb0
bool Manager::HasQueuedSession(Simulation::Diplomacy::Int player) const {
    for (const auto& s : open)
        if (s.HasQueuedStatements() && Simulation::Diplomacy::Includes(s, player)) return true;
    return false;
}

} // namespace GameCore::Diplomacy

namespace GameCore::Diplomacy::Session {

// Linux XP2 RVA 0x29176d0
bool Instance::Add(GameCore::Diplomacy::Statement::Instance statement, GameCore::Diplomacy::Manager& manager) {
    statement.SetSessionID(GetID());
    if (statement.GetInitiator() == -1) statement.SetInitiator(from);
    pending.push_back(statement);
    if (statement.from == manager.local_player && manager.broadcast_statement)
        manager.broadcast_statement(statement);
    return true;
}

} // namespace GameCore::Diplomacy::Session

namespace GameCore::Diplomacy {

// Linux XP2 RVA 0x2911fa0
bool Manager::RequestSession(GameCore::Diplomacy::Statement::Instance statement) {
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
bool Manager::AddStatement(Simulation::Diplomacy::Id id, GameCore::Diplomacy::Statement::Instance statement) {
    if (statement.from != local_player && !players.at(statement.from).ai) return true;
    auto* s = FindOpenSession(id);
    return s && s->Add(statement, *this);
}

// Linux XP2 RVA 0x2912c30
bool Manager::AbandonSession(Simulation::Diplomacy::Id id, Simulation::Diplomacy::Int actor) {
    auto it = std::ranges::find(open, id, &GameCore::Diplomacy::Session::Instance::GetID);
    if (it == open.end() || !Simulation::Diplomacy::CanClose(*this, actor)) return false;
    if (active_ == id) active_.reset();
    open.erase(it);
    return true;
}

// Linux XP2 RVA 0x2912d70
bool Manager::HandleCloseSession(Simulation::Diplomacy::Id id, Simulation::Diplomacy::Int actor) {
    auto it = std::ranges::find(open, id, &GameCore::Diplomacy::Session::Instance::GetID);
    if (it == open.end() || !Simulation::Diplomacy::CanClose(*this, actor)) return false;
    if (active_ == id) active_.reset();
    closed.splice(closed.end(), open, it);
    if (report_closed) report_closed(id);
    Process();
    return true;
}

// Linux XP2 RVA 0x2913300
void Manager::CloseAllOpenSessions() {
    std::vector<Simulation::Diplomacy::Id> ids;
    for (const auto& s : open) ids.push_back(s.id);
    for (Simulation::Diplomacy::Id id : ids) HandleCloseSession(id, -1);
}

// Linux XP2 RVA 0x2914bd0
void Manager::OnGameTurnEnded(Simulation::Diplomacy::Id) {
    if (!open.empty()) CloseAllOpenSessions();
}

} // namespace GameCore::Diplomacy

namespace GameCore::Diplomacy::Session {

// Linux XP2 RVA 0x2917360
void Instance::Validate(const GameCore::Diplomacy::Manager& manager) {
    if (!manager.players.contains(from)) return;
    for (auto it = pending.begin(); it != pending.end();) {
        bool valid;
        if (manager.wars && GameCore::Diplomacy::Statement::DeclareWar::Registered(it->type)) valid = GameCore::Diplomacy::Statement::DeclareWar::IsValid();
        else if (Simulation::Diplomacy::IsProposal(it->type) && (it->type == GameCore::Diplomacy::Statement::MakePeace::statement_type
                                          ? manager.wars != nullptr : manager.proposals != nullptr))
            valid = GameCore::Diplomacy::Statement::ProposeAction::IsValid(*it, manager);
        else if (it->type == GameCore::Diplomacy::Statement::Defeat::statement_type) valid = GameCore::Diplomacy::Statement::Defeat::IsValid();
        else if (it->type == GameCore::Diplomacy::Statement::Denounce::statement_type) valid = GameCore::Diplomacy::Statement::Denounce::IsValid();
        else if (it->type == GameCore::Diplomacy::Statement::Greeting::statement_type) valid = GameCore::Diplomacy::Statement::Greeting::IsValid();
        else if (it->type == GameCore::Diplomacy::Statement::Response::statement_type) valid = GameCore::Diplomacy::Statement::Response::IsValid();
        else if (GameCore::Diplomacy::Statement::Warning::Registered(it->type)) valid = GameCore::Diplomacy::Statement::Warning::IsValid();
        else if (Simulation::DealMessages::IsDeal(it->type)) valid = GameCore::Diplomacy::Statement::MakeDeal::IsValid();
        else if (Simulation::Diplomacy::IsMeeting(it->type)) valid = GameCore::Diplomacy::Statement::FirstMeeting::IsValid();
        else valid = !manager.valid || manager.valid(*it);
        if (!valid) it = pending.erase(it);
        else ++it;
    }
}

} // namespace GameCore::Diplomacy::Session

namespace GameCore::Diplomacy {

// Linux XP2 RVA 0x2914aa0
void Manager::ValidatePending(Simulation::Diplomacy::Int player) {
    if (!players.contains(player)) return;
    std::vector<Simulation::Diplomacy::Id> abandoned;
    for (auto& s : open) {
        if (&s == GetActiveSession() || s.from != player) continue;
        s.Validate(*this);
        if (!s.HasQueuedStatements() && !s.HasPendingStatement(player, Simulation::Diplomacy::either))
            abandoned.push_back(s.id);
    }
    for (Simulation::Diplomacy::Id id : abandoned) AbandonSession(id, -1);
}

} // namespace GameCore::Diplomacy

namespace GameCore::Diplomacy::Session {

// Linux XP2 RVA 0x2917270
std::optional<GameCore::Diplomacy::Statement::Instance> Instance::RemoveNextPendingStatement(Simulation::Diplomacy::Int player, Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int direction) {
    if (direction != Simulation::Diplomacy::outgoing) return {};
    for (auto it = pending.begin(); it != pending.end(); ++it) {
        if (it->from != player || (other != -1 && it->to != other)) continue;
        GameCore::Diplomacy::Statement::Instance result = *it;
        pending.erase(it);
        return result;
    }
    return {};
}

// Linux XP2 RVA 0x29179c0
void Instance::RemoveMatchingPendingStatement(const GameCore::Diplomacy::Statement::Instance& statement) {
    auto it = std::ranges::find(pending, statement.from, &GameCore::Diplomacy::Statement::Instance::from);
    if (it != pending.end()) pending.erase(it);
}

// Linux XP2 RVA 0x2917970
void Instance::Process(std::optional<GameCore::Diplomacy::Statement::Instance> statement, GameCore::Diplomacy::Manager& manager) {
    if (!statement) return;
    history.push_back(*statement);
    RemoveMatchingPendingStatement(*statement);
    manager.Dispatch(history.back(), this);
}

// Linux XP2 RVA 0x2917b10
void Instance::AddToQueue(std::optional<GameCore::Diplomacy::Statement::Instance> statement) {
    if (statement) queued.push_back(*statement);
}

// Linux XP2 RVA 0x2917ac0
bool Instance::ProcessQueue(GameCore::Diplomacy::Manager& manager) {
    if (!queued.empty()) {
        GameCore::Diplomacy::Statement::Instance statement = queued.front();
        queued.pop_front();
        Process(statement, manager);
    }
    return false;
}

} // namespace GameCore::Diplomacy::Session

namespace GameCore::Diplomacy {

// Linux XP2 RVA 0x29119b0
bool Manager::ProcessStatement(std::optional<GameCore::Diplomacy::Statement::Instance> statement) {
    if (!statement) return false;
    const auto& s = *statement;
    const auto send = [&](bool delivered) {
        if (Simulation::DealMessages::IsDeal(s.type)) GameCore::Diplomacy::Statement::MakeDeal::SendNotification(s, nullptr, delivered, *this);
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
bool Manager::ProcessPendingSessionStatement(Simulation::Diplomacy::Int player, Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int direction) {
    if (direction != Simulation::Diplomacy::outgoing) return false;
    for (auto& s : open) {
        if (!Simulation::Diplomacy::Includes(s, player) || (other != -1 && !Simulation::Diplomacy::Includes(s, other))) continue;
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
    for (Simulation::Diplomacy::Int player : order)
        if (players.at(player).ai)
            while (ProcessPendingSessionStatement(player, -1, Simulation::Diplomacy::outgoing)) {}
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
bool Manager::HasPendingAction(Simulation::Diplomacy::Int player, Simulation::Diplomacy::Int direction) const {
    for (const auto& a : actions) {
        if ((direction == Simulation::Diplomacy::incoming || direction == Simulation::Diplomacy::either) && a.GetToPlayer() == player) return true;
        if ((direction == Simulation::Diplomacy::outgoing || direction == Simulation::Diplomacy::either) && a.GetFromPlayer() == player) return true;
    }
    return false;
}

// Linux XP2 RVA 0x29131c0
void Manager::RemovePendingAction(Simulation::Diplomacy::PendingAction action) {
    auto it = std::ranges::find(actions, action);
    if (it != actions.end()) actions.erase(it);
}

bool Manager::ProcessAction(std::optional<Simulation::Diplomacy::ActionValue> decoded) {
    if (!decoded) return false;
    RemovePendingAction(*decoded);
    Dispatch(*decoded);
    return true;
}

// Linux XP2 RVA 0x2913b70
bool Manager::SendAction(std::optional<Simulation::Diplomacy::ActionValue> action) {
    if (!action || !IsActionAllowed(action->type, 0)) return false;
    const Simulation::Diplomacy::Id flags = action->GetFlags();
    const Simulation::Diplomacy::Int sender = (flags & 2) ? action->to : action->from;
    const Simulation::Diplomacy::Int recipient = (flags & 2) ? action->from : action->to;
    const auto human = [&](Simulation::Diplomacy::Int player) { return players.contains(player) && !IsAI(player); };
    if (!human(sender)) {
        Dispatch(*action);
    } else if (local_player == sender || (human(recipient) && local_player == recipient) || synchronous) {
        if (broadcast_action) broadcast_action(*action, flags);
    }
    return true;
}

} // namespace GameCore::Diplomacy

namespace Simulation::Diplomacy {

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

}

namespace GameCore::Diplomacy {

// Linux XP2 RVA 0x2aa8e00
bool Manager::HasDirectionalNotification(Simulation::Diplomacy::Id action, Simulation::Diplomacy::Int player, Simulation::Diplomacy::Int other) const {
    const Simulation::Diplomacy::Id converted = Simulation::Diplomacy::ConvertAIDiplomaticActionID(action);
    bool proposal_five = false, other_proposal = false;
    auto it = players.find(player);
    if (it != players.end() && it->second.notifications) {
        const auto& p = it->second;
        for (const auto& record : p.notifications->records) {
            if (record.type != 0xe661da67 || record.locks > 0 || record.dismissed) continue;
            auto payload = p.notices.find(record.id);
            if (payload == p.notices.end()) continue;
            const auto n = Simulation::Diplomacy::ResolveNotice(*this, player, record.id, payload->second);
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
bool Manager::HasPendingNotificationForAction(Simulation::Diplomacy::Id action, Simulation::Diplomacy::Int player, Simulation::Diplomacy::Int other) const {
    const bool first = HasDirectionalNotification(action, player, other);
    if (action == 0x4802dde8 || action == 0xd6c8e272)
        return first && HasDirectionalNotification(action, other, player);
    return first || HasDirectionalNotification(action, other, player);
}

// Linux XP2 RVA 0x2aa9090
void Manager::RemoveDirectionalNotification(Simulation::Diplomacy::Id action, Simulation::Diplomacy::Int player, Simulation::Diplomacy::Int other, std::optional<Simulation::Diplomacy::Id> except) {
    auto it = players.find(player);
    if (it == players.end() || !it->second.notifications) return;
    auto& p = it->second;
    const Simulation::Diplomacy::Id converted = Simulation::Diplomacy::ConvertAIDiplomaticActionID(action);
    for (auto& record : p.notifications->records) {
        if (record.id == except || record.type != 0xe661da67 || record.dismissed) continue;
        auto payload = p.notices.find(record.id);
        if (payload == p.notices.end()) continue;
        const auto n = Simulation::Diplomacy::ResolveNotice(*this, player, record.id, payload->second);
        if (n.expired || n.other != other || n.action != converted || !n.RequiresResponse()) continue;
        if (notification_effects) p.notifications->Dismiss(player, record.id, *notification_effects);
        else record.dismissed = true;
        return;
    }
}

// Linux XP2 RVA 0x2aa9280
void Manager::RemovePendingNotificationsForAction(Simulation::Diplomacy::Id action, Simulation::Diplomacy::Int player, Simulation::Diplomacy::Int other) {
    RemoveDirectionalNotification(action, player, other, {});
    RemoveDirectionalNotification(action, other, player, {});
}

// Linux XP2 RVA 0x2c757c0
bool Manager::HasPendingDealBetween(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to) const {
    for (const auto& pair : pending_deals)
        if (pair.GetFromPlayer() == from && (to == -1 || pair.GetToPlayer() == to)) return true;
    if (!Simulation::Diplomacy::Alive(*this, from)) {
        if (!Simulation::Diplomacy::Alive(*this, to)) return false;
        std::swap(from, to);
    }
    return HasPendingNotificationForAction(0x00eb1858, from, to) ||
           HasPendingNotificationForAction(0x03d12c08, from, to);
}

// Linux XP2 RVA 0x2913290
bool Manager::HasPendingDeal(Simulation::Diplomacy::Int player, Simulation::Diplomacy::Int) const {
    return HasPendingDealBetween(player, -1);
}

// Linux XP2 RVA 0x2c75160
void Manager::RemovePendingDeal(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to) {
    auto it = std::ranges::find(pending_deals, Simulation::Diplomacy::PendingDeal{from, to});
    if (it != pending_deals.end()) pending_deals.erase(it);
}

// Linux XP2 RVA 0x2c750a0
void Manager::RemoveNotifications(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to) {
    if (!Simulation::Diplomacy::Alive(*this, to)) {
        if (!Simulation::Diplomacy::Alive(*this, from)) return;
        std::swap(from, to);
    }
    RemovePendingNotificationsForAction(0x00eb1858, to, from);
    RemovePendingNotificationsForAction(0x03d12c08, to, from);
}

} // namespace GameCore::Diplomacy

namespace Simulation::Diplomacy {

GameCore::Diplomacy::Deal::Instance& AssignDeal(GameCore::Diplomacy::Deal::Instance& target, const GameCore::Diplomacy::Deal::Instance& source) {
    return target.Assign(source);
}

// Linux XP2 RVA 0x2c74700
GameCore::Diplomacy::Deal::Instance* SetWorkingDeal(GameCore::Diplomacy::Deal::Manager& deals, Deals::Direction direction, Int first,
                                Int second, const GameCore::Diplomacy::Deal::Instance& source) {
    auto* target = deals.GetWorkingDeal(direction, first, second);
    if (target) AssignDeal(*target, source);
    return target;
}

}

namespace GameCore::Diplomacy {

// Linux XP2 RVA 0x2c74fb0
Simulation::Diplomacy::Int Manager::ProcessDeal(Simulation::Diplomacy::Int action, Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, const GameCore::Diplomacy::Deal::Instance& proposal,
                         bool flag, GameCore::Diplomacy::Deal::Manager& deals) {
    RemovePendingDeal(from, to);
    if (action == 8 || action == 1 || action == 2 || action == 12) RemoveNotifications(from, to);
    if (action == 8) return 8;
    Simulation::Diplomacy::SetWorkingDeal(deals, Simulation::Deals::Direction::outgoing, from, to, proposal);
    Simulation::Diplomacy::SetWorkingDeal(deals, Simulation::Deals::Direction::incoming, to, from, proposal);
    if (Simulation::Diplomacy::Alive(*this, to)) {
        if (IsAI(to)) {
            if (ai_process_deal) return ai_process_deal(action, proposal, flag);
            auto* context = Context::Globals::GetContext();
            if (context && &context->GetStream().deals == &deals) {
                auto& game = context->GetStream().game;
                auto* player = game.GetPlayer(to);
                if (player && !game.IsMajor(to) && player->m_pkDiplomaticAi &&
                    player->GetDiplomaticAI().GetPlayer() == player)
                    return int(player->GetDiplomaticAI().ProcessDeal(Deal::ProposalAction{action}, proposal, flag));
            }
            throw std::logic_error("missing diplomatic AI deal handler");
        }
        if (action == 1) deals.EnactWorkingDeal(from, to);
    }
    return 8;
}

} // namespace GameCore::Diplomacy

namespace GameCore::Player {

// Linux XP2 RVA 0x2aac1a0
Simulation::Diplomacy::Int Diplomacy::GetLastTurnOfferedDeal(Simulation::Diplomacy::Int other) const {
    return Simulation::Diplomacy::Id(other) < last_deal_turn.size() ? last_deal_turn[other] : 0;
}

// Linux XP2 RVA 0x2aac1c0
void Diplomacy::SetLastTurnOfferedDeal(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int turn) {
    if (Simulation::Diplomacy::Id(other) < last_deal_turn.size()) last_deal_turn[other] = turn;
}

// Linux XP2 RVA 0x2aabdc0
void Diplomacy::CheckForEarlyResearchAgreementTrigger(Simulation::Diplomacy::Int tech, const GameCore::Game::DiplomaticRelations& game) const {
    for (Simulation::Diplomacy::Int other : alive_majors) {
        if (GetResearchAgreementTech(other, game) != tech) continue;
        const auto& source = game.sources.at(other);
        if (!game.technologies || !source.techs) throw std::logic_error("missing agreement research");
        if (!source.techs->HasBoostBeenTriggered(*game.technologies, tech))
            source.techs->TriggerBoost(*game.technologies, tech, 5, source.research_effects);
    }
}

// Linux XP2 RVA 0x2aa1af0
void Diplomacy::StartTradeRouteFrom(Simulation::WorkerCityID origin, Simulation::WorkerCityID destination,
                                          const Simulation::Contact::Manager& contacts) {
    if (origin.owner == player) RecheckVisibilityOn(destination.owner, contacts);
}

// Linux XP2 RVA 0x2aa1b40
void Diplomacy::EndTradeRouteFrom(Simulation::Diplomacy::Int origin, Simulation::Diplomacy::Int destination, const Simulation::Contact::Manager& contacts) {
    if (origin == player) RecheckVisibilityOn(destination, contacts);
}

// Linux XP2 RVA 0x2aa7290
bool Diplomacy::HasDenounced(Simulation::Diplomacy::Int other) const {
    return denounced_turn.at(other) >= 0;
}

// Linux XP2 RVA 0x2aaae60
Simulation::Diplomacy::Int Diplomacy::GetDenouncedTurn(Simulation::Diplomacy::Int other) const {
    return denounced_turn.at(other);
}

// Linux XP2 RVA 0x2aaae30
void Diplomacy::ResetDenouncement(Simulation::Diplomacy::Int other) {
    if (other != -1) denounced_turn.at(other) = -1;
}

// Linux XP2 RVA 0x2aac1f0
Simulation::Diplomacy::Int Diplomacy::GetWarWearinessFrom(Simulation::Diplomacy::Int other) const {
    return static_cast<Simulation::Diplomacy::Id>(other) < weariness.size() ? weariness[other] : 0;
}

// Linux XP2 RVA 0x2aa6e90
void Diplomacy::ChangeWarWearinessFrom(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int delta) {
    if (static_cast<Simulation::Diplomacy::Id>(other) >= weariness.size()) return;
    auto& value = weariness[other];
    value = std::max(Simulation::Diplomacy::Int{0}, static_cast<Simulation::Diplomacy::Int>(std::int64_t{value} + delta));
}

// Linux XP2 RVA 0x2aa2e80
void Diplomacy::DoWarWearinessDecay() {
    for (Simulation::Diplomacy::Int other : alive_majors) {
        if (!met.at(other) || GetWarWearinessFrom(other) <= 0) continue;
        const Simulation::Diplomacy::Int rate = at_war.at(other) ? decay_war : decay_peace;
        ChangeWarWearinessFrom(other, static_cast<Simulation::Diplomacy::Int>(-std::int64_t{rate}));
    }
}

} // namespace GameCore::Player

namespace Simulation::Diplomacy {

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

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2aaeab0
bool Diplomacy::HasFavorFor(Simulation::Diplomacy::Id reason) const {
    const Simulation::Diplomacy::Id promise = Simulation::Diplomacy::GetPromiseType(reason);
    if (promise == UINT32_MAX) return true;
    Simulation::Diplomacy::Int cost = 0;
    for (auto [type, amount] : promise_costs)
        if (type == promise) cost = static_cast<Simulation::Diplomacy::Int>(std::int64_t{cost} + amount);
    return favor >= cost;
}

} // namespace GameCore::Player

namespace Simulation::Diplomacy {

static void RequestMessage(GameCore::Player::Diplomacy& p, Message message, Id type) {
    if (!p.manager) throw std::logic_error("missing diplomacy manager for warning or kudo");
    const AiStateInformation info{message.kudo ? 3 : 4, message.reason};
    auto statement = GameCore::Diplomacy::Statement::Warning::Create(type, p.player, message.other, &info);
    if (!p.manager->RequestSession(statement)) p.messages.push_back(message);
    else if (p.sent) p.sent(message);
}

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2aa39f0
void Diplomacy::SendKudoTo(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id reason, bool alternate) {
    if (at_war.at(other)) return;
    Simulation::Diplomacy::RequestMessage(*this, {true, other, reason, alternate}, alternate ? 0x601660d6 : 0x3bde59e3);
}

// Linux XP2 RVA 0x2aa3ae0
void Diplomacy::SendWarningTo(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id reason, bool alternate) {
    if (allied.at(other) || at_war.at(other) || !HasFavorFor(reason)) return;
    Simulation::Diplomacy::RequestMessage(*this, {false, other, reason, alternate}, alternate ? 0x8e012493 : 0x379ac48b);
}

// Linux XP2 RVA 0x2aa2c70
void Diplomacy::DoTurn(Simulation::Diplomacy::Int turn) {
    EditBlackboard().Update();
    if (update_blackboard) update_blackboard();
    DoWarWearinessDecay();
    if (apply_weariness) apply_weariness();
    if (turn > denounce_limit) {
        const Simulation::Diplomacy::Int cutoff = static_cast<Simulation::Diplomacy::Int>(std::int64_t{turn} - denounce_limit);
        for (Simulation::Diplomacy::Int other : alive_majors) {
            auto& stamp = denounced_turn.at(other);
            if (stamp < 0 || stamp >= cutoff) continue;
            stamp = -1;
            if (denouncement_expired) denouncement_expired(other);
        }
    }
    std::vector<Simulation::Diplomacy::Message> retry;
    retry.swap(messages);
    for (auto m : retry) {
        if (m.kudo) SendKudoTo(m.other, m.reason, m.alternate);
        else SendWarningTo(m.other, m.reason, m.alternate);
    }
    if (manager && manager->wars) UpdateAvailableCasusBelli(*manager->wars);
}

// Linux XP2 RVA 0x2aa4c10
bool Diplomacy::IsAtWarWithHumans(std::span<const Simulation::Diplomacy::Int> alive, const GameCore::Diplomacy::Manager& game) const {
    for (auto id : alive) {
        if (id != player && !game.players.at(id).ai && at_war.at(id)) return true;
    }
    return false;
}

} // namespace GameCore::Player

namespace GameCore::Diplomacy::Action {

// XP2 pending 0x290e1b0
// XP2 pending 0x290e1c0
void Instance::Destruct() {
    /* XP2 assembly
    0x290e1b0: ret
    */
    /* XP2 assembly
    0x290e1c0: ud2
    */
    ::xp2::unimplemented(0x290e1b0);
}

} // namespace GameCore::Diplomacy::Action

namespace GameCore::Diplomacy {

// Linux XP2 RVA 0x2911220
const char * Manager::GetSafeKeyName(const Simulation::Diplomacy::MessageRegistry& registry, unsigned int uiKey) {
    const char* name = registry.GetKeyName(uiKey);
    return name ? name : "Unknown";
}

// XP2 pending 0x2911240
const char * Manager::GetKeyNameOrNumber(unsigned int uiKey, char * pszBuffer, unsigned int uiBufferSize) {
    /* XP2 assembly
    0x2911240: push   rbp
    0x2911241: push   r15
    0x2911243: push   r14
    0x2911245: push   rbx
    0x2911246: push   rax
    0x2911247: mov    r15d,edx
    0x291124a: mov    r14,rsi
    0x291124d: mov    ebp,edi
    0x291124f: call   1f0d8a0 <GameCore::Diplomacy::Manager::GetKeyName(unsigned int)@plt>
    0x2911254: mov    rbx,rax
    0x2911257: test   rbx,rbx
    0x291125a: je     291128e
    0x291125c: test   r14,r14
    0x291125f: je     291126f
    0x2911261: mov    edx,r15d
    0x2911264: mov    rdi,r14
    0x2911267: mov    rsi,rbx
    0x291126a: call   1fa44e0 <Platform::strncpy(char*, char const*, unsigned long)@plt>
    0x291126f: mov    rdi,rbx
    0x2911272: call   1eb9150 <strlen@plt>
    0x2911277: add    r15d,0xffffffff
    0x291127b: cmp    rax,r15
    0x291127e: mov    rax,rbx
    0x2911281: cmovb  rax,r14
    0x2911285: test   r14,r14
    0x2911288: cmove  rax,rbx
    0x291128c: jmp    29112ac
    0x291128e: test   r14,r14
    0x2911291: je     29112a9
    0x2911293: mov    esi,r15d
    0x2911296: lea    rdx,[rip+0x6742e8]        # 2f85585 <typeinfo name for GameCore::Messages::PlayerSwap+0x125>
    0x291129d: xor    eax,eax
    0x291129f: mov    rdi,r14
    0x29112a2: mov    ecx,ebp
    0x29112a4: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x29112a9: mov    rax,r14
    0x29112ac: add    rsp,0x8
    0x29112b0: pop    rbx
    0x29112b1: pop    r14
    0x29112b3: pop    r15
    0x29112b5: pop    rbp
    0x29112b6: ret
    */
    ::xp2::unimplemented(0x2911240);
}

// XP2 pending 0x2912270
void Manager::Log(const GameCore::Diplomacy::Statement::Instance * pkStatement, const char * szMessage) {
    /* XP2 assembly
    0x2912270: push   rbp
    0x2912271: push   r15
    0x2912273: push   r14
    0x2912275: push   r13
    0x2912277: push   r12
    0x2912279: push   rbx
    0x291227a: sub    rsp,0x368
    0x2912281: mov    r14,rsi
    0x2912284: mov    rbx,rdi
    0x2912287: test   rbx,rbx
    0x291228a: je     2912471
    0x2912290: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2912295: mov    rcx,QWORD PTR [rax]
    0x2912298: mov    esi,0x29df0af7
    0x291229d: mov    rdi,rax
    0x29122a0: call   QWORD PTR [rcx+0x48]
    0x29122a3: mov    r15,rax
    0x29122a6: test   r15,r15
    0x29122a9: je     2912471
    0x29122af: mov    rax,QWORD PTR [r15]
    0x29122b2: mov    rdi,r15
    0x29122b5: call   QWORD PTR [rax+0x38]
    0x29122b8: test   al,al
    0x29122ba: je     2912471
    0x29122c0: lea    rdi,[rsp+0x258]
    0x29122c8: call   1f22c30 <String::Buffer<256u, (String::Encoding)0>::Buffer()@plt>
    0x29122cd: lea    rdi,[rsp+0x148]
    0x29122d5: call   1f22c30 <String::Buffer<256u, (String::Encoding)0>::Buffer()@plt>
    0x29122da: lea    rdi,[rsp+0x38]
    0x29122df: call   1f22c30 <String::Buffer<256u, (String::Encoding)0>::Buffer()@plt>
    0x29122e4: mov    rax,QWORD PTR [r15]
    0x29122e7: mov    r12,QWORD PTR [rax+0x10]
    0x29122eb: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x29122f0: mov    rdi,rax
    0x29122f3: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x29122f8: mov    ebp,eax
    0x29122fa: mov    rdi,rbx
    0x29122fd: call   1f70bb0 <GameCore::Diplomacy::Statement::Instance::GetFromPlayer() const@plt>
    0x2912302: mov    DWORD PTR [rsp+0x2c],eax
    0x2912306: mov    rdi,rbx
    0x2912309: call   1f72ac0 <GameCore::Diplomacy::Statement::Instance::GetToPlayer() const@plt>
    0x291230e: mov    DWORD PTR [rsp+0x28],eax
    0x2912312: mov    rdi,rbx
    0x2912315: call   1f84700 <GameCore::Diplomacy::Statement::Instance::GetInitiator() const@plt>
    0x291231a: mov    DWORD PTR [rsp+0x24],eax
    0x291231e: mov    rdi,rbx
    0x2912321: call   1f9d830 <GameCore::Diplomacy::Statement::Instance::GetType() const@plt>
    0x2912326: mov    r13d,eax
    0x2912329: lea    rdi,[rsp+0x18]
    0x291232e: lea    rsi,[rsp+0x258]
    0x2912336: call   1f7adf0 <String::Buffer<256u, (String::Encoding)0>::GetBufferWriter()@plt>
    0x291233b: mov    DWORD PTR [rsp+0x20],ebp
    0x291233f: mov    QWORD PTR [rsp+0x30],r12
    0x2912344: lea    rdi,[rsp+0x18]
    0x2912349: call   1eafae0 <String::Buffer<256u, (String::Encoding)0>::Writer::operator char*()@plt>
    0x291234e: mov    rbp,rax
    0x2912351: lea    rdi,[rsp+0x258]
    0x2912359: call   1e54630 <String::Buffer<256u, (String::Encoding)0>::GetBufferSize() const@plt>
    0x291235e: mov    edi,r13d
    0x2912361: mov    rsi,rbp
    0x2912364: mov    edx,eax
    0x2912366: call   1f6b590 <GameCore::Diplomacy::Manager::GetKeyNameOrNumber(unsigned int, char*, unsigned int)@plt>
    0x291236b: mov    r13,rax
    0x291236e: mov    rdi,rbx
    0x2912371: call   1ecea40 <GameCore::Diplomacy::Statement::Instance::GetSubType() const@plt>
    0x2912376: mov    ebp,eax
    0x2912378: lea    rdi,[rsp+0x10]
    0x291237d: lea    rsi,[rsp+0x148]
    0x2912385: call   1f7adf0 <String::Buffer<256u, (String::Encoding)0>::GetBufferWriter()@plt>
    0x291238a: lea    rdi,[rsp+0x10]
    0x291238f: call   1eafae0 <String::Buffer<256u, (String::Encoding)0>::Writer::operator char*()@plt>
    0x2912394: mov    r12,rax
    0x2912397: lea    rdi,[rsp+0x148]
    0x291239f: call   1e54630 <String::Buffer<256u, (String::Encoding)0>::GetBufferSize() const@plt>
    0x29123a4: mov    edi,ebp
    0x29123a6: mov    rsi,r12
    0x29123a9: mov    edx,eax
    0x29123ab: call   1f6b590 <GameCore::Diplomacy::Manager::GetKeyNameOrNumber(unsigned int, char*, unsigned int)@plt>
    0x29123b0: mov    r12,rax
    0x29123b3: mov    rdi,rbx
    0x29123b6: call   1ef7b20 <GameCore::Diplomacy::Statement::Instance::GetResponseType() const@plt>
    0x29123bb: mov    ebx,eax
    0x29123bd: lea    rdi,[rsp+0x8]
    0x29123c2: lea    rsi,[rsp+0x38]
    0x29123c7: call   1f7adf0 <String::Buffer<256u, (String::Encoding)0>::GetBufferWriter()@plt>
    0x29123cc: lea    rdi,[rsp+0x8]
    0x29123d1: call   1eafae0 <String::Buffer<256u, (String::Encoding)0>::Writer::operator char*()@plt>
    0x29123d6: mov    rbp,rax
    0x29123d9: lea    rdi,[rsp+0x38]
    0x29123de: call   1e54630 <String::Buffer<256u, (String::Encoding)0>::GetBufferSize() const@plt>
    0x29123e3: mov    edi,ebx
    0x29123e5: mov    rsi,rbp
    0x29123e8: mov    edx,eax
    0x29123ea: call   1f6b590 <GameCore::Diplomacy::Manager::GetKeyNameOrNumber(unsigned int, char*, unsigned int)@plt>
    0x29123ef: mov    rbx,rax
    0x29123f2: test   r14,r14
    0x29123f5: lea    rbp,[rip+0x4ea956]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29123fc: cmovne rbp,r14
    0x2912400: lea    rsi,[rip+0x61d9be]        # 2f2fdc5 <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x4a5>
    0x2912407: mov    eax,0x0
    0x291240c: mov    rdi,r15
    0x291240f: mov    edx,DWORD PTR [rsp+0x20]
    0x2912413: mov    ecx,DWORD PTR [rsp+0x2c]
    0x2912417: mov    r8d,DWORD PTR [rsp+0x28]
    0x291241c: mov    r9d,DWORD PTR [rsp+0x24]
    0x2912421: push   rbp
    0x2912422: push   rbx
    0x2912423: push   r12
    0x2912425: push   r13
    0x2912427: call   QWORD PTR [rsp+0x50]
    0x291242b: add    rsp,0x20
    0x291242f: lea    rdi,[rsp+0x8]
    0x2912434: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2912439: lea    rdi,[rsp+0x10]
    0x291243e: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2912443: lea    rdi,[rsp+0x18]
    0x2912448: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x291244d: lea    rdi,[rsp+0x38]
    0x2912452: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2912457: lea    rdi,[rsp+0x148]
    0x291245f: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2912464: lea    rdi,[rsp+0x258]
    0x291246c: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2912471: add    rsp,0x368
    0x2912478: pop    rbx
    0x2912479: pop    r12
    0x291247b: pop    r13
    0x291247d: pop    r14
    0x291247f: pop    r15
    0x2912481: pop    rbp
    0x2912482: ret
    0x2912483: mov    rbx,rax
    0x2912486: jmp    29124c7
    0x2912488: mov    rbx,rax
    0x291248b: jmp    29124d4
    0x291248d: mov    rbx,rax
    0x2912490: lea    rdi,[rsp+0x8]
    0x2912495: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x291249a: jmp    291249f
    0x291249c: mov    rbx,rax
    0x291249f: lea    rdi,[rsp+0x10]
    0x29124a4: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x29124a9: jmp    29124ae
    0x29124ab: mov    rbx,rax
    0x29124ae: lea    rdi,[rsp+0x18]
    0x29124b3: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x29124b8: jmp    29124bd
    0x29124ba: mov    rbx,rax
    0x29124bd: lea    rdi,[rsp+0x38]
    0x29124c2: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x29124c7: lea    rdi,[rsp+0x148]
    0x29124cf: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x29124d4: lea    rdi,[rsp+0x258]
    0x29124dc: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x29124e1: mov    rdi,rbx
    0x29124e4: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2912270);
}

// XP2 pending 0x2912990
void Manager::Log(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, const char * szMessage) {
    /* XP2 assembly
    0x2912990: push   rbp
    0x2912991: push   r15
    0x2912993: push   r14
    0x2912995: push   r12
    0x2912997: push   rbx
    0x2912998: mov    rbx,rdx
    0x291299b: mov    r14d,esi
    0x291299e: mov    r15d,edi
    0x29129a1: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x29129a6: mov    rcx,QWORD PTR [rax]
    0x29129a9: mov    esi,0x29df0af7
    0x29129ae: mov    rdi,rax
    0x29129b1: call   QWORD PTR [rcx+0x48]
    0x29129b4: mov    rbp,rax
    0x29129b7: test   rbp,rbp
    0x29129ba: je     2912a11
    0x29129bc: mov    rax,QWORD PTR [rbp+0x0]
    0x29129c0: mov    rdi,rbp
    0x29129c3: call   QWORD PTR [rax+0x38]
    0x29129c6: test   al,al
    0x29129c8: je     2912a11
    0x29129ca: mov    rax,QWORD PTR [rbp+0x0]
    0x29129ce: mov    r12,QWORD PTR [rax+0x10]
    0x29129d2: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x29129d7: mov    rdi,rax
    0x29129da: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x29129df: mov    ecx,eax
    0x29129e1: test   rbx,rbx
    0x29129e4: lea    r9,[rip+0x4ea367]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29129eb: cmovne r9,rbx
    0x29129ef: lea    rsi,[rip+0x61d3f0]        # 2f2fde6 <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x4c6>
    0x29129f6: xor    eax,eax
    0x29129f8: mov    rdi,rbp
    0x29129fb: mov    edx,ecx
    0x29129fd: mov    ecx,r15d
    0x2912a00: mov    r8d,r14d
    0x2912a03: mov    r11,r12
    0x2912a06: pop    rbx
    0x2912a07: pop    r12
    0x2912a09: pop    r14
    0x2912a0b: pop    r15
    0x2912a0d: pop    rbp
    0x2912a0e: jmp    r11
    0x2912a11: pop    rbx
    0x2912a12: pop    r12
    0x2912a14: pop    r14
    0x2912a16: pop    r15
    0x2912a18: pop    rbp
    0x2912a19: ret
    */
    ::xp2::unimplemented(0x2912990);
}

// XP2 pending 0x2912fe0
void Manager::Log(const GameCore::Diplomacy::Action::Instance * pkAction, const char * szMessage) {
    /* XP2 assembly
    0x2912fe0: push   rbp
    0x2912fe1: push   r15
    0x2912fe3: push   r14
    0x2912fe5: push   r13
    0x2912fe7: push   r12
    0x2912fe9: push   rbx
    0x2912fea: sub    rsp,0x248
    0x2912ff1: mov    r14,rsi
    0x2912ff4: mov    rbx,rdi
    0x2912ff7: test   rbx,rbx
    0x2912ffa: je     2913161
    0x2913000: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2913005: mov    rcx,QWORD PTR [rax]
    0x2913008: mov    esi,0x29df0af7
    0x291300d: mov    rdi,rax
    0x2913010: call   QWORD PTR [rcx+0x48]
    0x2913013: mov    r15,rax
    0x2913016: test   r15,r15
    0x2913019: je     2913161
    0x291301f: mov    rax,QWORD PTR [r15]
    0x2913022: mov    rdi,r15
    0x2913025: call   QWORD PTR [rax+0x38]
    0x2913028: test   al,al
    0x291302a: je     2913161
    0x2913030: lea    rdi,[rsp+0x138]
    0x2913038: call   1f22c30 <String::Buffer<256u, (String::Encoding)0>::Buffer()@plt>
    0x291303d: lea    rdi,[rsp+0x28]
    0x2913042: call   1f22c30 <String::Buffer<256u, (String::Encoding)0>::Buffer()@plt>
    0x2913047: mov    rax,QWORD PTR [r15]
    0x291304a: mov    rax,QWORD PTR [rax+0x10]
    0x291304e: mov    QWORD PTR [rsp+0x20],rax
    0x2913053: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2913058: mov    rdi,rax
    0x291305b: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2913060: mov    DWORD PTR [rsp+0x1c],eax
    0x2913064: mov    rdi,rbx
    0x2913067: call   1f4f230 <GameCore::Diplomacy::Action::Instance::GetFromPlayer() const@plt>
    0x291306c: mov    DWORD PTR [rsp+0x18],eax
    0x2913070: mov    rdi,rbx
    0x2913073: call   1eeba70 <GameCore::Diplomacy::Action::Instance::GetToPlayer() const@plt>
    0x2913078: mov    r13d,eax
    0x291307b: mov    rdi,rbx
    0x291307e: call   1ec6170 <GameCore::Diplomacy::Action::Instance::GetType() const@plt>
    0x2913083: mov    r12d,eax
    0x2913086: lea    rdi,[rsp+0x10]
    0x291308b: lea    rsi,[rsp+0x138]
    0x2913093: call   1f7adf0 <String::Buffer<256u, (String::Encoding)0>::GetBufferWriter()@plt>
    0x2913098: lea    rdi,[rsp+0x10]
    0x291309d: call   1eafae0 <String::Buffer<256u, (String::Encoding)0>::Writer::operator char*()@plt>
    0x29130a2: mov    rbp,rax
    0x29130a5: lea    rdi,[rsp+0x138]
    0x29130ad: call   1e54630 <String::Buffer<256u, (String::Encoding)0>::GetBufferSize() const@plt>
    0x29130b2: mov    edi,r12d
    0x29130b5: mov    rsi,rbp
    0x29130b8: mov    edx,eax
    0x29130ba: call   1f6b590 <GameCore::Diplomacy::Manager::GetKeyNameOrNumber(unsigned int, char*, unsigned int)@plt>
    0x29130bf: mov    r12,rax
    0x29130c2: mov    rdi,rbx
    0x29130c5: call   1f3e520 <GameCore::Diplomacy::Action::Instance::GetSubType() const@plt>
    0x29130ca: mov    ebx,eax
    0x29130cc: lea    rdi,[rsp+0x8]
    0x29130d1: lea    rsi,[rsp+0x28]
    0x29130d6: call   1f7adf0 <String::Buffer<256u, (String::Encoding)0>::GetBufferWriter()@plt>
    0x29130db: lea    rdi,[rsp+0x8]
    0x29130e0: call   1eafae0 <String::Buffer<256u, (String::Encoding)0>::Writer::operator char*()@plt>
    0x29130e5: mov    rbp,rax
    0x29130e8: lea    rdi,[rsp+0x28]
    0x29130ed: call   1e54630 <String::Buffer<256u, (String::Encoding)0>::GetBufferSize() const@plt>
    0x29130f2: mov    edi,ebx
    0x29130f4: mov    rsi,rbp
    0x29130f7: mov    edx,eax
    0x29130f9: call   1f6b590 <GameCore::Diplomacy::Manager::GetKeyNameOrNumber(unsigned int, char*, unsigned int)@plt>
    0x29130fe: mov    rbp,rax
    0x2913101: test   r14,r14
    0x2913104: lea    rbx,[rip+0x4e9c47]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x291310b: cmovne rbx,r14
    0x291310f: lea    rsi,[rip+0x61cced]        # 2f2fe03 <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x4e3>
    0x2913116: mov    eax,0x0
    0x291311b: mov    rdi,r15
    0x291311e: mov    edx,DWORD PTR [rsp+0x1c]
    0x2913122: mov    ecx,DWORD PTR [rsp+0x18]
    0x2913126: mov    r8d,r13d
    0x2913129: mov    r9,r12
    0x291312c: push   rbx
    0x291312d: push   rbp
    0x291312e: call   QWORD PTR [rsp+0x30]
    0x2913132: add    rsp,0x10
    0x2913136: lea    rdi,[rsp+0x8]
    0x291313b: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2913140: lea    rdi,[rsp+0x10]
    0x2913145: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x291314a: lea    rdi,[rsp+0x28]
    0x291314f: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2913154: lea    rdi,[rsp+0x138]
    0x291315c: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2913161: add    rsp,0x248
    0x2913168: pop    rbx
    0x2913169: pop    r12
    0x291316b: pop    r13
    0x291316d: pop    r14
    0x291316f: pop    r15
    0x2913171: pop    rbp
    0x2913172: ret
    0x2913173: mov    rbx,rax
    0x2913176: jmp    29131a3
    0x2913178: mov    rbx,rax
    0x291317b: lea    rdi,[rsp+0x8]
    0x2913180: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2913185: jmp    291318a
    0x2913187: mov    rbx,rax
    0x291318a: lea    rdi,[rsp+0x10]
    0x291318f: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2913194: jmp    2913199
    0x2913196: mov    rbx,rax
    0x2913199: lea    rdi,[rsp+0x28]
    0x291319e: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x29131a3: lea    rdi,[rsp+0x138]
    0x29131ab: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x29131b0: mov    rdi,rbx
    0x29131b3: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2912fe0);
}

// XP2 pending 0x2914040
bool Manager::FindTextKey(char * pszOutputBuffer, unsigned int uiOutputLength, const char * pszKey, GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::MoodTypes::Type eMood, GameCore::PlayerTypes toPlayer) {
    /* XP2 assembly
    0x2914040: push   rbp
    0x2914041: push   r15
    0x2914043: push   r14
    0x2914045: push   r12
    0x2914047: push   rbx
    0x2914048: sub    rsp,0x110
    0x291404f: mov    r14d,r8d
    0x2914052: mov    ebx,ecx
    0x2914054: mov    r15d,esi
    0x2914057: mov    r12,rdi
    0x291405a: mov    rdi,rsp
    0x291405d: mov    rsi,rdx
    0x2914060: call   1fb40e0 <String::Buffer<256u, (String::Encoding)0>::Buffer(char const*)@plt>
    0x2914065: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x291406a: mov    rdi,rax
    0x291406d: mov    esi,ebx
    0x291406f: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x2914074: mov    rbp,rax
    0x2914077: mov    rdi,rsp
    0x291407a: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x291407f: mov    rbx,rax
    0x2914082: xor    esi,esi
    0x2914084: mov    rdi,rbp
    0x2914087: call   1fb94b8 <GameCore::Configuration::Player::Instance::GetLeaderTypeName(bool) const@plt>
    0x291408c: mov    rdi,r12
    0x291408f: mov    esi,r15d
    0x2914092: mov    rdx,rbx
    0x2914095: mov    rcx,rax
    0x2914098: mov    r8d,r14d
    0x291409b: call   2914120 <GameCore::Diplomacy::FindLeaderTextKey(char*, unsigned int, char const*, char const*, GameCore::Diplomacy::MoodTypes::Type)>
    0x29140a0: mov    bl,0x1
    0x29140a2: test   al,al
    0x29140a4: jne    29140ec
    0x29140a6: mov    rdi,rsp
    0x29140a9: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29140ae: lea    rcx,[rip+0x5f3847]        # 2f078fc <typeinfo name for GameCore::City::Commands::XP2::Purchase+0x25c>
    0x29140b5: mov    rdi,r12
    0x29140b8: mov    esi,r15d
    0x29140bb: mov    rdx,rax
    0x29140be: mov    r8d,r14d
    0x29140c1: call   2914120 <GameCore::Diplomacy::FindLeaderTextKey(char*, unsigned int, char const*, char const*, GameCore::Diplomacy::MoodTypes::Type)>
    0x29140c6: test   al,al
    0x29140c8: jne    29140ec
    0x29140ca: mov    rdi,rsp
    0x29140cd: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29140d2: lea    rcx,[rip+0x6146db]        # 2f287b4 <GameCore::Configuration::Game::CurrentVersion+0x2ed8>
    0x29140d9: mov    rdi,r12
    0x29140dc: mov    esi,r15d
    0x29140df: mov    rdx,rax
    0x29140e2: mov    r8d,r14d
    0x29140e5: call   2914120 <GameCore::Diplomacy::FindLeaderTextKey(char*, unsigned int, char const*, char const*, GameCore::Diplomacy::MoodTypes::Type)>
    0x29140ea: mov    ebx,eax
    0x29140ec: mov    rdi,rsp
    0x29140ef: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x29140f4: mov    eax,ebx
    0x29140f6: add    rsp,0x110
    0x29140fd: pop    rbx
    0x29140fe: pop    r12
    0x2914100: pop    r14
    0x2914102: pop    r15
    0x2914104: pop    rbp
    0x2914105: ret
    0x2914106: mov    rbx,rax
    0x2914109: mov    rdi,rsp
    0x291410c: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2914111: mov    rdi,rbx
    0x2914114: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2914040);
}

// XP2 pending 0x29143a0
bool Manager::FindReasonTextKey(char * pszOutputBuffer, unsigned int uiOutputLength, const char * pszKey, GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::AI::AiReasonTypes::Type eReason, GameCore::IDType eSubReason) {
    /* XP2 assembly
    0x29143a0: push   rbp
    0x29143a1: push   r15
    0x29143a3: push   r14
    0x29143a5: push   r13
    0x29143a7: push   r12
    0x29143a9: push   rbx
    0x29143aa: push   rax
    0x29143ab: mov    r14d,r9d
    0x29143ae: mov    ebx,r8d
    0x29143b1: mov    ebp,ecx
    0x29143b3: mov    r15,rdx
    0x29143b6: mov    r12d,esi
    0x29143b9: mov    r13,rdi
    0x29143bc: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x29143c1: mov    rdi,rax
    0x29143c4: mov    esi,ebp
    0x29143c6: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x29143cb: mov    rbp,rax
    0x29143ce: xor    esi,esi
    0x29143d0: mov    rdi,rbp
    0x29143d3: call   1fb94b8 <GameCore::Configuration::Player::Instance::GetLeaderTypeName(bool) const@plt>
    0x29143d8: mov    rdi,r13
    0x29143db: mov    esi,r12d
    0x29143de: mov    rdx,r15
    0x29143e1: mov    rcx,rax
    0x29143e4: mov    r8d,ebx
    0x29143e7: mov    r9d,r14d
    0x29143ea: call   2914440 <GameCore::Diplomacy::FindLeaderReasonTextKey(char*, unsigned int, char const*, char const*, GameCore::Diplomacy::AI::AiReasonTypes::Type, unsigned int)>
    0x29143ef: test   al,al
    0x29143f1: je     2914404
    0x29143f3: mov    al,0x1
    0x29143f5: add    rsp,0x8
    0x29143f9: pop    rbx
    0x29143fa: pop    r12
    0x29143fc: pop    r13
    0x29143fe: pop    r14
    0x2914400: pop    r15
    0x2914402: pop    rbp
    0x2914403: ret
    0x2914404: xor    esi,esi
    0x2914406: mov    rdi,rbp
    0x2914409: call   1fb94b8 <GameCore::Configuration::Player::Instance::GetLeaderTypeName(bool) const@plt>
    0x291440e: mov    r8d,0xffffffff
    0x2914414: mov    rdi,r13
    0x2914417: mov    esi,r12d
    0x291441a: mov    rdx,r15
    0x291441d: mov    rcx,rax
    0x2914420: mov    r9d,r14d
    0x2914423: add    rsp,0x8
    0x2914427: pop    rbx
    0x2914428: pop    r12
    0x291442a: pop    r13
    0x291442c: pop    r14
    0x291442e: pop    r15
    0x2914430: pop    rbp
    0x2914431: jmp    2914440 <GameCore::Diplomacy::FindLeaderReasonTextKey(char*, unsigned int, char const*, char const*, GameCore::Diplomacy::AI::AiReasonTypes::Type, unsigned int)>
    */
    ::xp2::unimplemented(0x29143a0);
}

// XP2 pending 0x2914760
Localization::String Manager::FindReasonAgendaTextKey(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::AI::AiReasonTypes::Type eReason, GameCore::IDType eSubReason) {
    /* XP2 assembly
    0x2914760: push   rbp
    0x2914761: push   r15
    0x2914763: push   r14
    0x2914765: push   r13
    0x2914767: push   r12
    0x2914769: push   rbx
    0x291476a: sub    rsp,0x2e8
    0x2914771: mov    r12d,r8d
    0x2914774: mov    ebp,ecx
    0x2914776: mov    r14d,edx
    0x2914779: mov    DWORD PTR [rsp+0xc],esi
    0x291477d: mov    rbx,rdi
    0x2914780: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2914785: mov    rdi,rax
    0x2914788: mov    esi,r14d
    0x291478b: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x2914790: mov    rdi,rbx
    0x2914793: call   1eeb740 <Localization::String::String()@plt>
    0x2914798: mov    rax,rbp
    0x291479b: mov    QWORD PTR [rsp+0x30],rax
    0x29147a0: lea    eax,[rbp-0x3]
    0x29147a3: mov    rbp,rbx
    0x29147a6: cmp    eax,0x1
    0x29147a9: ja     2914a23
    0x29147af: mov    r15,rbp
    0x29147b2: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x29147b7: mov    rdi,rax
    0x29147ba: mov    esi,DWORD PTR [rsp+0xc]
    0x29147be: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x29147c3: mov    rbp,rax
    0x29147c6: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x29147cb: mov    rdi,rax
    0x29147ce: mov    esi,r14d
    0x29147d1: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x29147d6: mov    r14,rax
    0x29147d9: mov    rdi,rbp
    0x29147dc: call   1edb750 <GameCore::Player::Instance::GetAgendas() const@plt>
    0x29147e1: mov    rbx,rax
    0x29147e4: mov    QWORD PTR [rsp+0x28],r14
    0x29147e9: mov    QWORD PTR [rsp+0x10],rbp
    0x29147ee: mov    rdi,rbx
    0x29147f1: call   1f84c00 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x29147f6: mov    r14,rax
    0x29147f9: mov    rdi,rbx
    0x29147fc: call   1ea9110 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2914801: mov    QWORD PTR [rsp+0x38],rax
    0x2914806: cmp    r14,rax
    0x2914809: mov    rbp,r15
    0x291480c: je     2914a23
    0x2914812: mov    QWORD PTR [rsp+0x20],rbp
    0x2914817: cmp    DWORD PTR [r14],0xffffffff
    0x291481b: je     29148e0
    0x2914821: call   1ef1980 <GameCore::Definitions::GetAgendaDefinitions()@plt>
    0x2914826: mov    esi,DWORD PTR [r14]
    0x2914829: mov    rdi,rax
    0x291482c: call   1f39790 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::Find(unsigned int) const@plt>
    0x2914831: mov    QWORD PTR [rsp+0x18],rax
    0x2914836: test   rax,rax
    0x2914839: je     29148e0
    0x291483f: mov    rdi,QWORD PTR [rsp+0x18]
    0x2914844: call   1e36590 <GameCore::Definition::Agenda::GetTraitCollection() const@plt>
    0x2914849: mov    rbx,rax
    0x291484c: mov    rdi,rbx
    0x291484f: call   1f5df70 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::begin() const@plt>
    0x2914854: mov    r13,rax
    0x2914857: mov    rdi,rbx
    0x291485a: call   1e5c8d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::end() const@plt>
    0x291485f: mov    QWORD PTR [rsp+0x40],rax
    0x2914864: cmp    r13,rax
    0x2914867: je     29148e0
    0x2914869: nop    DWORD PTR [rax+0x0]
    0x2914870: mov    rdi,QWORD PTR [r13+0x0]
    0x2914874: test   rdi,rdi
    0x2914877: je     29148cb
    0x2914879: call   1e5a470 <GameCore::Definition::Trait::GetModifierCollection() const@plt>
    0x291487e: mov    rbp,rax
    0x2914881: mov    rdi,rbp
    0x2914884: call   1e354a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TraitModifier>::begin() const@plt>
    0x2914889: mov    rbx,rax
    0x291488c: mov    rdi,rbp
    0x291488f: mov    rbp,QWORD PTR [rsp+0x20]
    0x2914894: call   1e63b30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TraitModifier>::end() const@plt>
    0x2914899: mov    r15,rax
    0x291489c: cmp    rbx,r15
    0x291489f: je     29148cb
    0x29148a1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x29148b0: mov    rdi,QWORD PTR [rbx]
    0x29148b3: test   rdi,rdi
    0x29148b6: je     29148c2
    0x29148b8: call   1f63400 <GameCore::Definition::TraitModifier::GetModifierIdHash() const@plt>
    0x29148bd: cmp    eax,r12d
    0x29148c0: je     29148f4
    0x29148c2: add    rbx,0x8
    0x29148c6: cmp    r15,rbx
    0x29148c9: jne    29148b0
    0x29148cb: add    r13,0x8
    0x29148cf: cmp    r13,QWORD PTR [rsp+0x40]
    0x29148d4: jne    2914870
    0x29148d6: cs nop WORD PTR [rax+rax*1+0x0]
    0x29148e0: add    r14,0x4
    0x29148e4: cmp    r14,QWORD PTR [rsp+0x38]
    0x29148e9: jne    2914817
    0x29148ef: jmp    2914a23
    0x29148f4: mov    rdi,QWORD PTR [rsp+0x28]
    0x29148f9: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x29148fe: mov    rdi,rax
    0x2914901: mov    esi,DWORD PTR [rsp+0xc]
    0x2914905: call   1fb89b8 <GameCore::Player::Diplomacy::GetVisibilityOn(GameCore::PlayerTypes) const@plt>
    0x291490a: mov    ebx,eax
    0x291490c: mov    esi,DWORD PTR [r14]
    0x291490f: mov    rdi,QWORD PTR [rsp+0x10]
    0x2914914: call   1f01f20 <GameCore::Player::Instance::GetVisibilityForAgenda(GameCore::AgendaTypes) const@plt>
    0x2914919: cmp    ebx,eax
    0x291491b: jl     2914a23
    0x2914921: lea    rsi,[rip+0x61b421]        # 2f2fd49 <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x429>
    0x2914928: lea    rdi,[rsp+0x1d8]
    0x2914930: call   1fb40e0 <String::Buffer<256u, (String::Encoding)0>::Buffer(char const*)@plt>
    0x2914935: lea    rsi,[rip+0x61b42f]        # 2f2fd6b <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x44b>
    0x291493c: lea    rdi,[rsp+0xc8]
    0x2914944: call   1fb40e0 <String::Buffer<256u, (String::Encoding)0>::Buffer(char const*)@plt>
    0x2914949: mov    rbx,QWORD PTR [rsp+0x10]
    0x291494e: cmp    DWORD PTR [rsp+0x30],0x3
    0x2914953: jne    291497e
    0x2914955: lea    rdi,[rsp+0x1d8]
    0x291495d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2914962: lea    rdi,[rsp+0x48]
    0x2914967: mov    rsi,rax
    0x291496a: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x291496f: lea    rsi,[rsp+0x48]
    0x2914974: mov    rdi,rbp
    0x2914977: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x291497c: jmp    29149a5
    0x291497e: lea    rdi,[rsp+0xc8]
    0x2914986: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x291498b: lea    rdi,[rsp+0x48]
    0x2914990: mov    rsi,rax
    0x2914993: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2914998: lea    rsi,[rsp+0x48]
    0x291499d: mov    rdi,rbp
    0x29149a0: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29149a5: lea    rdi,[rsp+0x48]
    0x29149aa: call   1e2f960 <Localization::String::~String()@plt>
    0x29149af: mov    rdi,rbx
    0x29149b2: call   1e93b50 <GameCore::Player::Instance::GetName() const@plt>
    0x29149b7: mov    rdi,rbp
    0x29149ba: mov    rsi,rax
    0x29149bd: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29149c2: mov    rdi,rbp
    0x29149c5: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29149ca: lea    rdx,[rip+0x6514de]        # 2f65eaf <Serialization::CurrentVersion+0x43>
    0x29149d1: mov    rdi,rbp
    0x29149d4: mov    esi,eax
    0x29149d6: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x29149db: mov    rdi,QWORD PTR [rsp+0x18]
    0x29149e0: call   1f660c0 <GameCore::Definition::Agenda::GetName() const@plt>
    0x29149e5: mov    rdi,rbp
    0x29149e8: mov    rsi,rax
    0x29149eb: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29149f0: mov    rdi,rbp
    0x29149f3: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29149f8: lea    rdx,[rip+0x51f728]        # 2e34127 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x347>
    0x29149ff: mov    rdi,rbp
    0x2914a02: mov    esi,eax
    0x2914a04: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2914a09: lea    rdi,[rsp+0xc8]
    0x2914a11: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2914a16: lea    rdi,[rsp+0x1d8]
    0x2914a1e: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2914a23: mov    rax,rbp
    0x2914a26: add    rsp,0x2e8
    0x2914a2d: pop    rbx
    0x2914a2e: pop    r12
    0x2914a30: pop    r13
    0x2914a32: pop    r14
    0x2914a34: pop    r15
    0x2914a36: pop    rbp
    0x2914a37: ret
    0x2914a38: jmp    2914a3c
    0x2914a3a: jmp    2914a5a
    0x2914a3c: mov    rbx,rax
    0x2914a3f: lea    rdi,[rsp+0x48]
    0x2914a44: call   1e2f960 <Localization::String::~String()@plt>
    0x2914a49: jmp    2914a5d
    0x2914a4b: jmp    2914a5a
    0x2914a4d: mov    rbx,rax
    0x2914a50: jmp    2914a6a
    0x2914a52: jmp    2914a88
    0x2914a54: jmp    2914a88
    0x2914a56: jmp    2914a80
    0x2914a58: jmp    2914a80
    0x2914a5a: mov    rbx,rax
    0x2914a5d: lea    rdi,[rsp+0xc8]
    0x2914a65: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2914a6a: lea    rdi,[rsp+0x1d8]
    0x2914a72: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2914a77: mov    rbp,QWORD PTR [rsp+0x20]
    0x2914a7c: jmp    2914a8b
    0x2914a7e: jmp    2914a80
    0x2914a80: mov    rbx,rax
    0x2914a83: mov    rbp,r15
    0x2914a86: jmp    2914a8b
    0x2914a88: mov    rbx,rax
    0x2914a8b: mov    rdi,rbp
    0x2914a8e: call   1e2f960 <Localization::String::~String()@plt>
    0x2914a93: mov    rdi,rbx
    0x2914a96: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2914760);
}

} // namespace GameCore::Diplomacy

namespace GameCore::Diplomacy::Session {

// XP2 pending 0x2916d70
void Instance::Destruct() {
    /* XP2 assembly
    0x2916d70: push   rbp
    0x2916d71: push   r15
    0x2916d73: push   r14
    0x2916d75: push   r13
    0x2916d77: push   r12
    0x2916d79: push   rbx
    0x2916d7a: sub    rsp,0x18
    0x2916d7e: mov    r14,rdi
    0x2916d81: lea    r13,[r14+0x10]
    0x2916d85: lea    rdi,[rsp+0x8]
    0x2916d8a: mov    rsi,r13
    0x2916d8d: call   1f28cb0 <eastl::list<GameCore::Diplomacy::Statement::Instance*, eastl::allocator>::begin()@plt>
    0x2916d92: lea    r15,[rsp+0x10]
    0x2916d97: lea    rbx,[rsp+0x8]
    0x2916d9c: jmp    2916da8
    0x2916d9e: xchg   ax,ax
    0x2916da0: mov    rdi,rbx
    0x2916da3: call   1f2c020 <eastl::ListIterator<GameCore::Diplomacy::Statement::Instance*, GameCore::Diplomacy::Statement::Instance**, GameCore::Diplomacy::Statement::Instance*&>::operator++()@plt>
    0x2916da8: mov    rdi,r15
    0x2916dab: mov    rsi,r13
    0x2916dae: call   1f260d0 <eastl::list<GameCore::Diplomacy::Statement::Instance*, eastl::allocator>::end()@plt>
    0x2916db3: mov    rdi,rbx
    0x2916db6: mov    rsi,r15
    0x2916db9: call   1e9c130 <bool eastl::operator!=<GameCore::Diplomacy::Statement::Instance*, GameCore::Diplomacy::Statement::Instance**, GameCore::Diplomacy::Statement::Instance*&>(eastl::ListIterator<GameCore::Diplomacy::Statement::Instance*, GameCore::Diplomacy::Statement::Instance**, GameCore::Diplomacy::Statement::Instance*&> const&, eastl::ListIterator<GameCore::Diplomacy::Statement::Instance*, GameCore::Diplomacy::Statement::Instance**, GameCore::Diplomacy::Statement::Instance*&> const&)@plt>
    0x2916dbe: test   al,al
    0x2916dc0: je     2916dda
    0x2916dc2: mov    rdi,rbx
    0x2916dc5: call   1e0ee20 <eastl::ListIterator<GameCore::Diplomacy::Statement::Instance*, GameCore::Diplomacy::Statement::Instance**, GameCore::Diplomacy::Statement::Instance*&>::operator*() const@plt>
    0x2916dca: mov    rdi,QWORD PTR [rax]
    0x2916dcd: test   rdi,rdi
    0x2916dd0: je     2916da0
    0x2916dd2: mov    rax,QWORD PTR [rdi]
    0x2916dd5: call   QWORD PTR [rax+0x8]
    0x2916dd8: jmp    2916da0
    0x2916dda: lea    r15,[r14+0x28]
    0x2916dde: lea    rdi,[rsp+0x8]
    0x2916de3: mov    rsi,r15
    0x2916de6: call   1f28cb0 <eastl::list<GameCore::Diplomacy::Statement::Instance*, eastl::allocator>::begin()@plt>
    0x2916deb: lea    r12,[rsp+0x10]
    0x2916df0: lea    rbx,[rsp+0x8]
    0x2916df5: jmp    2916e08
    0x2916df7: nop    WORD PTR [rax+rax*1+0x0]
    0x2916e00: mov    rdi,rbx
    0x2916e03: call   1f2c020 <eastl::ListIterator<GameCore::Diplomacy::Statement::Instance*, GameCore::Diplomacy::Statement::Instance**, GameCore::Diplomacy::Statement::Instance*&>::operator++()@plt>
    0x2916e08: mov    rdi,r12
    0x2916e0b: mov    rsi,r15
    0x2916e0e: call   1f260d0 <eastl::list<GameCore::Diplomacy::Statement::Instance*, eastl::allocator>::end()@plt>
    0x2916e13: mov    rdi,rbx
    0x2916e16: mov    rsi,r12
    0x2916e19: call   1e9c130 <bool eastl::operator!=<GameCore::Diplomacy::Statement::Instance*, GameCore::Diplomacy::Statement::Instance**, GameCore::Diplomacy::Statement::Instance*&>(eastl::ListIterator<GameCore::Diplomacy::Statement::Instance*, GameCore::Diplomacy::Statement::Instance**, GameCore::Diplomacy::Statement::Instance*&> const&, eastl::ListIterator<GameCore::Diplomacy::Statement::Instance*, GameCore::Diplomacy::Statement::Instance**, GameCore::Diplomacy::Statement::Instance*&> const&)@plt>
    0x2916e1e: test   al,al
    0x2916e20: je     2916e3a
    0x2916e22: mov    rdi,rbx
    0x2916e25: call   1e0ee20 <eastl::ListIterator<GameCore::Diplomacy::Statement::Instance*, GameCore::Diplomacy::Statement::Instance**, GameCore::Diplomacy::Statement::Instance*&>::operator*() const@plt>
    0x2916e2a: mov    rdi,QWORD PTR [rax]
    0x2916e2d: test   rdi,rdi
    0x2916e30: je     2916e00
    0x2916e32: mov    rax,QWORD PTR [rdi]
    0x2916e35: call   QWORD PTR [rax+0x8]
    0x2916e38: jmp    2916e00
    0x2916e3a: lea    r12,[r14+0x40]
    0x2916e3e: lea    rdi,[rsp+0x8]
    0x2916e43: mov    rsi,r12
    0x2916e46: call   1f28cb0 <eastl::list<GameCore::Diplomacy::Statement::Instance*, eastl::allocator>::begin()@plt>
    0x2916e4b: lea    rbx,[rsp+0x10]
    0x2916e50: lea    rbp,[rsp+0x8]
    0x2916e55: jmp    2916e68
    0x2916e57: nop    WORD PTR [rax+rax*1+0x0]
    0x2916e60: mov    rdi,rbp
    0x2916e63: call   1f2c020 <eastl::ListIterator<GameCore::Diplomacy::Statement::Instance*, GameCore::Diplomacy::Statement::Instance**, GameCore::Diplomacy::Statement::Instance*&>::operator++()@plt>
    0x2916e68: mov    rdi,rbx
    0x2916e6b: mov    rsi,r12
    0x2916e6e: call   1f260d0 <eastl::list<GameCore::Diplomacy::Statement::Instance*, eastl::allocator>::end()@plt>
    0x2916e73: mov    rdi,rbp
    0x2916e76: mov    rsi,rbx
    0x2916e79: call   1e9c130 <bool eastl::operator!=<GameCore::Diplomacy::Statement::Instance*, GameCore::Diplomacy::Statement::Instance**, GameCore::Diplomacy::Statement::Instance*&>(eastl::ListIterator<GameCore::Diplomacy::Statement::Instance*, GameCore::Diplomacy::Statement::Instance**, GameCore::Diplomacy::Statement::Instance*&> const&, eastl::ListIterator<GameCore::Diplomacy::Statement::Instance*, GameCore::Diplomacy::Statement::Instance**, GameCore::Diplomacy::Statement::Instance*&> const&)@plt>
    0x2916e7e: test   al,al
    0x2916e80: je     2916e9a
    0x2916e82: mov    rdi,rbp
    0x2916e85: call   1e0ee20 <eastl::ListIterator<GameCore::Diplomacy::Statement::Instance*, GameCore::Diplomacy::Statement::Instance**, GameCore::Diplomacy::Statement::Instance*&>::operator*() const@plt>
    0x2916e8a: mov    rdi,QWORD PTR [rax]
    0x2916e8d: test   rdi,rdi
    0x2916e90: je     2916e60
    0x2916e92: mov    rax,QWORD PTR [rdi]
    0x2916e95: call   QWORD PTR [rax+0x8]
    0x2916e98: jmp    2916e60
    0x2916e9a: mov    rdi,r12
    0x2916e9d: call   1f397b0 <eastl::ListBase<GameCore::Diplomacy::Statement::Instance*, eastl::allocator>::~ListBase()@plt>
    0x2916ea2: mov    rdi,r15
    0x2916ea5: call   1f397b0 <eastl::ListBase<GameCore::Diplomacy::Statement::Instance*, eastl::allocator>::~ListBase()@plt>
    0x2916eaa: mov    rdi,r13
    0x2916ead: call   1f397b0 <eastl::ListBase<GameCore::Diplomacy::Statement::Instance*, eastl::allocator>::~ListBase()@plt>
    0x2916eb2: add    rsp,0x18
    0x2916eb6: pop    rbx
    0x2916eb7: pop    r12
    0x2916eb9: pop    r13
    0x2916ebb: pop    r14
    0x2916ebd: pop    r15
    0x2916ebf: pop    rbp
    0x2916ec0: ret
    0x2916ec1: jmp    2916ecb
    0x2916ec3: jmp    2916ecb
    0x2916ec5: jmp    2916ecb
    0x2916ec7: jmp    2916ecb
    0x2916ec9: jmp    2916ecb
    0x2916ecb: mov    r15,rax
    0x2916ece: lea    rdi,[r14+0x40]
    0x2916ed2: call   1f397b0 <eastl::ListBase<GameCore::Diplomacy::Statement::Instance*, eastl::allocator>::~ListBase()@plt>
    0x2916ed7: add    r14,0x28
    0x2916edb: mov    rdi,r14
    0x2916ede: call   1f397b0 <eastl::ListBase<GameCore::Diplomacy::Statement::Instance*, eastl::allocator>::~ListBase()@plt>
    0x2916ee3: mov    rdi,r13
    0x2916ee6: call   1f397b0 <eastl::ListBase<GameCore::Diplomacy::Statement::Instance*, eastl::allocator>::~ListBase()@plt>
    0x2916eeb: mov    rdi,r15
    0x2916eee: call   1fcd1f0 <__clang_call_terminate>
    */
    ::xp2::unimplemented(0x2916d70);
}

} // namespace GameCore::Diplomacy::Session

namespace GameCore::Diplomacy::Statement {

// XP2 pending 0x2918110
// XP2 pending 0x2918120
void Instance::Destruct() {
    /* XP2 assembly
    0x2918110: ret
    */
    /* XP2 assembly
    0x2918120: ud2
    */
    ::xp2::unimplemented(0x2918110);
}

// XP2 pending 0x29187a0
bool Instance::GetDefaultNotificationText(const char * szKey, Localization::String & kMessage, Localization::String & kSummary) const {
    /* XP2 assembly
    0x29187a0: push   rbp
    0x29187a1: push   r15
    0x29187a3: push   r14
    0x29187a5: push   r13
    0x29187a7: push   r12
    0x29187a9: push   rbx
    0x29187aa: sub    rsp,0x198
    0x29187b1: mov    r14,rcx
    0x29187b4: mov    r12,rdx
    0x29187b7: mov    r15,rsi
    0x29187ba: mov    rbx,rdi
    0x29187bd: call   1ef7b20 <GameCore::Diplomacy::Statement::Instance::GetResponseType() const@plt>
    0x29187c2: cmp    eax,0x7e9d1c4a
    0x29187c7: jne    29187d2
    0x29187c9: lea    r13,[rip+0x617bc6]        # 2f30396 <typeinfo name for GameCore::Diplomacy::Statement::Embassy+0x56>
    0x29187d0: jmp    2918804
    0x29187d2: mov    rdi,rbx
    0x29187d5: call   1ef7b20 <GameCore::Diplomacy::Statement::Instance::GetResponseType() const@plt>
    0x29187da: cmp    eax,0x7332f7d6
    0x29187df: jne    29187ea
    0x29187e1: lea    r13,[rip+0x581df6]        # 2e9a5de <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4eae>
    0x29187e8: jmp    2918804
    0x29187ea: mov    rdi,rbx
    0x29187ed: call   1ef7b20 <GameCore::Diplomacy::Statement::Instance::GetResponseType() const@plt>
    0x29187f2: cmp    eax,0x164480cd
    0x29187f7: jne    2918924
    0x29187fd: lea    r13,[rip+0x581e0f]        # 2e9a613 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4ee3>
    0x2918804: lea    rbp,[rsp+0x88]
    0x291880c: mov    rdi,rbp
    0x291880f: call   1f22c30 <String::Buffer<256u, (String::Encoding)0>::Buffer()@plt>
    0x2918814: lea    rsi,[rip+0x6176dc]        # 2f2fef7 <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x5d7>
    0x291881b: xor    eax,eax
    0x291881d: mov    rdi,rbp
    0x2918820: mov    rdx,r15
    0x2918823: mov    rcx,r13
    0x2918826: call   1ed0cc0 <String::Buffer<256u, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x291882b: lea    rdi,[rsp+0x88]
    0x2918833: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2918838: lea    rdi,[rsp+0x8]
    0x291883d: mov    rsi,rax
    0x2918840: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2918845: lea    rsi,[rsp+0x8]
    0x291884a: mov    rdi,r12
    0x291884d: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2918852: lea    rdi,[rsp+0x8]
    0x2918857: call   1e2f960 <Localization::String::~String()@plt>
    0x291885c: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2918861: mov    rbp,rax
    0x2918864: mov    rdi,rbx
    0x2918867: call   1f70bb0 <GameCore::Diplomacy::Statement::Instance::GetFromPlayer() const@plt>
    0x291886c: mov    rdi,rbp
    0x291886f: mov    esi,eax
    0x2918871: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x2918876: mov    rdi,rax
    0x2918879: call   1fb9510 <GameCore::Configuration::Player::Instance::GetPlayerName() const@plt>
    0x291887e: mov    rdi,r12
    0x2918881: mov    rsi,rax
    0x2918884: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2918889: lea    rsi,[rip+0x617690]        # 2f2ff20 <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x600>
    0x2918890: lea    rdi,[rsp+0x88]
    0x2918898: xor    eax,eax
    0x291889a: mov    rdx,r15
    0x291889d: mov    rcx,r13
    0x29188a0: call   1ed0cc0 <String::Buffer<256u, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x29188a5: lea    rdi,[rsp+0x88]
    0x29188ad: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29188b2: lea    rdi,[rsp+0x8]
    0x29188b7: mov    rsi,rax
    0x29188ba: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29188bf: lea    rsi,[rsp+0x8]
    0x29188c4: mov    rdi,r14
    0x29188c7: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29188cc: lea    rdi,[rsp+0x8]
    0x29188d1: call   1e2f960 <Localization::String::~String()@plt>
    0x29188d6: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x29188db: mov    rbp,rax
    0x29188de: mov    rdi,rbx
    0x29188e1: call   1f70bb0 <GameCore::Diplomacy::Statement::Instance::GetFromPlayer() const@plt>
    0x29188e6: mov    rdi,rbp
    0x29188e9: mov    esi,eax
    0x29188eb: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x29188f0: mov    rdi,rax
    0x29188f3: call   1fb9510 <GameCore::Configuration::Player::Instance::GetPlayerName() const@plt>
    0x29188f8: mov    rdi,r14
    0x29188fb: mov    rsi,rax
    0x29188fe: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2918903: lea    rdi,[rsp+0x88]
    0x291890b: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2918910: mov    al,0x1
    0x2918912: add    rsp,0x198
    0x2918919: pop    rbx
    0x291891a: pop    r12
    0x291891c: pop    r13
    0x291891e: pop    r14
    0x2918920: pop    r15
    0x2918922: pop    rbp
    0x2918923: ret
    0x2918924: xor    eax,eax
    0x2918926: jmp    2918912
    0x2918928: jmp    291892a
    0x291892a: mov    rbx,rax
    0x291892d: lea    rdi,[rsp+0x8]
    0x2918932: call   1e2f960 <Localization::String::~String()@plt>
    0x2918937: jmp    2918940
    0x2918939: jmp    291893d
    0x291893b: jmp    291893d
    0x291893d: mov    rbx,rax
    0x2918940: lea    rdi,[rsp+0x88]
    0x2918948: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x291894d: mov    rdi,rbx
    0x2918950: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x29187a0);
}

// XP2 pending 0x2918960
bool Instance::GetDefaultNotificationText(const char * szKey, const char * szSuffix, Localization::String & kMessage, Localization::String & kSummary) const {
    /* XP2 assembly
    0x2918960: push   rbp
    0x2918961: push   r15
    0x2918963: push   r14
    0x2918965: push   r13
    0x2918967: push   r12
    0x2918969: push   rbx
    0x291896a: sub    rsp,0x198
    0x2918971: mov    r14,r8
    0x2918974: mov    r13,rcx
    0x2918977: mov    rbx,rdx
    0x291897a: mov    r12,rsi
    0x291897d: mov    r15,rdi
    0x2918980: test   rbx,rbx
    0x2918983: je     2918a99
    0x2918989: lea    rbp,[rsp+0x88]
    0x2918991: mov    rdi,rbp
    0x2918994: call   1f22c30 <String::Buffer<256u, (String::Encoding)0>::Buffer()@plt>
    0x2918999: lea    rsi,[rip+0x617557]        # 2f2fef7 <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x5d7>
    0x29189a0: xor    eax,eax
    0x29189a2: mov    rdi,rbp
    0x29189a5: mov    rdx,r12
    0x29189a8: mov    rcx,rbx
    0x29189ab: call   1ed0cc0 <String::Buffer<256u, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x29189b0: lea    rdi,[rsp+0x88]
    0x29189b8: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29189bd: lea    rdi,[rsp+0x8]
    0x29189c2: mov    rsi,rax
    0x29189c5: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29189ca: lea    rsi,[rsp+0x8]
    0x29189cf: mov    rdi,r13
    0x29189d2: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29189d7: lea    rdi,[rsp+0x8]
    0x29189dc: call   1e2f960 <Localization::String::~String()@plt>
    0x29189e1: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x29189e6: mov    rbp,rax
    0x29189e9: mov    rdi,r15
    0x29189ec: call   1f70bb0 <GameCore::Diplomacy::Statement::Instance::GetFromPlayer() const@plt>
    0x29189f1: mov    rdi,rbp
    0x29189f4: mov    esi,eax
    0x29189f6: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x29189fb: mov    rdi,rax
    0x29189fe: call   1fb9510 <GameCore::Configuration::Player::Instance::GetPlayerName() const@plt>
    0x2918a03: mov    rdi,r13
    0x2918a06: mov    rsi,rax
    0x2918a09: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2918a0e: lea    rsi,[rip+0x61750b]        # 2f2ff20 <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x600>
    0x2918a15: lea    rdi,[rsp+0x88]
    0x2918a1d: xor    eax,eax
    0x2918a1f: mov    rdx,r12
    0x2918a22: mov    rcx,rbx
    0x2918a25: call   1ed0cc0 <String::Buffer<256u, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2918a2a: lea    rdi,[rsp+0x88]
    0x2918a32: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2918a37: lea    rdi,[rsp+0x8]
    0x2918a3c: mov    rsi,rax
    0x2918a3f: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2918a44: lea    rsi,[rsp+0x8]
    0x2918a49: mov    rdi,r14
    0x2918a4c: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2918a51: lea    rdi,[rsp+0x8]
    0x2918a56: call   1e2f960 <Localization::String::~String()@plt>
    0x2918a5b: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2918a60: mov    rbx,rax
    0x2918a63: mov    rdi,r15
    0x2918a66: call   1f70bb0 <GameCore::Diplomacy::Statement::Instance::GetFromPlayer() const@plt>
    0x2918a6b: mov    rdi,rbx
    0x2918a6e: mov    esi,eax
    0x2918a70: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x2918a75: mov    rdi,rax
    0x2918a78: call   1fb9510 <GameCore::Configuration::Player::Instance::GetPlayerName() const@plt>
    0x2918a7d: mov    rdi,r14
    0x2918a80: mov    rsi,rax
    0x2918a83: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2918a88: lea    rdi,[rsp+0x88]
    0x2918a90: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2918a95: mov    al,0x1
    0x2918a97: jmp    2918a9b
    0x2918a99: xor    eax,eax
    0x2918a9b: add    rsp,0x198
    0x2918aa2: pop    rbx
    0x2918aa3: pop    r12
    0x2918aa5: pop    r13
    0x2918aa7: pop    r14
    0x2918aa9: pop    r15
    0x2918aab: pop    rbp
    0x2918aac: ret
    0x2918aad: jmp    2918aaf
    0x2918aaf: mov    rbx,rax
    0x2918ab2: lea    rdi,[rsp+0x8]
    0x2918ab7: call   1e2f960 <Localization::String::~String()@plt>
    0x2918abc: jmp    2918ac5
    0x2918abe: jmp    2918ac2
    0x2918ac0: jmp    2918ac2
    0x2918ac2: mov    rbx,rax
    0x2918ac5: lea    rdi,[rsp+0x88]
    0x2918acd: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2918ad2: mov    rdi,rbx
    0x2918ad5: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2918960);
}

} // namespace GameCore::Diplomacy::Statement

namespace GameCore::Player {

// XP2 pending 0x2aa0a90
void Diplomacy::Destruct() {
    /* XP2 assembly
    0x2aa0a90: push   rbx
    0x2aa0a91: mov    rbx,rdi
    0x2aa0a94: lea    rdi,[rbx+0x2c10]
    0x2aa0a9b: call   1eeebc0 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0aa0: lea    rdi,[rbx+0x2bd0]
    0x2aa0aa7: call   1efc310 <FAutoVariable<eastl::map<GameCore::PlayerTypes, eastl::vector_map<GameCore::PromiseTypes, Types::Vector<GameCore::Player::IncursionData, Types::LinearAlloc::Default<1u, 0u> >, eastl::less<GameCore::PromiseTypes>, eastl::allocator>, eastl::less<GameCore::PlayerTypes>, eastl::allocator>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0aac: lea    rdi,[rbx+0x2b90]
    0x2aa0ab3: call   1e1a5e0 <FAutoVariable<eastl::map<GameCore::PlayerTypes, eastl::vector_map<GameCore::PromiseTypes, GameCore::Player::PromiseData, eastl::less<GameCore::PromiseTypes>, eastl::allocator>, eastl::less<GameCore::PlayerTypes>, eastl::allocator>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0ab8: lea    rdi,[rbx+0x2b50]
    0x2aa0abf: call   1e1a5e0 <FAutoVariable<eastl::map<GameCore::PlayerTypes, eastl::vector_map<GameCore::PromiseTypes, GameCore::Player::PromiseData, eastl::less<GameCore::PromiseTypes>, eastl::allocator>, eastl::less<GameCore::PlayerTypes>, eastl::allocator>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0ac4: lea    rdi,[rbx+0x2b28]
    0x2aa0acb: call   1eb50b0 <FAutoVariable<Types::Vector<GameCore::Player::MessageData, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0ad0: lea    rdi,[rbx+0x2b18]
    0x2aa0ad7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2aa0adc: lea    rdi,[rbx+0x2b08]
    0x2aa0ae3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2aa0ae8: lea    rdi,[rbx+0x2af8]
    0x2aa0aef: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2aa0af4: lea    rdi,[rbx+0x2ae8]
    0x2aa0afb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2aa0b00: lea    rdi,[rbx+0x2ad8]
    0x2aa0b07: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2aa0b0c: lea    rdi,[rbx+0x2ac8]
    0x2aa0b13: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2aa0b18: lea    rdi,[rbx+0x2ab8]
    0x2aa0b1f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2aa0b24: lea    rdi,[rbx+0x2aa8]
    0x2aa0b2b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2aa0b30: lea    rdi,[rbx+0x2a98]
    0x2aa0b37: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2aa0b3c: lea    rdi,[rbx+0x2a88]
    0x2aa0b43: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2aa0b48: lea    rdi,[rbx+0x2a78]
    0x2aa0b4f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2aa0b54: lea    rdi,[rbx+0x2a68]
    0x2aa0b5b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2aa0b60: lea    rdi,[rbx+0x2a58]
    0x2aa0b67: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2aa0b6c: lea    rdi,[rbx+0x2a48]
    0x2aa0b73: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2aa0b78: lea    rdi,[rbx+0x2a38]
    0x2aa0b7f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2aa0b84: lea    rdi,[rbx+0x2a28]
    0x2aa0b8b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2aa0b90: lea    rdi,[rbx+0x2a10]
    0x2aa0b97: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0b9c: lea    rdi,[rbx+0x29f8]
    0x2aa0ba3: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0ba8: lea    rdi,[rbx+0x29e0]
    0x2aa0baf: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0bb4: lea    rdi,[rbx+0x29c8]
    0x2aa0bbb: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0bc0: lea    rdi,[rbx+0x29b0]
    0x2aa0bc7: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0bcc: lea    rdi,[rbx+0x2998]
    0x2aa0bd3: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0bd8: lea    rdi,[rbx+0x2980]
    0x2aa0bdf: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0be4: lea    rdi,[rbx+0x2968]
    0x2aa0beb: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0bf0: lea    rdi,[rbx+0x2950]
    0x2aa0bf7: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0bfc: lea    rdi,[rbx+0x2140]
    0x2aa0c03: call   1ef3130 <FAutoVariable<Types::StaticArray<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void>, 64ul>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0c08: lea    rdi,[rbx+0x2110]
    0x2aa0c0f: call   1ed7290 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0c14: lea    rdi,[rbx+0x20e0]
    0x2aa0c1b: call   1ed7290 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0c20: lea    rdi,[rbx+0x20c8]
    0x2aa0c27: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0c2c: lea    rdi,[rbx+0x20b0]
    0x2aa0c33: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0c38: lea    rdi,[rbx+0x2098]
    0x2aa0c3f: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0c44: lea    rdi,[rbx+0x2080]
    0x2aa0c4b: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0c50: lea    rdi,[rbx+0x2068]
    0x2aa0c57: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0c5c: lea    rdi,[rbx+0x2050]
    0x2aa0c63: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0c68: lea    rdi,[rbx+0x2038]
    0x2aa0c6f: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0c74: lea    rdi,[rbx+0x2020]
    0x2aa0c7b: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0c80: lea    rdi,[rbx+0x2008]
    0x2aa0c87: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0c8c: lea    rdi,[rbx+0x1ff0]
    0x2aa0c93: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0c98: lea    rdi,[rbx+0x1fc0]
    0x2aa0c9f: call   1f845d0 <FAutoVariable<eastl::vector<GameCore::Player::BannedDiploActionsSpecificCivilizations, eastl::allocator>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0ca4: lea    rdi,[rbx+0x1f90]
    0x2aa0cab: call   1ee3e80 <FAutoVariable<eastl::vector<GameCore::Player::DiploActionPrereqOverride, eastl::allocator>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0cb0: lea    rdi,[rbx+0x1f60]
    0x2aa0cb7: call   1f083a0 <FAutoVariable<eastl::vector<GameCore::Player::DiplomaticCombatModifier, eastl::allocator>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0cbc: lea    rdi,[rbx+0x1f30]
    0x2aa0cc3: call   1ef9e70 <FAutoVariable<eastl::vector<GameCore::Player::DiplomaticMovementModifier, eastl::allocator>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0cc8: lea    rdi,[rbx+0x1f00]
    0x2aa0ccf: call   1e9ff90 <FAutoVariable<eastl::vector<GameCore::Player::DiplomaticYieldModifier, eastl::allocator>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0cd4: lea    rdi,[rbx+0x1cb0]
    0x2aa0cdb: call   1e54480 <FAutoVariable<Types::StaticArray<GameCore::Player::CasusBelliData, 64ul>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0ce0: lea    rdi,[rbx+0x1c88]
    0x2aa0ce7: call   1e21ed0 <FAutoVariable<Types::Vector<GameCore::Player::CityWarWeariness, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0cec: lea    rdi,[rbx+0x12b8]
    0x2aa0cf3: call   1edf8f0 <FAutoVariable<GameCore::Player::DiplomacyBlackboard, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0cf8: lea    rdi,[rbx+0x12a0]
    0x2aa0cff: call   1eb7560 <FAutoVariable<bool, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0d04: lea    rdi,[rbx+0x1288]
    0x2aa0d0b: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0d10: lea    rdi,[rbx+0x1270]
    0x2aa0d17: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0d1c: lea    rdi,[rbx+0x1258]
    0x2aa0d23: call   1eb7560 <FAutoVariable<bool, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0d28: lea    rdi,[rbx+0x1240]
    0x2aa0d2f: call   1eb7560 <FAutoVariable<bool, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0d34: lea    rdi,[rbx+0x1228]
    0x2aa0d3b: call   1ed1f40 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0d40: lea    rdi,[rbx+0x1210]
    0x2aa0d47: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0d4c: lea    rdi,[rbx+0x11f8]
    0x2aa0d53: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0d58: lea    rdi,[rbx+0x11e0]
    0x2aa0d5f: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0d64: lea    rdi,[rbx+0x11c8]
    0x2aa0d6b: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0d70: lea    rdi,[rbx+0x11b0]
    0x2aa0d77: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0d7c: lea    rdi,[rbx+0x1198]
    0x2aa0d83: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0d88: lea    rdi,[rbx+0x1180]
    0x2aa0d8f: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0d94: lea    rdi,[rbx+0x1168]
    0x2aa0d9b: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0da0: lea    rdi,[rbx+0x1150]
    0x2aa0da7: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0dac: lea    rdi,[rbx+0x1138]
    0x2aa0db3: call   1ebfca0 <FAutoVariable<int, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0db8: lea    rdi,[rbx+0x1108]
    0x2aa0dbf: call   1e3d440 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0dc4: lea    rdi,[rbx+0x10d8]
    0x2aa0dcb: call   1e3d440 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0dd0: lea    rdi,[rbx+0xfc8]
    0x2aa0dd7: call   1e7a8b0 <FAutoVariable<Types::StaticArray<int, 64ul>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0ddc: lea    rdi,[rbx+0xeb8]
    0x2aa0de3: call   1e7a8b0 <FAutoVariable<Types::StaticArray<int, 64ul>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0de8: lea    rdi,[rbx+0xda8]
    0x2aa0def: call   1e7a8b0 <FAutoVariable<Types::StaticArray<int, 64ul>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0df4: lea    rdi,[rbx+0xc98]
    0x2aa0dfb: call   1e7a8b0 <FAutoVariable<Types::StaticArray<int, 64ul>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0e00: lea    rdi,[rbx+0xc48]
    0x2aa0e07: call   1e779b0 <FAutoVariable<Types::StaticArray<bool, 64ul>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0e0c: lea    rdi,[rbx+0xbf8]
    0x2aa0e13: call   1e779b0 <FAutoVariable<Types::StaticArray<bool, 64ul>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0e18: lea    rdi,[rbx+0xae8]
    0x2aa0e1f: call   1e7a8b0 <FAutoVariable<Types::StaticArray<int, 64ul>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0e24: lea    rdi,[rbx+0x9d8]
    0x2aa0e2b: call   1e7a8b0 <FAutoVariable<Types::StaticArray<int, 64ul>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0e30: lea    rdi,[rbx+0x8c8]
    0x2aa0e37: call   1e7a8b0 <FAutoVariable<Types::StaticArray<int, 64ul>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0e3c: lea    rdi,[rbx+0x7b8]
    0x2aa0e43: call   1e7a8b0 <FAutoVariable<Types::StaticArray<int, 64ul>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0e48: lea    rdi,[rbx+0x6a8]
    0x2aa0e4f: call   1e7a8b0 <FAutoVariable<Types::StaticArray<int, 64ul>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0e54: lea    rdi,[rbx+0x598]
    0x2aa0e5b: call   1e7a8b0 <FAutoVariable<Types::StaticArray<int, 64ul>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0e60: lea    rdi,[rbx+0x488]
    0x2aa0e67: call   1e7a8b0 <FAutoVariable<Types::StaticArray<int, 64ul>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0e6c: lea    rdi,[rbx+0x470]
    0x2aa0e73: call   1eb7560 <FAutoVariable<bool, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0e78: lea    rdi,[rbx+0x420]
    0x2aa0e7f: call   1e779b0 <FAutoVariable<Types::StaticArray<bool, 64ul>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0e84: lea    rdi,[rbx+0x3d0]
    0x2aa0e8b: call   1e779b0 <FAutoVariable<Types::StaticArray<bool, 64ul>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0e90: lea    rdi,[rbx+0x380]
    0x2aa0e97: call   1e779b0 <FAutoVariable<Types::StaticArray<bool, 64ul>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0e9c: lea    rdi,[rbx+0x350]
    0x2aa0ea3: call   1fa9890 <FAutoVariable<eastl::vector<GameCore::Player::DiploVisibilityAddition, eastl::allocator>, GameCore::Player::Instance>::~FAutoVariable()@plt>
    0x2aa0ea8: lea    rdi,[rbx+0x310]
    0x2aa0eaf: call   1f378e0 <FAutoVariable<eastl::map<GameCore::PlayerTypes, eastl::vector_map<GameCore::GossipTypes, unsigned int, eastl::less<GameCore::GossipTypes>, eastl::allocator>, eastl::less<GameCore::PlayerTypes>, eastl::allocator>, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0eb4: lea    rdi,[rbx+0x1d8]
    0x2aa0ebb: call   1f75e70 <FAutoVariable<Types::Vector<GameCore::DiplomaticVisibilitySources, Types::LinearAlloc::DefaultInline<GameCore::DiplomaticVisibilitySources, 64u, 1u, 0u> >, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0ec0: lea    rdi,[rbx+0xa0]
    0x2aa0ec7: call   1eb6f90 <FAutoVariable<Types::Vector<GameCore::DiplomaticVisibilityTypes, Types::LinearAlloc::DefaultInline<GameCore::DiplomaticVisibilityTypes, 64u, 1u, 0u> >, GameCore::Player::Diplomacy>::~FAutoVariable()@plt>
    0x2aa0ecc: lea    rdi,[rbx+0x98]
    0x2aa0ed3: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2aa0ed8: mov    rdi,rbx
    0x2aa0edb: pop    rbx
    0x2aa0edc: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    ::xp2::unimplemented(0x2aa0a90);
}

// Linux XP2 RVA 0x2aa7920
void Diplomacy::NeverMakePeaceWith(Simulation::Diplomacy::Int recipient, GameCore::AI::Diplomatic& ai) {
    ai.SetExcludedItem(recipient, 0x8bbf84cc, 0x209afa81);
}

// Linux XP2 RVA 0x2aaec30
GameCore::AI::DiplomaticStates Diplomacy::GetDiplomaticState(GameCore::PlayerTypes eOtherPlayer) const {
    return static_cast<AI::DiplomaticStates>(m_pPlayer->GetDiplomaticAI().GetDiplomaticStateIndex(eOtherPlayer));
}

// XP2 pending 0x2ab8ba0
AutoVariableString IncursionData::toString() const {
    /* XP2 assembly
    0x2ab8ba0: push   r14
    0x2ab8ba2: push   rbx
    0x2ab8ba3: push   rax
    0x2ab8ba4: mov    r14,rsi
    0x2ab8ba7: mov    rbx,rdi
    0x2ab8baa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ab8baf: mov    edx,DWORD PTR [r14]
    0x2ab8bb2: lea    rsi,[rip+0x4a2674]        # 2f5b22d <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0x179d>
    0x2ab8bb9: xor    eax,eax
    0x2ab8bbb: mov    rdi,rbx
    0x2ab8bbe: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2ab8bc3: mov    rax,rbx
    0x2ab8bc6: add    rsp,0x8
    0x2ab8bca: pop    rbx
    0x2ab8bcb: pop    r14
    0x2ab8bcd: ret
    0x2ab8bce: mov    r14,rax
    0x2ab8bd1: mov    rdi,rbx
    0x2ab8bd4: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ab8bd9: mov    rdi,r14
    0x2ab8bdc: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2ab8ba0);
}

// XP2 pending 0x2ab8b40
AutoVariableString PromiseData::toString() const {
    /* XP2 assembly
    0x2ab8b40: push   r14
    0x2ab8b42: push   rbx
    0x2ab8b43: push   rax
    0x2ab8b44: mov    rbx,rsi
    0x2ab8b47: mov    r14,rdi
    0x2ab8b4a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ab8b4f: movzx  ecx,BYTE PTR [rbx+0x4]
    0x2ab8b53: movzx  r8d,BYTE PTR [rbx+0x5]
    0x2ab8b58: movzx  r9d,BYTE PTR [rbx+0x6]
    0x2ab8b5d: movzx  r10d,BYTE PTR [rbx+0x7]
    0x2ab8b62: mov    edx,DWORD PTR [rbx]
    0x2ab8b64: mov    ebx,DWORD PTR [rbx+0x8]
    0x2ab8b67: lea    rsi,[rip+0x4a262e]        # 2f5b19c <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0x170c>
    0x2ab8b6e: mov    eax,0x0
    0x2ab8b73: mov    rdi,r14
    0x2ab8b76: push   rbx
    0x2ab8b77: push   r10
    0x2ab8b79: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2ab8b7e: add    rsp,0x10
    0x2ab8b82: mov    rax,r14
    0x2ab8b85: add    rsp,0x8
    0x2ab8b89: pop    rbx
    0x2ab8b8a: pop    r14
    0x2ab8b8c: ret
    0x2ab8b8d: mov    rbx,rax
    0x2ab8b90: mov    rdi,r14
    0x2ab8b93: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ab8b98: mov    rdi,rbx
    0x2ab8b9b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2ab8b40);
}

} // namespace GameCore::Player

namespace Simulation::Diplomacy {

AiStateInformation::AiStateInformation(Int value, Id why, Id extra)
    : state(value), reason(why), auxiliary(extra) {}

ActionValue::ActionValue(const Instance& base) : Instance(base) {}

ActionValue ActionValue::Snapshot() const { return *this; }

PendingAction::PendingAction(const Simulation::Diplomacy::ActionValue& action)
    : PendingAction(action.GetType(), action.GetFromPlayer(), action.GetToPlayer()) {}

} // namespace Simulation::Diplomacy

namespace GameCore::Diplomacy::Action {

Instance::Instance(Simulation::Diplomacy::Int sender, Simulation::Diplomacy::Int recipient,
        Simulation::Diplomacy::Id kind, Simulation::Diplomacy::Id sub, Simulation::Diplomacy::Id options)
    : Instance(kind, sub) { from = sender; to = recipient; flags = options; }

} // namespace GameCore::Diplomacy::Action

namespace GameCore::Diplomacy::Statement {

Instance::Instance(Simulation::Diplomacy::Int sender, Simulation::Diplomacy::Int recipient, Simulation::Diplomacy::Id kind)
    : from(sender), to(recipient), type(kind) {}

Instance::Instance(Simulation::Diplomacy::Int sender, Simulation::Diplomacy::Int recipient, Simulation::Diplomacy::Id kind,
         Simulation::Diplomacy::Id id, Simulation::Diplomacy::Int actor)
    : from(sender), to(recipient), type(kind), session(id), initiator(actor) {}

void Instance::ReadFields(const Simulation::Diplomacy::Fields& fields, std::span<const Simulation::Diplomacy::Id>) {
    FromVariants(fields);
}

} // namespace GameCore::Diplomacy::Statement

namespace GameCore::Diplomacy::Session {

Instance::Instance(Simulation::Diplomacy::Int sender, Simulation::Diplomacy::Int recipient)
    : Instance(sender, recipient, Simulation::Diplomacy::MakeID(sender, recipient)) {}

Instance::Instance(Simulation::Diplomacy::Int sender, Simulation::Diplomacy::Int recipient, Simulation::Diplomacy::Id sid) : Instance() {
    SetID(sid);
    SetFromPlayer(sender);
    SetToPlayer(recipient);
}

} // namespace GameCore::Diplomacy::Session
