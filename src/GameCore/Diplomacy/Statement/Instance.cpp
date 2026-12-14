#include "GameCore/Diplomacy/Statement/Instance.hpp"

#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/District/Pillage.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"

#include <algorithm>
#include <stdexcept>
#include <type_traits>

namespace Simulation::Diplomacy {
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

using Reader = void (*)(GameCore::Diplomacy::Statement::Instance&, const Fields&, std::span<const Id>);

Reader ProposalReader(Id type) {
    switch (type) {
    case GameCore::Diplomacy::Action::SetFriend::statement_type: return GameCore::Diplomacy::Action::SetFriend::FromVariants;
    case GameCore::Diplomacy::Action::SetDelegation::statement_type: return GameCore::Diplomacy::Action::SetDelegation::FromVariants;
    case GameCore::Diplomacy::Action::SetEmbassy::statement_type: return GameCore::Diplomacy::Action::SetEmbassy::FromVariants;
    case GameCore::Diplomacy::Action::SetAllied::statement_type: return GameCore::Diplomacy::Action::SetAllied::FromVariants;
    case GameCore::Diplomacy::Statement::MakePeace::statement_type: return GameCore::Diplomacy::Statement::MakePeace::FromVariants;
    case GameCore::Diplomacy::Action::SetOpenBorders::statement_type: return GameCore::Diplomacy::Action::SetOpenBorders::FromVariants;
    case GameCore::Diplomacy::Action::RenewAlliance::statement_type: return GameCore::Diplomacy::Action::RenewAlliance::FromVariants;
    default: return nullptr;
    }
}

void WriteStatement(const GameCore::Diplomacy::Statement::Instance& s, Fields& fields, const GameCore::Diplomacy::Session::Instance* session = nullptr) {
    if (s.meeting_instance || IsMeeting(s.type)) s.MeetingToVariants(fields, session);
    else if (DealMessages::IsDeal(s.type)) s.DealToVariants(fields, session);
    else if (IsProposal(s.type)) GameCore::Diplomacy::Statement::ProposeAction::ToVariants(s, fields, session);
    else if (s.type == GameCore::Diplomacy::Statement::Greeting::statement_type) GameCore::Diplomacy::Statement::Greeting::ToVariants(s, fields, session);
    else s.ToVariants(fields, session);
}

void ReadStatement(GameCore::Diplomacy::Statement::Instance& s, const Fields& fields, std::span<const Id> wars) {
    if (s.meeting_instance || IsMeeting(s.type)) s.MeetingFromVariants(fields);
    else if (DealMessages::IsDeal(s.type)) s.DealFromVariants(fields);
    else if (auto read = ProposalReader(s.type)) read(s, fields, wars);
    else if (s.type == GameCore::Diplomacy::Statement::Greeting::statement_type) GameCore::Diplomacy::Statement::Greeting::FromVariants(s, fields);
    else s.FromVariants(fields);
}

} // namespace

bool IsMeeting(Id type) {
    return type == hospitality || type == neutral || type == exchange || type == invite || type == visit;
}

bool IsProposal(Id type) { return ProposalReader(type) != nullptr; }

// Linux XP2 RVA 0x2d2bed0
std::optional<GameCore::Diplomacy::Statement::Instance> CreateNoticeStatement(const Fields& fields, std::span<const Id> wars) {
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
void ActivateStatement(const Fields& fields, Messages::Manager& queue, Int local,
                       std::span<const Id> wars) {
    if (const auto source = CreateNoticeStatement(fields, wars)) {
        GameCore::Messages::DiplomacySession restore{restore_command, *source};
        queue.QueueMessage(local, Simulation::Messages::Encode(restore));
    }
}

// Linux XP2 RVA 0x2d2bfd0
void ActivateNotice(Notice& notice, const Fields& fields, const GameCore::Diplomacy::Manager& game,
                    Messages::Manager& queue, bool paused) {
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

}

namespace GameCore::Diplomacy {

// Linux XP2 RVA 0x2913fc0
Simulation::Diplomacy::Int Manager::GetSessionMemberType(Simulation::Diplomacy::Id id) const {
    const Simulation::Diplomacy::Int first = Simulation::Diplomacy::GetPlayer1FromID(id), second = Simulation::Diplomacy::GetPlayer2FromID(id);
    if (!players.contains(first) || !players.contains(second)) return -1;
    return !IsAI(first) + !IsAI(second);
}

} // namespace GameCore::Diplomacy

namespace GameCore::Diplomacy::Session {

// Linux XP2 RVA 0x2917860
const GameCore::Diplomacy::Statement::Instance* Instance::GetResponseStatement(Simulation::Diplomacy::Int player) const {
    for (auto it = history.rbegin(); it != history.rend(); ++it)
        if (it->to == player) return &*it;
    return nullptr;
}

// Linux XP2 RVA 0x2916f00
Simulation::Diplomacy::Id Instance::GetStatementCount(Simulation::Diplomacy::Int player, Simulation::Diplomacy::Int direction) const {
    if (direction == Simulation::Diplomacy::either) return history.size();
    return std::ranges::count(history, player, direction == Simulation::Diplomacy::outgoing ? &GameCore::Diplomacy::Statement::Instance::from : &GameCore::Diplomacy::Statement::Instance::to);
}

} // namespace GameCore::Diplomacy::Session

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x2915180
Simulation::Diplomacy::Id Instance::GetResponseType() const { return response; }

// Linux XP2 RVA 0x2915190
void Instance::SetResponseType(Simulation::Diplomacy::Id value) { response = value; }

// Linux XP2 RVA 0x291b2a0
void Instance::SetSubType(Simulation::Diplomacy::Id value) { subtype = value; }

// Linux XP2 RVA 0x2915470
void Instance::SetFromPlayer(Simulation::Diplomacy::Int player) { from = player; }

// Linux XP2 RVA 0x2915480
void Instance::SetToPlayer(Simulation::Diplomacy::Int player) { to = player; }

// Linux XP2 RVA 0x29156c0
Simulation::Diplomacy::Int Instance::GetInitiator() const { return initiator; }

// Linux XP2 RVA 0x2917d10
void Instance::SetInitiator(Simulation::Diplomacy::Int player) { initiator = player; }

// Linux XP2 RVA 0x2918130
Simulation::Diplomacy::Int Instance::GetOtherPlayer(Simulation::Diplomacy::Int player) const { return player == from ? to : from; }

// Linux XP2 RVA 0x2918160
Simulation::Diplomacy::Id Instance::GetInitiatorType(const GameCore::Diplomacy::Manager& game) const {
    if (!game.players.contains(GetInitiator())) return UINT32_MAX;
    return game.IsAI(GetInitiator()) ? 0x58446a70 : 0xadc9e8ba;
}

// Linux XP2 RVA 0x291ac50
void Instance::DealToVariants(Simulation::Diplomacy::Fields& fields, const GameCore::Diplomacy::Session::Instance* owner) const {
    ToVariants(fields, owner);
    Simulation::Diplomacy::Set(fields, 0x26f0905f, terms);
    Simulation::Diplomacy::Set(fields, 0x3c255a0b, deal_action);
    Simulation::Diplomacy::Set(fields, 0xfe1e2e5d, responding_to);
}

// Linux XP2 RVA 0x291ad10
void Instance::DealFromVariants(const Simulation::Diplomacy::Fields& fields) {
    FromVariants(fields);
    Simulation::Diplomacy::Load(fields, 0x26f0905f, terms);
    Simulation::Diplomacy::Load(fields, 0x3c255a0b, deal_action);
    Simulation::Diplomacy::Load(fields, 0xfe1e2e5d, responding_to);
}

// Linux XP2 RVA 0x2918290
void Instance::ToVariants(Simulation::Diplomacy::Fields& fields, const GameCore::Diplomacy::Session::Instance* owner) const {
    Simulation::Diplomacy::Set(fields, Simulation::Diplomacy::statement_type, type);
    Simulation::Diplomacy::Set(fields, 0x1226a98f, subtype);
    Simulation::Diplomacy::Set(fields, 0x381588cb, initiator);
    Simulation::Diplomacy::Set(fields, Simulation::Diplomacy::from_player, from);
    Simulation::Diplomacy::Set(fields, Simulation::Diplomacy::to_player, to);
    Simulation::Diplomacy::Set(fields, 0x7f30e862, session);
    Simulation::Diplomacy::Set(fields, 0xb387e941, from_mood);
    Simulation::Diplomacy::Set(fields, 0x47ed08aa, to_mood);
    Simulation::Diplomacy::Set(fields, 0x9bba1fc1, response);
    Simulation::Diplomacy::Set(fields, 0xec12c74a, Simulation::Diplomacy::Id(ai_state));
    Simulation::Diplomacy::Set(fields, 0xaa26a82a, reason);
    if (owner) {
        const auto* previous = owner->GetResponseStatement(to);
        Simulation::Diplomacy::Set(fields, 0x27035944, !previous || previous->type != type);
        Simulation::Diplomacy::Set(fields, 0x9ec5f4e8, owner->GetStatementCount(to, Simulation::Diplomacy::either));
    }
}

// Linux XP2 RVA 0x2918420
void Instance::FromVariants(const Simulation::Diplomacy::Fields& fields) {
    Simulation::Diplomacy::Load(fields, Simulation::Diplomacy::statement_type, type);
    Simulation::Diplomacy::Load(fields, 0x1226a98f, subtype);
    Simulation::Diplomacy::Load(fields, 0x381588cb, initiator);
    Simulation::Diplomacy::Load(fields, Simulation::Diplomacy::from_player, from);
    Simulation::Diplomacy::Load(fields, Simulation::Diplomacy::to_player, to);
    Simulation::Diplomacy::Load(fields, 0x7f30e862, session);
    Simulation::Diplomacy::Load(fields, 0xb387e941, from_mood);
    Simulation::Diplomacy::Load(fields, 0x47ed08aa, to_mood);
    Simulation::Diplomacy::Load(fields, 0x9bba1fc1, response);
    Simulation::Diplomacy::Load(fields, 0xec12c74a, ai_state);
    Simulation::Diplomacy::Load(fields, 0xaa26a82a, reason);
}

// Linux XP2 RVA 0x291a0a0
void Instance::MeetingToVariants(Simulation::Diplomacy::Fields& fields, const GameCore::Diplomacy::Session::Instance* owner) const {
    ToVariants(fields, owner);
    Simulation::Diplomacy::Set(fields, 0xa005ae08, hospitality_city);
}

// Linux XP2 RVA 0x291a0e0
void Instance::MeetingFromVariants(const Simulation::Diplomacy::Fields& fields) {
    FromVariants(fields);
    Simulation::Diplomacy::Load(fields, 0xa005ae08, hospitality_city);
}

} // namespace GameCore::Diplomacy::Statement

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x290e1f0
void Instance::ToVariants(Simulation::Diplomacy::ActionFields& fields) const {
    fields[Simulation::Diplomacy::action_type] = type;
    fields[0x4d66d1e2] = subtype;
    fields[Simulation::Diplomacy::from_player] = from;
    fields[Simulation::Diplomacy::to_player] = to;
    fields[0x068cc46e] = flags;
    fields[0xec12c74a] = Simulation::Diplomacy::Id(ai_state);
    fields[0xaa26a82a] = reason;
}

// Linux XP2 RVA 0x290e2a0
void Instance::FromVariants(const Simulation::Diplomacy::ActionFields& fields) {
    Simulation::Diplomacy::Load(fields, Simulation::Diplomacy::action_type, type);
    Simulation::Diplomacy::Load(fields, 0x4d66d1e2, subtype);
    Simulation::Diplomacy::Load(fields, Simulation::Diplomacy::from_player, from);
    Simulation::Diplomacy::Load(fields, Simulation::Diplomacy::to_player, to);
    Simulation::Diplomacy::Load(fields, 0x068cc46e, flags);
    Simulation::Diplomacy::Load(fields, 0xec12c74a, ai_state);
    Simulation::Diplomacy::Load(fields, 0xaa26a82a, reason);
}

// Linux XP2 RVA 0x2910c60
void Instance::ResultToVariants(Simulation::Diplomacy::ActionFields& fields) const {
    ToVariants(fields);
    fields[0x99a197ee] = result;
}

// Linux XP2 RVA 0x2910cf0
void Instance::ResultFromVariants(const Simulation::Diplomacy::ActionFields& fields) {
    FromVariants(fields);
    Simulation::Diplomacy::Load(fields, 0x99a197ee, result);
}

// Linux XP2 RVA 0x2910e80
Instance Instance::CreateResult(const GameCore::Diplomacy::Statement::Instance& source) {
    Instance action{source.from, source.to, Simulation::Diplomacy::statement_result};
    Simulation::Diplomacy::WriteStatement(source, action.result);
    return action;
}

// Linux XP2 RVA 0x290fba0
Instance SetFriend::CreateAction(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, bool enabled, bool ignored) {
    GameCore::Diplomacy::Action::Instance action{from, to, action_type};
    action.enabled = enabled;
    action.alternate = ignored;
    return action;
}

// Linux XP2 RVA 0x2918c10
SetFriend::SetFriend(Simulation::Diplomacy::Id id) : GameCore::Diplomacy::Statement::ProposeAction(id) {}

// Linux XP2 RVA 0x2918c30
SetFriend::SetFriend(Simulation::Diplomacy::Id id, Simulation::Diplomacy::Int sender, Simulation::Diplomacy::Int recipient) : GameCore::Diplomacy::Statement::ProposeAction(id, sender, recipient) {
    proposed_action = CreateAction(GetInitiator(), GetOtherPlayer(GetInitiator()), true, false);
}

// Linux XP2 RVA 0x2918cc0
void SetFriend::FromVariants(GameCore::Diplomacy::Statement::Instance& s, const Simulation::Diplomacy::Fields& fields, std::span<const Simulation::Diplomacy::Id> wars) {
    GameCore::Diplomacy::Statement::ProposeAction::FromVariants(s, fields, wars);
    if (!s.proposed_action)
        s.proposed_action = CreateAction(s.initiator, s.GetOtherPlayer(s.initiator),
                                         s.response != 0x164480cd, s.response == 0x8fb405fd);
}

// Linux XP2 RVA 0x2918d40
GameCore::Diplomacy::Statement::Instance SetFriend::Create(Simulation::Diplomacy::Id id) { return SetFriend{id}; }

// Linux XP2 RVA 0x2918db0
GameCore::Diplomacy::Statement::Instance SetFriend::Create(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to) { return SetFriend{statement_type, from, to}; }

// Linux XP2 RVA 0x2918e40
void SetFriend::Register(Simulation::Diplomacy::StatementRegistry& registry) {
    Simulation::Diplomacy::RegisterStatement(registry, statement_type, &Create);
}

// Linux XP2 RVA 0x290ef10
Instance SetDelegation::CreateAction(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, bool enabled) {
    GameCore::Diplomacy::Action::Instance action{from, to, action_type};
    action.enabled = enabled;
    return action;
}

// Linux XP2 RVA 0x29194e0
SetDelegation::SetDelegation(Simulation::Diplomacy::Id id) : GameCore::Diplomacy::Statement::ProposeAction(id) {}

// Linux XP2 RVA 0x2919500
SetDelegation::SetDelegation(Simulation::Diplomacy::Id id, Simulation::Diplomacy::Int sender, Simulation::Diplomacy::Int recipient) : GameCore::Diplomacy::Statement::ProposeAction(id, sender, recipient) {
    proposed_action = CreateAction(GetInitiator(), GetOtherPlayer(GetInitiator()), true);
}

// Linux XP2 RVA 0x2919590
void SetDelegation::FromVariants(GameCore::Diplomacy::Statement::Instance& s, const Simulation::Diplomacy::Fields& fields, std::span<const Simulation::Diplomacy::Id> wars) {
    GameCore::Diplomacy::Statement::ProposeAction::FromVariants(s, fields, wars);
    if (!s.proposed_action)
        s.proposed_action = CreateAction(s.initiator, s.GetOtherPlayer(s.initiator), true);
}

// Linux XP2 RVA 0x29195e0
GameCore::Diplomacy::Statement::Instance SetDelegation::Create(Simulation::Diplomacy::Id id) { return SetDelegation{id}; }

// Linux XP2 RVA 0x2919650
GameCore::Diplomacy::Statement::Instance SetDelegation::Create(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to) { return SetDelegation{statement_type, from, to}; }

// Linux XP2 RVA 0x29196e0
void SetDelegation::Register(Simulation::Diplomacy::StatementRegistry& registry) {
    Simulation::Diplomacy::RegisterStatement(registry, statement_type, &Create);
}

// Linux XP2 RVA 0x290f720
Instance SetEmbassy::CreateAction(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, bool enabled) {
    GameCore::Diplomacy::Action::Instance action{from, to, action_type};
    action.enabled = enabled;
    return action;
}

// Linux XP2 RVA 0x29199e0
SetEmbassy::SetEmbassy(Simulation::Diplomacy::Id id) : GameCore::Diplomacy::Statement::ProposeAction(id) {}

// Linux XP2 RVA 0x2919a00
SetEmbassy::SetEmbassy(Simulation::Diplomacy::Id id, Simulation::Diplomacy::Int sender, Simulation::Diplomacy::Int recipient) : GameCore::Diplomacy::Statement::ProposeAction(id, sender, recipient) {
    proposed_action = CreateAction(GetInitiator(), GetOtherPlayer(GetInitiator()), true);
}

// Linux XP2 RVA 0x2919a90
void SetEmbassy::FromVariants(GameCore::Diplomacy::Statement::Instance& s, const Simulation::Diplomacy::Fields& fields, std::span<const Simulation::Diplomacy::Id> wars) {
    GameCore::Diplomacy::Statement::ProposeAction::FromVariants(s, fields, wars);
    if (!s.proposed_action)
        s.proposed_action = CreateAction(s.initiator, s.GetOtherPlayer(s.initiator), true);
}

// Linux XP2 RVA 0x2919ae0
GameCore::Diplomacy::Statement::Instance SetEmbassy::Create(Simulation::Diplomacy::Id id) { return SetEmbassy{id}; }

// Linux XP2 RVA 0x2919b50
GameCore::Diplomacy::Statement::Instance SetEmbassy::Create(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to) { return SetEmbassy{statement_type, from, to}; }

