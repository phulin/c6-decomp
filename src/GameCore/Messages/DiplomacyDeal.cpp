#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "GameCore/Diplomacy/Statement/Instance.hpp"
#include "GameCore/District/Pillage.hpp"
#include "Serialization/PropertyStream.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"

#include <stdexcept>

namespace Simulation::DealMessages {
namespace wire = MessageStream;

// Linux XP2 RVA 0x2d22770
void WriteAction(std::ostream& out, Action action) {
    wire::Write(out, action);
}

// Linux XP2 RVA 0x2d22790
Action ReadAction(std::istream& in) {
    Action action;
    wire::Read(in, action);
    return action;
}

// Linux XP2 RVA 0x2c729c0
void WriteItemType(std::ostream& out, Id type) {
    wire::Write(out, Int(type));
}

// Linux XP2 RVA 0x2c729a0
Id ReadItemType(std::istream& in) {
    Int type;
    wire::Read(in, type);
    return Id(type);
}

// Linux XP2 RVA 0x2954890
Id GetResourceTypeHash(const GameCore::AI::ValueManager& definitions, Id value) {
    if (value < definitions.resources.size()) return definitions.resources[value].hash;
    return IsHash(value) ? value : UINT32_MAX;
}

} // namespace Simulation::DealMessages

namespace Simulation::Deals {
namespace wire = MessageStream;
namespace {

const GameCore::AI::ValueManager& Definitions(const Context& context) {
    if (!context.definitions) throw std::logic_error("missing deal resource definitions");
    return *context.definitions;
}

void ReadMap(std::istream& in, GameCore::Diplomacy::Deal::Item::Instance& item) {
    wire::ReadProperties(in, item.parameters, {
        .register_key = [&](const char* name) { item.context.parameter_manager.RegisterKey(name); }
    });
}
} // namespace

}

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c72250
void Instance::WriteParameters(std::ostream& out) const {
    Simulation::MessageStream::Write(out, 1);
    Simulation::MessageStream::WriteProperties(out, parameters, Simulation::MessageStream::PropertyKeys::hashes);
}

// Linux XP2 RVA 0x2c72220
void Instance::ReadParameters(std::istream& in) {
    Simulation::Deals::Int version;
    Simulation::MessageStream::Read(in, version);
    Simulation::Deals::ReadMap(in, *this);
}

// Linux XP2 RVA 0x2c73390
void Resources::WriteParameters(std::ostream& out) const {
    Simulation::Deals::Parameters copy;
    copy.Copy(parameters);
    copy[value_key] = {2, Simulation::DealMessages::GetResourceTypeHash(Simulation::Deals::Definitions(context), Simulation::Deals::Id(resource))};
    Simulation::MessageStream::Write(out, 1);
    Simulation::MessageStream::WriteProperties(out, copy, Simulation::MessageStream::PropertyKeys::hashes);
}

// Linux XP2 RVA 0x2c73300
void Resources::ReadParameters(std::istream& in) {
    Simulation::Deals::Int version;
    Simulation::MessageStream::Read(in, version);
    Simulation::Deals::ReadMap(in, *this);
    const Simulation::TradeOperations::Resources table{Simulation::Deals::Definitions(context)};
    const auto* entry = parameters.FindVariant(value_key);
    const Simulation::Deals::Id value = entry ? entry->AsUnsigned() : UINT32_MAX;
    parameters.RemoveVariant(value_key);
    // ReadParameters resolves once, then SetValueType translates that index again.
    SetValueType({2, Simulation::Deals::Id(table.GetIndex(value))});
}

// Linux XP2 RVA 0x2c72150
void Instance::Write(std::ostream& out) const {
    Simulation::MessageStream::Write(out, 5);
    Simulation::MessageStream::Write(out, id);
    Simulation::MessageStream::Write(out, parent_id);
    Simulation::DealMessages::WriteItemType(out, stored_type);
    Simulation::MessageStream::Write(out, subtype);
    Simulation::MessageStream::Write(out, enacted_turn);
    Simulation::MessageStream::Write(out, duration);
    Simulation::MessageStream::Write(out, from);
    Simulation::MessageStream::Write(out, to);
    Simulation::MessageStream::Write(out, from_renewed);
    Simulation::MessageStream::Write(out, to_renewed);
    Simulation::MessageStream::Write(out, locked);
    Simulation::MessageStream::Write(out, unacceptable);
    WriteParameters(out);
}

// Linux XP2 RVA 0x2c72030
void Instance::Read(std::istream& in) {
    Simulation::Deals::Int version, stamp;
    Simulation::MessageStream::Read(in, version);
    Simulation::MessageStream::Read(in, id);
    if (version >= 5) Simulation::MessageStream::Read(in, parent_id);
    else parent_id = 0;
    stored_type = Simulation::DealMessages::ReadItemType(in);
    if (version >= 2) Simulation::MessageStream::Read(in, subtype);
    Simulation::MessageStream::Read(in, stamp);
    Simulation::MessageStream::Read(in, duration);
    Simulation::MessageStream::Read(in, from);
    Simulation::MessageStream::Read(in, to);
    Simulation::MessageStream::Read(in, from_renewed);
    Simulation::MessageStream::Read(in, to_renewed);
    if (version >= 3) Simulation::MessageStream::Read(in, locked);
    if (version >= 4) Simulation::MessageStream::Read(in, unacceptable);
    else unacceptable = false;
    if (version >= 2) ReadParameters(in);
    enacted_turn = stamp;
}

// Linux XP2 RVA 0x2c70940
void Gold::Write(std::ostream& out) const {
    Instance::Write(out);
    Simulation::MessageStream::Write(out, 1);
    Simulation::MessageStream::Write(out, amount);
}

// Linux XP2 RVA 0x2c70900
void Gold::Read(std::istream& in) {
    Instance::Read(in);
    Simulation::Deals::Int version;
    Simulation::MessageStream::Read(in, version);
    Simulation::MessageStream::Read(in, amount);
}

// Linux XP2 RVA 0x2c732c0
void Resources::Write(std::ostream& out) const {
    Instance::Write(out);
    Simulation::MessageStream::Write(out, 2);
    Simulation::MessageStream::Write(out, amount);
}

// Linux XP2 RVA 0x2c73270
void Resources::Read(std::istream& in) {
    Instance::Read(in);
    Simulation::Deals::Int version;
    Simulation::MessageStream::Read(in, version);
    Simulation::MessageStream::Read(in, amount);
    if (version == 1) {
        Simulation::Deals::Id hash;
        Simulation::MessageStream::Read(in, hash);
        const Simulation::TradeOperations::Resources table{Simulation::Deals::Definitions(context)};
        resource = table.GetIndex(Simulation::Deals::Id(table.GetTypeIndex(hash)));
    }
}

} // namespace GameCore::Diplomacy::Deal::Item

