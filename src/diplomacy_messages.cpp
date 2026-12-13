#include "c6/diplomacy_messages.hpp"

#include "c6/contact.hpp"
#include "c6/congress.hpp"
#include "c6/starting_grants.hpp"
#include "c6/deal_messages.hpp"
#include "c6/pillage.hpp"
#include "c6/treaty_terms.hpp"

#include <algorithm>
#include <stdexcept>
#include <type_traits>

namespace c6::diplomacy {
namespace {
constexpr Id statement_type = 0xbaef29be, action_type = 0xecdf8382;
constexpr Id from_player = 0x9c594aff, to_player = 0x18383f56;
constexpr Id hospitality = 0x411e77e0, neutral = 0xd69a0de2, exchange = 0xd6b6fe21;
constexpr Id invite = 0x6c01793e, visit = 0x6622681e;

void Set(Fields& fields, Id key, Variant value) {
    for (auto& [id, field] : fields) {
        if (id == key) {
            field = value;
            return;
        }
    }
    fields.emplace_back(key, value);
}

template<class Collection, class T>
void Load(const Collection& fields, Id key, T& destination) {
    for (const auto& [id, field] : fields) {
        if (id != key) continue;
        std::visit([&](const auto& value) {
            using V = std::decay_t<decltype(value)>;
            if constexpr (std::is_integral_v<V> && std::is_integral_v<T>)
                destination = static_cast<T>(value);
            else if constexpr (std::is_same_v<V, T>) destination = value;
        }, field);
        return;
    }
}

using Reader = void (*)(Statement&, const Fields&, std::span<const Id>);

Reader ProposalReader(Id type) {
    switch (type) {
    case DeclareFriend::statement_type: return DeclareFriend::FromVariants;
    case Delegation::statement_type: return Delegation::FromVariants;
    case Embassy::statement_type: return Embassy::FromVariants;
    case MakeAlliance::statement_type: return MakeAlliance::FromVariants;
    case MakePeace::statement_type: return MakePeace::FromVariants;
    case OpenBorders::statement_type: return OpenBorders::FromVariants;
    case RenewAlliance::statement_type: return RenewAlliance::FromVariants;
    default: return nullptr;
    }
}

void WriteStatement(const Statement& s, Fields& fields, const Session* session = nullptr) {
    if (s.meeting_instance || IsMeeting(s.type)) s.MeetingToVariants(fields, session);
    else if (deal_messages::IsDeal(s.type)) s.DealToVariants(fields, session);
    else if (IsProposal(s.type)) ProposeAction::ToVariants(s, fields, session);
    else if (s.type == Greeting::statement_type) Greeting::ToVariants(s, fields, session);
    else s.ToVariants(fields, session);
}

void ReadStatement(Statement& s, const Fields& fields, std::span<const Id> wars) {
    if (s.meeting_instance || IsMeeting(s.type)) s.MeetingFromVariants(fields);
    else if (deal_messages::IsDeal(s.type)) s.DealFromVariants(fields);
    else if (auto read = ProposalReader(s.type)) read(s, fields, wars);
    else if (s.type == Greeting::statement_type) Greeting::FromVariants(s, fields);
    else s.FromVariants(fields);
}

} // namespace

bool IsMeeting(Id type) {
    return type == hospitality || type == neutral || type == exchange || type == invite || type == visit;
}

bool IsProposal(Id type) { return ProposalReader(type) != nullptr; }

// Linux XP2 RVA 0x2d2bed0
std::optional<Statement> CreateNoticeStatement(const Fields& fields, std::span<const Id> wars) {
    Id type = 0;
    Load(fields, statement_type, type);
    auto statement = CreateStatement(type);
    if (statement) ReadStatement(*statement, fields, wars);
    return statement;
}

// Linux XP2 RVA 0x2d2bdd0
Int NoticeSender(const Fields& fields) {
    Int player = -1;
    Load(fields, from_player, player);
    return player;
}

// Linux XP2 RVA 0x2d2bb90
Int NoticeOtherPlayer(const Fields& fields, Int owner) {
    const Int recipient = NoticeRecipient(fields);
    return owner == recipient ? NoticeSender(fields) : recipient;
}

// Linux XP2 RVA 0x2d2be00
Int NoticeRecipient(const Fields& fields) {
    Int player = -1;
    Load(fields, to_player, player);
    return player;
}

// Linux XP2 RVA 0x2d2c060
void ActivateStatement(const Fields& fields, messages::Manager& queue, Int local,
                       std::span<const Id> wars) {
    if (const auto source = CreateNoticeStatement(fields, wars)) {
        messages::DiplomacySession restore{restore_command, *source};
        queue.QueueMessage(local, messages::Encode(restore));
    }
}

// Linux XP2 RVA 0x2d2bfd0
void ActivateNotice(Notice& notice, const Fields& fields, const Manager& game,
                    messages::Manager& queue, bool paused) {
    if (notice.expired) return;
    const auto it = game.players.find(NoticeRecipient(fields));
    if (it == game.players.end() || !it->second.alive || (!it->second.ai && paused) ||
        !it->second.active) return;
    notice.expired = true;
    ActivateStatement(fields, queue, game.local_player, game.war_types);
}

// Linux XP2 RVA 0x2917b60
Int GetPlayer1FromID(Id id) { return static_cast<std::uint16_t>(id); }

// Linux XP2 RVA 0x2917b70
Int GetPlayer2FromID(Id id) { return id >> 16; }

// Linux XP2 RVA 0x2913fc0
Int Manager::GetSessionMemberType(Id id) const {
    const Int first = GetPlayer1FromID(id), second = GetPlayer2FromID(id);
    if (!players.contains(first) || !players.contains(second)) return -1;
    return !IsAI(first) + !IsAI(second);
}

// Linux XP2 RVA 0x2917860
const Statement* Session::GetResponseStatement(Int player) const {
    for (auto it = history.rbegin(); it != history.rend(); ++it)
        if (it->to == player) return &*it;
    return nullptr;
}

// Linux XP2 RVA 0x2916f00
Id Session::GetStatementCount(Int player, Int direction) const {
    if (direction == either) return history.size();
    return std::ranges::count(history, player, direction == outgoing ? &Statement::from : &Statement::to);
}

// Linux XP2 RVA 0x2915180
Id Statement::GetResponseType() const { return response; }

// Linux XP2 RVA 0x2915190
void Statement::SetResponseType(Id value) { response = value; }

// Linux XP2 RVA 0x291b2a0
void Statement::SetSubType(Id value) { subtype = value; }

// Linux XP2 RVA 0x2915470
void Statement::SetFromPlayer(Int player) { from = player; }

// Linux XP2 RVA 0x2915480
void Statement::SetToPlayer(Int player) { to = player; }

// Linux XP2 RVA 0x29156c0
Int Statement::GetInitiator() const { return initiator; }

// Linux XP2 RVA 0x2917d10
void Statement::SetInitiator(Int player) { initiator = player; }

// Linux XP2 RVA 0x2918130
Int Statement::GetOtherPlayer(Int player) const { return player == from ? to : from; }

// Linux XP2 RVA 0x2918160
Id Statement::GetInitiatorType(const Manager& game) const {
    if (!game.players.contains(GetInitiator())) return UINT32_MAX;
    return game.IsAI(GetInitiator()) ? 0x58446a70 : 0xadc9e8ba;
}

// Linux XP2 RVA 0x291ac50
void Statement::DealToVariants(Fields& fields, const Session* owner) const {
    ToVariants(fields, owner);
    Set(fields, 0x26f0905f, terms);
    Set(fields, 0x3c255a0b, deal_action);
    Set(fields, 0xfe1e2e5d, responding_to);
}

// Linux XP2 RVA 0x291ad10
void Statement::DealFromVariants(const Fields& fields) {
    FromVariants(fields);
    Load(fields, 0x26f0905f, terms);
    Load(fields, 0x3c255a0b, deal_action);
    Load(fields, 0xfe1e2e5d, responding_to);
}

// Linux XP2 RVA 0x2918290
void Statement::ToVariants(Fields& fields, const Session* owner) const {
    Set(fields, statement_type, type);
    Set(fields, 0x1226a98f, subtype);
    Set(fields, 0x381588cb, initiator);
    Set(fields, from_player, from);
    Set(fields, to_player, to);
    Set(fields, 0x7f30e862, session);
    Set(fields, 0xb387e941, from_mood);
    Set(fields, 0x47ed08aa, to_mood);
    Set(fields, 0x9bba1fc1, response);
    Set(fields, 0xec12c74a, Id(ai_state));
    Set(fields, 0xaa26a82a, reason);
    if (owner) {
        const auto* previous = owner->GetResponseStatement(to);
        Set(fields, 0x27035944, !previous || previous->type != type);
        Set(fields, 0x9ec5f4e8, owner->GetStatementCount(to, either));
    }
}

// Linux XP2 RVA 0x2918420
void Statement::FromVariants(const Fields& fields) {
    Load(fields, statement_type, type);
    Load(fields, 0x1226a98f, subtype);
    Load(fields, 0x381588cb, initiator);
    Load(fields, from_player, from);
    Load(fields, to_player, to);
    Load(fields, 0x7f30e862, session);
    Load(fields, 0xb387e941, from_mood);
    Load(fields, 0x47ed08aa, to_mood);
    Load(fields, 0x9bba1fc1, response);
    Load(fields, 0xec12c74a, ai_state);
    Load(fields, 0xaa26a82a, reason);
}

// Linux XP2 RVA 0x291a0a0
void Statement::MeetingToVariants(Fields& fields, const Session* owner) const {
    ToVariants(fields, owner);
    Set(fields, 0xa005ae08, hospitality_city);
}

// Linux XP2 RVA 0x291a0e0
void Statement::MeetingFromVariants(const Fields& fields) {
    FromVariants(fields);
    Load(fields, 0xa005ae08, hospitality_city);
}

// Linux XP2 RVA 0x290e1f0
void Action::ToVariants(ActionFields& fields) const {
    fields[action_type] = type;
    fields[0x4d66d1e2] = subtype;
    fields[from_player] = from;
    fields[to_player] = to;
    fields[0x068cc46e] = flags;
    fields[0xec12c74a] = Id(ai_state);
    fields[0xaa26a82a] = reason;
}

// Linux XP2 RVA 0x290e2a0
void Action::FromVariants(const ActionFields& fields) {
    Load(fields, action_type, type);
    Load(fields, 0x4d66d1e2, subtype);
    Load(fields, from_player, from);
    Load(fields, to_player, to);
    Load(fields, 0x068cc46e, flags);
    Load(fields, 0xec12c74a, ai_state);
    Load(fields, 0xaa26a82a, reason);
}

// Linux XP2 RVA 0x2910c60
void Action::ResultToVariants(ActionFields& fields) const {
    ToVariants(fields);
    fields[0x99a197ee] = result;
}

// Linux XP2 RVA 0x2910cf0
void Action::ResultFromVariants(const ActionFields& fields) {
    FromVariants(fields);
    Load(fields, 0x99a197ee, result);
}

// Linux XP2 RVA 0x2910e80
Action Action::CreateResult(const Statement& source) {
    Action action{source.from, source.to, statement_result};
    WriteStatement(source, action.result);
    return action;
}

// Linux XP2 RVA 0x290fba0
Action DeclareFriend::CreateAction(Int from, Int to, bool enabled, bool ignored) {
    Action action{from, to, action_type};
    action.enabled = enabled;
    action.alternate = ignored;
    return action;
}

// Linux XP2 RVA 0x2918c10
DeclareFriend::DeclareFriend(Id id) : ProposeAction(id) {}

// Linux XP2 RVA 0x2918c30
DeclareFriend::DeclareFriend(Id id, Int sender, Int recipient) : ProposeAction(id, sender, recipient) {
    proposed_action = CreateAction(GetInitiator(), GetOtherPlayer(GetInitiator()), true, false);
}

// Linux XP2 RVA 0x2918cc0
void DeclareFriend::FromVariants(Statement& s, const Fields& fields, std::span<const Id> wars) {
    ProposeAction::FromVariants(s, fields, wars);
    if (!s.proposed_action)
        s.proposed_action = CreateAction(s.initiator, s.GetOtherPlayer(s.initiator),
                                         s.response != 0x164480cd, s.response == 0x8fb405fd);
}

// Linux XP2 RVA 0x2918d40
Statement DeclareFriend::Create(Id id) { return DeclareFriend{id}; }

// Linux XP2 RVA 0x2918db0
Statement DeclareFriend::Create(Int from, Int to) { return DeclareFriend{statement_type, from, to}; }

// Linux XP2 RVA 0x2918e40
void DeclareFriend::Register(StatementRegistry& registry) {
    RegisterStatement(registry, statement_type, &Create);
}

// Linux XP2 RVA 0x290ef10
Action Delegation::CreateAction(Int from, Int to, bool enabled) {
    Action action{from, to, action_type};
    action.enabled = enabled;
    return action;
}

// Linux XP2 RVA 0x29194e0
Delegation::Delegation(Id id) : ProposeAction(id) {}

// Linux XP2 RVA 0x2919500
Delegation::Delegation(Id id, Int sender, Int recipient) : ProposeAction(id, sender, recipient) {
    proposed_action = CreateAction(GetInitiator(), GetOtherPlayer(GetInitiator()), true);
}

// Linux XP2 RVA 0x2919590
void Delegation::FromVariants(Statement& s, const Fields& fields, std::span<const Id> wars) {
    ProposeAction::FromVariants(s, fields, wars);
    if (!s.proposed_action)
        s.proposed_action = CreateAction(s.initiator, s.GetOtherPlayer(s.initiator), true);
}

// Linux XP2 RVA 0x29195e0
Statement Delegation::Create(Id id) { return Delegation{id}; }

// Linux XP2 RVA 0x2919650
Statement Delegation::Create(Int from, Int to) { return Delegation{statement_type, from, to}; }

// Linux XP2 RVA 0x29196e0
void Delegation::Register(StatementRegistry& registry) {
    RegisterStatement(registry, statement_type, &Create);
}

// Linux XP2 RVA 0x290f720
Action Embassy::CreateAction(Int from, Int to, bool enabled) {
    Action action{from, to, action_type};
    action.enabled = enabled;
    return action;
}

// Linux XP2 RVA 0x29199e0
Embassy::Embassy(Id id) : ProposeAction(id) {}

// Linux XP2 RVA 0x2919a00
Embassy::Embassy(Id id, Int sender, Int recipient) : ProposeAction(id, sender, recipient) {
    proposed_action = CreateAction(GetInitiator(), GetOtherPlayer(GetInitiator()), true);
}

// Linux XP2 RVA 0x2919a90
void Embassy::FromVariants(Statement& s, const Fields& fields, std::span<const Id> wars) {
    ProposeAction::FromVariants(s, fields, wars);
    if (!s.proposed_action)
        s.proposed_action = CreateAction(s.initiator, s.GetOtherPlayer(s.initiator), true);
}

// Linux XP2 RVA 0x2919ae0
Statement Embassy::Create(Id id) { return Embassy{id}; }

// Linux XP2 RVA 0x2919b50
Statement Embassy::Create(Int from, Int to) { return Embassy{statement_type, from, to}; }

// Linux XP2 RVA 0x2919be0
void Embassy::Register(StatementRegistry& registry) {
    RegisterStatement(registry, statement_type, &Create);
}

// Linux XP2 RVA 0x290ea20
Action MakeAlliance::CreateAction(Int from, Int to, bool enabled) {
    Action action{from, to, action_type};
    action.enabled = enabled;
    return action;
}

// Linux XP2 RVA 0x291a6f0
MakeAlliance::MakeAlliance(Id id) : ProposeAction(id) {}

// Linux XP2 RVA 0x291a710
MakeAlliance::MakeAlliance(Id id, Int sender, Int recipient) : ProposeAction(id, sender, recipient) {
    proposed_action = CreateAction(GetInitiator(), GetOtherPlayer(GetInitiator()), true);
}

// Linux XP2 RVA 0x291a7a0
void MakeAlliance::FromVariants(Statement& s, const Fields& fields, std::span<const Id> wars) {
    ProposeAction::FromVariants(s, fields, wars);
    if (!s.proposed_action)
        s.proposed_action = CreateAction(s.initiator, s.GetOtherPlayer(s.initiator), true);
}

// Linux XP2 RVA 0x291a7f0
Statement MakeAlliance::Create(Id id) { return MakeAlliance{id}; }

// Linux XP2 RVA 0x291a860
Statement MakeAlliance::Create(Int from, Int to) { return MakeAlliance{statement_type, from, to}; }

// Linux XP2 RVA 0x291a8f0
void MakeAlliance::Register(StatementRegistry& registry) {
    RegisterStatement(registry, statement_type, &Create);
}

// Linux XP2 RVA 0x2910070
Action OpenBorders::CreateAction(Int from, Int to, bool enabled) {
    Action action{from, to, action_type};
    action.enabled = enabled;
    return action;
}

// Linux XP2 RVA 0x291b6c0
OpenBorders::OpenBorders(Id id) : ProposeAction(id) {}

// Linux XP2 RVA 0x291b6e0
OpenBorders::OpenBorders(Id id, Int sender, Int recipient) : ProposeAction(id, sender, recipient) {
    proposed_action = CreateAction(GetInitiator(), GetOtherPlayer(GetInitiator()), true);
}

// Linux XP2 RVA 0x291b770
void OpenBorders::FromVariants(Statement& s, const Fields& fields, std::span<const Id> wars) {
    ProposeAction::FromVariants(s, fields, wars);
    if (!s.proposed_action)
        s.proposed_action = CreateAction(s.initiator, s.GetOtherPlayer(s.initiator), true);
}

// Linux XP2 RVA 0x291b7c0
Statement OpenBorders::Create(Id id) { return OpenBorders{id}; }

// Linux XP2 RVA 0x291b830
Statement OpenBorders::Create(Int from, Int to) { return OpenBorders{statement_type, from, to}; }

// Linux XP2 RVA 0x291b8c0
void OpenBorders::Register(StatementRegistry& registry) {
    RegisterStatement(registry, statement_type, &Create);
}

// Linux XP2 RVA 0x290e7e0
Action RenewAlliance::CreateAction(Int from, Int to, bool enabled) {
    Action action{from, to, action_type};
    action.enabled = enabled;
    return action;
}

// Linux XP2 RVA 0x291be00
RenewAlliance::RenewAlliance(Id id) : ProposeAction(id) {}

// Linux XP2 RVA 0x291be20
RenewAlliance::RenewAlliance(Id id, Int sender, Int recipient) : ProposeAction(id, sender, recipient) {
    proposed_action = CreateAction(GetInitiator(), GetOtherPlayer(GetInitiator()), true);
}

// Linux XP2 RVA 0x291beb0
void RenewAlliance::FromVariants(Statement& s, const Fields& fields, std::span<const Id> wars) {
    ProposeAction::FromVariants(s, fields, wars);
    if (!s.proposed_action)
        s.proposed_action = CreateAction(s.initiator, s.GetOtherPlayer(s.initiator), true);
}

// Linux XP2 RVA 0x291bf00
Statement RenewAlliance::Create(Id id) { return RenewAlliance{id}; }

// Linux XP2 RVA 0x291bf70
Statement RenewAlliance::Create(Int from, Int to) { return RenewAlliance{statement_type, from, to}; }

// Linux XP2 RVA 0x291c000
void RenewAlliance::Register(StatementRegistry& registry) {
    RegisterStatement(registry, statement_type, &Create);
}

// Linux XP2 RVA 0x29135d0
bool RegisterStatement(StatementRegistry& registry, Id type, StatementFactory factory) {
    registry.emplace(type, factory);
    return true;
}

// Linux XP2 RVA 0x2918640
void Statement::SendNotification(const Session* owner, bool delivered, Manager& game) const {
    if (delivered) return;
    Fields fields;
    WriteStatement(*this, fields, owner);
    if (game.send_notice) game.send_notice(GetToPlayer(), 0xe661da67, fields);
    if (game.after_notice) game.after_notice(GetToPlayer());
}

namespace {
constexpr Id warning_types[] = {
    0xbdc2fdab, 0xfd477c47, 0x20592d83, 0x9ba93cc2, 0x7e1dc89c,
    0x3bde59e3, 0x379ac48b, 0x601660d6, 0x8e012493
};

Statement Directed(Statement s, Int from, Int to, const AiStateInformation* info = nullptr) {
    s.SetFromPlayer(from);
    s.SetToPlayer(to);
    if (info) s.SetAiInformation(*info);
    return s;
}
} // namespace

// Linux XP2 RVA 0x2919280
Defeat::Defeat(Id kind) : Statement(Statement::Construct(kind)) {}

// Linux XP2 RVA 0x2919350
Id Defeat::GetActionType() { return UINT32_MAX; }

// Linux XP2 RVA 0x2919360
bool Defeat::ActionRequiresResponse() { return false; }

// Linux XP2 RVA 0x2919370
bool Defeat::IsValid() { return true; }

// Linux XP2 RVA 0x2919380
Statement Defeat::Create(Id kind) { return Defeat{kind}; }

// Linux XP2 RVA 0x29193f0
Statement Defeat::Create(Int sender, Int recipient, const AiStateInformation* info) {
    auto s = Directed(Defeat{statement_type}, sender, recipient, info);
    s.SetInitiator(sender);
    return s;
}

// Linux XP2 RVA 0x29194a0
void Defeat::Register(StatementRegistry& registry) {
    RegisterStatement(registry, statement_type, Create);
}

// Linux XP2 RVA 0x2919720
Denounce::Denounce(Id kind) : Statement(Statement::Construct(kind)) {}

// Linux XP2 RVA 0x2919840
Id Denounce::GetActionType() { return statement_type; }

// Linux XP2 RVA 0x2919850
bool Denounce::ActionRequiresResponse() { return false; }

// Linux XP2 RVA 0x2919860
bool Denounce::IsValid() { return true; }

// Linux XP2 RVA 0x2919870
Statement Denounce::Create(Id kind) { return Denounce{kind}; }

// Linux XP2 RVA 0x29198e0
Statement Denounce::Create(Int sender, Int recipient, const AiStateInformation* info) {
    auto s = Directed(Denounce{statement_type}, sender, recipient, info);
    s.SetInitiator(sender);
    return s;
}

// Linux XP2 RVA 0x2919990
void Denounce::Register(StatementRegistry& registry) {
    RegisterStatement(registry, statement_type, Create);
}

// Linux XP2 RVA 0x2919c20
MeetingStatement::MeetingStatement(Id kind) : Statement(Statement::Construct(kind)) {
    meeting_instance = true;
}

// Linux XP2 RVA 0x291a150
Id MeetingStatement::GetActionType() { return UINT32_MAX; }

// Linux XP2 RVA 0x291a160
bool MeetingStatement::ActionRequiresResponse() { return false; }

// Linux XP2 RVA 0x291a170
bool MeetingStatement::IsValid() { return true; }

// Linux XP2 RVA 0x291a240
Statement MeetingStatement::Create(Id kind) { return MeetingStatement{kind}; }

// The endpoint-only factory uses the greeting type with the meeting constructor.
// Linux XP2 RVA 0x291a2b0
Statement MeetingStatement::Create(Int sender, Int recipient) {
    return Directed(Create(Greeting::statement_type), sender, recipient);
}

// Linux XP2 RVA 0x291a350
PlotCoord MeetingStatement::GetHospitalityCityLocation(const Statement& s) { return s.hospitality_city; }

// Linux XP2 RVA 0x291a2f0
void MeetingStatement::Register(StatementRegistry& registry) {
    for (Id kind : {hospitality, neutral, exchange, invite, visit}) RegisterStatement(registry, kind, Create);
}

// Linux XP2 RVA 0x291a3c0
Greeting::Greeting(Id kind) : Statement(Statement::Construct(kind)) {}

// Linux XP2 RVA 0x291a590
Id Greeting::GetActionType() { return UINT32_MAX; }

// Linux XP2 RVA 0x291a5a0
bool Greeting::ActionRequiresResponse() { return false; }

// Linux XP2 RVA 0x291a5b0
bool Greeting::IsValid() { return true; }

// Linux XP2 RVA 0x291a5d0
Statement Greeting::Create(Id kind) { return Greeting{kind}; }

// Linux XP2 RVA 0x291a640
Statement Greeting::Create(Int sender, Int recipient) {
    return Directed(Create(statement_type), sender, recipient);
}

// Linux XP2 RVA 0x291a680
Statement Greeting::Create(Id kind, Int sender, Int recipient) {
    return Directed(Create(kind), sender, recipient);
}

// Linux XP2 RVA 0x291a560
void Greeting::ToVariants(const Statement& s, Fields& fields, const Session* owner) {
    s.ToVariants(fields, owner);
}

// Linux XP2 RVA 0x291a570
void Greeting::FromVariants(Statement& s, const Fields& fields) {
    s.FromVariants(fields);
}

// Linux XP2 RVA 0x291a580
Statement Greeting::MakeResponse(const Statement& s, Id reply, Id sub, std::optional<Statement> target) {
    return s.MakeResponse(reply, sub, std::move(target));
}

// Linux XP2 RVA 0x291a6b0
void Greeting::Register(StatementRegistry& registry) {
    RegisterStatement(registry, statement_type, Create);
}

// Linux XP2 RVA 0x291c040
GenericResponse::GenericResponse(Id kind) : Statement(Statement::Construct(kind)) {}

// Linux XP2 RVA 0x291c070
Id GenericResponse::GetActionType() { return UINT32_MAX; }

// Linux XP2 RVA 0x291c080
bool GenericResponse::ActionRequiresResponse() { return false; }

// Linux XP2 RVA 0x291c090
bool GenericResponse::IsValid() { return true; }

// Linux XP2 RVA 0x291c0b0
Statement GenericResponse::Create(Id kind) { return GenericResponse{kind}; }

// Linux XP2 RVA 0x291c120
Statement GenericResponse::Create(Int sender, Int recipient) {
    return Directed(Create(statement_type), sender, recipient);
}

// Linux XP2 RVA 0x291c1c0
void GenericResponse::Register(StatementRegistry& registry) {
    RegisterStatement(registry, statement_type, Create);
}

// Linux XP2 RVA 0x291c200
Warning::Warning(Id kind) : Statement(Statement::Construct(kind)) {}

bool Warning::Registered(Id kind) {
    return std::ranges::find(warning_types, kind) != std::end(warning_types);
}

// Linux XP2 RVA 0x291c8b0
Id Warning::GetActionType(Id kind) {
    return GetPromiseType(kind) == UINT32_MAX ? UINT32_MAX : SetPromise::action_type;
}

// Linux XP2 RVA 0x291c910
bool Warning::ActionRequiresResponse() { return false; }

// Linux XP2 RVA 0x291c920
bool Warning::IsValid() { return true; }

// Linux XP2 RVA 0x291c930
Statement Warning::Create(Id kind) { return Warning{kind}; }

// Linux XP2 RVA 0x291c9a0
Statement Warning::Create(Id kind, Int sender, Int recipient, const AiStateInformation* info) {
    return Directed(Warning{kind}, sender, recipient, info);
}

// Linux XP2 RVA 0x291ca50
void Warning::Register(StatementRegistry& registry) {
    for (Id kind : warning_types) RegisterStatement(registry, kind, Create);
}

// Linux XP2 RVA 0x291c060
void GenericResponse::Process(const Statement&, Session*) {}

// Linux XP2 RVA 0x290eff0
SetDenounced::SetDenounced(Id kind) : Action(kind) {}

// Linux XP2 RVA 0x290f220
Action SetDenounced::Create(Id kind) { return SetDenounced{kind}; }

// Linux XP2 RVA 0x290f290
Action SetDenounced::Create(Int sender, Int recipient, bool value, const AiStateInformation* info) {
    SetDenounced a{Denounce::statement_type};
    a.SetFromPlayer(sender);
    a.SetToPlayer(recipient);
    if (info) a.SetAiState(*info);
    a.enabled = value;
    return a;
}

// Linux XP2 RVA 0x2910150
SetPromise::SetPromise(Id kind) : Action(kind) {}

// Linux XP2 RVA 0x29103c0
Action SetPromise::Create(Id kind) { return SetPromise{kind}; }

// Linux XP2 RVA 0x2910430
Action SetPromise::Create(Int sender, Int recipient, Id promise, Int turn, bool refused) {
    SetPromise a{action_type};
    a.SetFromPlayer(sender);
    a.SetToPlayer(recipient);
    a.SetSubType(promise);
    a.parameter = Int(promise);
    a.duration = turn;
    a.enabled = refused;
    return a;
}

// Linux XP2 RVA 0x29103a0
bool SetPromise::IsValid() { return true; }

// Linux XP2 RVA 0x29103b0
bool SetPromise::TestProcess(std::vector<Id>*) { return true; }

// Linux XP2 RVA 0x2910c20
StatementResult::StatementResult(Id kind) : Action(kind) {}

// Linux XP2 RVA 0x2910e10
Action StatementResult::Create(Id kind) { return StatementResult{kind}; }

// Linux XP2 RVA 0x2910f30
Action StatementResult::Create(const Fields& source) {
    StatementResult action{statement_result};
    Load(source, from_player, action.from);
    Load(source, to_player, action.to);
    action.result = source;
    return action;
}

// Linux XP2 RVA 0x2910df0
bool StatementResult::IsValid() { return true; }

// Linux XP2 RVA 0x2910e00
bool StatementResult::TestProcess(std::vector<Id>*) { return true; }

// Linux XP2 RVA 0x2911110
void MessageRegistry::RegisterName(const char* name) {
    if (name) names.try_emplace(initialization::MakeHash(name), name);
}

// Linux XP2 RVA 0x2913950
bool MessageRegistry::RegisterAction(Id kind, ActionFactory create) {
    actions.emplace(kind, create);
    return true;
}

// Linux XP2 RVA 0x290e440
VariantKeys& MessageRegistry::GetVariantManager() { return keys; }

// Linux XP2 RVA 0x290e390
void MessageRegistry::RegisterActionKeys() {
    auto& fields = GetVariantManager();
    fields.insert(fields.end(), {
        {action_type, 3}, {0x4d66d1e2, 3}, {from_player, 2}, {to_player, 2}, {0x068cc46e, 3},
        {0x9e3cae9f, {}}, {0x90d3d457, {}}, {0xbd03bdd8, {}}
    });
}

// Linux XP2 RVA 0x2918ae0
void MessageRegistry::RegisterStatementKeys() {
    keys.insert(keys.end(), {
        {statement_type, 3}, {0x1226a98f, 3}, {0x381588cb, 3}, {from_player, 2}, {to_player, 2},
        {0x7f30e862, 3}, {0xb387e941, 3}, {0x47ed08aa, 3}, {0x9bba1fc1, 3}, {0xec12c74a, 3},
        {0xaa26a82a, 3}, {0x27035944, 3}, {0x9ec5f4e8, 3}
    });
}

// Linux XP2 RVA 0x291b230
void MessageRegistry::RegisterMakeDeal() {
    RegisterStatement(statements, deal_messages::make_deal, deal_messages::MakeDeal::Create);
    keys.insert(keys.end(), {{0x3c255a0b, 3}, {0xfe1e2e5d, 3}, {0x26f0905f, 5}});
}

namespace {
Action PlainAction(Id kind) { return Action{kind}; }
} // namespace

// Linux XP2 RVA 0x2910bc0
void MessageRegistry::RegisterWar() {
    RegisterName("SET_WAR_STATE");
    RegisterAction(SetWarState::type, SetWarState::Create);
    GetVariantManager().emplace_back(0x0a653b30, 2);
}

// Linux XP2 RVA 0x290efb0
void MessageRegistry::RegisterDelegation() {
    RegisterName("SET_DELEGATION");
    RegisterAction(Delegation::action_type, PlainAction);
}

// Linux XP2 RVA 0x290f7c0
void MessageRegistry::RegisterEmbassy() {
    RegisterName("SET_EMBASSY");
    RegisterAction(Embassy::action_type, PlainAction);
}

// Linux XP2 RVA 0x2910110
void MessageRegistry::RegisterOpenBorders() {
    RegisterName("SET_OPEN_BORDERS");
    RegisterAction(OpenBorders::action_type, PlainAction);
}

// Linux XP2 RVA 0x290fc50
void MessageRegistry::RegisterFriendship() {
    RegisterName("DECLARE_FRIEND");
    RegisterAction(DeclareFriend::action_type, PlainAction);
    GetVariantManager().emplace_back(0xff452b8e, 2);
}

// Linux XP2 RVA 0x290f350
void MessageRegistry::RegisterDenouncement() {
    RegisterName("DENOUNCE");
    RegisterAction(Denounce::statement_type, SetDenounced::Create);
}

// Linux XP2 RVA 0x290eac0
void MessageRegistry::RegisterAlliance() {
    RegisterName("ALLY");
    RegisterAction(MakeAlliance::action_type, PlainAction);
}

// Linux XP2 RVA 0x2911000
void MessageRegistry::RegisterResult() {
    RegisterName("STATEMENT_RESULT");
    RegisterAction(statement_result, StatementResult::Create);
    GetVariantManager().emplace_back(0xdb0ea53b, 2);
}

// Linux XP2 RVA 0x29104f0
void MessageRegistry::RegisterPromise() {
    RegisterName("MAKE_PROMISE");
    RegisterAction(SetPromise::action_type, SetPromise::Create);
    GetVariantManager().emplace_back(0x19ac94e2, 2);
    GetVariantManager().emplace_back(0xee611ffb, 2);
    GetVariantManager().emplace_back(0x64540af5, 2);
}

// Linux XP2 RVA 0x290e880
void MessageRegistry::RegisterRenewal() {
    RegisterName("RENEW_ALLIANCE");
    RegisterAction(RenewAlliance::action_type, PlainAction);
}

// Linux XP2 RVA 0x29111a0
const char* MessageRegistry::GetKeyName(Id key) const {
    auto it = names.find(key);
    return it == names.end() ? nullptr : it->second.c_str();
}

// Linux XP2 RVA 0x29112c0
void Manager::Initialize(MessageRegistry& m, const NameRows& rows, TurnEffects* game) {
    for (auto* group : {&rows.moods, &rows.statements, &rows.subtypes, &rows.modifiers})
        for (const auto& name : *group) m.RegisterName(name.c_str());
    for (const char* name : {"AI", "HUMAN", "CLOSE", "RESTORE", "INITIAL", "ACKNOWLEDGE",
                             "POSITIVE", "NEGATIVE", "RESPONSE_IGNORE"})
        m.RegisterName(name);
    auto& statements = m.statements;
    m.RegisterStatementKeys();
    MeetingStatement::Register(statements);
    Greeting::Register(statements);
    GenericResponse::Register(statements);
    DeclareWar::Register(statements);
    statements.insert(MakePeace::Register());
    Warning::Register(statements);
    Delegation::Register(statements);
    Embassy::Register(statements);
    OpenBorders::Register(statements);
    DeclareFriend::Register(statements);
    Denounce::Register(statements);
    MakeAlliance::Register(statements);
    m.RegisterMakeDeal();
    deal_messages::MakeDemand::Register(statements);
    Defeat::Register(statements);
    RenewAlliance::Register(statements);
    m.RegisterActionKeys();
    m.RegisterWar();
    m.RegisterDelegation();
    m.RegisterEmbassy();
    m.RegisterOpenBorders();
    m.RegisterFriendship();
    m.RegisterDenouncement();
    m.RegisterAlliance();
    m.RegisterResult();
    m.RegisterPromise();
    m.RegisterRenewal();
    if (game) game->diplomacy = this;
}

// Linux XP2 RVA 0x2914d10
void SessionSetup::TurnEnded::operator()(Id turn) const {
    sessions.OnGameTurnEnded(turn);
}

// Linux XP2 RVA 0x29115f0
void Manager::Uninitialize(MessageRegistry& m, TurnEffects* game) {
    m.names.clear();
    m.statements.clear();
    m.actions.clear();
    open.clear();
    closed.clear();
    actions.clear();
    active_.reset();
    if (game && game->diplomacy == this) game->diplomacy = nullptr;
}

const MessageRegistry& StockMessages() {
    static const auto registry = [] {
        MessageRegistry m;
        Manager{}.Initialize(m, {}, nullptr);
        return m;
    }();
    return registry;
}

const StatementRegistry& StockStatements() { return StockMessages().statements; }

// Linux XP2 RVA 0x29128e0
bool IsValidStatementType(Id type, const StatementRegistry& registry) {
    return registry.contains(type);
}

// Linux XP2 RVA 0x2912ba0
std::optional<Statement> CreateStatement(Id type, const StatementRegistry& registry) {
    auto it = registry.find(type);
    if (it == registry.end() || !it->second) return {};
    return it->second(type);
}

// Linux XP2 RVA 0x2915490
void Statement::SetAiInformation(const AiStateInformation& info) {
    ai_auxiliary = info.auxiliary;
    ai_state = info.state;
    reason = info.reason;
}

// Linux XP2 RVA 0x29199b0
AiStateInformation Statement::GetAiInformation() const { return {ai_state, reason, ai_auxiliary}; }

// Linux XP2 RVA 0x2912940
std::optional<Statement> CreateStatement(Id type, Int from, Int to, const AiStateInformation* info) {
    auto statement = CreateStatement(type);
    if (statement) {
        statement->SetFromPlayer(from);
        statement->SetToPlayer(to);
        if (info) statement->SetAiInformation(*info);
    }
    return statement;
}

// Linux XP2 RVA 0x29185d0
Statement Statement::MakeResponse(Id reply, Id sub, std::optional<Statement> target) const {
    if (!target) target = CreateStatement(type);
    auto& next = target.value();
    next.subtype = sub;
    next.initiator = initiator;
    next.from = to;
    next.to = from;
    next.from_mood = to_mood;
    next.to_mood = from_mood;
    next.session = session;
    next.response = reply;
    return next;
}

// Linux XP2 RVA 0x291a130
Statement Statement::MeetingResponse(Id reply, Id sub, std::optional<Statement> target) const {
    auto next = MakeResponse(reply, sub, target);
    next.hospitality_city = hospitality_city;
    return next;
}

// Linux XP2 RVA 0x29185b0
Statement Statement::MakeResponse(Id reply) const {
    if (meeting_instance || IsMeeting(type)) return MeetingResponse(reply, subtype, {});
    if (type == Greeting::statement_type) return Greeting::MakeResponse(*this, reply, subtype, {});
    return MakeResponse(reply, subtype, {});
}

// Linux XP2 RVA 0x29185c0
Statement Statement::MakeResponse(Id reply, Id sub) const {
    if (meeting_instance || IsMeeting(type)) return MeetingResponse(reply, sub, {});
    if (type == Greeting::statement_type) return Greeting::MakeResponse(*this, reply, sub, {});
    return MakeResponse(reply, sub, {});
}

// Linux XP2 RVA 0x29126f0
bool Manager::RequestSession(Int from, Int to, Id type, const Fields* fields) {
    if (!players.contains(to) || !players.at(to).alive || !IsDiplomacyAllowed(0) ||
        !players.at(from).major || !players.at(to).major || !IsValidStatementType(type) ||
        HasOpenSession(MakeID(from, to))) return false;
    auto& session = open.emplace_back(Session{from, to});
    auto statement = CreateStatement(type, from, to).value();
    statement.response = initial;
    if (fields) ReadStatement(statement, *fields, war_types);
    session.Add(statement, *this);
    return true;
}

// Linux XP2 RVA 0x29177b0
bool Session::AddStatement(Int actor, Id type, const Fields* fields, Manager& manager) {
    auto statement = CreateStatement(type, actor, actor == from ? to : from);
    if (!statement) throw std::invalid_argument("unsupported diplomacy statement");
    if (fields) ReadStatement(*statement, *fields, manager.war_types);
    Add(*statement, manager);
    return true;
}

// Linux XP2 RVA 0x2912ab0
bool Manager::AddStatement(Id id, Int actor, Id type, const Fields* fields) {
    auto* session = FindOpenSession(id);
    if (!session) return false;
    session->AddStatement(actor, type, fields, *this);
    return true;
}

// Linux XP2 RVA 0x2917800
bool Session::AddResponse(Int actor, Id reply, const Fields*, Manager& manager) {
    if (const auto* source = GetResponseStatement(actor)) {
        Add(source->MakeResponse(reply), manager);
    } else {
        auto next = GenericResponse::Create(actor, actor == from ? to : from);
        next.response = reply;
        Add(next, manager);
    }
    return true;
}

// Linux XP2 RVA 0x2912ae0
bool Manager::AddResponse(Id id, Int actor, Id reply, const Fields* fields) {
    auto* session = FindOpenSession(id);
    return session && session->AddResponse(actor, reply, fields, *this);
}

// Linux XP2 RVA 0x2917910
bool Session::AddCommand(Id command, Int actor, const Fields*, Manager& manager) {
    if (manager.broadcast_command) manager.broadcast_command(id, command, actor);
    return true;
}

// Linux XP2 RVA 0x2912b10
bool Manager::AddCommand(Id id, Id command, Int actor, const Fields* fields) {
    auto* session = FindOpenSession(id);
    return session && session->AddCommand(command, actor, fields, *this);
}

// Linux XP2 RVA 0x2917b30
bool Session::Close(Int actor, Manager& manager) {
    return AddCommand(close_command, actor, nullptr, manager);
}

// Linux XP2 RVA 0x29132a0
bool Manager::CloseSession(Id id) {
    auto* session = FindOpenSession(id);
    if (!session) return false;
    session->Close(local_player, *this);
    return true;
}

// Linux XP2 RVA 0x2917ab0
void Session::Process(Id, Int, const Fields&) {}

// Linux XP2 RVA 0x2912d20
bool Manager::ProcessSession(Id id, Id command, Int actor, const Fields& fields) {
    if (command == close_command) return HandleCloseSession(id, actor);
    auto* session = FindOpenSession(id);
    if (!session) return false;
    session->Process(command, actor, fields);
    return true;
}

// Linux XP2 RVA 0x2912b40
bool Manager::ProcessStatement(Int, Int, const Fields& fields) {
    return IsDiplomacyAllowed(0) && ProcessStatement(CreateNoticeStatement(fields, war_types));
}

// Linux XP2 RVA 0x29124f0
bool Manager::RestoreSession(Statement statement) {
    // Both native IsMajor calls test the sender.
    if (!IsDiplomacyAllowed(0) || !players.at(statement.from).major ||
        (IsAI(statement.from) && IsAI(statement.to))) return false;
    auto* session = FindOpenSession(statement.from, statement.to);
    if (!session) {
        open.push_back({statement.from, statement.to});
        session = &open.back();
    }
    session->Process(statement, *this);
    return true;
}

// Linux XP2 RVA 0x2d2c1c0
void Manager::DismissMatching(Int player, const Statement& statement) {
    auto it = players.find(player);
    if (it == players.end() || !it->second.notifications) return;
    auto& p = it->second;
    std::vector<Id> matches;
    for (const auto& record : p.notifications->records) {
        if (record.type != 0xe661da67) continue;
        auto entry = p.notice_statements.find(record.id);
        if (entry == p.notice_statements.end()) continue;
        const auto candidate = CreateNoticeStatement(entry->second, war_types);
        if (candidate && candidate->from == statement.from && candidate->to == statement.to &&
            candidate->type == statement.type && candidate->subtype == statement.subtype)
            matches.push_back(record.id);
    }
    for (auto id : matches) {
        if (notification_effects) p.notifications->Dismiss(player, id, *notification_effects);
        else for (auto& record : p.notifications->records)
            if (record.id == id) record.dismissed = true;
    }
}

// Linux XP2 RVA 0x2d2c190
void Manager::DismissMatching(const Statement& statement) {
    DismissMatching(statement.from, statement);
    DismissMatching(statement.to, statement);
}

// Linux XP2 RVA 0x29590d0
Id WarTypeHash(Int type, std::span<const Id> wars) {
    if (Id(type) < wars.size()) return wars[type];
    return IsHash(type) ? Id(type) : UINT32_MAX;
}

// The other single-boolean payloads use this same key and base-class order.
// Linux XP2 RVA 0x290eb20
void Action::DelegationToVariants(ActionFields& fields) const {
    ToVariants(fields);
    fields[0x0a653b30] = enabled;
}

// Linux XP2 RVA 0x290eb50
void Action::DelegationFromVariants(const ActionFields& fields) {
    FromVariants(fields);
    Load(fields, 0x0a653b30, enabled);
}

// Linux XP2 RVA 0x290f820
void Action::FriendToVariants(ActionFields& fields) const {
    ToVariants(fields);
    fields[0x0a653b30] = enabled;
    fields[0xff452b8e] = alternate;
}

// Linux XP2 RVA 0x290f870
void Action::FriendFromVariants(const ActionFields& fields) {
    FromVariants(fields);
    Load(fields, 0x0a653b30, enabled);
    Load(fields, 0xff452b8e, alternate);
}

// Linux XP2 RVA 0x2910180
void Action::PromiseToVariants(ActionFields& fields) const {
    ToVariants(fields);
    fields[0x19ac94e2] = parameter;
    fields[0xee611ffb] = duration;
    fields[0x64540af5] = Int(enabled);
}

// Linux XP2 RVA 0x29101e0
void Action::PromiseFromVariants(const ActionFields& fields) {
    FromVariants(fields);
    Load(fields, 0x19ac94e2, parameter);
    Load(fields, 0xee611ffb, duration);
    Load(fields, 0x64540af5, enabled);
}

// Linux XP2 RVA 0x29105d0
void Action::WarToVariants(ActionFields& fields) const {
    ToVariants(fields);
    fields[0x0a653b30] = parameter;
    fields[0x34ed746c] = alternate;
}

// Linux XP2 RVA 0x2910620
void Action::WarFromVariants(const ActionFields& fields, std::span<const Id> wars) {
    FromVariants(fields);
    if (fields.contains(0x0a653b30)) {
        Load(fields, 0x0a653b30, parameter);
        parameter = Int(WarTypeHash(parameter, wars));
    }
    Load(fields, 0x34ed746c, alternate);
}

namespace {
struct ActionCodec {
    Id type;
    void (Action::*write)(ActionFields&) const;
    void (Action::*read)(const ActionFields&);
};

constexpr ActionCodec Toggle(Id type) {
    return {type, &Action::DelegationToVariants, &Action::DelegationFromVariants};
}

constexpr ActionCodec codecs[] = {
    Toggle(0x0f46727f), Toggle(0xcae88246), Toggle(0xc08d3473), Toggle(0x95fde458),
    Toggle(0xe7bac8f1), Toggle(0xb4f9542d),
    {0xc0b4a8bf, &Action::FriendToVariants, &Action::FriendFromVariants},
    {0x7a5c1020, &Action::PromiseToVariants, &Action::PromiseFromVariants},
    {0x44001a67, &Action::WarToVariants, nullptr},
    {statement_result, &Action::ResultToVariants, &Action::ResultFromVariants},
};

const ActionCodec* CodecFor(Id type) {
    for (const auto& codec : codecs) if (codec.type == type) return &codec;
    return nullptr;
}

void ReadAction(Action& action, const ActionFields& fields, std::span<const Id> wars) {
    auto read = CodecFor(action.type)->read;
    if (read) (action.*read)(fields);
    else action.WarFromVariants(fields, wars);
}

void WriteAction(const Action& action, ActionFields& fields) {
    if (auto* codec = CodecFor(action.type)) (action.*codec->write)(fields);
    else action.ToVariants(fields);
}
} // namespace

// Linux XP2 RVA 0x2913aa0
bool IsValidActionType(Id type) { return StockMessages().actions.contains(type); }

// Linux XP2 RVA 0x2913e40
bool Manager::TestAction(const Action* action, std::vector<Id>* report_keys) const {
    if (!IsDiplomacyAllowed(0) || !action) return false;
    switch (action->type) {
    case SetWarState::type: return SetWarState::TestProcess(*action, report_keys);
    case SetPromise::action_type: return SetPromise::TestProcess(report_keys);
    case statement_result: return StatementResult::TestProcess(report_keys);
    default: return action->TestProcess(report_keys);
    }
}

// Linux XP2 RVA 0x2913e80
bool Manager::TestAction(Int from, Int to, Id type, const ActionFields* fields, std::vector<Id>* report_keys) const {
    if (auto action = CreateAction(type, from, to)) {
        if (fields) ReadAction(*action, *fields, war_types);
        TestAction(&*action, report_keys);
    }
    return false;
}

// Linux XP2 RVA 0x29139a0
std::optional<Action> CreateAction(Id type) {
    const auto& actions = StockMessages().actions;
    auto it = actions.find(type);
    if (it == actions.end() || !it->second) return {};
    return it->second(type);
}

// Linux XP2 RVA 0x2912fa0
std::optional<Action> CreateAction(Id type, Int from, Int to) {
    auto action = CreateAction(type);
    if (action) {
        action->SetFromPlayer(from);
        action->SetToPlayer(to);
    }
    return action;
}

// Linux XP2 RVA 0x2913a20
std::optional<Action> CreateAction(const ActionFields& fields, std::span<const Id> wars) {
    Id type = 0;
    Int from = 0, to = 0;
    Load(fields, action_type, type);
    Load(fields, from_player, from);
    Load(fields, to_player, to);
    auto action = CreateAction(type, from, to);
    if (action) ReadAction(*action, fields, wars);
    return action;
}

// Linux XP2 RVA 0x291bc70
void ProposeAction::ToVariants(const Statement& s, Fields& fields, const Session* owner) {
    s.ToVariants(fields, owner);
    // Both native writes use the primary key. SetVariant replaces an existing entry.
    for (const auto* slot : {&s.proposed_action, &s.second_action}) {
        if (!*slot) continue;
        ActionFields action;
        WriteAction(**slot, action);
        Set(fields, 0x88916b23, std::move(action));
    }
}

// Linux XP2 RVA 0x291bd90
void ProposeAction::FromVariants(Statement& s, const Fields& fields, std::span<const Id> wars) {
    s.FromVariants(fields);
    const auto read = [&](Id key, std::optional<Action>& slot) {
        for (const auto& [id, field] : fields) {
            if (id != key) continue;
            if (const auto* map = std::get_if<ActionFields>(&field)) slot = CreateAction(*map, wars);
            break;
        }
    };
    read(0x88916b23, s.proposed_action);
    read(0x5540a810, s.second_action);
}

// Linux XP2 RVA 0x2913b00
bool Manager::SendAction(Int from, Int to, Id type, const ActionFields* fields) {
    auto action = CreateAction(type);
    if (!action) return false;
    action->SetFromPlayer(from);
    action->SetToPlayer(to);
    if (fields) ReadAction(*action, *fields, war_types);
    return SendAction(action);
}

// Linux XP2 RVA 0x2913dd0
bool Manager::SendAction(std::optional<Action> action, Id flags) {
    if (!action) return false;
    action->SetFlags(action->GetFlags() | flags);
    return SendAction(action);
}

// Linux XP2 RVA 0x2913e10
bool Manager::SendActionFrom(Int sender, Action action, Id flags) {
    if (sender != action.from) flags |= 2;
    return SendAction(action, flags);
}

// Linux XP2 RVA 0x2912f20
bool Manager::ProcessAction(Int from, Int to, const ActionFields& fields) {
    Id type = 0;
    Load(fields, action_type, type);
    auto action = CreateAction(type, from, to);
    if (!action) return false;
    ReadAction(*action, fields, war_types);
    return ProcessAction(action);
}

namespace {
bool DistinctPlayers(const deals::Context& game, const Action& a) {
    return game.Valid(a.from) && game.Valid(a.to) && a.from != a.to;
}

Int Response(const ProposalEffects& effects, const Action& a) {
    if (!effects.response) throw std::logic_error("missing external action response");
    return effects.response(a, a.from);
}

void ReportResult(const ProposalEffects& effects, const Action& a, Manager& game, Int value) {
    if (game.IsAI(a.from) && effects.result) effects.result(a, a.to, value);
}

void SetMission(WarContext& world, const Action& a) {
    auto& actor = world.treaties().relations.player(a.from);
    if (a.type == Delegation::action_type) actor.SetHasDelegationAt(a.to, a.enabled, world);
    else actor.SetHasEmbassyAt(a.to, a.enabled, world);
    if (world.contacts) actor.RecheckVisibilityOn(a.to, *world.contacts);
    else if (world.game.recheck_visibility) world.game.recheck_visibility(a.from, a.to);
}

void ChangeAccess(WarContext& world, const Action& a) {
    if (a.type != OpenBorders::action_type) return SetMission(world, a);
    auto& relations = world.treaties().relations;
    relations.player(a.from).SetHasOpenBordersFrom(a.to, a.enabled, relations, world.game.turn);
}

// Delegations, embassies and open borders check affordability only after
// getting a response. Insufficient funds still leave the result at one.
void PaidAction(const ProposalEffects& effects, const Action& a, Manager& game,
                Statement (*proposal)(Int, Int), const std::optional<Int>& price) {
    if (a.from == a.to) return;
    auto& world = effects.world;
    if (!a.enabled) return ChangeAccess(world, a);
    const bool human = !game.IsAI(a.to);
    if (human && SetWarState::ShowUI(a)) {
        game.RequestSession(proposal(a.from, a.to));
        return;
    }
    const Int result = human ? 1 : Response(effects, a);
    if (result == 1) {
        if (!price) throw std::logic_error("missing diplomatic action cost");
        const Id cost = Id(*price) << 8;
        auto& sender = world.game.players.at(a.from).treasury;
        if (sender.GetGoldBalance() >= Int(cost)) {
            sender.ChangeGoldBalance(Int(0u - cost));
            ChangeAccess(world, a);
            world.game.players.at(a.to).treasury.ChangeGoldBalance(Int(cost));
        }
    }
    ReportResult(effects, a, game, result);
}
} // namespace

// Linux XP2 RVA 0x290eb90
void ProposalEffects::SetDelegation(const Action& a, Manager& game) const {
    PaidAction(*this, a, game, Delegation::Create, delegation_cost);
}

// Linux XP2 RVA 0x290edf0
bool ProposalEffects::ValidDelegation(const Action& a) const {
    return DistinctPlayers(world.game, a) && (!a.enabled || !world.game.AtWar(a.from, a.to));
}

// Linux XP2 RVA 0x290f440
void ProposalEffects::SetEmbassy(const Action& a, Manager& game) const {
    PaidAction(*this, a, game, Embassy::Create, embassy_cost);
}

// Linux XP2 RVA 0x290f6a0
bool ProposalEffects::ValidEmbassy() const { return true; }

// Linux XP2 RVA 0x290fd40
void ProposalEffects::SetOpenBorders(const Action& a, Manager& game) const {
    PaidAction(*this, a, game, OpenBorders::Create, open_borders_cost);
}

// Linux XP2 RVA 0x290ff50
bool ProposalEffects::ValidOpenBorders(const Action& a) const {
    return DistinctPlayers(world.game, a) && (!a.enabled || !world.game.AtWar(a.from, a.to));
}

// Linux XP2 RVA 0x2aacdc0
void PlayerDiplomacy::SetHasDeclaredFriendship(Int other, bool value, DiplomaticRelations& relations, Int turn) {
    relations.SetHasDeclaredFriendship(player, other, value, turn);
    if (value && relations.effects.report) relations.effects.report(0x04d49a86, player, other, -1);
}

// Linux XP2 RVA 0x290f8d0
void ProposalEffects::SetFriend(const Action& a, Manager& game) const {
    if (a.from == a.to) return;
    const auto set = [&] {
        auto& r = world.treaties().relations;
        r.player(a.from).SetHasDeclaredFriendship(a.to, a.enabled, r, world.game.turn);
        r.player(a.to).SetHasDeclaredFriendship(a.from, a.enabled, r, world.game.turn);
    };
    if (!a.enabled) return set();
    const bool human = !game.IsAI(a.to);
    if (human && SetWarState::ShowUI(a)) {
        game.RequestSession(DeclareFriend::Create(a.from, a.to));
        return;
    }
    const Int value = human ? (a.alternate ? 12 : 1) : Response(*this, a);
    if (value == 1) set();
    ReportResult(*this, a, game, value);
}

// Linux XP2 RVA 0x290fa70
bool ProposalEffects::ValidFriend(const Action& a) const {
    if (!DistinctPlayers(world.game, a)) return false;
    if (!a.enabled) return true;
    if (!valid_action) throw std::logic_error("missing diplomatic action validity");
    return valid_action(a.from, 0xe6955567, a.to);
}

// Linux XP2 RVA 0x290e990
void ProposalEffects::SetAllied() const {}

// Linux XP2 RVA 0x290e9a0
bool ProposalEffects::ValidAllied() const { return true; }

// Linux XP2 RVA 0x2aab140
void PlayerDiplomacy::RenewAlliance(Int other, DiplomaticRelations& relations, Int turn) {
    relations.ResetAllianceDuration(player, other, turn);
}

// Linux XP2 RVA 0x290e4e0
void ProposalEffects::Renew(const Action& a, Manager& game) const {
    if (a.from == a.to || !a.enabled) return;
    const bool human = !game.IsAI(a.to);
    if (human && SetWarState::ShowUI(a)) {
        game.RequestSession(RenewAlliance::Create(a.from, a.to));
        return;
    }
    const Int value = human ? 1 : Response(*this, a);
    if (value == 1) {
        auto& r = world.treaties().relations;
        r.player(a.from).RenewAlliance(a.to, r, world.game.turn);
    }
    ReportResult(*this, a, game, value);
}

// Linux XP2 RVA 0x290e610
bool ProposalEffects::ValidRenewal(const Action& a) const {
    if (!DistinctPlayers(world.game, a)) return false;
    if (!a.enabled) return true;
    const Int type = world.treaties().relations.GetAllianceType(a.from, a.to);
    if (type == -1) return false;
    const auto it = alliance_actions.find(type);
    if (it == alliance_actions.end()) return false;
    for (const auto& action : it->second) {
        if (!action) continue;
        if (!valid_action) throw std::logic_error("missing diplomatic action validity");
        return valid_action(a.from, Id(*action), a.to);
    }
    return false;
}

// Linux XP2 RVA 0x29192a0
void Defeat::Process(const Statement& s, const Session* owner, Manager& game, const ProposalEffects& effects) {
    if (s.GetResponseType() == initial && game.IsAI(s.GetToPlayer())) {
        game.AddStatement(s.GetSessionID(), s.MakeResponse(0, 0xb6fa1284));
        return;
    }
    ProcessBase(s, owner, game, effects.world.report_statement);
}

// Linux XP2 RVA 0x2919740
void Denounce::Process(const Statement& s, const Session* owner, Manager& game, const ProposalEffects& effects) {
    if (s.GetResponseType() == initial) {
        if (s.GetInitiator() == game.local_player) {
            const auto info = s.GetAiInformation();
            game.SendAction(SetDenounced::Create(s.from, s.to, true, &info), 1);
        }
        if (game.IsAI(s.to)) {
            game.AddStatement(s.session, s.MakeResponse(0, 0xb6fa1284));
            return;
        }
    }
    ProcessBase(s, owner, game, effects.world.report_statement);
}

// Linux XP2 RVA 0x291a3e0
void Greeting::Process(const Statement& s, const Session* owner, Manager& game, const ProposalEffects& effects) {
    if (s.to == game.local_player) return ProcessBase(s, owner, game, effects.world.report_statement);
    if (s.from != game.local_player) return;
    if (s.response == initial) {
        game.AddStatement(s.session, s.MakeResponse(0));
        return;
    }
    static const std::pair<Id, Id> choices[] = {
        {initialization::MakeHash("CHOICE_DECLARE_FRIENDSHIP"), DeclareFriend::statement_type},
        {initialization::MakeHash("CHOICE_DIPLOMATIC_DELEGATION"), Delegation::statement_type},
        {initialization::MakeHash("CHOICE_RESIDENT_EMBASSY"), Embassy::statement_type},
        {initialization::MakeHash("CHOICE_OPEN_BORDERS"), OpenBorders::statement_type},
        {initialization::MakeHash("CHOICE_DENOUNCE"), Denounce::statement_type},
        {initialization::MakeHash("CHOICE_RENEW_ALLIANCE"), RenewAlliance::statement_type}
    };
    for (auto [reply, kind] : choices) {
        if (s.response != reply) continue;
        game.AddStatement(s.session, s.from, kind);
        return;
    }
}

// The bool is ignored in the native player setter, including on the false path.
// Linux XP2 RVA 0x2aaabf0
void PlayerDiplomacy::SetHasDenounced(Int other, bool, const ProposalEffects& effects) {
    if (!effects.grievances_for_denouncement) throw std::logic_error("missing denouncement grievances");
    denounced_turn.at(other) = effects.world.game.turn;
    if (effects.denounced) effects.denounced(player, other);
    auto& relations = effects.world.treaties().relations;
    relations.player(other).ApplyGrievancesFromPlayer(player, *effects.grievances_for_denouncement, relations,
        effects.world.game.turn, "LOC_DIPLO_GRIEVANCE_LOG_DENOUNCED");
}

// Linux XP2 RVA 0x290f080
void SetDenounced::Process(const Action& a, Manager& game, const ProposalEffects& effects) {
    if (a.from == a.to) return;
    auto& sender = effects.world.treaties().relations.player(a.from);
    sender.SetHasDenounced(a.to, a.enabled, effects);
    if (a.enabled && !game.IsAI(a.to) && SetWarState::ShowUI(a)) {
        const auto info = a.GetAiState();
        game.RequestSession(Denounce::Create(a.from, a.to, &info));
    }
}

// Linux XP2 RVA 0x290f160
bool SetDenounced::IsValid(const Action& a, const ProposalEffects& effects) {
    if (!DistinctPlayers(effects.world.game, a)) return false;
    if (!a.enabled) return true;
    if (!effects.valid_action) throw std::logic_error("missing diplomatic action validity");
    return effects.valid_action(a.from, 0xa9b9dcbf, a.to);
}

// Linux XP2 RVA 0x2aaef30
void PlayerDiplomacy::RecordLastPromiseData(Int other, Id kind, Int turn) {
    last_promises[other][kind].turn = turn;
}

namespace {
void ChangeFavor(const ProposalEffects& effects, Int player, Int amount, Int reason) {
    auto& congress = *effects.congress.at(player);
    congress.ChangeDiplomaticFavor(amount, reason);
    effects.world.treaties().relations.player(player).favor = congress.favor;
}
} // namespace

// Linux XP2 RVA 0x2aaec60
void PlayerDiplomacy::AddPromiseData(Int other, Id kind, Int turn, bool refused, const ProposalEffects& effects) {
    auto& data = promises[other][kind];
    data.turn = turn;
    data.refused = refused;
    for (auto rule : effects.promise_rules) {
        if (rule.type != kind) continue;
        if (refused) {
            ChangeFavor(effects, player, rule.cost, 9);
            if (rule.grievances_for_refusal)
                ApplyGrievancesFromPlayer(other, rule.grievances_for_refusal, effects.world.treaties().relations,
                    effects.world.game.turn, "LOC_DIPLO_GRIEVANCE_LOG_PROMISE_REFUSED");
        } else {
            ChangeFavor(effects, other, rule.cost, 10);
        }
        break;
    }
    RecordLastPromiseData(other, kind, turn);
}

// Linux XP2 RVA 0x2910260
void SetPromise::Process(const Action& a, const Manager& game, const ProposalEffects& effects) {
    const Id kind = Id(a.parameter);
    if (a.from == a.to || kind == UINT32_MAX) return;
    auto& sender = effects.world.treaties().relations.player(a.from);
    if (a.enabled) {
        if (kind == 0x9c55a0d8) sender.EditBlackboard().ChangeNoPledgesOn(a.to, 1);
        else {
            sender.EditBlackboard().ChangeNoPromisesOn(a.to, 1);
            if (effects.log_promise) effects.log_promise(a.from, a.to, kind, true);
        }
    } else if (game.IsAI(a.from)) {
        if (effects.make_promise) effects.make_promise(a.from, a.to, kind);
        if (effects.log_promise) effects.log_promise(a.from, a.to, kind, false);
    }
    sender.AddPromiseData(a.to, kind, a.duration, a.enabled, effects);
}

// Linux XP2 RVA 0x291c280
void Warning::Process(const Statement& s, const Session* owner, Manager& game, const ProposalEffects& effects) {
    constexpr Id negative = 0x164480cd, decline_and_close = 0x355c730d;
    const auto promise = GetPromiseType(s.type);
    const auto reply = [&](Id value) {
        game.AddStatement(s.session, s.MakeResponse(value, value));
    };
    const auto action = [&](Int from, Int to, bool refused) {
        return SetPromise::Create(from, to, promise, effects.world.game.turn, refused);
    };

    if (s.response == initial) {
        for (auto rule : effects.promise_rules) {
            if (rule.type != promise) continue;
            ChangeFavor(effects, s.from, Int(0u - Id(rule.cost)), 10);
            break;
        }
        if (!game.IsAI(s.to)) return ProcessBase(s, owner, game, effects.world.report_statement);
        const bool refused = Response(effects, action(s.from, s.to, false)) != 1;
        reply(refused ? negative : positive);
        game.SendAction(action(s.from, s.to, refused), 1);
        return;
    }

    if (game.IsAI(s.from)) return ProcessBase(s, owner, game, effects.world.report_statement);
    if (s.from == s.initiator) {
        game.CloseSession(s.session);
        return;
    }
    if (s.response != positive && s.response != negative && s.response != decline_and_close) return;
    if (s.GetInitiatorType(game) != 0x58446a70) {
        game.CloseSession(s.session);
        return;
    }
    if (s.response == positive) {
        reply(positive);
        game.SendActionFrom(s.from, action(s.to, s.from, false), 1);
    } else if (s.response == decline_and_close) {
        game.SendActionFrom(s.from, action(s.to, s.from, true), 1);
        game.CloseSession(s.session);
    } else if (s.type == 0xfd477c47) {
        auto declaration = DeclareWar::Create(0xeabd49ad, s.from, s.to);
        declaration.SetResponseType(initial);
        declaration.SetInitiator(s.from);
        game.AddStatement(s.session, declaration);
    } else {
        effects.world.treaties().relations.player(s.to).EditBlackboard().ChangeNoPromisesOn(s.from, 1);
        game.SendActionFrom(s.from, action(s.to, s.from, true), 1);
        reply(negative);
    }
}

void Manager::Dispatch(Statement& statement, Session* owner) {
    if (statement.meeting_instance || IsMeeting(statement.type)) {
        if (meetings) return meetings->ProcessMeeting(statement, owner, *this);
        if (process_statement) process_statement(statement, owner);
        return;
    }
    if (statement.type == GenericResponse::statement_type) return GenericResponse::Process(statement, owner);
    if (proposals) {
        if (statement.type == Defeat::statement_type) return Defeat::Process(statement, owner, *this, *proposals);
        if (statement.type == Denounce::statement_type) return Denounce::Process(statement, owner, *this, *proposals);
        if (statement.type == Greeting::statement_type) return Greeting::Process(statement, owner, *this, *proposals);
        if (Warning::Registered(statement.type)) return Warning::Process(statement, owner, *this, *proposals);
    }
    if (wars && DeclareWar::Registered(statement.type)) DeclareWar::Process(statement, owner, *this, *wars);
    else if (wars && statement.type == MakePeace::statement_type)
        ProposeAction::Process(statement, owner, *this, *wars);
    else if (proposals && IsProposal(statement.type) && statement.type != MakePeace::statement_type)
        ProposeAction::Process(statement, owner, *this, proposals->world);
    else if (deal_manager && deal_messages::IsDeal(statement.type))
        deal_messages::Process(statement, owner, *this, *deal_manager);
    else if (process_statement) process_statement(statement, owner);
}

void Manager::Dispatch(const Action& action) {
    if (proposals) {
        switch (action.type) {
        case Denounce::statement_type: return SetDenounced::Process(action, *this, *proposals);
        case SetPromise::action_type: return SetPromise::Process(action, *this, *proposals);
        case DeclareFriend::action_type: return proposals->SetFriend(action, *this);
        case Delegation::action_type: return proposals->SetDelegation(action, *this);
        case Embassy::action_type: return proposals->SetEmbassy(action, *this);
        case MakeAlliance::action_type: return proposals->SetAllied();
        case OpenBorders::action_type: return proposals->SetOpenBorders(action, *this);
        case RenewAlliance::action_type: return proposals->Renew(action, *this);
        }
    }
    if (wars && action.type == SetWarState::type) SetWarState::Process(action, *this, *wars);
    else if (meetings && action.type == statement_result) meetings->ProcessResult(action);
    else if (process_action) process_action(action);
}

// Linux XP2 RVA 0x2aaa100
bool PlayerDiplomacy::HadFriendlyMeeting(Int other) const {
    return friendly_meeting.at(other);
}

// Linux XP2 RVA 0x2aaa120
void PlayerDiplomacy::SetHadFriendlyMeeting(Int other, bool value) {
    friendly_meeting.at(other) = value;
}

// Linux XP2 RVA 0x29181c0
void ProcessBase(const Statement& s, const Session* owner, Manager& game,
                 const std::function<void(Id, const Fields&)>& report) {
    if (s.response == initial && !game.players.at(s.to).ai && s.from == game.local_player) {
        game.CloseSession(s.session);
        return;
    }
    if (s.to == game.local_player) {
        Fields fields;
        WriteStatement(s, fields, owner);
        if (report) report(0xfc731e25, fields);
    }
}

// Linux XP2 RVA 0x2918630
void MeetingEffects::SendResultAction(const Statement& s, Manager& game) const {
    game.SendAction(Action::CreateResult(s));
}

// Linux XP2 RVA 0x2919c60
void MeetingEffects::ProcessMeeting(const Statement& s, const Session* owner, Manager& game) const {
    if (s.response == initial || s.from != game.local_player) {
        ProcessBase(s, owner, game, report);
        return;
    }
    if (s.response != positive) return;
    if (s.type == invite || s.type == neutral) {
        auto next = contact::FirstMeeting::Create(s.type == invite ? visit : exchange, s.to, s.from);
        contact::FirstMeeting::SetHospitalityCityLocation(next, MeetingStatement::GetHospitalityCityLocation(s));
        game.AddStatement(s.session, next);
    } else if (s.type == visit || s.type == exchange) {
        SendResultAction(s, game);
        game.CloseSession(s.session);
    } else if (s.type == hospitality) {
        SendResultAction(s, game);
        game.AddStatement(s.session, s.MakeResponse(positive, positive));
    }
}

// Linux XP2 RVA 0x2910d40
void MeetingEffects::ProcessResult(const Action& action) const {
    if (action.from == action.to) return;
    const auto source = CreateNoticeStatement(action.result);
    if (!source) return;
    if (IsMeeting(source->type)) ProcessMeetingResult(*source);
    else {
        source->ProcessResultAction();
        if (other_result) other_result(*source);
    }
}

// Linux XP2 RVA 0x2919e40
void MeetingEffects::ProcessMeetingResult(const Statement& s) const {
    if (s.response != positive) return;
    if (s.type == visit || s.type == hospitality) {
        const bool visiting = s.type == visit;
        const Int viewer = visiting ? s.from : s.to;
        players.at(viewer)->SetHadFriendlyMeeting(visiting ? s.to : s.from, true);
        visibility.ChangeRadiusVisibilityCount(viewer, map.GetPlotIndex(s.hospitality_city), 1, 0);
    } else if (s.type == exchange) {
        players.at(s.to)->SetHadFriendlyMeeting(s.from, true);
        players.at(s.from)->SetHadFriendlyMeeting(s.to, true);
        if (auto plot = capital(s.from)) visibility.ChangeRadiusVisibilityCount(s.to, *plot, 1, 0);
        if (auto plot = capital(s.to)) visibility.ChangeRadiusVisibilityCount(s.from, *plot, 1, 0);
    }
}

} // namespace c6::diplomacy