// Linux XP2 RVA 0x2919be0
void SetEmbassy::Register(Simulation::Diplomacy::StatementRegistry& registry) {
    Simulation::Diplomacy::RegisterStatement(registry, statement_type, &Create);
}

// Linux XP2 RVA 0x290ea20
Instance SetAllied::CreateAction(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, bool enabled) {
    GameCore::Diplomacy::Action::Instance action{from, to, action_type};
    action.enabled = enabled;
    return action;
}

// Linux XP2 RVA 0x291a6f0
SetAllied::SetAllied(Simulation::Diplomacy::Id id) : GameCore::Diplomacy::Statement::ProposeAction(id) {}

// Linux XP2 RVA 0x291a710
SetAllied::SetAllied(Simulation::Diplomacy::Id id, Simulation::Diplomacy::Int sender, Simulation::Diplomacy::Int recipient) : GameCore::Diplomacy::Statement::ProposeAction(id, sender, recipient) {
    proposed_action = CreateAction(GetInitiator(), GetOtherPlayer(GetInitiator()), true);
}

// Linux XP2 RVA 0x291a7a0
void SetAllied::FromVariants(GameCore::Diplomacy::Statement::Instance& s, const Simulation::Diplomacy::Fields& fields, std::span<const Simulation::Diplomacy::Id> wars) {
    GameCore::Diplomacy::Statement::ProposeAction::FromVariants(s, fields, wars);
    if (!s.proposed_action)
        s.proposed_action = CreateAction(s.initiator, s.GetOtherPlayer(s.initiator), true);
}

// Linux XP2 RVA 0x291a7f0
GameCore::Diplomacy::Statement::Instance SetAllied::Create(Simulation::Diplomacy::Id id) { return SetAllied{id}; }

// Linux XP2 RVA 0x291a860
GameCore::Diplomacy::Statement::Instance SetAllied::Create(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to) { return SetAllied{statement_type, from, to}; }

// Linux XP2 RVA 0x291a8f0
void SetAllied::Register(Simulation::Diplomacy::StatementRegistry& registry) {
    Simulation::Diplomacy::RegisterStatement(registry, statement_type, &Create);
}

// Linux XP2 RVA 0x2910070
Instance SetOpenBorders::CreateAction(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, bool enabled) {
    GameCore::Diplomacy::Action::Instance action{from, to, action_type};
    action.enabled = enabled;
    return action;
}

// Linux XP2 RVA 0x291b6c0
SetOpenBorders::SetOpenBorders(Simulation::Diplomacy::Id id) : GameCore::Diplomacy::Statement::ProposeAction(id) {}

// Linux XP2 RVA 0x291b6e0
SetOpenBorders::SetOpenBorders(Simulation::Diplomacy::Id id, Simulation::Diplomacy::Int sender, Simulation::Diplomacy::Int recipient) : GameCore::Diplomacy::Statement::ProposeAction(id, sender, recipient) {
    proposed_action = CreateAction(GetInitiator(), GetOtherPlayer(GetInitiator()), true);
}

// Linux XP2 RVA 0x291b770
void SetOpenBorders::FromVariants(GameCore::Diplomacy::Statement::Instance& s, const Simulation::Diplomacy::Fields& fields, std::span<const Simulation::Diplomacy::Id> wars) {
    GameCore::Diplomacy::Statement::ProposeAction::FromVariants(s, fields, wars);
    if (!s.proposed_action)
        s.proposed_action = CreateAction(s.initiator, s.GetOtherPlayer(s.initiator), true);
}

// Linux XP2 RVA 0x291b7c0
GameCore::Diplomacy::Statement::Instance SetOpenBorders::Create(Simulation::Diplomacy::Id id) { return SetOpenBorders{id}; }

// Linux XP2 RVA 0x291b830
GameCore::Diplomacy::Statement::Instance SetOpenBorders::Create(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to) { return SetOpenBorders{statement_type, from, to}; }

// Linux XP2 RVA 0x291b8c0
void SetOpenBorders::Register(Simulation::Diplomacy::StatementRegistry& registry) {
    Simulation::Diplomacy::RegisterStatement(registry, statement_type, &Create);
}

// Linux XP2 RVA 0x290e7e0
Instance RenewAlliance::CreateAction(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, bool enabled) {
    GameCore::Diplomacy::Action::Instance action{from, to, action_type};
    action.enabled = enabled;
    return action;
}

// Linux XP2 RVA 0x291be00
RenewAlliance::RenewAlliance(Simulation::Diplomacy::Id id) : GameCore::Diplomacy::Statement::ProposeAction(id) {}

// Linux XP2 RVA 0x291be20
RenewAlliance::RenewAlliance(Simulation::Diplomacy::Id id, Simulation::Diplomacy::Int sender, Simulation::Diplomacy::Int recipient) : GameCore::Diplomacy::Statement::ProposeAction(id, sender, recipient) {
    proposed_action = CreateAction(GetInitiator(), GetOtherPlayer(GetInitiator()), true);
}

// Linux XP2 RVA 0x291beb0
void RenewAlliance::FromVariants(GameCore::Diplomacy::Statement::Instance& s, const Simulation::Diplomacy::Fields& fields, std::span<const Simulation::Diplomacy::Id> wars) {
    GameCore::Diplomacy::Statement::ProposeAction::FromVariants(s, fields, wars);
    if (!s.proposed_action)
        s.proposed_action = CreateAction(s.initiator, s.GetOtherPlayer(s.initiator), true);
}

// Linux XP2 RVA 0x291bf00
GameCore::Diplomacy::Statement::Instance RenewAlliance::Create(Simulation::Diplomacy::Id id) { return RenewAlliance{id}; }

// Linux XP2 RVA 0x291bf70
GameCore::Diplomacy::Statement::Instance RenewAlliance::Create(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to) { return RenewAlliance{statement_type, from, to}; }

// Linux XP2 RVA 0x291c000
void RenewAlliance::Register(Simulation::Diplomacy::StatementRegistry& registry) {
    Simulation::Diplomacy::RegisterStatement(registry, statement_type, &Create);
}

} // namespace GameCore::Diplomacy::Action

namespace Simulation::Diplomacy {

// Linux XP2 RVA 0x29135d0
bool RegisterStatement(StatementRegistry& registry, Id type, StatementFactory factory) {
    registry.emplace(type, factory);
    return true;
}

}

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x2918640
void Instance::SendNotification(const GameCore::Diplomacy::Session::Instance* owner, bool delivered, GameCore::Diplomacy::Manager& game) const {
    if (delivered) return;
    Simulation::Diplomacy::Fields fields;
    Simulation::Diplomacy::WriteStatement(*this, fields, owner);
    if (game.send_notice) game.send_notice(GetToPlayer(), 0xe661da67, fields);
    if (game.after_notice) game.after_notice(GetToPlayer());
}

} // namespace GameCore::Diplomacy::Statement

namespace Simulation::Diplomacy {

namespace {
constexpr Id warning_types[] = {
    0xbdc2fdab, 0xfd477c47, 0x20592d83, 0x9ba93cc2, 0x7e1dc89c,
    0x3bde59e3, 0x379ac48b, 0x601660d6, 0x8e012493
};

GameCore::Diplomacy::Statement::Instance Directed(GameCore::Diplomacy::Statement::Instance s, Int from, Int to, const AiStateInformation* info = nullptr) {
    s.SetFromPlayer(from);
    s.SetToPlayer(to);
    if (info) s.SetAiInformation(*info);
    return s;
}
} // namespace

}

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x2919280
Defeat::Defeat(Simulation::Diplomacy::Id kind) : Instance(Instance::Construct(kind)) {}

// Linux XP2 RVA 0x2919350
Simulation::Diplomacy::Id Defeat::GetActionType() { return UINT32_MAX; }

// Linux XP2 RVA 0x2919360
bool Defeat::ActionRequiresResponse() { return false; }

// Linux XP2 RVA 0x2919370
bool Defeat::IsValid() { return true; }

// Linux XP2 RVA 0x2919380
Instance Defeat::Create(Simulation::Diplomacy::Id kind) { return Defeat{kind}; }

// Linux XP2 RVA 0x29193f0
Instance Defeat::Create(Simulation::Diplomacy::Int sender, Simulation::Diplomacy::Int recipient, const Simulation::Diplomacy::AiStateInformation* info) {
    auto s = Simulation::Diplomacy::Directed(Defeat{statement_type}, sender, recipient, info);
    s.SetInitiator(sender);
    return s;
}

// Linux XP2 RVA 0x29194a0
void Defeat::Register(Simulation::Diplomacy::StatementRegistry& registry) {
    Simulation::Diplomacy::RegisterStatement(registry, statement_type, Create);
}

// Linux XP2 RVA 0x2919720
Denounce::Denounce(Simulation::Diplomacy::Id kind) : Instance(Instance::Construct(kind)) {}

// Linux XP2 RVA 0x2919840
Simulation::Diplomacy::Id Denounce::GetActionType() { return statement_type; }

// Linux XP2 RVA 0x2919850
bool Denounce::ActionRequiresResponse() { return false; }

// Linux XP2 RVA 0x2919860
bool Denounce::IsValid() { return true; }

// Linux XP2 RVA 0x2919870
Instance Denounce::Create(Simulation::Diplomacy::Id kind) { return Denounce{kind}; }

// Linux XP2 RVA 0x29198e0
Instance Denounce::Create(Simulation::Diplomacy::Int sender, Simulation::Diplomacy::Int recipient, const Simulation::Diplomacy::AiStateInformation* info) {
    auto s = Simulation::Diplomacy::Directed(Denounce{statement_type}, sender, recipient, info);
    s.SetInitiator(sender);
    return s;
}

// Linux XP2 RVA 0x2919990
void Denounce::Register(Simulation::Diplomacy::StatementRegistry& registry) {
    Simulation::Diplomacy::RegisterStatement(registry, statement_type, Create);
}

// Linux XP2 RVA 0x2919c20
FirstMeeting::FirstMeeting(Simulation::Diplomacy::Id kind) : Instance(Instance::Construct(kind)) {
    meeting_instance = true;
}

// Linux XP2 RVA 0x291a150
Simulation::Diplomacy::Id FirstMeeting::GetActionType() { return UINT32_MAX; }

// Linux XP2 RVA 0x291a160
bool FirstMeeting::ActionRequiresResponse() { return false; }

// Linux XP2 RVA 0x291a170
bool FirstMeeting::IsValid() { return true; }

// Linux XP2 RVA 0x291a240
Instance FirstMeeting::Create(Simulation::Diplomacy::Id kind) { return FirstMeeting{kind}; }

// The endpoint-only factory uses the greeting type with the meeting constructor.
// Linux XP2 RVA 0x291a2b0
Instance FirstMeeting::Create(Simulation::Diplomacy::Int sender, Simulation::Diplomacy::Int recipient) {
    return Simulation::Diplomacy::Directed(Create(Greeting::statement_type), sender, recipient);
}

// Linux XP2 RVA 0x291a350
Simulation::PlotCoord FirstMeeting::GetHospitalityCityLocation(const Instance& s) { return s.hospitality_city; }

// Linux XP2 RVA 0x291a2f0
void FirstMeeting::Register(Simulation::Diplomacy::StatementRegistry& registry) {
    for (Simulation::Diplomacy::Id kind : {Simulation::Diplomacy::hospitality, Simulation::Diplomacy::neutral, Simulation::Diplomacy::exchange, Simulation::Diplomacy::invite, Simulation::Diplomacy::visit}) Simulation::Diplomacy::RegisterStatement(registry, kind, Create);
}

// Linux XP2 RVA 0x291a3c0
Greeting::Greeting(Simulation::Diplomacy::Id kind) : Instance(Instance::Construct(kind)) {}

// Linux XP2 RVA 0x291a590
Simulation::Diplomacy::Id Greeting::GetActionType() { return UINT32_MAX; }

// Linux XP2 RVA 0x291a5a0
bool Greeting::ActionRequiresResponse() { return false; }

// Linux XP2 RVA 0x291a5b0
bool Greeting::IsValid() { return true; }

// Linux XP2 RVA 0x291a5d0
Instance Greeting::Create(Simulation::Diplomacy::Id kind) { return Greeting{kind}; }

// Linux XP2 RVA 0x291a640
Instance Greeting::Create(Simulation::Diplomacy::Int sender, Simulation::Diplomacy::Int recipient) {
    return Simulation::Diplomacy::Directed(Create(statement_type), sender, recipient);
}

// Linux XP2 RVA 0x291a680
Instance Greeting::Create(Simulation::Diplomacy::Id kind, Simulation::Diplomacy::Int sender, Simulation::Diplomacy::Int recipient) {
    return Simulation::Diplomacy::Directed(Create(kind), sender, recipient);
}

// Linux XP2 RVA 0x291a560
void Greeting::ToVariants(const Instance& s, Simulation::Diplomacy::Fields& fields, const GameCore::Diplomacy::Session::Instance* owner) {
    s.ToVariants(fields, owner);
}

// Linux XP2 RVA 0x291a570
void Greeting::FromVariants(Instance& s, const Simulation::Diplomacy::Fields& fields) {
    s.FromVariants(fields);
}

// Linux XP2 RVA 0x291a580
Instance Greeting::MakeResponse(const Instance& s, Simulation::Diplomacy::Id reply, Simulation::Diplomacy::Id sub, std::optional<Instance> target) {
    return s.MakeResponse(reply, sub, std::move(target));
}

// Linux XP2 RVA 0x291a6b0
void Greeting::Register(Simulation::Diplomacy::StatementRegistry& registry) {
    Simulation::Diplomacy::RegisterStatement(registry, statement_type, Create);
}

// Linux XP2 RVA 0x291c040
Response::Response(Simulation::Diplomacy::Id kind) : Instance(Instance::Construct(kind)) {}

// Linux XP2 RVA 0x291c070
Simulation::Diplomacy::Id Response::GetActionType() { return UINT32_MAX; }

// Linux XP2 RVA 0x291c080
bool Response::ActionRequiresResponse() { return false; }

// Linux XP2 RVA 0x291c090
bool Response::IsValid() { return true; }

// Linux XP2 RVA 0x291c0b0
Instance Response::Create(Simulation::Diplomacy::Id kind) { return Response{kind}; }

// Linux XP2 RVA 0x291c120
Instance Response::Create(Simulation::Diplomacy::Int sender, Simulation::Diplomacy::Int recipient) {
    return Simulation::Diplomacy::Directed(Create(statement_type), sender, recipient);
}

// Linux XP2 RVA 0x291c1c0
void Response::Register(Simulation::Diplomacy::StatementRegistry& registry) {
    Simulation::Diplomacy::RegisterStatement(registry, statement_type, Create);
}

// Linux XP2 RVA 0x291c200
Warning::Warning(Simulation::Diplomacy::Id kind) : Instance(Instance::Construct(kind)) {}

bool Warning::Registered(Simulation::Diplomacy::Id kind) {
    return std::ranges::find(Simulation::Diplomacy::warning_types, kind) != std::end(Simulation::Diplomacy::warning_types);
}

// Linux XP2 RVA 0x291c8b0
Simulation::Diplomacy::Id Warning::GetActionType(Simulation::Diplomacy::Id kind) {
    return Simulation::Diplomacy::GetPromiseType(kind) == UINT32_MAX ? UINT32_MAX : GameCore::Diplomacy::Action::SetPromise::action_type;
}

// Linux XP2 RVA 0x291c910
bool Warning::ActionRequiresResponse() { return false; }

// Linux XP2 RVA 0x291c920
bool Warning::IsValid() { return true; }

// Linux XP2 RVA 0x291c930
Instance Warning::Create(Simulation::Diplomacy::Id kind) { return Warning{kind}; }

// Linux XP2 RVA 0x291c9a0
Instance Warning::Create(Simulation::Diplomacy::Id kind, Simulation::Diplomacy::Int sender, Simulation::Diplomacy::Int recipient, const Simulation::Diplomacy::AiStateInformation* info) {
    return Simulation::Diplomacy::Directed(Warning{kind}, sender, recipient, info);
}

// Linux XP2 RVA 0x291ca50
void Warning::Register(Simulation::Diplomacy::StatementRegistry& registry) {
    for (Simulation::Diplomacy::Id kind : Simulation::Diplomacy::warning_types) Simulation::Diplomacy::RegisterStatement(registry, kind, Create);
}

// Linux XP2 RVA 0x291c060
void Response::Process(const Instance&, GameCore::Diplomacy::Session::Instance*) {}

} // namespace GameCore::Diplomacy::Statement

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x290eff0
SetDenounced::SetDenounced(Simulation::Diplomacy::Id kind) : Instance(kind) {}

// Linux XP2 RVA 0x290f220
Instance SetDenounced::Create(Simulation::Diplomacy::Id kind) { return SetDenounced{kind}; }

// Linux XP2 RVA 0x290f290
Instance SetDenounced::Create(Simulation::Diplomacy::Int sender, Simulation::Diplomacy::Int recipient, bool value, const Simulation::Diplomacy::AiStateInformation* info) {
    SetDenounced a{GameCore::Diplomacy::Statement::Denounce::statement_type};
    a.SetFromPlayer(sender);
    a.SetToPlayer(recipient);
    if (info) a.SetAiState(*info);
    a.enabled = value;
    return a;
}

// Linux XP2 RVA 0x2910150
SetPromise::SetPromise(Simulation::Diplomacy::Id kind) : Instance(kind) {}

// Linux XP2 RVA 0x29103c0
Instance SetPromise::Create(Simulation::Diplomacy::Id kind) { return SetPromise{kind}; }

// Linux XP2 RVA 0x2910430
Instance SetPromise::Create(Simulation::Diplomacy::Int sender, Simulation::Diplomacy::Int recipient, Simulation::Diplomacy::Id promise, Simulation::Diplomacy::Int turn, bool refused) {
    SetPromise a{action_type};
    a.SetFromPlayer(sender);
    a.SetToPlayer(recipient);
    a.SetSubType(promise);
    a.parameter = Simulation::Diplomacy::Int(promise);
    a.duration = turn;
    a.enabled = refused;
    return a;
}

// Linux XP2 RVA 0x29103a0
bool SetPromise::IsValid() { return true; }

// Linux XP2 RVA 0x29103b0
bool SetPromise::TestProcess(std::vector<Simulation::Diplomacy::Id>*) { return true; }