namespace GameCore::Diplomacy::Deal {

// Linux XP2 RVA 0x2c755b0
bool Manager::Read(std::istream& in) {
    deals_.clear();
    players_.clear(); // Drop borrowed views if a manager is reused.
    Simulation::Deals::Id version, count;
    Simulation::MessageStream::Read(in, version);
    if (version > 2) return false;
    if (version == 2) Simulation::MessageStream::Read(in, next_id);
    Simulation::MessageStream::Read(in, count);
    deals_.reserve(count);
    for (; count; --count) {
        auto deal = std::make_unique<Instance>(context_);
        Simulation::DealMessages::ReadDeal(in, *deal);
        for (const auto& item : deal->items) {
            auto* gold = dynamic_cast<GameCore::Diplomacy::Deal::Item::Gold*>(item.get());
            if (gold && gold->IsEnacted() && gold->duration != 0) gold->BindLookup(deal->id);
        }
        AddDeal(std::move(deal));
    }
    return true;
}

// Linux XP2 RVA 0x2c75720
bool Manager::Write(std::ostream& out) const {
    Simulation::MessageStream::Write(out, 2);
    Simulation::MessageStream::Write(out, next_id);
    Simulation::MessageStream::Write(out, Simulation::Deals::Id(deals_.size()));
    for (const auto& deal : deals_) Simulation::DealMessages::WriteDeal(out, *deal);
    return true;
}

} // namespace GameCore::Diplomacy::Deal

namespace Simulation::DealMessages {

// Linux XP2 RVA 0x2c67c20
std::ostream& WriteDeal(std::ostream& out, const GameCore::Diplomacy::Deal::Instance& deal) {
    wire::Write(out, 5);
    wire::Write(out, deal.id);
    wire::Write(out, deal.first);
    wire::Write(out, deal.second);
    wire::Write(out, deal.enacted);
    wire::Write(out, deal.demand);
    wire::Write(out, deal.gift);
    wire::Write(out, Id(deal.items.size()));
    for (const auto& item : deal.items) {
        wire::Write(out, item->GetType());
        item->Write(out);
    }
    return out;
}

// Linux XP2 RVA 0x2c67d00
std::istream& ReadDeal(std::istream& in, GameCore::Diplomacy::Deal::Instance& deal) {
    Int version;
    wire::Read(in, version);
    if (version == 2 || version == 3) {
        Id obsolete;
        wire::Read(in, obsolete);
    }
    deal.ClearItems();
    wire::Read(in, deal.id);
    wire::Read(in, deal.first);
    wire::Read(in, deal.second);
    wire::Read(in, deal.enacted);
    if (version >= 3) wire::Read(in, deal.demand);
    if (version >= 5) wire::Read(in, deal.gift);
    Id count;
    wire::Read(in, count);
    for (; count; --count) {
        Id type;
        wire::Read(in, type);
        auto item = GameCore::Diplomacy::Deal::Manager::CreateDealItem(deal.context, type);
        if (!item) continue;
        item->Read(in);
        deal.AddItem(item);
    }
    return in;
}

}

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d22760
std::string_view DiplomacyDeal::GetInstanceName() { return "DiplomacyDeal"; }

// Linux XP2 RVA 0x2d22560
DiplomacyDeal::DiplomacyDeal(Simulation::Deals::Context& context)
    : name(GetInstanceName()), proposal(context) {}

// Linux XP2 RVA 0x2d225b0
DiplomacyDeal::DiplomacyDeal(Simulation::DealMessages::Action action, Simulation::DealMessages::Int from, Simulation::DealMessages::Int to, const GameCore::Diplomacy::Deal::Instance& deal)
    : DiplomacyDeal(deal.context) {
    Init(action, from, to, deal);
}

// Linux XP2 RVA 0x2d22640
void DiplomacyDeal::Init(Simulation::DealMessages::Action next, Simulation::DealMessages::Int sender, Simulation::DealMessages::Int recipient, const GameCore::Diplomacy::Deal::Instance& deal) {
    action = next;
    from = sender;
    to = recipient;
    proposal.Assign(deal);
}

// Linux XP2 RVA 0x2d227d0
std::unique_ptr<DiplomacyDeal> DiplomacyDeal::CreateMessage(Simulation::Deals::Context& context) {
    return std::make_unique<DiplomacyDeal>(context);
}

// Linux XP2 RVA 0x2d22840
bool DiplomacyDeal::GetUnreadiesTurn() const { return false; }

// Linux XP2 RVA 0x2d22690
void DiplomacyDeal::PutInBufferBody(std::ostream& out) const {
    Simulation::DealMessages::WriteAction(out, action);
    Simulation::MessageStream::Write(out, from);
    Simulation::MessageStream::Write(out, to);
    Simulation::DealMessages::WriteDeal(out, proposal);
}

// Linux XP2 RVA 0x2d226e0
void DiplomacyDeal::SetFromBufferBody(std::istream& in) {
    action = Simulation::DealMessages::ReadAction(in);
    Simulation::MessageStream::Read(in, from);
    Simulation::MessageStream::Read(in, to);
    Simulation::DealMessages::ReadDeal(in, proposal);
}

// Linux XP2 RVA 0x2d22660
void DiplomacyDeal::Execute(GameCore::Diplomacy::Manager& sessions, GameCore::Diplomacy::Deal::Manager& manager,
                            GameCore::Phase::Processor& turns, Simulation::TurnEffects& effects) const {
    sessions.ProcessDeal(Simulation::DealMessages::Int(action), from, to, proposal, false, manager);
    turns.GameUpdate(effects);
}

} // namespace GameCore::Messages