namespace c6::messages {
namespace {
using diplomacy::ActionFields;
using diplomacy::DealFields;
using diplomacy::Fields;
namespace wire = message_stream;

// Host map streams with serialization options zero. The two 16-bit type
// words are packed together below. The supported values have no modifiers.
template<class Collection>
void WriteFields(std::ostream& out, const Collection& fields) {
    wire::Write(out, Hash(fields.size()));
    for (const auto& [key, field] : fields) {
        wire::Write(out, key);
        std::visit([&](const auto& value) {
            using T = std::decay_t<decltype(value)>;
            if constexpr (std::is_same_v<T, Fields> || std::is_same_v<T, DealFields> ||
                          std::is_same_v<T, ActionFields>) {
                constexpr bool tree = std::is_same_v<T, ActionFields>;
                wire::Write(out, tree ? 10u : 22u);
                wire::Write(out, tree ? 0x05000000u : 0x41000000u);
                wire::Write(out, 0u);
                WriteFields(out, value);
            } else if constexpr (std::is_same_v<T, std::string>) {
                if (value.empty() || value.size() > 0xffffff)
                    throw std::length_error("invalid deal payload length");
                wire::Write(out, 5u);
                wire::Write(out, 0x21000000u | Hash(value.size()));
                wire::Write(out, 1u);
                out.write(value.data(), value.size());
                if (!out) throw std::runtime_error("short deal payload write");
            } else if constexpr (std::is_same_v<T, PlotCoord>) {
                wire::Write(out, 13u);
                wire::Write(out, 0x01000001u);
                wire::Write(out, 8u);
                wire::Write(out, value);
            } else {
                wire::Write(out, std::is_same_v<T, bool> ? 1u : std::is_signed_v<T> ? 2u : 3u);
                wire::Write(out, 0u);
                wire::Write(out, 0u);
                wire::Write(out, Hash(value));
            }
        }, field);
    }
}

template<class Collection>
void ReadFields(std::istream& in, Collection& fields) {
    fields.clear();
    Id count;
    wire::Read(in, count);
    if (count < 0) throw std::runtime_error("unsupported named diplomacy fields");
    for (Id i = 0; i < count; ++i) {
        Hash key, type, flags, width;
        wire::Read(in, key);
        wire::Read(in, type);
        wire::Read(in, flags);
        wire::Read(in, width);
        const auto put = [&](auto value) {
            if constexpr (std::is_same_v<Collection, Fields>) diplomacy::Set(fields, key, value);
            else if constexpr (std::is_same_v<Collection, DealFields>) {
                for (auto& [id, field] : fields) {
                    if (id == key) { field = value; return; }
                }
                fields.emplace_back(key, value);
            } else fields[key] = value;
        };
        if (!flags && !width && type >= 1 && type <= 3) {
            Hash bits;
            wire::Read(in, bits);
            if (type == 1) put(bool(bits & 0xff));
            else if (type == 2) put(Id(bits));
            else put(bits);
            continue;
        }
        if constexpr (std::is_same_v<Collection, Fields>) {
            if (type == 10 && flags == 0x05000000 && width == 0) {
                ActionFields action;
                ReadFields(in, action);
                put(std::move(action));
                continue;
            }
            if (type == 13 && flags == 0x01000001 && width == 8) {
                PlotCoord plot;
                wire::Read(in, plot);
                put(plot);
                continue;
            }
            if (type == 22 && flags == 0x41000000 && width == 0) {
                DealFields deal;
                ReadFields(in, deal);
                put(deal);
                continue;
            }
        } else if constexpr (std::is_same_v<Collection, DealFields>) {
            if (type == 5 && (flags & 0xff000000) == 0x21000000 && width == 1) {
                std::string bytes(flags & 0xffffff, '\0');
                if (bytes.empty() || !in.read(bytes.data(), bytes.size()))
                    throw std::runtime_error("short deal bytes");
                put(bytes);
                continue;
            }
        } else if (type == 22 && flags == 0x41000000 && width == 0) {
            Fields nested;
            ReadFields(in, nested);
            put(nested);
            continue;
        }
        throw std::runtime_error("unsupported diplomacy variant");
    }
}
} // namespace

// Linux XP2 RVA 0x2d22d70
DiplomacyStatement::DiplomacyStatement() = default;

// Linux XP2 RVA 0x2d22dc0
DiplomacyStatement::DiplomacyStatement(Id a, Id b, const Fields& input) { Init(a, b, input); }

// Linux XP2 RVA 0x2d22e40
void DiplomacyStatement::Init(Id a, Id b, const Fields& input) {
    from = a;
    to = b;
    fields = input;
}

// Linux XP2 RVA 0x2d22e60
DiplomacyStatement::DiplomacyStatement(const diplomacy::Statement& s) { Init(s); }

// Linux XP2 RVA 0x2d22ed0
void DiplomacyStatement::Init(const diplomacy::Statement& s) {
    from = s.from;
    to = s.to;
    diplomacy::WriteStatement(s, fields);
}

// Linux XP2 RVA 0x2d22f10
void DiplomacyStatement::Execute(diplomacy::Manager& game) const {
    game.ProcessStatement(from, to, fields);
    game.ProcessPending();
}

// Linux XP2 RVA 0x2d22f30
void DiplomacyStatement::PutInBufferBody(std::ostream& out) const {
    wire::Write(out, from);
    wire::Write(out, to);
    WriteFields(out, fields);
}

// Linux XP2 RVA 0x2d22f70
void DiplomacyStatement::SetFromBufferBody(std::istream& in) {
    wire::Read(in, from);
    wire::Read(in, to);
    ReadFields(in, fields);
}

// Linux XP2 RVA 0x2d23020
std::string_view DiplomacyStatement::GetInstanceName() { return "DiplomacyStatement"; }

// Linux XP2 RVA 0x2d23050
std::unique_ptr<DiplomacyStatement> DiplomacyStatement::CreateMessage() {
    return std::make_unique<DiplomacyStatement>();
}

// Linux XP2 RVA 0x2d230c0
bool DiplomacyStatement::GetUnreadiesTurn() const { return false; }

// Linux XP2 RVA 0x2d22200
DiplomacyAction::DiplomacyAction() = default;

// Linux XP2 RVA 0x2d22250
DiplomacyAction::DiplomacyAction(Id a, Id b, const ActionFields& input) { Init(a, b, input); }

// Linux XP2 RVA 0x2d222d0
void DiplomacyAction::Init(Id a, Id b, const ActionFields& input) {
    from = a;
    to = b;
    fields = input;
}

// Linux XP2 RVA 0x2d222f0
DiplomacyAction::DiplomacyAction(const diplomacy::Action& action) { Init(action); }

// Linux XP2 RVA 0x2d22360
void DiplomacyAction::Init(const diplomacy::Action& action) {
    from = action.from;
    to = action.to;
    diplomacy::WriteAction(action, fields);
}

// Linux XP2 RVA 0x2d223a0
void DiplomacyAction::Execute(diplomacy::Manager& game, Processor& processor, TurnEffects& effects) const {
    game.ProcessAction(from, to, fields);
    processor.GameUpdate(effects);
}

// Linux XP2 RVA 0x2d223c0
void DiplomacyAction::PutInBufferBody(std::ostream& out) const {
    wire::Write(out, from);
    wire::Write(out, to);
    WriteFields(out, fields);
}

// Linux XP2 RVA 0x2d22400
void DiplomacyAction::SetFromBufferBody(std::istream& in) {
    wire::Read(in, from);
    wire::Read(in, to);
    ReadFields(in, fields);
}

// Linux XP2 RVA 0x2d224b0
std::string_view DiplomacyAction::GetInstanceName() { return "DiplomacyAction"; }

// Linux XP2 RVA 0x2d224e0
std::unique_ptr<DiplomacyAction> DiplomacyAction::CreateMessage() {
    return std::make_unique<DiplomacyAction>();
}

// Linux XP2 RVA 0x2d22550
bool DiplomacyAction::GetUnreadiesTurn() const { return true; }

// Linux XP2 RVA 0x2d22850
DiplomacySession::DiplomacySession() = default;

// Linux XP2 RVA 0x2d228d0
DiplomacySession::DiplomacySession(Hash session) { Init(session, 0x3dc84696, -1); }

// Linux XP2 RVA 0x2d22950
void DiplomacySession::Init(Hash session, Hash operation, Id player) {
    id = session;
    command = operation;
    actor = player;
}

// Linux XP2 RVA 0x2d22960
DiplomacySession::DiplomacySession(Hash session, Hash operation, Id player) {
    Init(session, operation, player);
}

// Linux XP2 RVA 0x2d229f0
DiplomacySession::DiplomacySession(Hash operation, const diplomacy::Statement& source) {
    Init(operation, source);
}

// Linux XP2 RVA 0x2d22a80
void DiplomacySession::Init(Hash operation, const diplomacy::Statement& source) {
    id = source.session;
    command = operation;
    actor = source.from;
    diplomacy::WriteStatement(source, statement);
}

// Linux XP2 RVA 0x2d22ac0
void DiplomacySession::Execute(diplomacy::Manager& game, Processor& processor, TurnEffects& effects) const {
    const auto members = game.GetSessionMemberType(id);
    if (command == diplomacy::restore_command) {
        auto decoded = diplomacy::CreateNoticeStatement(statement, game.war_types);
        if (!decoded) return;
        game.DismissMatching(*decoded);
        if (decoded->to == game.local_player) {
            game.RestoreSession(*decoded);
            game.Process();
        }
        return;
    }
    game.ProcessSession(id, command, actor, parameters);
    if (members != 2 && command == diplomacy::close_command && !processor.GetActiveHumanPlayerCount())
        processor.GameUpdate(effects);
}

// Linux XP2 RVA 0x2d22b90
void DiplomacySession::PutInBufferBody(std::ostream& out) const {
    wire::Write(out, id);
    wire::Write(out, command);
    wire::Write(out, actor);
    WriteFields(out, parameters);
    WriteFields(out, statement);
}

// Linux XP2 RVA 0x2d22be0
void DiplomacySession::SetFromBufferBody(std::istream& in) {
    wire::Read(in, id);
    wire::Read(in, command);
    wire::Read(in, actor);
    ReadFields(in, parameters);
    ReadFields(in, statement);
}

// Linux XP2 RVA 0x2d22c80
std::string_view DiplomacySession::GetInstanceName() { return "DiplomacySession"; }

// Linux XP2 RVA 0x2d22cf0
std::unique_ptr<DiplomacySession> DiplomacySession::CreateMessage() {
    return std::make_unique<DiplomacySession>();
}

// Linux XP2 RVA 0x2d22d60
bool DiplomacySession::GetUnreadiesTurn() const { return false; }

void BindDiplomacy(Manager& queue, diplomacy::Manager& game, Processor& processor,
                   TurnEffects& effects, bool loopback) {
    effects.diplomacy = &game;
    queue.BindMessage<DiplomacyStatement>(DiplomacyStatement::type, Codec{},
        [&](const auto& message) { message.Execute(game); });
    queue.BindMessage<DiplomacyAction>(DiplomacyAction::type, Codec{},
        [&](const auto& message) { message.Execute(game, processor, effects); });
    queue.BindMessage<DiplomacySession>(DiplomacySession::type, Codec{},
        [&](const auto& message) { message.Execute(game, processor, effects); });
    if (!loopback) return;
    auto broadcast = [&](const auto& message) {
        processor.HandleSendTurnUnready(message.GetUnreadiesTurn(), effects, [&](PlayerTurnUnready unready) {
            queue.QueueMessage(processor.local_player, Encode(unready));
        });
        queue.QueueMessage(processor.local_player, Encode(message));
    };
    game.broadcast_statement = [broadcast](const auto& s) { broadcast(DiplomacyStatement{s}); };
    game.broadcast_action = [broadcast](const auto& a, Hash) { broadcast(DiplomacyAction{a}); };
    game.broadcast_command = [broadcast](Hash id, Hash command, Id actor) {
        broadcast(DiplomacySession{id, command, actor});
    };
}

} // namespace c6::messages