// Linux XP2 RVA 0x2910c20
StatementResult::StatementResult(Simulation::Diplomacy::Id kind) : Instance(kind) {}

// Linux XP2 RVA 0x2910e10
Instance StatementResult::Create(Simulation::Diplomacy::Id kind) { return StatementResult{kind}; }

// Linux XP2 RVA 0x2910f30
Instance StatementResult::Create(const Simulation::Diplomacy::Fields& source) {
    StatementResult action{Simulation::Diplomacy::statement_result};
    Simulation::Diplomacy::Load(source, Simulation::Diplomacy::from_player, action.from);
    Simulation::Diplomacy::Load(source, Simulation::Diplomacy::to_player, action.to);
    action.result = source;
    return action;
}

// Linux XP2 RVA 0x2910df0
bool StatementResult::IsValid() { return true; }

// Linux XP2 RVA 0x2910e00
bool StatementResult::TestProcess(std::vector<Simulation::Diplomacy::Id>*) { return true; }

} // namespace GameCore::Diplomacy::Action

namespace Simulation::Diplomacy {

// Linux XP2 RVA 0x2911110
void MessageRegistry::RegisterName(const char* name) {
    if (name) names.try_emplace(GameCore::Utilities::MakeHash(name), name);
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
    RegisterStatement(statements, DealMessages::make_deal, GameCore::Diplomacy::Statement::MakeDeal::Create);
    keys.insert(keys.end(), {{0x3c255a0b, 3}, {0xfe1e2e5d, 3}, {0x26f0905f, 5}});
}

namespace {
GameCore::Diplomacy::Action::Instance PlainAction(Id kind) { return GameCore::Diplomacy::Action::Instance{kind}; }
} // namespace

// Linux XP2 RVA 0x2910bc0
void MessageRegistry::RegisterWar() {
    RegisterName("SET_WAR_STATE");
    RegisterAction(GameCore::Diplomacy::Action::SetWarState::type, GameCore::Diplomacy::Action::SetWarState::Create);
    GetVariantManager().emplace_back(0x0a653b30, 2);
}

// Linux XP2 RVA 0x290efb0
void MessageRegistry::RegisterDelegation() {
    RegisterName("SET_DELEGATION");
    RegisterAction(GameCore::Diplomacy::Action::SetDelegation::action_type, PlainAction);
}

// Linux XP2 RVA 0x290f7c0
void MessageRegistry::RegisterEmbassy() {
    RegisterName("SET_EMBASSY");
    RegisterAction(GameCore::Diplomacy::Action::SetEmbassy::action_type, PlainAction);
}

// Linux XP2 RVA 0x2910110
void MessageRegistry::RegisterOpenBorders() {
    RegisterName("SET_OPEN_BORDERS");
    RegisterAction(GameCore::Diplomacy::Action::SetOpenBorders::action_type, PlainAction);
}

// Linux XP2 RVA 0x290fc50
void MessageRegistry::RegisterFriendship() {
    RegisterName("DECLARE_FRIEND");
    RegisterAction(GameCore::Diplomacy::Action::SetFriend::action_type, PlainAction);
    GetVariantManager().emplace_back(0xff452b8e, 2);
}

// Linux XP2 RVA 0x290f350
void MessageRegistry::RegisterDenouncement() {
    RegisterName("DENOUNCE");
    RegisterAction(GameCore::Diplomacy::Statement::Denounce::statement_type, GameCore::Diplomacy::Action::SetDenounced::Create);
}

// Linux XP2 RVA 0x290eac0
void MessageRegistry::RegisterAlliance() {
    RegisterName("ALLY");
    RegisterAction(GameCore::Diplomacy::Action::SetAllied::action_type, PlainAction);
}

// Linux XP2 RVA 0x2911000
void MessageRegistry::RegisterResult() {
    RegisterName("STATEMENT_RESULT");
    RegisterAction(statement_result, GameCore::Diplomacy::Action::StatementResult::Create);
    GetVariantManager().emplace_back(0xdb0ea53b, 2);
}

// Linux XP2 RVA 0x29104f0
void MessageRegistry::RegisterPromise() {
    RegisterName("MAKE_PROMISE");
    RegisterAction(GameCore::Diplomacy::Action::SetPromise::action_type, GameCore::Diplomacy::Action::SetPromise::Create);
    GetVariantManager().emplace_back(0x19ac94e2, 2);
    GetVariantManager().emplace_back(0xee611ffb, 2);
    GetVariantManager().emplace_back(0x64540af5, 2);
}

// Linux XP2 RVA 0x290e880
void MessageRegistry::RegisterRenewal() {
    RegisterName("RENEW_ALLIANCE");
    RegisterAction(GameCore::Diplomacy::Action::RenewAlliance::action_type, PlainAction);
}

// Linux XP2 RVA 0x29111a0
const char* MessageRegistry::GetKeyName(Id key) const {
    auto it = names.find(key);
    return it == names.end() ? nullptr : it->second.c_str();
}

}