namespace Simulation::DealMessages {

void Bind(GameCore::Exports::Context& context, GameCore::Diplomacy::Manager& sessions, GameCore::Diplomacy::Deal::Manager& manager) {
    sessions.deal_manager = &manager;
    manager.GetContext().messages = &context;
    context.manager.DealMessage(manager.GetContext());
    context.manager.BindMessage<GameCore::Messages::DiplomacyDeal>(GameCore::Messages::DiplomacyDeal::type, Messages::Codec{},
        [&sessions, &manager, &turns = context.turns, &effects = context.effects](const auto& message) {
            message.Execute(sessions, manager, turns, effects);
        });
}

// Linux XP2 RVA 0x2c69e90
void ToVariants(const GameCore::Diplomacy::Deal::Instance& deal, Diplomacy::DealFields& fields) {
    const auto put = [&](Id key, auto value) {
        for (auto& [id, field] : fields) {
            if (id == key) { field = value; return; }
        }
        fields.emplace_back(key, value);
    };
    put(0x197b3dfc, deal.id);
    put(0x8edea579, deal.first);
    put(0x17d7f4c3, deal.second);
    put(0xe1b900b5, deal.enacted);
    put(0x856cee00, deal.demand);
    put(0xfd1276c8, deal.gift);
    std::ostringstream body;
    WriteDeal(body, deal);
    put(0x9740dd19, body.str());
}

// Linux XP2 RVA 0x2c69fb0
void FromVariants(GameCore::Diplomacy::Deal::Instance& deal, const Diplomacy::DealFields& fields) {
    for (const auto& [key, value] : fields) {
        if (key != 0x9740dd19) continue;
        std::istringstream body(std::get<std::string>(value));
        ReadDeal(body, deal);
        return;
    }
}

// Linux XP2 RVA 0x2c751f0
void PrepareDealFromStatement(GameCore::Diplomacy::Manager& game, GameCore::Diplomacy::Deal::Manager& deals, Int from, Int to,
                              const Diplomacy::DealFields& terms) {
    GameCore::Diplomacy::Deal::Instance proposal{deals.GetContext()};
    FromVariants(proposal, terms);
    game.RemovePendingDeal(from, to);
    Diplomacy::SetWorkingDeal(deals, Deals::Direction::outgoing, from, to, proposal);
    Diplomacy::SetWorkingDeal(deals, Deals::Direction::incoming, to, from, proposal);
}

// Linux XP2 RVA 0x291aee0
void SetDeal(GameCore::Diplomacy::Statement::Instance& statement, const GameCore::Diplomacy::Deal::Instance& proposal) {
    ToVariants(proposal, statement.terms);
}

// Linux XP2 RVA 0x2722de0
const Diplomacy::DealFields& GetDealData(const GameCore::Diplomacy::Statement::Instance& statement) { return statement.terms; }

// Linux XP2 RVA 0x2722df0
Action GetDealAction(const GameCore::Diplomacy::Statement::Instance& statement) { return Action(statement.deal_action); }

// Linux XP2 RVA 0x291aef0
void SetDealAction(GameCore::Diplomacy::Statement::Instance& statement, Action action) { statement.deal_action = Id(action); }

// Linux XP2 RVA 0x291af00
void SetRespondingToDealAction(GameCore::Diplomacy::Statement::Instance& statement, Action action) {
    statement.responding_to = Id(action);
}

}

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x291a930
MakeDeal::MakeDeal(Simulation::DealMessages::Id kind) : Instance(kind) {}

// Linux XP2 RVA 0x291af10
Simulation::DealMessages::Id MakeDeal::GetActionType() { return Simulation::DealMessages::make_deal; }

// Linux XP2 RVA 0x291af70
bool MakeDeal::IsValid() { return true; }

// Linux XP2 RVA 0x291af80
void MakeDeal::SendNotification(const Instance& s, const GameCore::Diplomacy::Session::Instance* owner,
                                bool delivered, GameCore::Diplomacy::Manager& game) {
    if (delivered) game.RemoveNotifications(s.GetFromPlayer(), s.GetToPlayer());
    else s.SendNotification(owner, false, game);
}

// Linux XP2 RVA 0x291b120
std::unique_ptr<Instance> MakeDeal::Create(Simulation::DealMessages::Id kind) { return std::make_unique<MakeDeal>(kind); }

// Linux XP2 RVA 0x291b200
Instance MakeDeal::Create(Simulation::DealMessages::Id kind, Simulation::DealMessages::Int sender, Simulation::DealMessages::Int recipient) {
    auto statement = Create(kind);
    statement->SetFromPlayer(sender);
    statement->SetToPlayer(recipient);
    return std::move(*statement);
}

// Linux XP2 RVA 0x291b310
MakeDemand::MakeDemand(Simulation::DealMessages::Id kind) : MakeDeal(kind) {}

// Linux XP2 RVA 0x291b330
std::unique_ptr<Instance> MakeDemand::Create(Simulation::DealMessages::Id kind) { return std::make_unique<MakeDemand>(kind); }

// Linux XP2 RVA 0x291b410
Instance MakeDemand::Create(Simulation::DealMessages::Id kind, Simulation::DealMessages::Int sender, Simulation::DealMessages::Int recipient) {
    auto statement = Create(kind);
    statement->SetFromPlayer(sender);
    statement->SetToPlayer(recipient);
    return std::move(*statement);
}

// Linux XP2 RVA 0x291b440
void MakeDemand::Register(Simulation::Diplomacy::StatementRegistry& registry) {
    Simulation::Diplomacy::RegisterStatement(registry, Simulation::DealMessages::make_demand, Create);
}

} // namespace GameCore::Diplomacy::Statement