#if 0 // XP2 scaffold
// GameCore::Diplomacy::Action::RenewAlliance
// XP2 pending 0x290e8e0
GameCore::Diplomacy::Action::RenewAlliance::~RenewAlliance() {
    throw "TODO: reconstruct 0x290e8e0";
}
// XP2 pending 0x290e470
void GameCore::Diplomacy::Action::RenewAlliance::ToVariants(Data::TypedVariantMap & kMap) const {
    throw "TODO: reconstruct 0x290e470";
}
// XP2 pending 0x290e4a0
void GameCore::Diplomacy::Action::RenewAlliance::FromVariants(const Data::TypedVariantMap & kMap) {
    throw "TODO: reconstruct 0x290e4a0";
}
// XP2 pending 0x290e770
GameCore::Diplomacy::Action::Instance * GameCore::Diplomacy::Action::RenewAlliance::Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID) {
    throw "TODO: reconstruct 0x290e770";
}
// XP2 pending 0x290e450
GameCore::Diplomacy::Action::RenewAlliance::RenewAlliance(GameCore::Diplomacy::Action::Types::Type eType) {
    throw "TODO: reconstruct 0x290e450";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Diplomacy::Action::SetAllied
// XP2 pending 0x290eae0
GameCore::Diplomacy::Action::SetAllied::~SetAllied() {
    throw "TODO: reconstruct 0x290eae0";
}
// XP2 pending 0x290e920
void GameCore::Diplomacy::Action::SetAllied::ToVariants(Data::TypedVariantMap & kMap) const {
    throw "TODO: reconstruct 0x290e920";
}
// XP2 pending 0x290e950
void GameCore::Diplomacy::Action::SetAllied::FromVariants(const Data::TypedVariantMap & kMap) {
    throw "TODO: reconstruct 0x290e950";
}
// XP2 pending 0x290e9b0
GameCore::Diplomacy::Action::Instance * GameCore::Diplomacy::Action::SetAllied::Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID) {
    throw "TODO: reconstruct 0x290e9b0";
}
// XP2 pending 0x290e900
GameCore::Diplomacy::Action::SetAllied::SetAllied(GameCore::Diplomacy::Action::Types::Type eType) {
    throw "TODO: reconstruct 0x290e900";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Diplomacy::Action::SetDelegation
// XP2 pending 0x290efd0
GameCore::Diplomacy::Action::SetDelegation::~SetDelegation() {
    throw "TODO: reconstruct 0x290efd0";
}
// XP2 pending 0x290eea0
GameCore::Diplomacy::Action::Instance * GameCore::Diplomacy::Action::SetDelegation::Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID) {
    throw "TODO: reconstruct 0x290eea0";
}
// XP2 pending 0x290eb00
GameCore::Diplomacy::Action::SetDelegation::SetDelegation(GameCore::Diplomacy::Action::Types::Type eType) {
    throw "TODO: reconstruct 0x290eb00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Diplomacy::Action::SetDenounced
// XP2 pending 0x290f390
c6::diplomacy::SetDenounced::~SetDenounced() {
    throw "TODO: reconstruct 0x290f390";
}
// XP2 pending 0x290f010
void c6::diplomacy::SetDenounced::ToVariants(Data::TypedVariantMap & kMap) const {
    throw "TODO: reconstruct 0x290f010";
}
// XP2 pending 0x290f040
void c6::diplomacy::SetDenounced::FromVariants(const Data::TypedVariantMap & kMap) {
    throw "TODO: reconstruct 0x290f040";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Diplomacy::Action::SetEmbassy
// XP2 pending 0x290f7e0
GameCore::Diplomacy::Action::SetEmbassy::~SetEmbassy() {
    throw "TODO: reconstruct 0x290f7e0";
}
// XP2 pending 0x290f3d0
void GameCore::Diplomacy::Action::SetEmbassy::ToVariants(Data::TypedVariantMap & kMap) const {
    throw "TODO: reconstruct 0x290f3d0";
}
// XP2 pending 0x290f400
void GameCore::Diplomacy::Action::SetEmbassy::FromVariants(const Data::TypedVariantMap & kMap) {
    throw "TODO: reconstruct 0x290f400";
}
// XP2 pending 0x290f6b0
GameCore::Diplomacy::Action::Instance * GameCore::Diplomacy::Action::SetEmbassy::Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID) {
    throw "TODO: reconstruct 0x290f6b0";
}
// XP2 pending 0x290f3b0
GameCore::Diplomacy::Action::SetEmbassy::SetEmbassy(GameCore::Diplomacy::Action::Types::Type eType) {
    throw "TODO: reconstruct 0x290f3b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Diplomacy::Action::SetFriend
// XP2 pending 0x290fc90
GameCore::Diplomacy::Action::SetFriend::~SetFriend() {
    throw "TODO: reconstruct 0x290fc90";
}
// XP2 pending 0x290fb30
GameCore::Diplomacy::Action::Instance * GameCore::Diplomacy::Action::SetFriend::Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID) {
    throw "TODO: reconstruct 0x290fb30";
}
// XP2 pending 0x290f800
GameCore::Diplomacy::Action::SetFriend::SetFriend(GameCore::Diplomacy::Action::Types::Type eType) {
    throw "TODO: reconstruct 0x290f800";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Diplomacy::Action::SetOpenBorders
// XP2 pending 0x2910130
GameCore::Diplomacy::Action::SetOpenBorders::~SetOpenBorders() {
    throw "TODO: reconstruct 0x2910130";
}
// XP2 pending 0x290fcd0
void GameCore::Diplomacy::Action::SetOpenBorders::ToVariants(Data::TypedVariantMap & kMap) const {
    throw "TODO: reconstruct 0x290fcd0";
}
// XP2 pending 0x290fd00
void GameCore::Diplomacy::Action::SetOpenBorders::FromVariants(const Data::TypedVariantMap & kMap) {
    throw "TODO: reconstruct 0x290fd00";
}
// XP2 pending 0x2910000
GameCore::Diplomacy::Action::Instance * GameCore::Diplomacy::Action::SetOpenBorders::Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID) {
    throw "TODO: reconstruct 0x2910000";
}
// XP2 pending 0x290fcb0
GameCore::Diplomacy::Action::SetOpenBorders::SetOpenBorders(GameCore::Diplomacy::Action::Types::Type eType) {
    throw "TODO: reconstruct 0x290fcb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Diplomacy::Action::SetPromise
// XP2 pending 0x2910580
c6::diplomacy::SetPromise::~SetPromise() {
    throw "TODO: reconstruct 0x2910580";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Diplomacy::Action::StatementResult
// XP2 pending 0x29110c0
GameCore::Diplomacy::Action::StatementResult::~StatementResult() {
    throw "TODO: reconstruct 0x29110c0";
}
// XP2 pending 0x29110f0
GameCore::Diplomacy::Action::StatementResult::~StatementResult() {
    throw "TODO: reconstruct 0x29110f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Diplomacy::Statement::DeclareFriend
// XP2 pending 0x2918e60
c6::diplomacy::DeclareFriend::~DeclareFriend() {
    throw "TODO: reconstruct 0x2918e60";
}
// XP2 pending 0x2918ca0
bool c6::diplomacy::DeclareFriend::GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const {
    throw "TODO: reconstruct 0x2918ca0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Diplomacy::Statement::Defeat
// XP2 pending 0x29194c0
c6::diplomacy::Defeat::~Defeat() {
    throw "TODO: reconstruct 0x29194c0";
}
// XP2 pending 0x2919330
bool c6::diplomacy::Defeat::GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const {
    throw "TODO: reconstruct 0x2919330";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Diplomacy::Statement::Delegation
// XP2 pending 0x2919700
c6::diplomacy::Delegation::~Delegation() {
    throw "TODO: reconstruct 0x2919700";
}
// XP2 pending 0x2919570
bool c6::diplomacy::Delegation::GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const {
    throw "TODO: reconstruct 0x2919570";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Diplomacy::Statement::Denounce
// XP2 pending 0x29199c0
c6::diplomacy::Denounce::~Denounce() {
    throw "TODO: reconstruct 0x29199c0";
}
// XP2 pending 0x2919820
bool c6::diplomacy::Denounce::GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const {
    throw "TODO: reconstruct 0x2919820";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Diplomacy::Statement::Embassy
// XP2 pending 0x2919c00
c6::diplomacy::Embassy::~Embassy() {
    throw "TODO: reconstruct 0x2919c00";
}
// XP2 pending 0x2919a70
bool c6::diplomacy::Embassy::GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const {
    throw "TODO: reconstruct 0x2919a70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Diplomacy::Statement::FirstMeeting
// XP2 pending 0x291a3a0
c6::diplomacy::MeetingStatement::~MeetingStatement() {
    throw "TODO: reconstruct 0x291a3a0";
}
// XP2 pending 0x291a180
bool c6::diplomacy::MeetingStatement::GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const {
    throw "TODO: reconstruct 0x291a180";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Diplomacy::Statement::Greeting
// XP2 pending 0x291a6d0
c6::diplomacy::Greeting::~Greeting() {
    throw "TODO: reconstruct 0x291a6d0";
}
// XP2 pending 0x291a5c0
bool c6::diplomacy::Greeting::GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const {
    throw "TODO: reconstruct 0x291a5c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Diplomacy::Statement::MakeAlliance
// XP2 pending 0x291a910
c6::diplomacy::MakeAlliance::~MakeAlliance() {
    throw "TODO: reconstruct 0x291a910";
}
// XP2 pending 0x291a780
bool c6::diplomacy::MakeAlliance::GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const {
    throw "TODO: reconstruct 0x291a780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Diplomacy::Statement::OpenBorders
// XP2 pending 0x291b8e0
c6::diplomacy::OpenBorders::~OpenBorders() {
    throw "TODO: reconstruct 0x291b8e0";
}
// XP2 pending 0x291b750
bool c6::diplomacy::OpenBorders::GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const {
    throw "TODO: reconstruct 0x291b750";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Diplomacy::Statement::RenewAlliance
// XP2 pending 0x291c020
c6::diplomacy::RenewAlliance::~RenewAlliance() {
    throw "TODO: reconstruct 0x291c020";
}
// XP2 pending 0x291be90
bool c6::diplomacy::RenewAlliance::GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const {
    throw "TODO: reconstruct 0x291be90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Diplomacy::Statement::Response
// XP2 pending 0x291c1e0
c6::diplomacy::GenericResponse::~GenericResponse() {
    throw "TODO: reconstruct 0x291c1e0";
}
// XP2 pending 0x291c0a0
bool c6::diplomacy::GenericResponse::GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const {
    throw "TODO: reconstruct 0x291c0a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Diplomacy::Statement::Warning
// XP2 pending 0x291cb10
c6::diplomacy::Warning::~Warning() {
    throw "TODO: reconstruct 0x291cb10";
}
// XP2 pending 0x291c7d0
bool c6::diplomacy::Warning::GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const {
    throw "TODO: reconstruct 0x291c7d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::DiplomacyAction
// XP2 pending 0x29155b0
c6::messages::DiplomacyAction::~DiplomacyAction() {
    throw "TODO: reconstruct 0x29155b0";
}
// XP2 pending 0x2d224c0
c6::messages::DiplomacyAction::~DiplomacyAction() {
    throw "TODO: reconstruct 0x2d224c0";
}
// XP2 pending 0x2d22440
void c6::messages::DiplomacyAction::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    throw "TODO: reconstruct 0x2d22440";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::DiplomacySession
// XP2 pending 0x2917d60
c6::messages::DiplomacySession::~DiplomacySession() {
    throw "TODO: reconstruct 0x2917d60";
}
// XP2 pending 0x2d22cd0
c6::messages::DiplomacySession::~DiplomacySession() {
    throw "TODO: reconstruct 0x2d22cd0";
}
// XP2 pending 0x2d22c30
void c6::messages::DiplomacySession::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    throw "TODO: reconstruct 0x2d22c30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::DiplomacyStatement
// XP2 pending 0x2917d30
c6::messages::DiplomacyStatement::~DiplomacyStatement() {
    throw "TODO: reconstruct 0x2917d30";
}
// XP2 pending 0x2d23030
c6::messages::DiplomacyStatement::~DiplomacyStatement() {
    throw "TODO: reconstruct 0x2d23030";
}
// XP2 pending 0x2d22fb0
void c6::messages::DiplomacyStatement::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    throw "TODO: reconstruct 0x2d22fb0";
}
#endif // XP2 scaffold