namespace GameCore::Diplomacy {

// Linux XP2 RVA 0x29112c0
void Manager::Initialize(Simulation::Diplomacy::MessageRegistry& m, const Simulation::Diplomacy::NameRows& rows, Simulation::TurnEffects* game) {
    for (auto* group : {&rows.moods, &rows.statements, &rows.subtypes, &rows.modifiers})
        for (const auto& name : *group) m.RegisterName(name.c_str());
    for (const char* name : {"AI", "HUMAN", "CLOSE", "RESTORE", "INITIAL", "ACKNOWLEDGE",
                             "POSITIVE", "NEGATIVE", "RESPONSE_IGNORE"})
        m.RegisterName(name);
    auto& statements = m.statements;
    m.RegisterStatementKeys();
    GameCore::Diplomacy::Statement::FirstMeeting::Register(statements);
    GameCore::Diplomacy::Statement::Greeting::Register(statements);
    GameCore::Diplomacy::Statement::Response::Register(statements);
    GameCore::Diplomacy::Statement::DeclareWar::Register(statements);
    statements.insert(GameCore::Diplomacy::Statement::MakePeace::Register());
    GameCore::Diplomacy::Statement::Warning::Register(statements);
    GameCore::Diplomacy::Action::SetDelegation::Register(statements);
    GameCore::Diplomacy::Action::SetEmbassy::Register(statements);
    GameCore::Diplomacy::Action::SetOpenBorders::Register(statements);
    GameCore::Diplomacy::Action::SetFriend::Register(statements);
    GameCore::Diplomacy::Statement::Denounce::Register(statements);
    GameCore::Diplomacy::Action::SetAllied::Register(statements);
    m.RegisterMakeDeal();
    GameCore::Diplomacy::Statement::MakeDemand::Register(statements);
    GameCore::Diplomacy::Statement::Defeat::Register(statements);
    GameCore::Diplomacy::Action::RenewAlliance::Register(statements);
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

} // namespace GameCore::Diplomacy

namespace Simulation::Diplomacy {

// Linux XP2 RVA 0x2914d10
void SessionSetup::TurnEnded::operator()(Id turn) const {
    sessions.OnGameTurnEnded(turn);
}

}

namespace GameCore::Diplomacy {

// Linux XP2 RVA 0x29115f0
void Manager::Uninitialize(Simulation::Diplomacy::MessageRegistry& m, Simulation::TurnEffects* game) {
    m.names.clear();
    m.statements.clear();
    m.actions.clear();
    open.clear();
    closed.clear();
    actions.clear();
    active_.reset();
    if (game && game->diplomacy == this) game->diplomacy = nullptr;
}

} // namespace GameCore::Diplomacy

namespace Simulation::Diplomacy {

const MessageRegistry& StockMessages() {
    static const auto registry = [] {
        MessageRegistry m;
        GameCore::Diplomacy::Manager{}.Initialize(m, {}, nullptr);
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
std::optional<GameCore::Diplomacy::Statement::Instance> CreateStatement(Id type, const StatementRegistry& registry) {
    auto it = registry.find(type);
    if (it == registry.end() || !it->second) return {};
    return it->second(type);
}

}

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x2915490
void Instance::SetAiInformation(const Simulation::Diplomacy::AiStateInformation& info) {
    ai_auxiliary = info.auxiliary;
    ai_state = info.state;
    reason = info.reason;
}

// Linux XP2 RVA 0x29199b0
Simulation::Diplomacy::AiStateInformation Instance::GetAiInformation() const { return {ai_state, reason, ai_auxiliary}; }

} // namespace GameCore::Diplomacy::Statement

namespace Simulation::Diplomacy {

// Linux XP2 RVA 0x2912940
std::optional<GameCore::Diplomacy::Statement::Instance> CreateStatement(Id type, Int from, Int to, const AiStateInformation* info) {
    auto statement = CreateStatement(type);
    if (statement) {
        statement->SetFromPlayer(from);
        statement->SetToPlayer(to);
        if (info) statement->SetAiInformation(*info);
    }
    return statement;
}

}

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x29185d0
Instance Instance::MakeResponse(Simulation::Diplomacy::Id reply, Simulation::Diplomacy::Id sub, std::optional<Instance> target) const {
    if (!target) target = Simulation::Diplomacy::CreateStatement(type);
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
Instance Instance::MeetingResponse(Simulation::Diplomacy::Id reply, Simulation::Diplomacy::Id sub, std::optional<Instance> target) const {
    auto next = MakeResponse(reply, sub, target);
    next.hospitality_city = hospitality_city;
    return next;
}

// Linux XP2 RVA 0x29185b0
Instance Instance::MakeResponse(Simulation::Diplomacy::Id reply) const {
    if (meeting_instance || Simulation::Diplomacy::IsMeeting(type)) return MeetingResponse(reply, subtype, {});
    if (type == Greeting::statement_type) return Greeting::MakeResponse(*this, reply, subtype, {});
    return MakeResponse(reply, subtype, {});
}

// Linux XP2 RVA 0x29185c0
Instance Instance::MakeResponse(Simulation::Diplomacy::Id reply, Simulation::Diplomacy::Id sub) const {
    if (meeting_instance || Simulation::Diplomacy::IsMeeting(type)) return MeetingResponse(reply, sub, {});
    if (type == Greeting::statement_type) return Greeting::MakeResponse(*this, reply, sub, {});
    return MakeResponse(reply, sub, {});
}

} // namespace GameCore::Diplomacy::Statement

namespace GameCore::Diplomacy {

// Linux XP2 RVA 0x29126f0
bool Manager::RequestSession(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, Simulation::Diplomacy::Id type, const Simulation::Diplomacy::Fields* fields) {
    if (!players.contains(to) || !players.at(to).alive || !IsDiplomacyAllowed(0) ||
        !players.at(from).major || !players.at(to).major || !Simulation::Diplomacy::IsValidStatementType(type) ||
        HasOpenSession(Simulation::Diplomacy::MakeID(from, to))) return false;
    auto& session = open.emplace_back(GameCore::Diplomacy::Session::Instance{from, to});
    auto statement = Simulation::Diplomacy::CreateStatement(type, from, to).value();
    statement.response = Simulation::Diplomacy::initial;
    if (fields) Simulation::Diplomacy::ReadStatement(statement, *fields, war_types);
    session.Add(statement, *this);
    return true;
}

} // namespace GameCore::Diplomacy

namespace GameCore::Diplomacy::Session {

// Linux XP2 RVA 0x29177b0
bool Instance::AddStatement(Simulation::Diplomacy::Int actor, Simulation::Diplomacy::Id type, const Simulation::Diplomacy::Fields* fields, GameCore::Diplomacy::Manager& manager) {
    auto statement = Simulation::Diplomacy::CreateStatement(type, actor, actor == from ? to : from);
    if (!statement) throw std::invalid_argument("unsupported diplomacy statement");
    if (fields) Simulation::Diplomacy::ReadStatement(*statement, *fields, manager.war_types);
    Add(*statement, manager);
    return true;
}

} // namespace GameCore::Diplomacy::Session

namespace GameCore::Diplomacy {

// Linux XP2 RVA 0x2912ab0
bool Manager::AddStatement(Simulation::Diplomacy::Id id, Simulation::Diplomacy::Int actor, Simulation::Diplomacy::Id type, const Simulation::Diplomacy::Fields* fields) {
    auto* session = FindOpenSession(id);
    if (!session) return false;
    session->AddStatement(actor, type, fields, *this);
    return true;
}

} // namespace GameCore::Diplomacy

namespace GameCore::Diplomacy::Session {

// Linux XP2 RVA 0x2917800
bool Instance::AddResponse(Simulation::Diplomacy::Int actor, Simulation::Diplomacy::Id reply, const Simulation::Diplomacy::Fields*, GameCore::Diplomacy::Manager& manager) {
    if (const auto* source = GetResponseStatement(actor)) {
        Add(source->MakeResponse(reply), manager);
    } else {
        auto next = GameCore::Diplomacy::Statement::Response::Create(actor, actor == from ? to : from);
        next.response = reply;
        Add(next, manager);
    }
    return true;
}

} // namespace GameCore::Diplomacy::Session

namespace GameCore::Diplomacy {

// Linux XP2 RVA 0x2912ae0
bool Manager::AddResponse(Simulation::Diplomacy::Id id, Simulation::Diplomacy::Int actor, Simulation::Diplomacy::Id reply, const Simulation::Diplomacy::Fields* fields) {
    auto* session = FindOpenSession(id);
    return session && session->AddResponse(actor, reply, fields, *this);
}

} // namespace GameCore::Diplomacy

namespace GameCore::Diplomacy::Session {

// Linux XP2 RVA 0x2917910
bool Instance::AddCommand(Simulation::Diplomacy::Id command, Simulation::Diplomacy::Int actor, const Simulation::Diplomacy::Fields*, GameCore::Diplomacy::Manager& manager) {
    if (manager.broadcast_command) manager.broadcast_command(id, command, actor);
    return true;
}

} // namespace GameCore::Diplomacy::Session

namespace GameCore::Diplomacy {

// Linux XP2 RVA 0x2912b10
bool Manager::AddCommand(Simulation::Diplomacy::Id id, Simulation::Diplomacy::Id command, Simulation::Diplomacy::Int actor, const Simulation::Diplomacy::Fields* fields) {
    auto* session = FindOpenSession(id);
    return session && session->AddCommand(command, actor, fields, *this);
}

} // namespace GameCore::Diplomacy

namespace GameCore::Diplomacy::Session {

// Linux XP2 RVA 0x2917b30
bool Instance::Close(Simulation::Diplomacy::Int actor, GameCore::Diplomacy::Manager& manager) {
    return AddCommand(Simulation::Diplomacy::close_command, actor, nullptr, manager);
}

} // namespace GameCore::Diplomacy::Session

namespace GameCore::Diplomacy {

// Linux XP2 RVA 0x29132a0
bool Manager::CloseSession(Simulation::Diplomacy::Id id) {
    auto* session = FindOpenSession(id);
    if (!session) return false;
    session->Close(local_player, *this);
    return true;
}

} // namespace GameCore::Diplomacy

namespace GameCore::Diplomacy::Session {

// Linux XP2 RVA 0x2917ab0
void Instance::Process(Simulation::Diplomacy::Id, Simulation::Diplomacy::Int, const Simulation::Diplomacy::Fields&) {}

} // namespace GameCore::Diplomacy::Session

namespace GameCore::Diplomacy {

// Linux XP2 RVA 0x2912d20
bool Manager::ProcessSession(Simulation::Diplomacy::Id id, Simulation::Diplomacy::Id command, Simulation::Diplomacy::Int actor, const Simulation::Diplomacy::Fields& fields) {
    if (command == Simulation::Diplomacy::close_command) return HandleCloseSession(id, actor);
    auto* session = FindOpenSession(id);
    if (!session) return false;
    session->Process(command, actor, fields);
    return true;
}

// Linux XP2 RVA 0x2912b40
bool Manager::ProcessStatement(Simulation::Diplomacy::Int, Simulation::Diplomacy::Int, const Simulation::Diplomacy::Fields& fields) {
    return IsDiplomacyAllowed(0) && ProcessStatement(Simulation::Diplomacy::CreateNoticeStatement(fields, war_types));
}

// Linux XP2 RVA 0x29124f0
bool Manager::RestoreSession(GameCore::Diplomacy::Statement::Instance statement) {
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
void Manager::DismissMatching(Simulation::Diplomacy::Int player, const GameCore::Diplomacy::Statement::Instance& statement) {
    auto it = players.find(player);
    if (it == players.end() || !it->second.notifications) return;
    auto& p = it->second;
    std::vector<Simulation::Diplomacy::Id> matches;
    for (const auto& record : p.notifications->records) {
        if (record.type != 0xe661da67) continue;
        auto entry = p.notice_statements.find(record.id);
        if (entry == p.notice_statements.end()) continue;
        const auto candidate = Simulation::Diplomacy::CreateNoticeStatement(entry->second, war_types);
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
void Manager::DismissMatching(const GameCore::Diplomacy::Statement::Instance& statement) {
    DismissMatching(statement.from, statement);
    DismissMatching(statement.to, statement);
}

} // namespace GameCore::Diplomacy

namespace Simulation::Diplomacy {

// Linux XP2 RVA 0x29590d0
Id WarTypeHash(Int type, std::span<const Id> wars) {
    if (Id(type) < wars.size()) return wars[type];
    return IsHash(type) ? Id(type) : UINT32_MAX;
}

}

namespace GameCore::Diplomacy::Action {

// The other single-boolean payloads use this same key and base-class order.
// Linux XP2 RVA 0x290eb20
void Instance::DelegationToVariants(Simulation::Diplomacy::ActionFields& fields) const {
    ToVariants(fields);
    fields[0x0a653b30] = enabled;
}

// Linux XP2 RVA 0x290eb50
void Instance::DelegationFromVariants(const Simulation::Diplomacy::ActionFields& fields) {
    FromVariants(fields);
    Simulation::Diplomacy::Load(fields, 0x0a653b30, enabled);
}

// Linux XP2 RVA 0x290f820
void Instance::FriendToVariants(Simulation::Diplomacy::ActionFields& fields) const {
    ToVariants(fields);
    fields[0x0a653b30] = enabled;
    fields[0xff452b8e] = alternate;
}

// Linux XP2 RVA 0x290f870
void Instance::FriendFromVariants(const Simulation::Diplomacy::ActionFields& fields) {
    FromVariants(fields);
    Simulation::Diplomacy::Load(fields, 0x0a653b30, enabled);
    Simulation::Diplomacy::Load(fields, 0xff452b8e, alternate);
}

// Linux XP2 RVA 0x2910180
void Instance::PromiseToVariants(Simulation::Diplomacy::ActionFields& fields) const {
    ToVariants(fields);
    fields[0x19ac94e2] = parameter;
    fields[0xee611ffb] = duration;
    fields[0x64540af5] = Simulation::Diplomacy::Int(enabled);
}

// Linux XP2 RVA 0x29101e0
void Instance::PromiseFromVariants(const Simulation::Diplomacy::ActionFields& fields) {
    FromVariants(fields);
    Simulation::Diplomacy::Load(fields, 0x19ac94e2, parameter);
    Simulation::Diplomacy::Load(fields, 0xee611ffb, duration);
    Simulation::Diplomacy::Load(fields, 0x64540af5, enabled);
}

// Linux XP2 RVA 0x29105d0
void Instance::WarToVariants(Simulation::Diplomacy::ActionFields& fields) const {
    ToVariants(fields);
    fields[0x0a653b30] = parameter;
    fields[0x34ed746c] = alternate;
}

// Linux XP2 RVA 0x2910620
void Instance::WarFromVariants(const Simulation::Diplomacy::ActionFields& fields, std::span<const Simulation::Diplomacy::Id> wars) {
    FromVariants(fields);
    if (fields.contains(0x0a653b30)) {
        Simulation::Diplomacy::Load(fields, 0x0a653b30, parameter);
        parameter = Simulation::Diplomacy::Int(Simulation::Diplomacy::WarTypeHash(parameter, wars));
    }
    Simulation::Diplomacy::Load(fields, 0x34ed746c, alternate);
}

} // namespace GameCore::Diplomacy::Action

namespace Simulation::Diplomacy {

namespace {
struct ActionCodec {
    Id type;
    void (GameCore::Diplomacy::Action::Instance::*write)(ActionFields&) const;
    void (GameCore::Diplomacy::Action::Instance::*read)(const ActionFields&);
};

constexpr ActionCodec Toggle(Id type) {
    return {type, &GameCore::Diplomacy::Action::Instance::DelegationToVariants, &GameCore::Diplomacy::Action::Instance::DelegationFromVariants};
}

constexpr ActionCodec codecs[] = {
    Toggle(0x0f46727f), Toggle(0xcae88246), Toggle(0xc08d3473), Toggle(0x95fde458),
    Toggle(0xe7bac8f1), Toggle(0xb4f9542d),
    {0xc0b4a8bf, &GameCore::Diplomacy::Action::Instance::FriendToVariants, &GameCore::Diplomacy::Action::Instance::FriendFromVariants},
    {0x7a5c1020, &GameCore::Diplomacy::Action::Instance::PromiseToVariants, &GameCore::Diplomacy::Action::Instance::PromiseFromVariants},
    {0x44001a67, &GameCore::Diplomacy::Action::Instance::WarToVariants, nullptr},
    {statement_result, &GameCore::Diplomacy::Action::Instance::ResultToVariants, &GameCore::Diplomacy::Action::Instance::ResultFromVariants},
};

const ActionCodec* CodecFor(Id type) {
    for (const auto& codec : codecs) if (codec.type == type) return &codec;
    return nullptr;
}

void ReadAction(GameCore::Diplomacy::Action::Instance& action, const ActionFields& fields, std::span<const Id> wars) {
    auto read = CodecFor(action.type)->read;
    if (read) (action.*read)(fields);
    else action.WarFromVariants(fields, wars);
}

void WriteAction(const GameCore::Diplomacy::Action::Instance& action, ActionFields& fields) {
    if (auto* codec = CodecFor(action.type)) (action.*codec->write)(fields);
    else action.ToVariants(fields);
}
} // namespace

// Linux XP2 RVA 0x2913aa0
bool IsValidActionType(Id type) { return StockMessages().actions.contains(type); }

}

namespace GameCore::Diplomacy {

// Linux XP2 RVA 0x2913e40
bool Manager::TestAction(const GameCore::Diplomacy::Action::Instance* action, std::vector<Simulation::Diplomacy::Id>* report_keys) const {
    if (!IsDiplomacyAllowed(0) || !action) return false;
    switch (action->type) {
    case GameCore::Diplomacy::Action::SetWarState::type: return GameCore::Diplomacy::Action::SetWarState::TestProcess(*action, report_keys);
    case GameCore::Diplomacy::Action::SetPromise::action_type: return GameCore::Diplomacy::Action::SetPromise::TestProcess(report_keys);
    case Simulation::Diplomacy::statement_result: return GameCore::Diplomacy::Action::StatementResult::TestProcess(report_keys);
    default: return action->TestProcess(report_keys);
    }
}

// Linux XP2 RVA 0x2913e80
bool Manager::TestAction(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, Simulation::Diplomacy::Id type, const Simulation::Diplomacy::ActionFields* fields, std::vector<Simulation::Diplomacy::Id>* report_keys) const {
    if (auto action = Simulation::Diplomacy::CreateAction(type, from, to)) {
        if (fields) Simulation::Diplomacy::ReadAction(*action, *fields, war_types);
        TestAction(&*action, report_keys);
    }
    return false;
}

} // namespace GameCore::Diplomacy

namespace Simulation::Diplomacy {

// Linux XP2 RVA 0x29139a0
std::optional<GameCore::Diplomacy::Action::Instance> CreateAction(Id type) {
    const auto& actions = StockMessages().actions;
    auto it = actions.find(type);
    if (it == actions.end() || !it->second) return {};
    return it->second(type);
}

// Linux XP2 RVA 0x2912fa0
std::optional<GameCore::Diplomacy::Action::Instance> CreateAction(Id type, Int from, Int to) {
    auto action = CreateAction(type);
    if (action) {
        action->SetFromPlayer(from);
        action->SetToPlayer(to);
    }
    return action;
}

// Linux XP2 RVA 0x2913a20
std::optional<GameCore::Diplomacy::Action::Instance> CreateAction(const ActionFields& fields, std::span<const Id> wars) {
    Id type = 0;
    Int from = 0, to = 0;
    Load(fields, action_type, type);
    Load(fields, from_player, from);
    Load(fields, to_player, to);
    auto action = CreateAction(type, from, to);
    if (action) ReadAction(*action, fields, wars);
    return action;
}

}

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x291bc70
void ProposeAction::ToVariants(const Instance& s, Simulation::Diplomacy::Fields& fields, const GameCore::Diplomacy::Session::Instance* owner) {
    s.ToVariants(fields, owner);
    // Both native writes use the primary key. SetVariant replaces an existing entry.
    for (const auto* slot : {&s.proposed_action, &s.second_action}) {
        if (!*slot) continue;
        Simulation::Diplomacy::ActionFields action;
        Simulation::Diplomacy::WriteAction(**slot, action);
        Simulation::Diplomacy::Set(fields, 0x88916b23, std::move(action));
    }
}

// Linux XP2 RVA 0x291bd90
void ProposeAction::FromVariants(Instance& s, const Simulation::Diplomacy::Fields& fields, std::span<const Simulation::Diplomacy::Id> wars) {
    s.FromVariants(fields);
    const auto read = [&](Simulation::Diplomacy::Id key, std::optional<GameCore::Diplomacy::Action::Instance>& slot) {
        for (const auto& [id, field] : fields) {
            if (id != key) continue;
            if (const auto* map = std::get_if<Simulation::Diplomacy::ActionFields>(&field)) slot = Simulation::Diplomacy::CreateAction(*map, wars);
            break;
        }
    };
    read(0x88916b23, s.proposed_action);
    read(0x5540a810, s.second_action);
}

} // namespace GameCore::Diplomacy::Statement

namespace GameCore::Diplomacy {

// Linux XP2 RVA 0x2913b00
bool Manager::SendAction(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, Simulation::Diplomacy::Id type, const Simulation::Diplomacy::ActionFields* fields) {
    auto action = Simulation::Diplomacy::CreateAction(type);
    if (!action) return false;
    action->SetFromPlayer(from);
    action->SetToPlayer(to);
    if (fields) Simulation::Diplomacy::ReadAction(*action, *fields, war_types);
    return SendAction(action);
}

// Linux XP2 RVA 0x2913dd0
bool Manager::SendAction(std::optional<GameCore::Diplomacy::Action::Instance> action, Simulation::Diplomacy::Id flags) {
    if (!action) return false;
    action->SetFlags(action->GetFlags() | flags);
    return SendAction(action);
}

// Linux XP2 RVA 0x2913e10
bool Manager::SendActionFrom(Simulation::Diplomacy::Int sender, GameCore::Diplomacy::Action::Instance action, Simulation::Diplomacy::Id flags) {
    if (sender != action.from) flags |= 2;
    return SendAction(action, flags);
}

// Linux XP2 RVA 0x2912f20
bool Manager::ProcessAction(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, const Simulation::Diplomacy::ActionFields& fields) {
    Simulation::Diplomacy::Id type = 0;
    Simulation::Diplomacy::Load(fields, Simulation::Diplomacy::action_type, type);
    auto action = Simulation::Diplomacy::CreateAction(type, from, to);
    if (!action) return false;
    Simulation::Diplomacy::ReadAction(*action, fields, war_types);
    return ProcessAction(action);
}

} // namespace GameCore::Diplomacy

namespace Simulation::Diplomacy {

namespace {
bool DistinctPlayers(const Deals::Context& game, const GameCore::Diplomacy::Action::Instance& a) {
    return game.Valid(a.from) && game.Valid(a.to) && a.from != a.to;
}

Int Response(const ProposalEffects& effects, const GameCore::Diplomacy::Action::Instance& a) {
    if (!effects.response) throw std::logic_error("missing external action response");
    return effects.response(a, a.from);
}

void ReportResult(const ProposalEffects& effects, const GameCore::Diplomacy::Action::Instance& a, GameCore::Diplomacy::Manager& game, Int value) {
    if (game.IsAI(a.from) && effects.result) effects.result(a, a.to, value);
}

void SetMission(WarContext& world, const GameCore::Diplomacy::Action::Instance& a) {
    auto& actor = world.treaties().relations.player(a.from);
    if (a.type == GameCore::Diplomacy::Action::SetDelegation::action_type) actor.SetHasDelegationAt(a.to, a.enabled, world);
    else actor.SetHasEmbassyAt(a.to, a.enabled, world);
    if (world.contacts) actor.RecheckVisibilityOn(a.to, *world.contacts);
    else if (world.game.recheck_visibility) world.game.recheck_visibility(a.from, a.to);
}

void ChangeAccess(WarContext& world, const GameCore::Diplomacy::Action::Instance& a) {
    if (a.type != GameCore::Diplomacy::Action::SetOpenBorders::action_type) return SetMission(world, a);
    auto& relations = world.treaties().relations;
    relations.player(a.from).SetHasOpenBordersFrom(a.to, a.enabled, relations, world.game.turn);
}

// Delegations, embassies and open borders check affordability only after
// getting a response. Insufficient funds still leave the result at one.
void PaidAction(const ProposalEffects& effects, const GameCore::Diplomacy::Action::Instance& a, GameCore::Diplomacy::Manager& game,
                GameCore::Diplomacy::Statement::Instance (*proposal)(Int, Int), const std::optional<Int>& price) {
    if (a.from == a.to) return;
    auto& world = effects.world;
    if (!a.enabled) return ChangeAccess(world, a);
    const bool human = !game.IsAI(a.to);
    if (human && GameCore::Diplomacy::Action::SetWarState::ShowUI(a)) {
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
void ProposalEffects::SetDelegation(const GameCore::Diplomacy::Action::Instance& a, GameCore::Diplomacy::Manager& game) const {
    PaidAction(*this, a, game, GameCore::Diplomacy::Action::SetDelegation::Create, delegation_cost);
}

// Linux XP2 RVA 0x290edf0
bool ProposalEffects::ValidDelegation(const GameCore::Diplomacy::Action::Instance& a) const {
    return DistinctPlayers(world.game, a) && (!a.enabled || !world.game.AtWar(a.from, a.to));
}

// Linux XP2 RVA 0x290f440
void ProposalEffects::SetEmbassy(const GameCore::Diplomacy::Action::Instance& a, GameCore::Diplomacy::Manager& game) const {
    PaidAction(*this, a, game, GameCore::Diplomacy::Action::SetEmbassy::Create, embassy_cost);
}

// Linux XP2 RVA 0x290f6a0
bool ProposalEffects::ValidEmbassy() const { return true; }

// Linux XP2 RVA 0x290fd40
void ProposalEffects::SetOpenBorders(const GameCore::Diplomacy::Action::Instance& a, GameCore::Diplomacy::Manager& game) const {
    PaidAction(*this, a, game, GameCore::Diplomacy::Action::SetOpenBorders::Create, open_borders_cost);
}

// Linux XP2 RVA 0x290ff50
bool ProposalEffects::ValidOpenBorders(const GameCore::Diplomacy::Action::Instance& a) const {
    return DistinctPlayers(world.game, a) && (!a.enabled || !world.game.AtWar(a.from, a.to));
}

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2aacdc0
void Diplomacy::SetHasDeclaredFriendship(Simulation::Diplomacy::Int other, bool value, GameCore::Game::DiplomaticRelations& relations, Simulation::Diplomacy::Int turn) {
    relations.SetHasDeclaredFriendship(player, other, value, turn);
    if (value && relations.effects.report) relations.effects.report(0x04d49a86, player, other, -1);
}

} // namespace GameCore::Player

namespace Simulation::Diplomacy {

// Linux XP2 RVA 0x290f8d0
void ProposalEffects::SetFriend(const GameCore::Diplomacy::Action::Instance& a, GameCore::Diplomacy::Manager& game) const {
    if (a.from == a.to) return;
    const auto set = [&] {
        auto& r = world.treaties().relations;
        r.player(a.from).SetHasDeclaredFriendship(a.to, a.enabled, r, world.game.turn);
        r.player(a.to).SetHasDeclaredFriendship(a.from, a.enabled, r, world.game.turn);
    };
    if (!a.enabled) return set();
    const bool human = !game.IsAI(a.to);
    if (human && GameCore::Diplomacy::Action::SetWarState::ShowUI(a)) {
        game.RequestSession(GameCore::Diplomacy::Action::SetFriend::Create(a.from, a.to));
        return;
    }
    const Int value = human ? (a.alternate ? 12 : 1) : Response(*this, a);
    if (value == 1) set();
    ReportResult(*this, a, game, value);
}

// Linux XP2 RVA 0x290fa70
bool ProposalEffects::ValidFriend(const GameCore::Diplomacy::Action::Instance& a) const {
    if (!DistinctPlayers(world.game, a)) return false;
    if (!a.enabled) return true;
    if (!valid_action) throw std::logic_error("missing diplomatic action validity");
    return valid_action(a.from, 0xe6955567, a.to);
}

// Linux XP2 RVA 0x290e990
void ProposalEffects::SetAllied() const {}

// Linux XP2 RVA 0x290e9a0
bool ProposalEffects::ValidAllied() const { return true; }

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2aab140
void Diplomacy::RenewAlliance(Simulation::Diplomacy::Int other, GameCore::Game::DiplomaticRelations& relations, Simulation::Diplomacy::Int turn) {
    relations.ResetAllianceDuration(player, other, turn);
}

} // namespace GameCore::Player

namespace Simulation::Diplomacy {

// Linux XP2 RVA 0x290e4e0
void ProposalEffects::Renew(const GameCore::Diplomacy::Action::Instance& a, GameCore::Diplomacy::Manager& game) const {
    if (a.from == a.to || !a.enabled) return;
    const bool human = !game.IsAI(a.to);
    if (human && GameCore::Diplomacy::Action::SetWarState::ShowUI(a)) {
        game.RequestSession(GameCore::Diplomacy::Action::RenewAlliance::Create(a.from, a.to));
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
bool ProposalEffects::ValidRenewal(const GameCore::Diplomacy::Action::Instance& a) const {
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

}

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x29192a0
void Defeat::Process(const Instance& s, const GameCore::Diplomacy::Session::Instance* owner, GameCore::Diplomacy::Manager& game, const Simulation::Diplomacy::ProposalEffects& effects) {
    if (s.GetResponseType() == Simulation::Diplomacy::initial && game.IsAI(s.GetToPlayer())) {
        game.AddStatement(s.GetSessionID(), s.MakeResponse(0, 0xb6fa1284));
        return;
    }
    Simulation::Diplomacy::ProcessBase(s, owner, game, effects.world.report_statement);
}

// Linux XP2 RVA 0x2919740
void Denounce::Process(const Instance& s, const GameCore::Diplomacy::Session::Instance* owner, GameCore::Diplomacy::Manager& game, const Simulation::Diplomacy::ProposalEffects& effects) {
    if (s.GetResponseType() == Simulation::Diplomacy::initial) {
        if (s.GetInitiator() == game.local_player) {
            const auto info = s.GetAiInformation();
            game.SendAction(GameCore::Diplomacy::Action::SetDenounced::Create(s.from, s.to, true, &info), 1);
        }
        if (game.IsAI(s.to)) {
            game.AddStatement(s.session, s.MakeResponse(0, 0xb6fa1284));
            return;
        }
    }
    Simulation::Diplomacy::ProcessBase(s, owner, game, effects.world.report_statement);
}

// Linux XP2 RVA 0x291a3e0
void Greeting::Process(const Instance& s, const GameCore::Diplomacy::Session::Instance* owner, GameCore::Diplomacy::Manager& game, const Simulation::Diplomacy::ProposalEffects& effects) {
    if (s.to == game.local_player) return Simulation::Diplomacy::ProcessBase(s, owner, game, effects.world.report_statement);
    if (s.from != game.local_player) return;
    if (s.response == Simulation::Diplomacy::initial) {
        game.AddStatement(s.session, s.MakeResponse(0));
        return;
    }
    static const std::pair<Simulation::Diplomacy::Id, Simulation::Diplomacy::Id> choices[] = {
        {GameCore::Utilities::MakeHash("CHOICE_DECLARE_FRIENDSHIP"), GameCore::Diplomacy::Action::SetFriend::statement_type},
        {GameCore::Utilities::MakeHash("CHOICE_DIPLOMATIC_DELEGATION"), GameCore::Diplomacy::Action::SetDelegation::statement_type},
        {GameCore::Utilities::MakeHash("CHOICE_RESIDENT_EMBASSY"), GameCore::Diplomacy::Action::SetEmbassy::statement_type},
        {GameCore::Utilities::MakeHash("CHOICE_OPEN_BORDERS"), GameCore::Diplomacy::Action::SetOpenBorders::statement_type},
        {GameCore::Utilities::MakeHash("CHOICE_DENOUNCE"), Denounce::statement_type},
        {GameCore::Utilities::MakeHash("CHOICE_RENEW_ALLIANCE"), GameCore::Diplomacy::Action::RenewAlliance::statement_type}
    };
    for (auto [reply, kind] : choices) {
        if (s.response != reply) continue;
        game.AddStatement(s.session, s.from, kind);
        return;
    }
}

} // namespace GameCore::Diplomacy::Statement

namespace GameCore::Player {

// The bool is ignored in the native player setter, including on the false path.
// Linux XP2 RVA 0x2aaabf0
void Diplomacy::SetHasDenounced(Simulation::Diplomacy::Int other, bool, const Simulation::Diplomacy::ProposalEffects& effects) {
    if (!effects.grievances_for_denouncement) throw std::logic_error("missing denouncement grievances");
    denounced_turn.at(other) = effects.world.game.turn;
    if (effects.denounced) effects.denounced(player, other);
    auto& relations = effects.world.treaties().relations;
    relations.player(other).ApplyGrievancesFromPlayer(player, *effects.grievances_for_denouncement, relations,
        effects.world.game.turn, "LOC_DIPLO_GRIEVANCE_LOG_DENOUNCED");
}

} // namespace GameCore::Player

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x290f080
void SetDenounced::Process(const Instance& a, GameCore::Diplomacy::Manager& game, const Simulation::Diplomacy::ProposalEffects& effects) {
    if (a.from == a.to) return;
    auto& sender = effects.world.treaties().relations.player(a.from);
    sender.SetHasDenounced(a.to, a.enabled, effects);
    if (a.enabled && !game.IsAI(a.to) && SetWarState::ShowUI(a)) {
        const auto info = a.GetAiState();
        game.RequestSession(GameCore::Diplomacy::Statement::Denounce::Create(a.from, a.to, &info));
    }
}

// Linux XP2 RVA 0x290f160
bool SetDenounced::IsValid(const Instance& a, const Simulation::Diplomacy::ProposalEffects& effects) {
    if (!Simulation::Diplomacy::DistinctPlayers(effects.world.game, a)) return false;
    if (!a.enabled) return true;
    if (!effects.valid_action) throw std::logic_error("missing diplomatic action validity");
    return effects.valid_action(a.from, 0xa9b9dcbf, a.to);
}

} // namespace GameCore::Diplomacy::Action

namespace GameCore::Player {

// Linux XP2 RVA 0x2aaef30
void Diplomacy::RecordLastPromiseData(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id kind, Simulation::Diplomacy::Int turn) {
    last_promises[other][kind].turn = turn;
}

} // namespace GameCore::Player

namespace Simulation::Diplomacy {

namespace {
void ChangeFavor(const ProposalEffects& effects, Int player, Int amount, Int reason) {
    auto& congress = *effects.congress.at(player);
    congress.ChangeDiplomaticFavor(amount, reason);
    effects.world.treaties().relations.player(player).favor = congress.favor;
}
} // namespace

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2aaec60
void Diplomacy::AddPromiseData(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id kind, Simulation::Diplomacy::Int turn, bool refused, const Simulation::Diplomacy::ProposalEffects& effects) {
    auto& data = promises[other][kind];
    data.turn = turn;
    data.refused = refused;
    for (auto rule : effects.promise_rules) {
        if (rule.type != kind) continue;
        if (refused) {
            Simulation::Diplomacy::ChangeFavor(effects, player, rule.cost, 9);
            if (rule.grievances_for_refusal)
                ApplyGrievancesFromPlayer(other, rule.grievances_for_refusal, effects.world.treaties().relations,
                    effects.world.game.turn, "LOC_DIPLO_GRIEVANCE_LOG_PROMISE_REFUSED");
        } else {
            Simulation::Diplomacy::ChangeFavor(effects, other, rule.cost, 10);
        }
        break;
    }
    RecordLastPromiseData(other, kind, turn);
}

} // namespace GameCore::Player

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x2910260
void SetPromise::Process(const Instance& a, const GameCore::Diplomacy::Manager& game, const Simulation::Diplomacy::ProposalEffects& effects) {
    const Simulation::Diplomacy::Id kind = Simulation::Diplomacy::Id(a.parameter);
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

} // namespace GameCore::Diplomacy::Action

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x291c280
void Warning::Process(const Instance& s, const GameCore::Diplomacy::Session::Instance* owner, GameCore::Diplomacy::Manager& game, const Simulation::Diplomacy::ProposalEffects& effects) {
    constexpr Simulation::Diplomacy::Id negative = 0x164480cd, decline_and_close = 0x355c730d;
    const auto promise = Simulation::Diplomacy::GetPromiseType(s.type);
    const auto reply = [&](Simulation::Diplomacy::Id value) {
        game.AddStatement(s.session, s.MakeResponse(value, value));
    };
    const auto action = [&](Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, bool refused) {
        return GameCore::Diplomacy::Action::SetPromise::Create(from, to, promise, effects.world.game.turn, refused);
    };

    if (s.response == Simulation::Diplomacy::initial) {
        for (auto rule : effects.promise_rules) {
            if (rule.type != promise) continue;
            Simulation::Diplomacy::ChangeFavor(effects, s.from, Simulation::Diplomacy::Int(0u - Simulation::Diplomacy::Id(rule.cost)), 10);
            break;
        }
        if (!game.IsAI(s.to)) return Simulation::Diplomacy::ProcessBase(s, owner, game, effects.world.report_statement);
        const bool refused = Simulation::Diplomacy::Response(effects, action(s.from, s.to, false)) != 1;
        reply(refused ? negative : Simulation::Diplomacy::positive);
        game.SendAction(action(s.from, s.to, refused), 1);
        return;
    }

    if (game.IsAI(s.from)) return Simulation::Diplomacy::ProcessBase(s, owner, game, effects.world.report_statement);
    if (s.from == s.initiator) {
        game.CloseSession(s.session);
        return;
    }
    if (s.response != Simulation::Diplomacy::positive && s.response != negative && s.response != decline_and_close) return;
    if (s.GetInitiatorType(game) != 0x58446a70) {
        game.CloseSession(s.session);
        return;
    }
    if (s.response == Simulation::Diplomacy::positive) {
        reply(Simulation::Diplomacy::positive);
        game.SendActionFrom(s.from, action(s.to, s.from, false), 1);
    } else if (s.response == decline_and_close) {
        game.SendActionFrom(s.from, action(s.to, s.from, true), 1);
        game.CloseSession(s.session);
    } else if (s.type == 0xfd477c47) {
        auto declaration = DeclareWar::Create(0xeabd49ad, s.from, s.to);
        declaration.SetResponseType(Simulation::Diplomacy::initial);
        declaration.SetInitiator(s.from);
        game.AddStatement(s.session, declaration);
    } else {
        effects.world.treaties().relations.player(s.to).EditBlackboard().ChangeNoPromisesOn(s.from, 1);
        game.SendActionFrom(s.from, action(s.to, s.from, true), 1);
        reply(negative);
    }
}

} // namespace GameCore::Diplomacy::Statement

namespace GameCore::Diplomacy {

void Manager::Dispatch(GameCore::Diplomacy::Statement::Instance& statement, GameCore::Diplomacy::Session::Instance* owner) {
    if (statement.meeting_instance || Simulation::Diplomacy::IsMeeting(statement.type)) {
        if (meetings) return meetings->ProcessMeeting(statement, owner, *this);
        if (process_statement) process_statement(statement, owner);
        return;
    }
    if (statement.type == GameCore::Diplomacy::Statement::Response::statement_type) return GameCore::Diplomacy::Statement::Response::Process(statement, owner);
    if (proposals) {
        if (statement.type == GameCore::Diplomacy::Statement::Defeat::statement_type) return GameCore::Diplomacy::Statement::Defeat::Process(statement, owner, *this, *proposals);
        if (statement.type == GameCore::Diplomacy::Statement::Denounce::statement_type) return GameCore::Diplomacy::Statement::Denounce::Process(statement, owner, *this, *proposals);
        if (statement.type == GameCore::Diplomacy::Statement::Greeting::statement_type) return GameCore::Diplomacy::Statement::Greeting::Process(statement, owner, *this, *proposals);
        if (GameCore::Diplomacy::Statement::Warning::Registered(statement.type)) return GameCore::Diplomacy::Statement::Warning::Process(statement, owner, *this, *proposals);
    }
    if (wars && GameCore::Diplomacy::Statement::DeclareWar::Registered(statement.type)) GameCore::Diplomacy::Statement::DeclareWar::Process(statement, owner, *this, *wars);
    else if (wars && statement.type == GameCore::Diplomacy::Statement::MakePeace::statement_type)
        GameCore::Diplomacy::Statement::ProposeAction::Process(statement, owner, *this, *wars);
    else if (proposals && Simulation::Diplomacy::IsProposal(statement.type) && statement.type != GameCore::Diplomacy::Statement::MakePeace::statement_type)
        GameCore::Diplomacy::Statement::ProposeAction::Process(statement, owner, *this, proposals->world);
    else if (deal_manager && Simulation::DealMessages::IsDeal(statement.type))
        Simulation::DealMessages::Process(statement, owner, *this, *deal_manager);
    else if (process_statement) process_statement(statement, owner);
}

void Manager::Dispatch(const GameCore::Diplomacy::Action::Instance& action) {
    if (proposals) {
        switch (action.type) {
        case GameCore::Diplomacy::Statement::Denounce::statement_type: return GameCore::Diplomacy::Action::SetDenounced::Process(action, *this, *proposals);
        case GameCore::Diplomacy::Action::SetPromise::action_type: return GameCore::Diplomacy::Action::SetPromise::Process(action, *this, *proposals);
        case GameCore::Diplomacy::Action::SetFriend::action_type: return proposals->SetFriend(action, *this);
        case GameCore::Diplomacy::Action::SetDelegation::action_type: return proposals->SetDelegation(action, *this);
        case GameCore::Diplomacy::Action::SetEmbassy::action_type: return proposals->SetEmbassy(action, *this);
        case GameCore::Diplomacy::Action::SetAllied::action_type: return proposals->SetAllied();
        case GameCore::Diplomacy::Action::SetOpenBorders::action_type: return proposals->SetOpenBorders(action, *this);
        case GameCore::Diplomacy::Action::RenewAlliance::action_type: return proposals->Renew(action, *this);
        }
    }
    if (wars && action.type == GameCore::Diplomacy::Action::SetWarState::type) GameCore::Diplomacy::Action::SetWarState::Process(action, *this, *wars);
    else if (meetings && action.type == Simulation::Diplomacy::statement_result) meetings->ProcessResult(action);
    else if (process_action) process_action(action);
}

} // namespace GameCore::Diplomacy

namespace GameCore::Player {

// Linux XP2 RVA 0x2aaa100
bool Diplomacy::HadFriendlyMeeting(Simulation::Diplomacy::Int other) const {
    return friendly_meeting.at(other);
}

// Linux XP2 RVA 0x2aaa120
void Diplomacy::SetHadFriendlyMeeting(Simulation::Diplomacy::Int other, bool value) {
    friendly_meeting.at(other) = value;
}

} // namespace GameCore::Player

namespace Simulation::Diplomacy {

// Linux XP2 RVA 0x29181c0
void ProcessBase(const GameCore::Diplomacy::Statement::Instance& s, const GameCore::Diplomacy::Session::Instance* owner, GameCore::Diplomacy::Manager& game,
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
void MeetingEffects::SendResultAction(const GameCore::Diplomacy::Statement::Instance& s, GameCore::Diplomacy::Manager& game) const {
    game.SendAction(GameCore::Diplomacy::Action::Instance::CreateResult(s));
}

// Linux XP2 RVA 0x2919c60
void MeetingEffects::ProcessMeeting(const GameCore::Diplomacy::Statement::Instance& s, const GameCore::Diplomacy::Session::Instance* owner, GameCore::Diplomacy::Manager& game) const {
    if (s.response == initial || s.from != game.local_player) {
        ProcessBase(s, owner, game, report);
        return;
    }
    if (s.response != positive) return;
    if (s.type == invite || s.type == neutral) {
        auto next = Contact::FirstMeeting::Create(s.type == invite ? visit : exchange, s.to, s.from);
        Contact::FirstMeeting::SetHospitalityCityLocation(next, GameCore::Diplomacy::Statement::FirstMeeting::GetHospitalityCityLocation(s));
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
void MeetingEffects::ProcessResult(const GameCore::Diplomacy::Action::Instance& action) const {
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
void MeetingEffects::ProcessMeetingResult(const GameCore::Diplomacy::Statement::Instance& s) const {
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

} // namespace Simulation::Diplomacy

namespace Simulation::Messages {
namespace {
using Diplomacy::ActionFields;
using Diplomacy::DealFields;
using Diplomacy::Fields;
namespace wire = MessageStream;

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
            if constexpr (std::is_same_v<Collection, Fields>) Diplomacy::Set(fields, key, value);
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

}

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d22d70
DiplomacyStatement::DiplomacyStatement() = default;

// Linux XP2 RVA 0x2d22dc0
DiplomacyStatement::DiplomacyStatement(Simulation::Messages::Id a, Simulation::Messages::Id b, const Simulation::Diplomacy::Fields& input) { Init(a, b, input); }

// Linux XP2 RVA 0x2d22e40
void DiplomacyStatement::Init(Simulation::Messages::Id a, Simulation::Messages::Id b, const Simulation::Diplomacy::Fields& input) {
    from = a;
    to = b;
    fields = input;
}

// Linux XP2 RVA 0x2d22e60
DiplomacyStatement::DiplomacyStatement(const GameCore::Diplomacy::Statement::Instance& s) { Init(s); }

// Linux XP2 RVA 0x2d22ed0
void DiplomacyStatement::Init(const GameCore::Diplomacy::Statement::Instance& s) {
    from = s.from;
    to = s.to;
    Simulation::Diplomacy::WriteStatement(s, fields);
}

// Linux XP2 RVA 0x2d22f10
void DiplomacyStatement::Execute(GameCore::Diplomacy::Manager& game) const {
    game.ProcessStatement(from, to, fields);
    game.ProcessPending();
}

// Linux XP2 RVA 0x2d22f30
void DiplomacyStatement::PutInBufferBody(std::ostream& out) const {
    Simulation::MessageStream::Write(out, from);
    Simulation::MessageStream::Write(out, to);
    Simulation::Messages::WriteFields(out, fields);
}

// Linux XP2 RVA 0x2d22f70
void DiplomacyStatement::SetFromBufferBody(std::istream& in) {
    Simulation::MessageStream::Read(in, from);
    Simulation::MessageStream::Read(in, to);
    Simulation::Messages::ReadFields(in, fields);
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
DiplomacyAction::DiplomacyAction(Simulation::Messages::Id a, Simulation::Messages::Id b, const Simulation::Diplomacy::ActionFields& input) { Init(a, b, input); }

// Linux XP2 RVA 0x2d222d0
void DiplomacyAction::Init(Simulation::Messages::Id a, Simulation::Messages::Id b, const Simulation::Diplomacy::ActionFields& input) {
    from = a;
    to = b;
    fields = input;
}

// Linux XP2 RVA 0x2d222f0
DiplomacyAction::DiplomacyAction(const GameCore::Diplomacy::Action::Instance& action) { Init(action); }

// Linux XP2 RVA 0x2d22360
void DiplomacyAction::Init(const GameCore::Diplomacy::Action::Instance& action) {
    from = action.from;
    to = action.to;
    Simulation::Diplomacy::WriteAction(action, fields);
}

// Linux XP2 RVA 0x2d223a0
void DiplomacyAction::Execute(GameCore::Diplomacy::Manager& game, GameCore::Phase::Processor& processor, Simulation::TurnEffects& effects) const {
    game.ProcessAction(from, to, fields);
    processor.GameUpdate(effects);
}

// Linux XP2 RVA 0x2d223c0
void DiplomacyAction::PutInBufferBody(std::ostream& out) const {
    Simulation::MessageStream::Write(out, from);
    Simulation::MessageStream::Write(out, to);
    Simulation::Messages::WriteFields(out, fields);
}

// Linux XP2 RVA 0x2d22400
void DiplomacyAction::SetFromBufferBody(std::istream& in) {
    Simulation::MessageStream::Read(in, from);
    Simulation::MessageStream::Read(in, to);
    Simulation::Messages::ReadFields(in, fields);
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
DiplomacySession::DiplomacySession(Simulation::Messages::Hash session) { Init(session, 0x3dc84696, -1); }

// Linux XP2 RVA 0x2d22950
void DiplomacySession::Init(Simulation::Messages::Hash session, Simulation::Messages::Hash operation, Simulation::Messages::Id player) {
    id = session;
    command = operation;
    actor = player;
}

// Linux XP2 RVA 0x2d22960
DiplomacySession::DiplomacySession(Simulation::Messages::Hash session, Simulation::Messages::Hash operation, Simulation::Messages::Id player) {
    Init(session, operation, player);
}

// Linux XP2 RVA 0x2d229f0
DiplomacySession::DiplomacySession(Simulation::Messages::Hash operation, const GameCore::Diplomacy::Statement::Instance& source) {
    Init(operation, source);
}

// Linux XP2 RVA 0x2d22a80
void DiplomacySession::Init(Simulation::Messages::Hash operation, const GameCore::Diplomacy::Statement::Instance& source) {
    id = source.session;
    command = operation;
    actor = source.from;
    Simulation::Diplomacy::WriteStatement(source, statement);
}

// Linux XP2 RVA 0x2d22ac0
void DiplomacySession::Execute(GameCore::Diplomacy::Manager& game, GameCore::Phase::Processor& processor, Simulation::TurnEffects& effects) const {
    const auto members = game.GetSessionMemberType(id);
    if (command == Simulation::Diplomacy::restore_command) {
        auto decoded = Simulation::Diplomacy::CreateNoticeStatement(statement, game.war_types);
        if (!decoded) return;
        game.DismissMatching(*decoded);
        if (decoded->to == game.local_player) {
            game.RestoreSession(*decoded);
            game.Process();
        }
        return;
    }
    game.ProcessSession(id, command, actor, parameters);
    if (members != 2 && command == Simulation::Diplomacy::close_command && !processor.GetActiveHumanPlayerCount())
        processor.GameUpdate(effects);
}

// Linux XP2 RVA 0x2d22b90
void DiplomacySession::PutInBufferBody(std::ostream& out) const {
    Simulation::MessageStream::Write(out, id);
    Simulation::MessageStream::Write(out, command);
    Simulation::MessageStream::Write(out, actor);
    Simulation::Messages::WriteFields(out, parameters);
    Simulation::Messages::WriteFields(out, statement);
}

// Linux XP2 RVA 0x2d22be0
void DiplomacySession::SetFromBufferBody(std::istream& in) {
    Simulation::MessageStream::Read(in, id);
    Simulation::MessageStream::Read(in, command);
    Simulation::MessageStream::Read(in, actor);
    Simulation::Messages::ReadFields(in, parameters);
    Simulation::Messages::ReadFields(in, statement);
}

// Linux XP2 RVA 0x2d22c80
std::string_view DiplomacySession::GetInstanceName() { return "DiplomacySession"; }

// Linux XP2 RVA 0x2d22cf0
std::unique_ptr<DiplomacySession> DiplomacySession::CreateMessage() {
    return std::make_unique<DiplomacySession>();
}

// Linux XP2 RVA 0x2d22d60
bool DiplomacySession::GetUnreadiesTurn() const { return false; }

} // namespace GameCore::Messages

namespace Simulation::Messages {

void BindDiplomacy(Manager& queue, GameCore::Diplomacy::Manager& game, GameCore::Phase::Processor& processor,
                   TurnEffects& effects, bool loopback) {
    effects.diplomacy = &game;
    queue.BindMessage<GameCore::Messages::DiplomacyStatement>(GameCore::Messages::DiplomacyStatement::type, Codec{},
        [&](const auto& message) { message.Execute(game); });
    queue.BindMessage<GameCore::Messages::DiplomacyAction>(GameCore::Messages::DiplomacyAction::type, Codec{},
        [&](const auto& message) { message.Execute(game, processor, effects); });
    queue.BindMessage<GameCore::Messages::DiplomacySession>(GameCore::Messages::DiplomacySession::type, Codec{},
        [&](const auto& message) { message.Execute(game, processor, effects); });
    if (!loopback) return;
    auto broadcast = [&](const auto& message) {
        processor.HandleSendTurnUnready(message.GetUnreadiesTurn(), effects, [&](GameCore::Messages::PlayerTurnUnready unready) {
            queue.QueueMessage(processor.local_player, Encode(unready));
        });
        queue.QueueMessage(processor.local_player, Encode(message));
    };
    game.broadcast_statement = [broadcast](const auto& s) { broadcast(GameCore::Messages::DiplomacyStatement{s}); };
    game.broadcast_action = [broadcast](const auto& a, Hash) { broadcast(GameCore::Messages::DiplomacyAction{a}); };
    game.broadcast_command = [broadcast](Hash id, Hash command, Id actor) {
        broadcast(GameCore::Messages::DiplomacySession{id, command, actor});
    };
}

} // namespace Simulation::Messages

namespace GameCore::Diplomacy::Action {

// XP2 pending 0x290e450
void RenewAlliance::Construct(GameCore::Diplomacy::Action::Types::Type eType) {
    /* XP2 assembly
    0x290e450: push   rbx
    0x290e451: mov    rbx,rdi
    0x290e454: call   1f061d0 <GameCore::Diplomacy::Action::Instance::Instance(GameCore::Diplomacy::Action::Types::Type)@plt>
    0x290e459: mov    rax,QWORD PTR [rip+0x12109c8]        # 3b1ee28 <vtable for GameCore::Diplomacy::Action::RenewAlliance+0x5b078>
    0x290e460: add    rax,0x10
    0x290e464: mov    QWORD PTR [rbx],rax
    0x290e467: mov    BYTE PTR [rbx+0x28],0x0
    0x290e46b: pop    rbx
    0x290e46c: ret
    */
    ::xp2::unimplemented(0x290e450);
}

// XP2 pending 0x290e470
void RenewAlliance::ToVariants(::Data::TypedVariantMap & kMap) const {
    /* XP2 assembly
    0x290e470: push   r14
    0x290e472: push   rbx
    0x290e473: push   rax
    0x290e474: mov    rbx,rsi
    0x290e477: mov    r14,rdi
    0x290e47a: call   1e718b0 <GameCore::Diplomacy::Action::Instance::ToVariants(Data::TypedVariantMap&) const@plt>
    0x290e47f: mov    rax,QWORD PTR [rbx]
    0x290e482: mov    rax,QWORD PTR [rax+0x88]
    0x290e489: movzx  edx,BYTE PTR [r14+0x28]
    0x290e48e: mov    esi,0xa653b30
    0x290e493: mov    rdi,rbx
    0x290e496: add    rsp,0x8
    0x290e49a: pop    rbx
    0x290e49b: pop    r14
    0x290e49d: jmp    rax
    */
    ::xp2::unimplemented(0x290e470);
}

// XP2 pending 0x290e4a0
void RenewAlliance::FromVariants(const ::Data::TypedVariantMap & kMap) {
    /* XP2 assembly
    0x290e4a0: push   r14
    0x290e4a2: push   rbx
    0x290e4a3: push   rax
    0x290e4a4: mov    rbx,rsi
    0x290e4a7: mov    r14,rdi
    0x290e4aa: call   1e02290 <GameCore::Diplomacy::Action::Instance::FromVariants(Data::TypedVariantMap const&)@plt>
    0x290e4af: mov    rax,QWORD PTR [rbx]
    0x290e4b2: mov    esi,0xa653b30
    0x290e4b7: mov    rdi,rbx
    0x290e4ba: call   QWORD PTR [rax+0x60]
    0x290e4bd: test   rax,rax
    0x290e4c0: je     290e4ce
    0x290e4c2: mov    rdi,rax
    0x290e4c5: call   1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x290e4ca: mov    BYTE PTR [r14+0x28],al
    0x290e4ce: add    rsp,0x8
    0x290e4d2: pop    rbx
    0x290e4d3: pop    r14
    0x290e4d5: ret
    */
    ::xp2::unimplemented(0x290e4a0);
}

// XP2 pending 0x290e770
GameCore::Diplomacy::Action::Instance * RenewAlliance::Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID) {
    /* XP2 assembly
    0x290e770: push   rbp
    0x290e771: push   r14
    0x290e773: push   rbx
    0x290e774: mov    ebp,edi
    0x290e776: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x290e77b: mov    r14d,eax
    0x290e77e: lea    rdx,[rip+0x620ab1]        # 2f2f236 <typeinfo name for GameCore::Diplomacy::Action::Instance+0x26>
    0x290e785: mov    edi,0x30
    0x290e78a: mov    ecx,0x80
    0x290e78f: mov    r8d,0x33
    0x290e795: xor    r9d,r9d
    0x290e798: mov    esi,r14d
    0x290e79b: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x290e7a0: mov    rbx,rax
    0x290e7a3: mov    rdi,rbx
    0x290e7a6: mov    esi,ebp
    0x290e7a8: call   1f766c0 <GameCore::Diplomacy::Action::RenewAlliance::RenewAlliance(GameCore::Diplomacy::Action::Types::Type)@plt>
    0x290e7ad: mov    rax,rbx
    0x290e7b0: pop    rbx
    0x290e7b1: pop    r14
    0x290e7b3: pop    rbp
    0x290e7b4: ret
    0x290e7b5: mov    rbp,rax
    0x290e7b8: lea    rdx,[rip+0x620a77]        # 2f2f236 <typeinfo name for GameCore::Diplomacy::Action::Instance+0x26>
    0x290e7bf: mov    ecx,0x80
    0x290e7c4: mov    r8d,0x33
    0x290e7ca: xor    r9d,r9d
    0x290e7cd: mov    rdi,rbx
    0x290e7d0: mov    esi,r14d
    0x290e7d3: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x290e7d8: mov    rdi,rbp
    0x290e7db: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x290e770);
}

// XP2 pending 0x290e8e0
void RenewAlliance::Destruct() {
    /* XP2 assembly
    0x290e8e0: push   rbx
    0x290e8e1: mov    rbx,rdi
    0x290e8e4: call   1e37bc0 <GameCore::Diplomacy::Action::Instance::~Instance()@plt>
    0x290e8e9: mov    rdi,rbx
    0x290e8ec: pop    rbx
    0x290e8ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x290e8e0);
}

// XP2 pending 0x290e900
void SetAllied::Construct(GameCore::Diplomacy::Action::Types::Type eType) {
    /* XP2 assembly
    0x290e900: push   rbx
    0x290e901: mov    rbx,rdi
    0x290e904: call   1f061d0 <GameCore::Diplomacy::Action::Instance::Instance(GameCore::Diplomacy::Action::Types::Type)@plt>
    0x290e909: mov    rax,QWORD PTR [rip+0x11ffde8]        # 3b0e6f8 <vtable for GameCore::Diplomacy::Action::SetAllied+0x4a8d8>
    0x290e910: add    rax,0x10
    0x290e914: mov    QWORD PTR [rbx],rax
    0x290e917: mov    BYTE PTR [rbx+0x28],0x0
    0x290e91b: pop    rbx
    0x290e91c: ret
    */
    ::xp2::unimplemented(0x290e900);
}

// XP2 pending 0x290e920
void SetAllied::ToVariants(::Data::TypedVariantMap & kMap) const {
    /* XP2 assembly
    0x290e920: push   r14
    0x290e922: push   rbx
    0x290e923: push   rax
    0x290e924: mov    rbx,rsi
    0x290e927: mov    r14,rdi
    0x290e92a: call   1e718b0 <GameCore::Diplomacy::Action::Instance::ToVariants(Data::TypedVariantMap&) const@plt>
    0x290e92f: mov    rax,QWORD PTR [rbx]
    0x290e932: mov    rax,QWORD PTR [rax+0x88]
    0x290e939: movzx  edx,BYTE PTR [r14+0x28]
    0x290e93e: mov    esi,0xa653b30
    0x290e943: mov    rdi,rbx
    0x290e946: add    rsp,0x8
    0x290e94a: pop    rbx
    0x290e94b: pop    r14
    0x290e94d: jmp    rax
    */
    ::xp2::unimplemented(0x290e920);
}

// XP2 pending 0x290e950
void SetAllied::FromVariants(const ::Data::TypedVariantMap & kMap) {
    /* XP2 assembly
    0x290e950: push   r14
    0x290e952: push   rbx
    0x290e953: push   rax
    0x290e954: mov    rbx,rsi
    0x290e957: mov    r14,rdi
    0x290e95a: call   1e02290 <GameCore::Diplomacy::Action::Instance::FromVariants(Data::TypedVariantMap const&)@plt>
    0x290e95f: mov    rax,QWORD PTR [rbx]
    0x290e962: mov    esi,0xa653b30
    0x290e967: mov    rdi,rbx
    0x290e96a: call   QWORD PTR [rax+0x60]
    0x290e96d: test   rax,rax
    0x290e970: je     290e97e
    0x290e972: mov    rdi,rax
    0x290e975: call   1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x290e97a: mov    BYTE PTR [r14+0x28],al
    0x290e97e: add    rsp,0x8
    0x290e982: pop    rbx
    0x290e983: pop    r14
    0x290e985: ret
    */
    ::xp2::unimplemented(0x290e950);
}

// XP2 pending 0x290e9b0
GameCore::Diplomacy::Action::Instance * SetAllied::Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID) {
    /* XP2 assembly
    0x290e9b0: push   rbp
    0x290e9b1: push   r14
    0x290e9b3: push   rbx
    0x290e9b4: mov    ebp,edi
    0x290e9b6: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x290e9bb: mov    r14d,eax
    0x290e9be: lea    rdx,[rip+0x6208f7]        # 2f2f2bc <typeinfo name for GameCore::Diplomacy::Action::RenewAlliance+0x2c>
    0x290e9c5: mov    edi,0x30
    0x290e9ca: mov    ecx,0x63
    0x290e9cf: mov    r8d,0x33
    0x290e9d5: xor    r9d,r9d
    0x290e9d8: mov    esi,r14d
    0x290e9db: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x290e9e0: mov    rbx,rax
    0x290e9e3: mov    rdi,rbx
    0x290e9e6: mov    esi,ebp
    0x290e9e8: call   1f3ba90 <GameCore::Diplomacy::Action::SetAllied::SetAllied(GameCore::Diplomacy::Action::Types::Type)@plt>
    0x290e9ed: mov    rax,rbx
    0x290e9f0: pop    rbx
    0x290e9f1: pop    r14
    0x290e9f3: pop    rbp
    0x290e9f4: ret
    0x290e9f5: mov    rbp,rax
    0x290e9f8: lea    rdx,[rip+0x6208bd]        # 2f2f2bc <typeinfo name for GameCore::Diplomacy::Action::RenewAlliance+0x2c>
    0x290e9ff: mov    ecx,0x63
    0x290ea04: mov    r8d,0x33
    0x290ea0a: xor    r9d,r9d
    0x290ea0d: mov    rdi,rbx
    0x290ea10: mov    esi,r14d
    0x290ea13: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x290ea18: mov    rdi,rbp
    0x290ea1b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x290e9b0);
}

// XP2 pending 0x290eae0
void SetAllied::Destruct() {
    /* XP2 assembly
    0x290eae0: push   rbx
    0x290eae1: mov    rbx,rdi
    0x290eae4: call   1e37bc0 <GameCore::Diplomacy::Action::Instance::~Instance()@plt>
    0x290eae9: mov    rdi,rbx
    0x290eaec: pop    rbx
    0x290eaed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x290eae0);
}

// XP2 pending 0x290eb00
void SetDelegation::Construct(GameCore::Diplomacy::Action::Types::Type eType) {
    /* XP2 assembly
    0x290eb00: push   rbx
    0x290eb01: mov    rbx,rdi
    0x290eb04: call   1f061d0 <GameCore::Diplomacy::Action::Instance::Instance(GameCore::Diplomacy::Action::Types::Type)@plt>
    0x290eb09: mov    rax,QWORD PTR [rip+0x120ec88]        # 3b1d798 <vtable for GameCore::Diplomacy::Action::SetDelegation+0x59908>
    0x290eb10: add    rax,0x10
    0x290eb14: mov    QWORD PTR [rbx],rax
    0x290eb17: mov    BYTE PTR [rbx+0x28],0x0
    0x290eb1b: pop    rbx
    0x290eb1c: ret
    */
    ::xp2::unimplemented(0x290eb00);
}

// XP2 pending 0x290eea0
GameCore::Diplomacy::Action::Instance * SetDelegation::Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID) {
    /* XP2 assembly
    0x290eea0: push   rbp
    0x290eea1: push   r14
    0x290eea3: push   rbx
    0x290eea4: mov    ebp,edi
    0x290eea6: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x290eeab: mov    r14d,eax
    0x290eeae: lea    rdx,[rip+0x620492]        # 2f2f347 <typeinfo name for GameCore::Diplomacy::Action::SetAllied+0x27>
    0x290eeb5: mov    edi,0x30
    0x290eeba: mov    ecx,0x7c
    0x290eebf: mov    r8d,0x33
    0x290eec5: xor    r9d,r9d
    0x290eec8: mov    esi,r14d
    0x290eecb: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x290eed0: mov    rbx,rax
    0x290eed3: mov    rdi,rbx
    0x290eed6: mov    esi,ebp
    0x290eed8: call   1e04610 <GameCore::Diplomacy::Action::SetDelegation::SetDelegation(GameCore::Diplomacy::Action::Types::Type)@plt>
    0x290eedd: mov    rax,rbx
    0x290eee0: pop    rbx
    0x290eee1: pop    r14
    0x290eee3: pop    rbp
    0x290eee4: ret
    0x290eee5: mov    rbp,rax
    0x290eee8: lea    rdx,[rip+0x620458]        # 2f2f347 <typeinfo name for GameCore::Diplomacy::Action::SetAllied+0x27>
    0x290eeef: mov    ecx,0x7c
    0x290eef4: mov    r8d,0x33
    0x290eefa: xor    r9d,r9d
    0x290eefd: mov    rdi,rbx
    0x290ef00: mov    esi,r14d
    0x290ef03: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x290ef08: mov    rdi,rbp
    0x290ef0b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x290eea0);
}

// XP2 pending 0x290efd0
void SetDelegation::Destruct() {
    /* XP2 assembly
    0x290efd0: push   rbx
    0x290efd1: mov    rbx,rdi
    0x290efd4: call   1e37bc0 <GameCore::Diplomacy::Action::Instance::~Instance()@plt>
    0x290efd9: mov    rdi,rbx
    0x290efdc: pop    rbx
    0x290efdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x290efd0);
}

// XP2 pending 0x290f010
void SetDenounced::ToVariants(::Data::TypedVariantMap & kMap) const {
    /* XP2 assembly
    0x290f010: push   r14
    0x290f012: push   rbx
    0x290f013: push   rax
    0x290f014: mov    rbx,rsi
    0x290f017: mov    r14,rdi
    0x290f01a: call   1e718b0 <GameCore::Diplomacy::Action::Instance::ToVariants(Data::TypedVariantMap&) const@plt>
    0x290f01f: mov    rax,QWORD PTR [rbx]
    0x290f022: mov    rax,QWORD PTR [rax+0x88]
    0x290f029: movzx  edx,BYTE PTR [r14+0x28]
    0x290f02e: mov    esi,0xa653b30
    0x290f033: mov    rdi,rbx
    0x290f036: add    rsp,0x8
    0x290f03a: pop    rbx
    0x290f03b: pop    r14
    0x290f03d: jmp    rax
    */
    ::xp2::unimplemented(0x290f010);
}

// XP2 pending 0x290f040
void SetDenounced::FromVariants(const ::Data::TypedVariantMap & kMap) {
    /* XP2 assembly
    0x290f040: push   r14
    0x290f042: push   rbx
    0x290f043: push   rax
    0x290f044: mov    rbx,rsi
    0x290f047: mov    r14,rdi
    0x290f04a: call   1e02290 <GameCore::Diplomacy::Action::Instance::FromVariants(Data::TypedVariantMap const&)@plt>
    0x290f04f: mov    rax,QWORD PTR [rbx]
    0x290f052: mov    esi,0xa653b30
    0x290f057: mov    rdi,rbx
    0x290f05a: call   QWORD PTR [rax+0x60]
    0x290f05d: test   rax,rax
    0x290f060: je     290f06e
    0x290f062: mov    rdi,rax
    0x290f065: call   1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x290f06a: mov    BYTE PTR [r14+0x28],al
    0x290f06e: add    rsp,0x8
    0x290f072: pop    rbx
    0x290f073: pop    r14
    0x290f075: ret
    */
    ::xp2::unimplemented(0x290f040);
}

// XP2 pending 0x290f390
void SetDenounced::Destruct() {
    /* XP2 assembly
    0x290f390: push   rbx
    0x290f391: mov    rbx,rdi
    0x290f394: call   1e37bc0 <GameCore::Diplomacy::Action::Instance::~Instance()@plt>
    0x290f399: mov    rdi,rbx
    0x290f39c: pop    rbx
    0x290f39d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x290f390);
}

// XP2 pending 0x290f3b0
void SetEmbassy::Construct(GameCore::Diplomacy::Action::Types::Type eType) {
    /* XP2 assembly
    0x290f3b0: push   rbx
    0x290f3b1: mov    rbx,rdi
    0x290f3b4: call   1f061d0 <GameCore::Diplomacy::Action::Instance::Instance(GameCore::Diplomacy::Action::Types::Type)@plt>
    0x290f3b9: mov    rax,QWORD PTR [rip+0x1209208]        # 3b185c8 <vtable for GameCore::Diplomacy::Action::SetEmbassy+0x54658>
    0x290f3c0: add    rax,0x10
    0x290f3c4: mov    QWORD PTR [rbx],rax
    0x290f3c7: mov    BYTE PTR [rbx+0x28],0x0
    0x290f3cb: pop    rbx
    0x290f3cc: ret
    */
    ::xp2::unimplemented(0x290f3b0);
}

// XP2 pending 0x290f3d0
void SetEmbassy::ToVariants(::Data::TypedVariantMap & kMap) const {
    /* XP2 assembly
    0x290f3d0: push   r14
    0x290f3d2: push   rbx
    0x290f3d3: push   rax
    0x290f3d4: mov    rbx,rsi
    0x290f3d7: mov    r14,rdi
    0x290f3da: call   1e718b0 <GameCore::Diplomacy::Action::Instance::ToVariants(Data::TypedVariantMap&) const@plt>
    0x290f3df: mov    rax,QWORD PTR [rbx]
    0x290f3e2: mov    rax,QWORD PTR [rax+0x88]
    0x290f3e9: movzx  edx,BYTE PTR [r14+0x28]
    0x290f3ee: mov    esi,0xa653b30
    0x290f3f3: mov    rdi,rbx
    0x290f3f6: add    rsp,0x8
    0x290f3fa: pop    rbx
    0x290f3fb: pop    r14
    0x290f3fd: jmp    rax
    */
    ::xp2::unimplemented(0x290f3d0);
}

// XP2 pending 0x290f400
void SetEmbassy::FromVariants(const ::Data::TypedVariantMap & kMap) {
    /* XP2 assembly
    0x290f400: push   r14
    0x290f402: push   rbx
    0x290f403: push   rax
    0x290f404: mov    rbx,rsi
    0x290f407: mov    r14,rdi
    0x290f40a: call   1e02290 <GameCore::Diplomacy::Action::Instance::FromVariants(Data::TypedVariantMap const&)@plt>
    0x290f40f: mov    rax,QWORD PTR [rbx]
    0x290f412: mov    esi,0xa653b30
    0x290f417: mov    rdi,rbx
    0x290f41a: call   QWORD PTR [rax+0x60]
    0x290f41d: test   rax,rax
    0x290f420: je     290f42e
    0x290f422: mov    rdi,rax
    0x290f425: call   1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x290f42a: mov    BYTE PTR [r14+0x28],al
    0x290f42e: add    rsp,0x8
    0x290f432: pop    rbx
    0x290f433: pop    r14
    0x290f435: ret
    */
    ::xp2::unimplemented(0x290f400);
}

// XP2 pending 0x290f6b0
GameCore::Diplomacy::Action::Instance * SetEmbassy::Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID) {
    /* XP2 assembly
    0x290f6b0: push   rbp
    0x290f6b1: push   r14
    0x290f6b3: push   rbx
    0x290f6b4: mov    ebp,edi
    0x290f6b6: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x290f6bb: mov    r14d,eax
    0x290f6be: lea    rdx,[rip+0x61fda6]        # 2f2f46b <typeinfo name for GameCore::Diplomacy::Action::SetDenounced+0x2b>
    0x290f6c5: mov    edi,0x30
    0x290f6ca: mov    ecx,0x6f
    0x290f6cf: mov    r8d,0x33
    0x290f6d5: xor    r9d,r9d
    0x290f6d8: mov    esi,r14d
    0x290f6db: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x290f6e0: mov    rbx,rax
    0x290f6e3: mov    rdi,rbx
    0x290f6e6: mov    esi,ebp
    0x290f6e8: call   1e3bcb0 <GameCore::Diplomacy::Action::SetEmbassy::SetEmbassy(GameCore::Diplomacy::Action::Types::Type)@plt>
    0x290f6ed: mov    rax,rbx
    0x290f6f0: pop    rbx
    0x290f6f1: pop    r14
    0x290f6f3: pop    rbp
    0x290f6f4: ret
    0x290f6f5: mov    rbp,rax
    0x290f6f8: lea    rdx,[rip+0x61fd6c]        # 2f2f46b <typeinfo name for GameCore::Diplomacy::Action::SetDenounced+0x2b>
    0x290f6ff: mov    ecx,0x6f
    0x290f704: mov    r8d,0x33
    0x290f70a: xor    r9d,r9d
    0x290f70d: mov    rdi,rbx
    0x290f710: mov    esi,r14d
    0x290f713: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x290f718: mov    rdi,rbp
    0x290f71b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x290f6b0);
}

// XP2 pending 0x290f7e0
void SetEmbassy::Destruct() {
    /* XP2 assembly
    0x290f7e0: push   rbx
    0x290f7e1: mov    rbx,rdi
    0x290f7e4: call   1e37bc0 <GameCore::Diplomacy::Action::Instance::~Instance()@plt>
    0x290f7e9: mov    rdi,rbx
    0x290f7ec: pop    rbx
    0x290f7ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x290f7e0);
}

// XP2 pending 0x290f800
void SetFriend::Construct(GameCore::Diplomacy::Action::Types::Type eType) {
    /* XP2 assembly
    0x290f800: push   rbx
    0x290f801: mov    rbx,rdi
    0x290f804: call   1f061d0 <GameCore::Diplomacy::Action::Instance::Instance(GameCore::Diplomacy::Action::Types::Type)@plt>
    0x290f809: mov    rax,QWORD PTR [rip+0x11facb0]        # 3b0a4c0 <vtable for GameCore::Diplomacy::Action::SetFriend+0x464e0>
    0x290f810: add    rax,0x10
    0x290f814: mov    QWORD PTR [rbx],rax
    0x290f817: mov    WORD PTR [rbx+0x28],0x0
    0x290f81d: pop    rbx
    0x290f81e: ret
    */
    ::xp2::unimplemented(0x290f800);
}

// XP2 pending 0x290fb30
GameCore::Diplomacy::Action::Instance * SetFriend::Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID) {
    /* XP2 assembly
    0x290fb30: push   rbp
    0x290fb31: push   r14
    0x290fb33: push   rbx
    0x290fb34: mov    ebp,edi
    0x290fb36: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x290fb3b: mov    r14d,eax
    0x290fb3e: lea    rdx,[rip+0x61f9b4]        # 2f2f4f9 <typeinfo name for GameCore::Diplomacy::Action::SetEmbassy+0x29>
    0x290fb45: mov    edi,0x30
    0x290fb4a: mov    ecx,0x76
    0x290fb4f: mov    r8d,0x33
    0x290fb55: xor    r9d,r9d
    0x290fb58: mov    esi,r14d
    0x290fb5b: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x290fb60: mov    rbx,rax
    0x290fb63: mov    rdi,rbx
    0x290fb66: mov    esi,ebp
    0x290fb68: call   1f1d180 <GameCore::Diplomacy::Action::SetFriend::SetFriend(GameCore::Diplomacy::Action::Types::Type)@plt>
    0x290fb6d: mov    rax,rbx
    0x290fb70: pop    rbx
    0x290fb71: pop    r14
    0x290fb73: pop    rbp
    0x290fb74: ret
    0x290fb75: mov    rbp,rax
    0x290fb78: lea    rdx,[rip+0x61f97a]        # 2f2f4f9 <typeinfo name for GameCore::Diplomacy::Action::SetEmbassy+0x29>
    0x290fb7f: mov    ecx,0x76
    0x290fb84: mov    r8d,0x33
    0x290fb8a: xor    r9d,r9d
    0x290fb8d: mov    rdi,rbx
    0x290fb90: mov    esi,r14d
    0x290fb93: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x290fb98: mov    rdi,rbp
    0x290fb9b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x290fb30);
}

// XP2 pending 0x290fc90
void SetFriend::Destruct() {
    /* XP2 assembly
    0x290fc90: push   rbx
    0x290fc91: mov    rbx,rdi
    0x290fc94: call   1e37bc0 <GameCore::Diplomacy::Action::Instance::~Instance()@plt>
    0x290fc99: mov    rdi,rbx
    0x290fc9c: pop    rbx
    0x290fc9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x290fc90);
}

// XP2 pending 0x290fcb0
void SetOpenBorders::Construct(GameCore::Diplomacy::Action::Types::Type eType) {
    /* XP2 assembly
    0x290fcb0: push   rbx
    0x290fcb1: mov    rbx,rdi
    0x290fcb4: call   1f061d0 <GameCore::Diplomacy::Action::Instance::Instance(GameCore::Diplomacy::Action::Types::Type)@plt>
    0x290fcb9: mov    rax,QWORD PTR [rip+0x1211fc8]        # 3b21c88 <vtable for GameCore::Diplomacy::Action::SetOpenBorders+0x5dc38>
    0x290fcc0: add    rax,0x10
    0x290fcc4: mov    QWORD PTR [rbx],rax
    0x290fcc7: mov    BYTE PTR [rbx+0x28],0x0
    0x290fccb: pop    rbx
    0x290fccc: ret
    */
    ::xp2::unimplemented(0x290fcb0);
}

// XP2 pending 0x290fcd0
void SetOpenBorders::ToVariants(::Data::TypedVariantMap & kMap) const {
    /* XP2 assembly
    0x290fcd0: push   r14
    0x290fcd2: push   rbx
    0x290fcd3: push   rax
    0x290fcd4: mov    rbx,rsi
    0x290fcd7: mov    r14,rdi
    0x290fcda: call   1e718b0 <GameCore::Diplomacy::Action::Instance::ToVariants(Data::TypedVariantMap&) const@plt>
    0x290fcdf: mov    rax,QWORD PTR [rbx]
    0x290fce2: mov    rax,QWORD PTR [rax+0x88]
    0x290fce9: movzx  edx,BYTE PTR [r14+0x28]
    0x290fcee: mov    esi,0xa653b30
    0x290fcf3: mov    rdi,rbx
    0x290fcf6: add    rsp,0x8
    0x290fcfa: pop    rbx
    0x290fcfb: pop    r14
    0x290fcfd: jmp    rax
    */
    ::xp2::unimplemented(0x290fcd0);
}

// XP2 pending 0x290fd00
void SetOpenBorders::FromVariants(const ::Data::TypedVariantMap & kMap) {
    /* XP2 assembly
    0x290fd00: push   r14
    0x290fd02: push   rbx
    0x290fd03: push   rax
    0x290fd04: mov    rbx,rsi
    0x290fd07: mov    r14,rdi
    0x290fd0a: call   1e02290 <GameCore::Diplomacy::Action::Instance::FromVariants(Data::TypedVariantMap const&)@plt>
    0x290fd0f: mov    rax,QWORD PTR [rbx]
    0x290fd12: mov    esi,0xa653b30
    0x290fd17: mov    rdi,rbx
    0x290fd1a: call   QWORD PTR [rax+0x60]
    0x290fd1d: test   rax,rax
    0x290fd20: je     290fd2e
    0x290fd22: mov    rdi,rax
    0x290fd25: call   1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x290fd2a: mov    BYTE PTR [r14+0x28],al
    0x290fd2e: add    rsp,0x8
    0x290fd32: pop    rbx
    0x290fd33: pop    r14
    0x290fd35: ret
    */
    ::xp2::unimplemented(0x290fd00);
}

// XP2 pending 0x2910000
GameCore::Diplomacy::Action::Instance * SetOpenBorders::Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID) {
    /* XP2 assembly
    0x2910000: push   rbp
    0x2910001: push   r14
    0x2910003: push   rbx
    0x2910004: mov    ebp,edi
    0x2910006: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x291000b: mov    r14d,eax
    0x291000e: lea    rdx,[rip+0x61f582]        # 2f2f597 <typeinfo name for GameCore::Diplomacy::Action::SetFriend+0x27>
    0x2910015: mov    edi,0x30
    0x291001a: mov    ecx,0x79
    0x291001f: mov    r8d,0x33
    0x2910025: xor    r9d,r9d
    0x2910028: mov    esi,r14d
    0x291002b: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2910030: mov    rbx,rax
    0x2910033: mov    rdi,rbx
    0x2910036: mov    esi,ebp
    0x2910038: call   1ee2940 <GameCore::Diplomacy::Action::SetOpenBorders::SetOpenBorders(GameCore::Diplomacy::Action::Types::Type)@plt>
    0x291003d: mov    rax,rbx
    0x2910040: pop    rbx
    0x2910041: pop    r14
    0x2910043: pop    rbp
    0x2910044: ret
    0x2910045: mov    rbp,rax
    0x2910048: lea    rdx,[rip+0x61f548]        # 2f2f597 <typeinfo name for GameCore::Diplomacy::Action::SetFriend+0x27>
    0x291004f: mov    ecx,0x79
    0x2910054: mov    r8d,0x33
    0x291005a: xor    r9d,r9d
    0x291005d: mov    rdi,rbx
    0x2910060: mov    esi,r14d
    0x2910063: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2910068: mov    rdi,rbp
    0x291006b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2910000);
}

// XP2 pending 0x2910130
void SetOpenBorders::Destruct() {
    /* XP2 assembly
    0x2910130: push   rbx
    0x2910131: mov    rbx,rdi
    0x2910134: call   1e37bc0 <GameCore::Diplomacy::Action::Instance::~Instance()@plt>
    0x2910139: mov    rdi,rbx
    0x291013c: pop    rbx
    0x291013d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2910130);
}

// XP2 pending 0x2910580
void SetPromise::Destruct() {
    /* XP2 assembly
    0x2910580: push   rbx
    0x2910581: mov    rbx,rdi
    0x2910584: call   1e37bc0 <GameCore::Diplomacy::Action::Instance::~Instance()@plt>
    0x2910589: mov    rdi,rbx
    0x291058c: pop    rbx
    0x291058d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2910580);
}

// XP2 pending 0x29110c0
// XP2 pending 0x29110f0
void StatementResult::Destruct() {
    /* XP2 assembly
    0x29110c0: push   rbx
    0x29110c1: mov    rbx,rdi
    0x29110c4: mov    rax,QWORD PTR [rip+0x1203fed]        # 3b150b8 <vtable for GameCore::Diplomacy::Action::StatementResult+0x50f18>
    0x29110cb: add    rax,0x10
    0x29110cf: mov    QWORD PTR [rbx],rax
    0x29110d2: lea    rdi,[rbx+0x28]
    0x29110d6: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x29110db: mov    rdi,rbx
    0x29110de: pop    rbx
    0x29110df: jmp    1e37bc0 <GameCore::Diplomacy::Action::Instance::~Instance()@plt>
    */
    /* XP2 assembly
    0x29110f0: push   rbx
    0x29110f1: mov    rbx,rdi
    0x29110f4: call   1e2d000 <GameCore::Diplomacy::Action::StatementResult::~StatementResult()@plt>
    0x29110f9: mov    rdi,rbx
    0x29110fc: pop    rbx
    0x29110fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x29110c0);
}

} // namespace GameCore::Diplomacy::Action

namespace GameCore::Diplomacy::Statement {

// XP2 pending 0x2919330
bool Defeat::GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const {
    /* XP2 assembly
    0x2919330: mov    r8,rdx
    0x2919333: mov    rcx,rsi
    0x2919336: mov    rdx,QWORD PTR [rdi]
    0x2919339: mov    rax,QWORD PTR [rdx+0x68]
    0x291933d: lea    rsi,[rip+0x582ea8]        # 2e9c1ec <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6abc>
    0x2919344: mov    rdx,rcx
    0x2919347: mov    rcx,r8
    0x291934a: jmp    rax
    */
    ::xp2::unimplemented(0x2919330);
}

// XP2 pending 0x29194c0
void Defeat::Destruct() {
    /* XP2 assembly
    0x29194c0: push   rbx
    0x29194c1: mov    rbx,rdi
    0x29194c4: call   1facf10 <GameCore::Diplomacy::Statement::Instance::~Instance()@plt>
    0x29194c9: mov    rdi,rbx
    0x29194cc: pop    rbx
    0x29194cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x29194c0);
}

// XP2 pending 0x2919820
bool Denounce::GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const {
    /* XP2 assembly
    0x2919820: mov    r8,rdx
    0x2919823: mov    rcx,rsi
    0x2919826: mov    rdx,QWORD PTR [rdi]
    0x2919829: mov    rax,QWORD PTR [rdx+0x68]
    0x291982d: lea    rsi,[rip+0x616c94]        # 2f304c8 <typeinfo name for GameCore::Diplomacy::Statement::FirstMeeting+0x98>
    0x2919834: mov    rdx,rcx
    0x2919837: mov    rcx,r8
    0x291983a: jmp    rax
    */
    ::xp2::unimplemented(0x2919820);
}

// XP2 pending 0x29199c0
void Denounce::Destruct() {
    /* XP2 assembly
    0x29199c0: push   rbx
    0x29199c1: mov    rbx,rdi
    0x29199c4: call   1facf10 <GameCore::Diplomacy::Statement::Instance::~Instance()@plt>
    0x29199c9: mov    rdi,rbx
    0x29199cc: pop    rbx
    0x29199cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x29199c0);
}

// XP2 pending 0x291a180
bool FirstMeeting::GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const {
    /* XP2 assembly
    0x291a180: push   r15
    0x291a182: push   r14
    0x291a184: push   r12
    0x291a186: push   rbx
    0x291a187: sub    rsp,0x88
    0x291a18e: mov    r15,rdx
    0x291a191: mov    rbx,rsi
    0x291a194: mov    r14,rdi
    0x291a197: lea    rsi,[rip+0x6161ca]        # 2f30368 <typeinfo name for GameCore::Diplomacy::Statement::Embassy+0x28>
    0x291a19e: lea    r12,[rsp+0x8]
    0x291a1a3: mov    rdi,r12
    0x291a1a6: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x291a1ab: mov    rdi,rbx
    0x291a1ae: mov    rsi,r12
    0x291a1b1: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x291a1b6: lea    rdi,[rsp+0x8]
    0x291a1bb: call   1e2f960 <Localization::String::~String()@plt>
    0x291a1c0: lea    rsi,[rip+0x6161d7]        # 2f3039e <typeinfo name for GameCore::Diplomacy::Statement::Embassy+0x5e>
    0x291a1c7: lea    rbx,[rsp+0x8]
    0x291a1cc: mov    rdi,rbx
    0x291a1cf: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x291a1d4: mov    rdi,r15
    0x291a1d7: mov    rsi,rbx
    0x291a1da: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x291a1df: lea    rdi,[rsp+0x8]
    0x291a1e4: call   1e2f960 <Localization::String::~String()@plt>
    0x291a1e9: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x291a1ee: mov    rbx,rax
    0x291a1f1: mov    rdi,r14
    0x291a1f4: call   1f70bb0 <GameCore::Diplomacy::Statement::Instance::GetFromPlayer() const@plt>
    0x291a1f9: mov    rdi,rbx
    0x291a1fc: mov    esi,eax
    0x291a1fe: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x291a203: mov    rdi,rax
    0x291a206: call   1fb9280 <GameCore::Configuration::Player::Instance::GetCivilizationDescription() const@plt>
    0x291a20b: mov    rdi,r15
    0x291a20e: mov    rsi,rax
    0x291a211: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x291a216: mov    al,0x1
    0x291a218: add    rsp,0x88
    0x291a21f: pop    rbx
    0x291a220: pop    r12
    0x291a222: pop    r14
    0x291a224: pop    r15
    0x291a226: ret
    0x291a227: jmp    291a229
    0x291a229: mov    rbx,rax
    0x291a22c: lea    rdi,[rsp+0x8]
    0x291a231: call   1e2f960 <Localization::String::~String()@plt>
    0x291a236: mov    rdi,rbx
    0x291a239: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x291a180);
}

// XP2 pending 0x291a3a0
void FirstMeeting::Destruct() {
    /* XP2 assembly
    0x291a3a0: push   rbx
    0x291a3a1: mov    rbx,rdi
    0x291a3a4: call   1facf10 <GameCore::Diplomacy::Statement::Instance::~Instance()@plt>
    0x291a3a9: mov    rdi,rbx
    0x291a3ac: pop    rbx
    0x291a3ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x291a3a0);
}

// XP2 pending 0x291a5c0
bool Greeting::GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const {
    /* XP2 assembly
    0x291a5c0: xor    eax,eax
    0x291a5c2: ret
    */
    ::xp2::unimplemented(0x291a5c0);
}

// XP2 pending 0x291a6d0
void Greeting::Destruct() {
    /* XP2 assembly
    0x291a6d0: push   rbx
    0x291a6d1: mov    rbx,rdi
    0x291a6d4: call   1facf10 <GameCore::Diplomacy::Statement::Instance::~Instance()@plt>
    0x291a6d9: mov    rdi,rbx
    0x291a6dc: pop    rbx
    0x291a6dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x291a6d0);
}

// XP2 pending 0x291c0a0
bool Response::GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const {
    /* XP2 assembly
    0x291c0a0: xor    eax,eax
    0x291c0a2: ret
    */
    ::xp2::unimplemented(0x291c0a0);
}

// XP2 pending 0x291c1e0
void Response::Destruct() {
    /* XP2 assembly
    0x291c1e0: push   rbx
    0x291c1e1: mov    rbx,rdi
    0x291c1e4: call   1facf10 <GameCore::Diplomacy::Statement::Instance::~Instance()@plt>
    0x291c1e9: mov    rdi,rbx
    0x291c1ec: pop    rbx
    0x291c1ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x291c1e0);
}

// XP2 pending 0x291c7d0
bool Warning::GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const {
    /* XP2 assembly
    0x291c7d0: push   r15
    0x291c7d2: push   r14
    0x291c7d4: push   rbx
    0x291c7d5: mov    r14,rdx
    0x291c7d8: mov    r15,rsi
    0x291c7db: mov    rbx,rdi
    0x291c7de: call   1f9d830 <GameCore::Diplomacy::Statement::Instance::GetType() const@plt>
    0x291c7e3: cmp    eax,0xbdc2fdab
    0x291c7e8: je     291c853
    0x291c7ea: mov    rdi,rbx
    0x291c7ed: call   1f9d830 <GameCore::Diplomacy::Statement::Instance::GetType() const@plt>
    0x291c7f2: cmp    eax,0xfd477c47
    0x291c7f7: je     291c853
    0x291c7f9: mov    rdi,rbx
    0x291c7fc: call   1f9d830 <GameCore::Diplomacy::Statement::Instance::GetType() const@plt>
    0x291c801: cmp    eax,0x20592d83
    0x291c806: je     291c853
    0x291c808: mov    rdi,rbx
    0x291c80b: call   1f9d830 <GameCore::Diplomacy::Statement::Instance::GetType() const@plt>
    0x291c810: cmp    eax,0x9ba93cc2
    0x291c815: je     291c853
    0x291c817: mov    rdi,rbx
    0x291c81a: call   1f9d830 <GameCore::Diplomacy::Statement::Instance::GetType() const@plt>
    0x291c81f: cmp    eax,0x7e1dc89c
    0x291c824: je     291c853
    0x291c826: mov    rdi,rbx
    0x291c829: call   1f9d830 <GameCore::Diplomacy::Statement::Instance::GetType() const@plt>
    0x291c82e: cmp    eax,0x379ac48b
    0x291c833: je     291c853
    0x291c835: mov    rdi,rbx
    0x291c838: call   1f9d830 <GameCore::Diplomacy::Statement::Instance::GetType() const@plt>
    0x291c83d: cmp    eax,0x8e012493
    0x291c842: je     291c853
    0x291c844: mov    rdi,rbx
    0x291c847: call   1f9d830 <GameCore::Diplomacy::Statement::Instance::GetType() const@plt>
    0x291c84c: cmp    eax,0x7e1dc89c
    0x291c851: jne    291c871
    0x291c853: mov    rax,QWORD PTR [rbx]
    0x291c856: mov    rax,QWORD PTR [rax+0x68]
    0x291c85a: lea    rsi,[rip+0x622e6d]        # 2f3f6ce <typeinfo name for GameCore::Game::Gossip::Occurrence+0x4e>
    0x291c861: mov    rdi,rbx
    0x291c864: mov    rdx,r15
    0x291c867: mov    rcx,r14
    0x291c86a: pop    rbx
    0x291c86b: pop    r14
    0x291c86d: pop    r15
    0x291c86f: jmp    rax
    0x291c871: mov    rdi,rbx
    0x291c874: call   1f9d830 <GameCore::Diplomacy::Statement::Instance::GetType() const@plt>
    0x291c879: cmp    eax,0x601660d6
    0x291c87e: je     291c88f
    0x291c880: mov    rdi,rbx
    0x291c883: call   1f9d830 <GameCore::Diplomacy::Statement::Instance::GetType() const@plt>
    0x291c888: cmp    eax,0x3bde59e3
    0x291c88d: jne    291c89f
    0x291c88f: mov    rax,QWORD PTR [rbx]
    0x291c892: mov    rax,QWORD PTR [rax+0x68]
    0x291c896: lea    rsi,[rip+0x6141dc]        # 2f30a79 <typeinfo name for GameCore::Diplomacy::Statement::Response+0x29>
    0x291c89d: jmp    291c861
    0x291c89f: mov    rax,QWORD PTR [rbx]
    0x291c8a2: mov    rax,QWORD PTR [rax+0x68]
    0x291c8a6: lea    rsi,[rip+0x621a90]        # 2f3e33d <typeinfo name for GameCore::Message::Slot<GameCore::Game::Fallout::Manager, void, GameCore::Map::Instance*>(GameCore::Game::Fallout::Manager*, void (GameCore::Game::Fallout::Manager::*)(GameCore::Map::Instance*))::{lambda(GameCore::Map::Instance*)#1}+0x327d>
    0x291c8ad: jmp    291c861
    */
    ::xp2::unimplemented(0x291c7d0);
}

// XP2 pending 0x291cb10
void Warning::Destruct() {
    /* XP2 assembly
    0x291cb10: push   rbx
    0x291cb11: mov    rbx,rdi
    0x291cb14: call   1facf10 <GameCore::Diplomacy::Statement::Instance::~Instance()@plt>
    0x291cb19: mov    rdi,rbx
    0x291cb1c: pop    rbx
    0x291cb1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x291cb10);
}

} // namespace GameCore::Diplomacy::Statement

namespace GameCore::Messages {

// XP2 pending 0x29155b0
// XP2 pending 0x2d224c0
void DiplomacyAction::Destruct() {
    /* XP2 assembly
    0x29155b0: push   rbx
    0x29155b1: mov    rbx,rdi
    0x29155b4: mov    rax,QWORD PTR [rip+0x11f726d]        # 3b0c828 <vtable for GameCore::Messages::DiplomacyAction+0x18838>
    0x29155bb: add    rax,0x10
    0x29155bf: mov    QWORD PTR [rbx],rax
    0x29155c2: lea    rdi,[rbx+0x20]
    0x29155c6: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x29155cb: mov    rdi,rbx
    0x29155ce: pop    rbx
    0x29155cf: jmp    1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    */
    /* XP2 assembly
    0x2d224c0: push   rbx
    0x2d224c1: mov    rbx,rdi
    0x2d224c4: call   1e4db90 <GameCore::Messages::DiplomacyAction::~DiplomacyAction()@plt>
    0x2d224c9: mov    rdi,rbx
    0x2d224cc: pop    rbx
    0x2d224cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x29155b0);
}

// XP2 pending 0x2d22440
void DiplomacyAction::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d22440: push   rbp
    0x2d22441: push   r15
    0x2d22443: push   r14
    0x2d22445: push   rbx
    0x2d22446: push   rax
    0x2d22447: mov    r14,rdx
    0x2d2244a: mov    r15,rsi
    0x2d2244d: mov    rbx,rdi
    0x2d22450: lea    rdi,[rbx+0x20]
    0x2d22454: mov    esi,0xecdf8382
    0x2d22459: call   1e81e60 <Data::TypedVariantMap::GetVariant(unsigned int) const@plt>
    0x2d2245e: mov    rdi,rax
    0x2d22461: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x2d22466: mov    ebp,eax
    0x2d22468: mov    edi,ebp
    0x2d2246a: call   1f0d8a0 <GameCore::Diplomacy::Manager::GetKeyName(unsigned int)@plt>
    0x2d2246f: mov    ecx,DWORD PTR [rbx+0x18]
    0x2d22472: mov    r8d,DWORD PTR [rbx+0x1c]
    0x2d22476: test   rax,rax
    0x2d22479: lea    r9,[rip+0xdbaf1]        # 2dfdf71 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x441>
    0x2d22480: cmovne r9,rax
    0x2d22484: mov    DWORD PTR [rsp],ebp
    0x2d22487: lea    rdx,[rip+0x26244d]        # 2f848db <typeinfo name for GameCore::Messages::CivicsCommand+0x10b>
    0x2d2248e: xor    eax,eax
    0x2d22490: mov    rdi,r15
    0x2d22493: mov    rsi,r14
    0x2d22496: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2d2249b: add    rsp,0x8
    0x2d2249f: pop    rbx
    0x2d224a0: pop    r14
    0x2d224a2: pop    r15
    0x2d224a4: pop    rbp
    0x2d224a5: ret
    */
    ::xp2::unimplemented(0x2d22440);
}

// XP2 pending 0x2917d60
// XP2 pending 0x2d22cd0
void DiplomacySession::Destruct() {
    /* XP2 assembly
    0x2917d60: push   rbx
    0x2917d61: mov    rbx,rdi
    0x2917d64: mov    rax,QWORD PTR [rip+0x11ef3b5]        # 3b07120 <vtable for GameCore::Messages::DiplomacySession+0x13050>
    0x2917d6b: add    rax,0x10
    0x2917d6f: mov    QWORD PTR [rbx],rax
    0x2917d72: lea    rdi,[rbx+0x70]
    0x2917d76: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x2917d7b: lea    rdi,[rbx+0x28]
    0x2917d7f: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x2917d84: mov    rdi,rbx
    0x2917d87: pop    rbx
    0x2917d88: jmp    1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    */
    /* XP2 assembly
    0x2d22cd0: push   rbx
    0x2d22cd1: mov    rbx,rdi
    0x2d22cd4: call   1e47880 <GameCore::Messages::DiplomacySession::~DiplomacySession()@plt>
    0x2d22cd9: mov    rdi,rbx
    0x2d22cdc: pop    rbx
    0x2d22cdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2917d60);
}

// XP2 pending 0x2d22c30
void DiplomacySession::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d22c30: push   r15
    0x2d22c32: push   r14
    0x2d22c34: push   rbx
    0x2d22c35: mov    r14,rdx
    0x2d22c38: mov    r15,rsi
    0x2d22c3b: mov    rbx,rdi
    0x2d22c3e: mov    edi,DWORD PTR [rbx+0x1c]
    0x2d22c41: call   1f0d8a0 <GameCore::Diplomacy::Manager::GetKeyName(unsigned int)@plt>
    0x2d22c46: test   rax,rax
    0x2d22c49: lea    rcx,[rip+0xdb321]        # 2dfdf71 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x441>
    0x2d22c50: cmovne rcx,rax
    0x2d22c54: mov    r8d,DWORD PTR [rbx+0x1c]
    0x2d22c58: mov    r9d,DWORD PTR [rbx+0x20]
    0x2d22c5c: lea    rdx,[rip+0x261df2]        # 2f84a55 <typeinfo name for GameCore::Messages::DiplomacyDeal+0x35>
    0x2d22c63: xor    eax,eax
    0x2d22c65: mov    rdi,r15
    0x2d22c68: mov    rsi,r14
    0x2d22c6b: pop    rbx
    0x2d22c6c: pop    r14
    0x2d22c6e: pop    r15
    0x2d22c70: jmp    1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    */
    ::xp2::unimplemented(0x2d22c30);
}

// XP2 pending 0x2917d30
// XP2 pending 0x2d23030
void DiplomacyStatement::Destruct() {
    /* XP2 assembly
    0x2917d30: push   rbx
    0x2917d31: mov    rbx,rdi
    0x2917d34: mov    rax,QWORD PTR [rip+0x12080ad]        # 3b1fde8 <vtable for GameCore::Messages::DiplomacyStatement+0x2bca8>
    0x2917d3b: add    rax,0x10
    0x2917d3f: mov    QWORD PTR [rbx],rax
    0x2917d42: lea    rdi,[rbx+0x20]
    0x2917d46: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x2917d4b: mov    rdi,rbx
    0x2917d4e: pop    rbx
    0x2917d4f: jmp    1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    */
    /* XP2 assembly
    0x2d23030: push   rbx
    0x2d23031: mov    rbx,rdi
    0x2d23034: call   1e2a700 <GameCore::Messages::DiplomacyStatement::~DiplomacyStatement()@plt>
    0x2d23039: mov    rdi,rbx
    0x2d2303c: pop    rbx
    0x2d2303d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2917d30);
}

// XP2 pending 0x2d22fb0
void DiplomacyStatement::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d22fb0: push   rbp
    0x2d22fb1: push   r15
    0x2d22fb3: push   r14
    0x2d22fb5: push   rbx
    0x2d22fb6: push   rax
    0x2d22fb7: mov    r14,rdx
    0x2d22fba: mov    r15,rsi
    0x2d22fbd: mov    rbx,rdi
    0x2d22fc0: lea    rdi,[rbx+0x20]
    0x2d22fc4: mov    esi,0xbaef29be
    0x2d22fc9: call   1f69040 <Data::TypedVariantVectorMap::GetVariant(unsigned int) const@plt>
    0x2d22fce: mov    rdi,rax
    0x2d22fd1: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x2d22fd6: mov    ebp,eax
    0x2d22fd8: mov    edi,ebp
    0x2d22fda: call   1f0d8a0 <GameCore::Diplomacy::Manager::GetKeyName(unsigned int)@plt>
    0x2d22fdf: mov    ecx,DWORD PTR [rbx+0x18]
    0x2d22fe2: mov    r8d,DWORD PTR [rbx+0x1c]
    0x2d22fe6: test   rax,rax
    0x2d22fe9: lea    r9,[rip+0xdaf81]        # 2dfdf71 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x441>
    0x2d22ff0: cmovne r9,rax
    0x2d22ff4: mov    DWORD PTR [rsp],ebp
    0x2d22ff7: lea    rdx,[rip+0x2618dd]        # 2f848db <typeinfo name for GameCore::Messages::CivicsCommand+0x10b>
    0x2d22ffe: xor    eax,eax
    0x2d23000: mov    rdi,r15
    0x2d23003: mov    rsi,r14
    0x2d23006: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2d2300b: add    rsp,0x8
    0x2d2300f: pop    rbx
    0x2d23010: pop    r14
    0x2d23012: pop    r15
    0x2d23014: pop    rbp
    0x2d23015: ret
    */
    ::xp2::unimplemented(0x2d22fb0);
}

} // namespace GameCore::Messages