namespace Simulation::DealMessages {

namespace {
GameCore::Diplomacy::Statement::Instance offer(Id type, Int from, Int to, const GameCore::Diplomacy::Deal::Instance& proposal,
                           Action action, Action previous) {
    auto owner = Diplomacy::CreateStatement(type);
    auto& statement = *owner;
    statement.SetFromPlayer(from);
    statement.SetToPlayer(to);
    SetDeal(statement, proposal);
    SetDealAction(statement, action);
    SetRespondingToDealAction(statement, previous);
    return statement;
}
}

// Linux XP2 RVA 0x291b190
GameCore::Diplomacy::Statement::Instance CreateDeal(Int from, Int to, const GameCore::Diplomacy::Deal::Instance& proposal,
                                Action action, Action previous) {
    return offer(make_deal, from, to, proposal, action, previous);
}

// Linux XP2 RVA 0x291b3a0
GameCore::Diplomacy::Statement::Instance CreateDemand(Int from, Int to, const GameCore::Diplomacy::Deal::Instance& proposal,
                                  Action action, Action previous) {
    return offer(make_demand, from, to, proposal, action, previous);
}

// Linux XP2 RVA 0x291ade0
void SetResponse(GameCore::Diplomacy::Statement::Instance& reply, Action action, Action previous,
                 const GameCore::Diplomacy::Deal::Instance& proposal, const GameCore::Diplomacy::Manager& game) {
    Id response = 0, subtype = 0xb6fa1284;
    const auto human = [&] { return game.players.contains(reply.from) && !game.IsAI(reply.from); };
    switch (action) {
    case Action::accepted:
        subtype = human() ? 0xc20ef7ff : 0x988a4fb4;
        response = Diplomacy::positive;
        break;
    case Action::rejected:
    case Action::rejected_permanent:
        subtype = human() ? 0x374a9ab5 : 0x6dce22fe;
        response = 0x164480cd;
        break;
    case Action::adjusted:
        response = subtype = Diplomacy::positive;
        break;
    default: break;
    }
    reply.SetResponseType(response);
    reply.SetSubType(subtype);
    SetDeal(reply, proposal);
    SetDealAction(reply, action);
    SetRespondingToDealAction(reply, previous);
}

// Linux XP2 RVA 0x291ada0
GameCore::Diplomacy::Statement::Instance MakeResponse(const GameCore::Diplomacy::Statement::Instance& prior, Action action, Action previous,
                                  const GameCore::Diplomacy::Deal::Instance& proposal, const GameCore::Diplomacy::Manager& game) {
    auto reply = prior.MakeResponse(0, 0xb6fa1284);
    SetResponse(reply, action, previous, proposal, game);
    return reply;
}

// Linux XP2 RVA 0x291a980
void Process(const GameCore::Diplomacy::Statement::Instance& s, const GameCore::Diplomacy::Session::Instance* session,
             GameCore::Diplomacy::Manager& game, GameCore::Diplomacy::Deal::Manager& deals) {
    const auto& terms = GetDealData(s);
    const auto prepare = [&] {
        if (!terms.empty()) PrepareDealFromStatement(game, deals, s.from, s.to, terms);
    };
    if (s.GetResponseType() == Diplomacy::initial) {
        if (game.IsAI(s.to)) {
            game.AddStatement(s.session, s.MakeResponse(0xcaff10c3));
        } else if (s.from == game.local_player || s.to == game.local_player) {
            prepare();
            Diplomacy::Fields fields;
            s.DealToVariants(fields, session);
            if (game.deal_report) game.deal_report(0xfc731e25, fields);
        }
        return;
    }
    if (s.to == game.local_player) {
        prepare();
        const auto action = GetDealAction(s);
        const bool counter = action >= Action::adjusted && action <= Action::inspect;
        if (counter ? terms.empty() : game.players.contains(s.from) && !game.IsAI(s.from)) {
            game.CloseSession(s.session);
            return;
        }
    } else if (s.from != game.local_player) {
        return;
    } else if (s.GetResponseType() == Diplomacy::positive) {
        if (game.IsAI(s.to)) game.AddStatement(s.session, s.MakeResponse(Diplomacy::positive, 0xc20ef7ff));
        else game.CloseSession(s.session);
        return;
    } else if (s.GetResponseType() == 0x164480cd || s.GetResponseType() == 0x8fb405fd) {
        if (s.GetInitiatorType(game) == 0x58446a70)
            game.AddStatement(s.session, s.MakeResponse(s.GetResponseType(), 0x374a9ab5));
        else game.CloseSession(s.session);
        return;
    }
    Diplomacy::ProcessBase(s, session, game, game.deal_report);
}

// Linux XP2 RVA 0x2c74aa0
Int Requests::SendWorkingDeal(Action action, Int from, Int to, Action responding_to) const {
    using enum Action;
    if (!diplomacy.IsActionAllowed(make_deal, 0)) return 0;
    auto* deal = deals.GetWorkingDeal(Deals::Direction::outgoing, from, to);
    if (!deal) return 0;
    if (action != closed) {
        const Int status = deal->IsValid();
        if (status != 1) return status;
        if (action == demanded) {
            deal->demand = true;
            deal->gift = false;
        } else if (action == gifted) {
            deal->demand = false;
            deal->gift = true;
            action = proposed;
        } else if (action == proposed || action == inspect) {
            const auto count = [&](Int a, Int b) {
                return deal->GetItemCount(a, b, GameCore::Diplomacy::Deal::Instance::any_type, UINT32_MAX);
            };
            const Int forward = count(deal->first, deal->second);
            const Int reverse = count(deal->second, deal->first);
            deal->demand = false;
            deal->gift = (forward > 0 && !reverse && deal->first == from) ||
                         (reverse > 0 && !forward && deal->second == from);
        }
    }

    const bool recipient = diplomacy.players.contains(to) && !diplomacy.IsAI(to);
    const bool sender = diplomacy.players.contains(from) && !diplomacy.IsAI(from);
    const bool immediate = responding_to == equalize || responding_to == inspect;
    if (!recipient) {
        if (!sender || (action >= adjusted && action <= inspect)) {
            diplomacy.ProcessDeal(Int(action), from, to, *deal, sender, deals);
            return 1;
        }
    } else if (sender && from != diplomacy.local_player) return 1;

    // XP2 visits previous pending pairs but never branches on the match.
    diplomacy.pending_deals.emplace_back(from, to);
    if ((sender || (to == diplomacy.local_player && !immediate)) &&
        (action == accepted || action == rejected || action == closed || action == rejected_permanent)) {
        GameCore::Messages::DiplomacyDeal message{deal->context};
        message.Init(action, from, to, *deal);
        messages.BroadcastMessage(message);
    }

    auto* session = diplomacy.FindOpenSession(from, to);
    const auto create = [&] {
        const Id type = responding_to == demanded || action == demanded ? make_demand : make_deal;
        if (statements.create) return statements.create(type, from, to, *deal, action, responding_to);
        const auto factory = type == make_deal ? CreateDeal : CreateDemand;
        return std::optional{factory(from, to, *deal, action, responding_to)};
    };
    if (!session) {
        if (auto statement = create()) diplomacy.RequestSession(*statement);
        return 1;
    }
    std::optional<GameCore::Diplomacy::Statement::Instance> statement;
    if (const auto* prior = session->GetResponseStatement(from)) {
        if (prior->type != make_deal && prior->type != make_demand) return 1;
        if (statements.make_response) statement = statements.make_response(*prior, action, responding_to, *deal);
        else statement = MakeResponse(*prior, action, responding_to, *deal, diplomacy);
    } else {
        statement = create();
        if (statement) {
            if (statements.set_response) statements.set_response(*statement, action, responding_to, *deal);
            else SetResponse(*statement, action, responding_to, *deal, diplomacy);
        }
    }
    if (!statement) return 1;
    if (immediate) {
        statement->session = session->id;
        diplomacy.ProcessStatement(*statement);
    } else diplomacy.AddStatement(session->id, *statement);
    return 1;
}

}

namespace GameCore::Cache::Diplomacy::Deal {

// Linux XP2 RVA 0x2722920
GameCore::Diplomacy::Deal::Instance* Manager::GetWorkingDeal(Simulation::Deals::Direction direction, Simulation::DealMessages::Int first, Simulation::DealMessages::Int second) const {
    return requests.deals.GetWorkingDeal(direction, first, second);
}

// Linux XP2 RVA 0x2722930
void Manager::CopyIncomingToOutgoingWorkingDeal(Simulation::DealMessages::Int first, Simulation::DealMessages::Int second) const {
    requests.deals.CopyIncomingToOutgoingWorkingDeal(first, second);
}

// Linux XP2 RVA 0x2722940
Simulation::DealMessages::Int Manager::SendWorkingDeal(Simulation::DealMessages::Action action, Simulation::DealMessages::Int from, Simulation::DealMessages::Int to, Simulation::DealMessages::Action responding_to) const {
    return requests.SendWorkingDeal(action, from, to, responding_to);
}

// Linux XP2 RVA 0x2722980
void Manager::ClearWorkingDeal(Simulation::Deals::Direction direction, Simulation::DealMessages::Int first, Simulation::DealMessages::Int second) const {
    requests.deals.ClearWorkingDeal(direction, first, second);
}

// XP2 pending 0x27228f0
void Manager::Initialize() {
    /* XP2 assembly
    0x27228f0: ret
    */
    ::xp2::unimplemented(0x27228f0);
}

// XP2 pending 0x2722900
void Manager::Uninitialize() {
    /* XP2 assembly
    0x2722900: ret
    */
    ::xp2::unimplemented(0x2722900);
}

// XP2 pending 0x2722910
const GameCore::Cache::Diplomacy::Deal::DealArray & Manager::GetPlayerDeals(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2722910: jmp    1f62d20 <GameCore::Diplomacy::Deal::Manager::GetPlayerDeals(GameCore::PlayerTypes)@plt>
    */
    ::xp2::unimplemented(0x2722910);
}

// XP2 pending 0x2722950
GameCore::Cache::Diplomacy::Deal::DealRef Manager::CreateDeal(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer) {
    /* XP2 assembly
    0x2722950: push   rbx
    0x2722951: mov    rbx,rdi
    0x2722954: call   1e70480 <GameCore::Diplomacy::Deal::Manager::CreateDeal(GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x2722959: mov    rax,rbx
    0x272295c: pop    rbx
    0x272295d: ret
    */
    ::xp2::unimplemented(0x2722950);
}

// XP2 pending 0x2722960
GameCore::Cache::Diplomacy::Deal::ItemRef Manager::CreateDealItem(GameCore::Diplomacy::Deal::Item::Types eType) {
    /* XP2 assembly
    0x2722960: push   rbx
    0x2722961: mov    rbx,rdi
    0x2722964: call   1f60800 <GameCore::Diplomacy::Deal::Manager::CreateDealItem(GameCore::Diplomacy::Deal::Item::Types)@plt>
    0x2722969: mov    rax,rbx
    0x272296c: pop    rbx
    0x272296d: ret
    */
    ::xp2::unimplemented(0x2722960);
}

// XP2 pending 0x2722970
void Manager::GetPossibleDealItems(GameCore::PlayerTypes eThisPlayer, GameCore::PlayerTypes eOtherPlayer, GameCore::Diplomacy::Deal::Item::Types eType, GameCore::Cache::Diplomacy::Deal::ItemArray & kItems) {
    /* XP2 assembly
    0x2722970: ret
    */
    ::xp2::unimplemented(0x2722970);
}

// XP2 pending 0x2722990
bool Manager::ViewPendingDeal(GameCore::PlayerTypes eThisPlayer, GameCore::PlayerTypes eOtherPlayer) {
    /* XP2 assembly
    0x2722990: push   rbp
    0x2722991: push   r15
    0x2722993: push   r14
    0x2722995: push   r13
    0x2722997: push   r12
    0x2722999: push   rbx
    0x272299a: sub    rsp,0x58
    0x272299e: mov    r14d,esi
    0x27229a1: mov    r13d,edi
    0x27229a4: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27229a9: mov    rdi,rax
    0x27229ac: mov    esi,r14d
    0x27229af: call   1fb93d0 <GameCore::Cache::Player::Manager::IsAlive(GameCore::PlayerTypes) const@plt>
    0x27229b4: test   al,al
    0x27229b6: je     2722cdb
    0x27229bc: call   1f85f10 <GameCore::Reporting::Notification::Manager::Get()@plt>
    0x27229c1: mov    rcx,QWORD PTR [rax]
    0x27229c4: mov    rdi,rax
    0x27229c7: mov    esi,r14d
    0x27229ca: call   QWORD PTR [rcx+0xa8]
    0x27229d0: mov    rdi,rax
    0x27229d3: call   1ef0a10 <GameCore::Reporting::Notification::PlayerNotifications::GetList() const@plt>
    0x27229d8: mov    rbx,rax
    0x27229db: mov    rdi,rbx
    0x27229de: call   1facb50 <eastl::list<GameCore::Reporting::Notification::Instance*, eastl::fixed_node_allocator<24ul, 32ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x27229e3: mov    QWORD PTR [rsp+0x18],rax
    0x27229e8: mov    rdi,rbx
    0x27229eb: call   1ec9820 <eastl::list<GameCore::Reporting::Notification::Instance*, eastl::fixed_node_allocator<24ul, 32ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x27229f0: mov    QWORD PTR [rsp+0x8],rax
    0x27229f5: lea    rdi,[rsp+0x18]
    0x27229fa: lea    rsi,[rsp+0x8]
    0x27229ff: call   1f3a6b0 <bool eastl::operator!=<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&>(eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&> const&, eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&> const&)@plt>
    0x2722a04: test   al,al
    0x2722a06: je     2722b7b
    0x2722a0c: lea    rbx,[rsp+0x18]
    0x2722a11: lea    rbp,[rsp+0x10]
    0x2722a16: lea    r15,[rsp+0x8]
    0x2722a1b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2722a20: mov    rdi,rbx
    0x2722a23: call   1e5dd30 <eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&>::operator*() const@plt>
    0x2722a28: mov    r12,QWORD PTR [rax]
    0x2722a2b: mov    rdi,r12
    0x2722a2e: call   1fb8a40 <GameCore::Reporting::Notification::Instance::GetType() const@plt>
    0x2722a33: cmp    eax,0xe661da67
    0x2722a38: jne    2722b60
    0x2722a3e: mov    rax,QWORD PTR [r12]
    0x2722a42: mov    rdi,r12
    0x2722a45: call   QWORD PTR [rax+0x28]
    0x2722a48: test   al,al
    0x2722a4a: jne    2722b60
    0x2722a50: mov    rdi,r12
    0x2722a53: call   1fb8d00 <GameCore::Reporting::Notification::Instance::IsDismissed() const@plt>
    0x2722a58: test   al,al
    0x2722a5a: jne    2722b60
    0x2722a60: mov    rdi,r12
    0x2722a63: call   1e29590 <GameCore::Reporting::Notification::DiplomacySession::GetOtherPlayer() const@plt>
    0x2722a68: cmp    eax,r13d
    0x2722a6b: jne    2722b60
    0x2722a71: mov    rdi,rbp
    0x2722a74: mov    rsi,r12
    0x2722a77: call   1e1cb70 <GameCore::Reporting::Notification::DiplomacySession::CreateStatement() const@plt>
    0x2722a7c: mov    rdi,QWORD PTR [rsp+0x10]
    0x2722a81: test   rdi,rdi
    0x2722a84: je     2722b60
    0x2722a8a: mov    rax,QWORD PTR [rdi]
    0x2722a8d: call   QWORD PTR [rax+0x50]
    0x2722a90: cmp    eax,0x84e9dc8a
    0x2722a95: jne    2722b37
    0x2722a9b: mov    rdi,QWORD PTR [rsp+0x10]
    0x2722aa0: mov    rax,QWORD PTR [rdi]
    0x2722aa3: call   QWORD PTR [rax+0x58]
    0x2722aa6: xor    r12d,r12d
    0x2722aa9: test   al,al
    0x2722aab: je     2722b3a
    0x2722ab1: mov    rdi,QWORD PTR [rsp+0x10]
    0x2722ab6: call   1ea1d20 <GameCore::Diplomacy::Statement::MakeDeal::GetDealData() const@plt>
    0x2722abb: mov    rcx,QWORD PTR [rax]
    0x2722abe: mov    QWORD PTR [rsp+0x20],rax
    0x2722ac3: mov    rdi,rax
    0x2722ac6: call   QWORD PTR [rcx+0x1e0]
    0x2722acc: test   eax,eax
    0x2722ace: je     2722b3a
    0x2722ad0: lea    r12,[rsp+0x28]
    0x2722ad5: mov    rdi,r12
    0x2722ad8: call   1e68ce0 <GameCore::Diplomacy::Deal::Instance::Instance()@plt>
    0x2722add: mov    rdi,r12
    0x2722ae0: mov    rsi,QWORD PTR [rsp+0x20]
    0x2722ae5: call   1f89e70 <GameCore::Diplomacy::Deal::Instance::FromVariants(Data::TypedVariantVectorMap const&)@plt>
    0x2722aea: mov    rdi,QWORD PTR [rsp+0x10]
    0x2722aef: call   1e1fc00 <GameCore::Diplomacy::Statement::MakeDeal::GetDealAction() const@plt>
    0x2722af4: mov    rcx,r12
    0x2722af7: mov    r12d,eax
    0x2722afa: xor    edi,edi
    0x2722afc: mov    esi,r13d
    0x2722aff: mov    edx,r14d
    0x2722b02: call   1e058c0 <GameCore::Diplomacy::Deal::Manager::SetWorkingDeal(GameCore::Diplomacy::Deal::Direction, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Instance const&)@plt>
    0x2722b07: cmp    r12d,0x5
    0x2722b0b: mov    edx,0x84e9dc8a
    0x2722b10: mov    eax,0x134ca13e
    0x2722b15: cmove  edx,eax
    0x2722b18: xor    ecx,ecx
    0x2722b1a: mov    edi,r13d
    0x2722b1d: mov    esi,r14d
    0x2722b20: call   1f5d780 <GameCore::Diplomacy::Manager::RequestSession(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Statement::Types::Type, Data::TypedVariantVectorMap const*)@plt>
    0x2722b25: lea    rdi,[rsp+0x28]
    0x2722b2a: call   1fb3a30 <GameCore::Diplomacy::Deal::Instance::~Instance()@plt>
    0x2722b2f: mov    r12d,0x1
    0x2722b35: jmp    2722b3a
    0x2722b37: xor    r12d,r12d
    0x2722b3a: mov    rdi,QWORD PTR [rsp+0x10]
    0x2722b3f: mov    QWORD PTR [rsp+0x10],0x0
    0x2722b48: test   rdi,rdi
    0x2722b4b: je     2722b53
    0x2722b4d: mov    rax,QWORD PTR [rdi]
    0x2722b50: call   QWORD PTR [rax+0x8]
    0x2722b53: test   r12d,r12d
    0x2722b56: jne    2722cec
    0x2722b5c: nop    DWORD PTR [rax+0x0]
    0x2722b60: mov    rdi,rbx
    0x2722b63: call   1e5eed0 <eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&>::operator++()@plt>
    0x2722b68: mov    rdi,rbx
    0x2722b6b: mov    rsi,r15
    0x2722b6e: call   1f3a6b0 <bool eastl::operator!=<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&>(eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&> const&, eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&> const&)@plt>
    0x2722b73: test   al,al
    0x2722b75: jne    2722a20
    0x2722b7b: call   1f85f10 <GameCore::Reporting::Notification::Manager::Get()@plt>
    0x2722b80: mov    rcx,QWORD PTR [rax]
    0x2722b83: mov    rdi,rax
    0x2722b86: mov    esi,r13d
    0x2722b89: call   QWORD PTR [rcx+0xa8]
    0x2722b8f: mov    rdi,rax
    0x2722b92: call   1ef0a10 <GameCore::Reporting::Notification::PlayerNotifications::GetList() const@plt>
    0x2722b97: mov    rbx,rax
    0x2722b9a: mov    rdi,rbx
    0x2722b9d: call   1facb50 <eastl::list<GameCore::Reporting::Notification::Instance*, eastl::fixed_node_allocator<24ul, 32ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2722ba2: mov    QWORD PTR [rsp+0x28],rax
    0x2722ba7: mov    rdi,rbx
    0x2722baa: call   1ec9820 <eastl::list<GameCore::Reporting::Notification::Instance*, eastl::fixed_node_allocator<24ul, 32ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2722baf: mov    QWORD PTR [rsp+0x18],rax
    0x2722bb4: lea    rdi,[rsp+0x28]
    0x2722bb9: lea    rsi,[rsp+0x18]
    0x2722bbe: call   1f3a6b0 <bool eastl::operator!=<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&>(eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&> const&, eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&> const&)@plt>
    0x2722bc3: test   al,al
    0x2722bc5: je     2722cdb
    0x2722bcb: lea    rbx,[rsp+0x28]
    0x2722bd0: lea    r12,[rsp+0x8]
    0x2722bd5: lea    r13,[rsp+0x18]
    0x2722bda: nop    WORD PTR [rax+rax*1+0x0]
    0x2722be0: mov    rdi,rbx
    0x2722be3: call   1e5dd30 <eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&>::operator*() const@plt>
    0x2722be8: mov    rbp,QWORD PTR [rax]
    0x2722beb: mov    rdi,rbp
    0x2722bee: call   1fb8a40 <GameCore::Reporting::Notification::Instance::GetType() const@plt>
    0x2722bf3: cmp    eax,0xe661da67
    0x2722bf8: jne    2722cc0
    0x2722bfe: mov    rax,QWORD PTR [rbp+0x0]
    0x2722c02: mov    rdi,rbp
    0x2722c05: call   QWORD PTR [rax+0x28]
    0x2722c08: test   al,al
    0x2722c0a: jne    2722cc0
    0x2722c10: mov    rdi,rbp
    0x2722c13: call   1fb8d00 <GameCore::Reporting::Notification::Instance::IsDismissed() const@plt>
    0x2722c18: test   al,al
    0x2722c1a: jne    2722cc0
    0x2722c20: mov    rdi,rbp
    0x2722c23: call   1e29590 <GameCore::Reporting::Notification::DiplomacySession::GetOtherPlayer() const@plt>
    0x2722c28: cmp    eax,r14d
    0x2722c2b: jne    2722cc0
    0x2722c31: mov    rdi,r12
    0x2722c34: mov    rsi,rbp
    0x2722c37: call   1e1cb70 <GameCore::Reporting::Notification::DiplomacySession::CreateStatement() const@plt>
    0x2722c3c: mov    rdi,QWORD PTR [rsp+0x8]
    0x2722c41: test   rdi,rdi
    0x2722c44: je     2722cc0
    0x2722c46: mov    rax,QWORD PTR [rdi]
    0x2722c49: call   QWORD PTR [rax+0x50]
    0x2722c4c: xor    r15d,r15d
    0x2722c4f: cmp    eax,0x84e9dc8a
    0x2722c54: jne    2722c9b
    0x2722c56: mov    rdi,QWORD PTR [rsp+0x8]
    0x2722c5b: mov    rax,QWORD PTR [rdi]
    0x2722c5e: call   QWORD PTR [rax+0x58]
    0x2722c61: test   al,al
    0x2722c63: je     2722c9b
    0x2722c65: call   1f359d0 <GameCore::Reporting::Notification::Manager::Edit()@plt>
    0x2722c6a: mov    r15,rax
    0x2722c6d: mov    rax,QWORD PTR [r15]
    0x2722c70: mov    r12,QWORD PTR [rax+0x88]
    0x2722c77: lea    rdi,[rsp+0x10]
    0x2722c7c: mov    rsi,rbp
    0x2722c7f: mov    rbp,rdi
    0x2722c82: call   1e413a0 <GameCore::Reporting::Notification::Instance::GetID() const@plt>
    0x2722c87: mov    rdi,r15
    0x2722c8a: mov    rsi,rbp
    0x2722c8d: call   r12
    0x2722c90: mov    r15d,0x1
    0x2722c96: lea    r12,[rsp+0x8]
    0x2722c9b: mov    rdi,QWORD PTR [rsp+0x8]
    0x2722ca0: mov    QWORD PTR [rsp+0x8],0x0
    0x2722ca9: test   rdi,rdi
    0x2722cac: je     2722cb4
    0x2722cae: mov    rax,QWORD PTR [rdi]
    0x2722cb1: call   QWORD PTR [rax+0x8]
    0x2722cb4: test   r15d,r15d
    0x2722cb7: jne    2722cec
    0x2722cb9: nop    DWORD PTR [rax+0x0]
    0x2722cc0: mov    rdi,rbx
    0x2722cc3: call   1e5eed0 <eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&>::operator++()@plt>
    0x2722cc8: mov    rdi,rbx
    0x2722ccb: mov    rsi,r13
    0x2722cce: call   1f3a6b0 <bool eastl::operator!=<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&>(eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&> const&, eastl::ListIterator<GameCore::Reporting::Notification::Instance*, GameCore::Reporting::Notification::Instance* const*, GameCore::Reporting::Notification::Instance* const&> const&)@plt>
    0x2722cd3: test   al,al
    0x2722cd5: jne    2722be0
    0x2722cdb: xor    eax,eax
    0x2722cdd: add    rsp,0x58
    0x2722ce1: pop    rbx
    0x2722ce2: pop    r12
    0x2722ce4: pop    r13
    0x2722ce6: pop    r14
    0x2722ce8: pop    r15
    0x2722cea: pop    rbp
    0x2722ceb: ret
    0x2722cec: mov    al,0x1
    0x2722cee: jmp    2722cdd
    0x2722cf0: jmp    2722cf6
    0x2722cf2: jmp    2722d07
    0x2722cf4: jmp    2722d07
    0x2722cf6: mov    rbx,rax
    0x2722cf9: lea    rdi,[rsp+0x28]
    0x2722cfe: call   1fb3a30 <GameCore::Diplomacy::Deal::Instance::~Instance()@plt>
    0x2722d03: jmp    2722d0a
    0x2722d05: jmp    2722d2b
    0x2722d07: mov    rbx,rax
    0x2722d0a: mov    rdi,QWORD PTR [rsp+0x10]
    0x2722d0f: mov    QWORD PTR [rsp+0x10],0x0
    0x2722d18: test   rdi,rdi
    0x2722d1b: je     2722d23
    0x2722d1d: mov    rax,QWORD PTR [rdi]
    0x2722d20: call   QWORD PTR [rax+0x8]
    0x2722d23: mov    rdi,rbx
    0x2722d26: call   1f76d40 <_Unwind_Resume@plt>
    0x2722d2b: mov    rbx,rax
    0x2722d2e: mov    rdi,QWORD PTR [rsp+0x8]
    0x2722d33: mov    QWORD PTR [rsp+0x8],0x0
    0x2722d3c: test   rdi,rdi
    0x2722d3f: je     2722d23
    0x2722d41: jmp    2722d1d
    */
    ::xp2::unimplemented(0x2722990);
}

} // namespace GameCore::Cache::Diplomacy::Deal

namespace GameCore::Diplomacy::Statement {

// XP2 pending 0x291afc0
bool MakeDeal::GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const {
    /* XP2 assembly
    0x291afc0: push   r15
    0x291afc2: push   r14
    0x291afc4: push   r12
    0x291afc6: push   rbx
    0x291afc7: push   rax
    0x291afc8: mov    r14,rdx
    0x291afcb: mov    r15,rsi
    0x291afce: mov    rbx,rdi
    0x291afd1: call   1e1fc00 <GameCore::Diplomacy::Statement::MakeDeal::GetDealAction() const@plt>
    0x291afd6: cmp    eax,0x3
    0x291afd9: jne    291afe7
    0x291afdb: lea    r12,[rip+0x615687]        # 2f30669 <typeinfo name for GameCore::Diplomacy::Statement::MakeDeal+0x29>
    0x291afe2: jmp    291b0cc
    0x291afe7: mov    rdi,rbx
    0x291afea: call   1e1fc00 <GameCore::Diplomacy::Statement::MakeDeal::GetDealAction() const@plt>
    0x291afef: cmp    eax,0x5
    0x291aff2: jne    291b000
    0x291aff4: lea    r12,[rip+0x615677]        # 2f30672 <typeinfo name for GameCore::Diplomacy::Statement::MakeDeal+0x32>
    0x291affb: jmp    291b0cc
    0x291b000: mov    rdi,rbx
    0x291b003: call   1e1fc00 <GameCore::Diplomacy::Statement::MakeDeal::GetDealAction() const@plt>
    0x291b008: cmp    eax,0x4
    0x291b00b: jne    291b019
    0x291b00d: lea    r12,[rip+0x615667]        # 2f3067b <typeinfo name for GameCore::Diplomacy::Statement::MakeDeal+0x3b>
    0x291b014: jmp    291b0cc
    0x291b019: mov    rdi,rbx
    0x291b01c: call   1e1fc00 <GameCore::Diplomacy::Statement::MakeDeal::GetDealAction() const@plt>
    0x291b021: cmp    eax,0x6
    0x291b024: jne    291b032
    0x291b026: lea    r12,[rip+0x615657]        # 2f30684 <typeinfo name for GameCore::Diplomacy::Statement::MakeDeal+0x44>
    0x291b02d: jmp    291b0cc
    0x291b032: mov    rdi,rbx
    0x291b035: call   1e1fc00 <GameCore::Diplomacy::Statement::MakeDeal::GetDealAction() const@plt>
    0x291b03a: cmp    eax,0x7
    0x291b03d: jne    291b04b
    0x291b03f: lea    r12,[rip+0x615647]        # 2f3068d <typeinfo name for GameCore::Diplomacy::Statement::MakeDeal+0x4d>
    0x291b046: jmp    291b0cc
    0x291b04b: mov    rdi,rbx
    0x291b04e: call   1e1fc00 <GameCore::Diplomacy::Statement::MakeDeal::GetDealAction() const@plt>
    0x291b053: cmp    eax,0x8
    0x291b056: jne    291b061
    0x291b058: lea    r12,[rip+0x60ae72]        # 2f25ed1 <GameCore::Configuration::Game::CurrentVersion+0x5f5>
    0x291b05f: jmp    291b0cc
    0x291b061: mov    rdi,rbx
    0x291b064: call   1ef7b20 <GameCore::Diplomacy::Statement::Instance::GetResponseType() const@plt>
    0x291b069: cmp    eax,0x7e9d1c4a
    0x291b06e: jne    291b079
    0x291b070: lea    r12,[rip+0x61531f]        # 2f30396 <typeinfo name for GameCore::Diplomacy::Statement::Embassy+0x56>
    0x291b077: jmp    291b0cc
    0x291b079: mov    rdi,rbx
    0x291b07c: call   1e1fc00 <GameCore::Diplomacy::Statement::MakeDeal::GetDealAction() const@plt>
    0x291b081: lea    r12,[rip+0x57f556]        # 2e9a5de <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4eae>
    0x291b088: cmp    eax,0x1
    0x291b08b: je     291b0cc
    0x291b08d: mov    rdi,rbx
    0x291b090: call   1ef7b20 <GameCore::Diplomacy::Statement::Instance::GetResponseType() const@plt>
    0x291b095: cmp    eax,0x7332f7d6
    0x291b09a: je     291b0cc
    0x291b09c: mov    rdi,rbx
    0x291b09f: call   1e1fc00 <GameCore::Diplomacy::Statement::MakeDeal::GetDealAction() const@plt>
    0x291b0a4: cmp    eax,0x2
    0x291b0a7: je     291b0c5
    0x291b0a9: mov    rdi,rbx
    0x291b0ac: call   1ef7b20 <GameCore::Diplomacy::Statement::Instance::GetResponseType() const@plt>
    0x291b0b1: cmp    eax,0x164480cd
    0x291b0b6: je     291b0c5
    0x291b0b8: mov    rdi,rbx
    0x291b0bb: call   1e1fc00 <GameCore::Diplomacy::Statement::MakeDeal::GetDealAction() const@plt>
    0x291b0c0: cmp    eax,0xc
    0x291b0c3: jne    291b0f3
    0x291b0c5: lea    r12,[rip+0x57f547]        # 2e9a613 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4ee3>
    0x291b0cc: mov    rax,QWORD PTR [rbx]
    0x291b0cf: mov    rax,QWORD PTR [rax+0x70]
    0x291b0d3: lea    rsi,[rip+0x6155bb]        # 2f30695 <typeinfo name for GameCore::Diplomacy::Statement::MakeDeal+0x55>
    0x291b0da: mov    rdi,rbx
    0x291b0dd: mov    rdx,r12
    0x291b0e0: mov    rcx,r15
    0x291b0e3: mov    r8,r14
    0x291b0e6: add    rsp,0x8
    0x291b0ea: pop    rbx
    0x291b0eb: pop    r12
    0x291b0ed: pop    r14
    0x291b0ef: pop    r15
    0x291b0f1: jmp    rax
    0x291b0f3: xor    r12d,r12d
    0x291b0f6: jmp    291b0cc
    */
    ::xp2::unimplemented(0x291afc0);
}

// XP2 pending 0x291b2b0
// XP2 pending 0x291b2e0
void MakeDeal::Destruct() {
    /* XP2 assembly
    0x291b2b0: push   rbx
    0x291b2b1: mov    rbx,rdi
    0x291b2b4: mov    rax,QWORD PTR [rip+0x120265d]        # 3b1d918 <vtable for GameCore::Diplomacy::Statement::MakeDeal+0x58fb8>
    0x291b2bb: add    rax,0x10
    0x291b2bf: mov    QWORD PTR [rbx],rax
    0x291b2c2: lea    rdi,[rbx+0x38]
    0x291b2c6: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x291b2cb: mov    rdi,rbx
    0x291b2ce: pop    rbx
    0x291b2cf: jmp    1facf10 <GameCore::Diplomacy::Statement::Instance::~Instance()@plt>
    */
    /* XP2 assembly
    0x291b2e0: push   rbx
    0x291b2e1: mov    rbx,rdi
    0x291b2e4: call   1e45450 <GameCore::Diplomacy::Statement::MakeDeal::~MakeDeal()@plt>
    0x291b2e9: mov    rdi,rbx
    0x291b2ec: pop    rbx
    0x291b2ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x291b2b0);
}

// Linux XP2 RVA 0x291b460
MakeDemand::~MakeDemand() = default;

} // namespace GameCore::Diplomacy::Statement

namespace GameCore::Messages {

// XP2 pending 0x2c76110
// XP2 pending 0x2d227b0
void DiplomacyDeal::Destruct() {
    /* XP2 assembly
    0x2c76110: push   rbx
    0x2c76111: mov    rbx,rdi
    0x2c76114: mov    rax,QWORD PTR [rip+0xe98985]        # 3b0eaa0 <vtable for GameCore::Messages::DiplomacyDeal+0x1aa40>
    0x2c7611b: add    rax,0x10
    0x2c7611f: mov    QWORD PTR [rbx],rax
    0x2c76122: lea    rdi,[rbx+0x28]
    0x2c76126: call   1fb3a30 <GameCore::Diplomacy::Deal::Instance::~Instance()@plt>
    0x2c7612b: mov    rdi,rbx
    0x2c7612e: pop    rbx
    0x2c7612f: jmp    1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    */
    /* XP2 assembly
    0x2d227b0: push   rbx
    0x2d227b1: mov    rbx,rdi
    0x2d227b4: call   1f38c50 <GameCore::Messages::DiplomacyDeal::~DiplomacyDeal()@plt>
    0x2d227b9: mov    rdi,rbx
    0x2d227bc: pop    rbx
    0x2d227bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2c76110);
}

// XP2 pending 0x2d22730
void DiplomacyDeal::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d22730: mov    ecx,DWORD PTR [rdi+0x18]
    0x2d22733: mov    r8d,DWORD PTR [rdi+0x1c]
    0x2d22737: mov    r9d,DWORD PTR [rdi+0x20]
    0x2d2273b: lea    r10,[rip+0x262254]        # 2f84996 <typeinfo name for GameCore::Messages::DiplomacyAction+0x26>
    0x2d22742: xor    eax,eax
    0x2d22744: mov    rdi,rsi
    0x2d22747: mov    rsi,rdx
    0x2d2274a: mov    rdx,r10
    0x2d2274d: jmp    1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    */
    ::xp2::unimplemented(0x2d22730);
}

} // namespace GameCore::Messages

namespace Simulation::DealMessages {

bool IsDeal(Id type) { return type == make_deal || type == make_demand; }

} // namespace Simulation::DealMessages

namespace GameCore::Diplomacy::Statement {

void MakeDeal::ReadFields(const Simulation::Diplomacy::Fields& fields, std::span<const Simulation::Diplomacy::Id>) {
    DealFromVariants(fields);
}

} // namespace GameCore::Diplomacy::Statement
