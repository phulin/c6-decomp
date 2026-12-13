#include "c6/deal_messages.hpp"

#include "c6/diplomacy_messages.hpp"
#include "c6/pillage.hpp"
#include "c6/trade_operations.hpp"

#include <stdexcept>

namespace c6::deal_messages {
namespace wire = message_stream;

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
Id GetResourceTypeHash(const plot_yield::Definitions& definitions, Id value) {
    if (value < definitions.resources.size()) return definitions.resources[value].hash;
    return IsHash(value) ? value : UINT32_MAX;
}

} // namespace c6::deal_messages

namespace c6::deals {
namespace wire = message_stream;
namespace {

const plot_yield::Definitions& Definitions(const Context& context) {
    if (!context.definitions) throw std::logic_error("missing deal resource definitions");
    return *context.definitions;
}

// Host TypedVariantMap with option zero, ordered by unsigned key. Only
// inline integer entries are represented. Names are consumed on input.
using Parameters = std::map<Id, Parameter>;

void WriteMap(std::ostream& out, const Parameters& parameters) {
    wire::Write(out, Id(parameters.size()));
    for (const auto& [key, value] : parameters) {
        if (value.tag != 2 && value.tag != 3) throw std::invalid_argument("deal parameter type");
        wire::Write(out, key);
        wire::Write(out, value.tag);
        wire::Write(out, std::uint16_t{0});
        wire::Write(out, 0u);
        wire::Write(out, 0u);
        wire::Write(out, value.bits);
    }
}

void ReadMap(std::istream& in, Parameters& parameters) {
    parameters.clear();
    Id header;
    wire::Read(in, header);
    Id count = header;
    if (header >> 31) wire::Read(in, count);
    for (; count; --count) {
        Id key, flags, width;
        std::uint16_t modifiers;
        Parameter value;
        wire::Read(in, key);
        if ((header & 0x80000001) == 0x80000001) {
            std::uint16_t length;
            wire::Read(in, length);
            in.ignore(length);
        }
        wire::Read(in, value.tag);
        wire::Read(in, modifiers);
        wire::Read(in, flags);
        wire::Read(in, width);
        if ((value.tag != 2 && value.tag != 3) || modifiers || flags || width)
            throw std::runtime_error("unsupported deal parameter");
        wire::Read(in, value.bits);
        parameters[key] = value;
    }
}
} // namespace

// Linux XP2 RVA 0x2c72250
void Item::WriteParameters(std::ostream& out) const {
    wire::Write(out, 1);
    WriteMap(out, parameters);
}

// Linux XP2 RVA 0x2c72220
void Item::ReadParameters(std::istream& in) {
    Int version;
    wire::Read(in, version);
    ReadMap(in, parameters);
}

// Linux XP2 RVA 0x2c73390
void Resources::WriteParameters(std::ostream& out) const {
    auto copy = parameters;
    copy[value_key] = {deal_messages::GetResourceTypeHash(Definitions(context), Id(resource))};
    wire::Write(out, 1);
    WriteMap(out, copy);
}

// Linux XP2 RVA 0x2c73300
void Resources::ReadParameters(std::istream& in) {
    Int version;
    wire::Read(in, version);
    ReadMap(in, parameters);
    const trade_operations::Resources table{Definitions(context)};
    auto node = parameters.extract(value_key);
    const Id value = node ? node.mapped().bits : UINT32_MAX;
    // ReadParameters resolves once, then SetValueType translates that index again.
    SetValueType({Id(table.GetIndex(value))});
}

// Linux XP2 RVA 0x2c72150
void Item::Write(std::ostream& out) const {
    wire::Write(out, 5);
    wire::Write(out, id);
    wire::Write(out, parent_id);
    deal_messages::WriteItemType(out, stored_type);
    wire::Write(out, subtype);
    wire::Write(out, enacted_turn);
    wire::Write(out, duration);
    wire::Write(out, from);
    wire::Write(out, to);
    wire::Write(out, from_renewed);
    wire::Write(out, to_renewed);
    wire::Write(out, locked);
    wire::Write(out, unacceptable);
    WriteParameters(out);
}

// Linux XP2 RVA 0x2c72030
void Item::Read(std::istream& in) {
    Int version, stamp;
    wire::Read(in, version);
    wire::Read(in, id);
    if (version >= 5) wire::Read(in, parent_id);
    else parent_id = 0;
    stored_type = deal_messages::ReadItemType(in);
    if (version >= 2) wire::Read(in, subtype);
    wire::Read(in, stamp);
    wire::Read(in, duration);
    wire::Read(in, from);
    wire::Read(in, to);
    wire::Read(in, from_renewed);
    wire::Read(in, to_renewed);
    if (version >= 3) wire::Read(in, locked);
    if (version >= 4) wire::Read(in, unacceptable);
    else unacceptable = false;
    if (version >= 2) ReadParameters(in);
    enacted_turn = stamp;
}

// Linux XP2 RVA 0x2c70940
void Gold::Write(std::ostream& out) const {
    Item::Write(out);
    wire::Write(out, 1);
    wire::Write(out, amount);
}

// Linux XP2 RVA 0x2c70900
void Gold::Read(std::istream& in) {
    Item::Read(in);
    Int version;
    wire::Read(in, version);
    wire::Read(in, amount);
}

// Linux XP2 RVA 0x2c732c0
void Resources::Write(std::ostream& out) const {
    Item::Write(out);
    wire::Write(out, 2);
    wire::Write(out, amount);
}

// Linux XP2 RVA 0x2c73270
void Resources::Read(std::istream& in) {
    Item::Read(in);
    Int version;
    wire::Read(in, version);
    wire::Read(in, amount);
    if (version == 1) {
        Id hash;
        wire::Read(in, hash);
        const trade_operations::Resources table{Definitions(context)};
        resource = table.GetIndex(Id(table.GetTypeIndex(hash)));
    }
}

// Linux XP2 RVA 0x2c755b0
bool Manager::Read(std::istream& in) {
    deals_.clear();
    players_.clear(); // Drop borrowed views if a manager is reused.
    Id version, count;
    wire::Read(in, version);
    if (version > 2) return false;
    if (version == 2) wire::Read(in, next_id);
    wire::Read(in, count);
    deals_.reserve(count);
    for (; count; --count) {
        auto deal = std::make_unique<Instance>(context_);
        deal_messages::ReadDeal(in, *deal);
        for (const auto& item : deal->items) {
            auto* gold = dynamic_cast<Gold*>(item.get());
            if (gold && gold->IsEnacted() && gold->duration != 0) gold->BindLookup(deal->id);
        }
        AddDeal(std::move(deal));
    }
    return true;
}

// Linux XP2 RVA 0x2c75720
bool Manager::Write(std::ostream& out) const {
    wire::Write(out, 2);
    wire::Write(out, next_id);
    wire::Write(out, Id(deals_.size()));
    for (const auto& deal : deals_) deal_messages::WriteDeal(out, *deal);
    return true;
}

} // namespace c6::deals

namespace c6::deal_messages {

// Linux XP2 RVA 0x2c67c20
std::ostream& WriteDeal(std::ostream& out, const deals::Instance& deal) {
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
std::istream& ReadDeal(std::istream& in, deals::Instance& deal) {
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
        auto item = deals::Manager::CreateDealItem(deal.context, type);
        if (!item) continue;
        item->Read(in);
        deal.AddItem(item);
    }
    return in;
}

// Linux XP2 RVA 0x2d22760
std::string_view DiplomacyDeal::GetInstanceName() { return "DiplomacyDeal"; }

// Linux XP2 RVA 0x2d22560
DiplomacyDeal::DiplomacyDeal(deals::Context& context)
    : name(GetInstanceName()), proposal(context) {}

// Linux XP2 RVA 0x2d225b0
DiplomacyDeal::DiplomacyDeal(Action action, Int from, Int to, const deals::Instance& deal)
    : DiplomacyDeal(deal.context) {
    Init(action, from, to, deal);
}

// Linux XP2 RVA 0x2d22640
void DiplomacyDeal::Init(Action next, Int sender, Int recipient, const deals::Instance& deal) {
    action = next;
    from = sender;
    to = recipient;
    proposal.Assign(deal);
}

// Linux XP2 RVA 0x2d227d0
std::unique_ptr<DiplomacyDeal> DiplomacyDeal::CreateMessage(deals::Context& context) {
    return std::make_unique<DiplomacyDeal>(context);
}

// Linux XP2 RVA 0x2d22840
bool DiplomacyDeal::GetUnreadiesTurn() const { return false; }

// Linux XP2 RVA 0x2d22690
void DiplomacyDeal::PutInBufferBody(std::ostream& out) const {
    WriteAction(out, action);
    wire::Write(out, from);
    wire::Write(out, to);
    WriteDeal(out, proposal);
}

// Linux XP2 RVA 0x2d226e0
void DiplomacyDeal::SetFromBufferBody(std::istream& in) {
    action = ReadAction(in);
    wire::Read(in, from);
    wire::Read(in, to);
    ReadDeal(in, proposal);
}

// Linux XP2 RVA 0x2d22660
void DiplomacyDeal::Execute(diplomacy::Manager& sessions, deals::Manager& manager,
                            Processor& turns, TurnEffects& effects) const {
    sessions.ProcessDeal(Int(action), from, to, proposal, false, manager);
    turns.GameUpdate(effects);
}

void Bind(messages::Context& context, diplomacy::Manager& sessions, deals::Manager& manager) {
    sessions.deal_manager = &manager;
    context.manager.DealMessage(manager.GetContext());
    context.manager.BindMessage<DiplomacyDeal>(DiplomacyDeal::type, messages::Codec{},
        [&sessions, &manager, &turns = context.turns, &effects = context.effects](const auto& message) {
            message.Execute(sessions, manager, turns, effects);
        });
}

// Linux XP2 RVA 0x2c69e90
void ToVariants(const deals::Instance& deal, diplomacy::DealFields& fields) {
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
void FromVariants(deals::Instance& deal, const diplomacy::DealFields& fields) {
    for (const auto& [key, value] : fields) {
        if (key != 0x9740dd19) continue;
        std::istringstream body(std::get<std::string>(value));
        ReadDeal(body, deal);
        return;
    }
}

// Linux XP2 RVA 0x2c751f0
void PrepareDealFromStatement(diplomacy::Manager& game, deals::Manager& deals, Int from, Int to,
                              const diplomacy::DealFields& terms) {
    deals::Instance proposal{deals.GetContext()};
    FromVariants(proposal, terms);
    game.RemovePendingDeal(from, to);
    diplomacy::SetWorkingDeal(deals, deals::Direction::outgoing, from, to, proposal);
    diplomacy::SetWorkingDeal(deals, deals::Direction::incoming, to, from, proposal);
}

// Linux XP2 RVA 0x291aee0
void SetDeal(diplomacy::Statement& statement, const deals::Instance& proposal) {
    ToVariants(proposal, statement.terms);
}

// Linux XP2 RVA 0x2722df0
Action GetDealAction(const diplomacy::Statement& statement) { return Action(statement.deal_action); }

// Linux XP2 RVA 0x291aef0
void SetDealAction(diplomacy::Statement& statement, Action action) { statement.deal_action = Id(action); }

// Linux XP2 RVA 0x291af00
void SetRespondingToDealAction(diplomacy::Statement& statement, Action action) {
    statement.responding_to = Id(action);
}

// Linux XP2 RVA 0x291a930
MakeDeal::MakeDeal(Id kind) : Statement(Statement::Construct(kind)) {}

// Linux XP2 RVA 0x291af10
Id MakeDeal::GetActionType() { return make_deal; }

// Linux XP2 RVA 0x291af70
bool MakeDeal::IsValid() { return true; }

// Linux XP2 RVA 0x291af80
void MakeDeal::SendNotification(const diplomacy::Statement& s, const diplomacy::Session* owner,
                                bool delivered, diplomacy::Manager& game) {
    if (delivered) game.RemoveNotifications(s.GetFromPlayer(), s.GetToPlayer());
    else s.SendNotification(owner, false, game);
}

// Linux XP2 RVA 0x291b120
diplomacy::Statement MakeDeal::Create(Id kind) { return MakeDeal{kind}; }

// Linux XP2 RVA 0x291b200
diplomacy::Statement MakeDeal::Create(Id kind, Int sender, Int recipient) {
    auto statement = Create(kind);
    statement.SetFromPlayer(sender);
    statement.SetToPlayer(recipient);
    return statement;
}

// Linux XP2 RVA 0x291b310
MakeDemand::MakeDemand(Id kind) : MakeDeal(kind) {}

// Linux XP2 RVA 0x291b330
diplomacy::Statement MakeDemand::Create(Id kind) { return MakeDemand{kind}; }

// Linux XP2 RVA 0x291b410
diplomacy::Statement MakeDemand::Create(Id kind, Int sender, Int recipient) {
    auto statement = Create(kind);
    statement.SetFromPlayer(sender);
    statement.SetToPlayer(recipient);
    return statement;
}

// Linux XP2 RVA 0x291b440
void MakeDemand::Register(diplomacy::StatementRegistry& registry) {
    diplomacy::RegisterStatement(registry, make_demand, Create);
}

namespace {
diplomacy::Statement offer(Id type, Int from, Int to, const deals::Instance& proposal,
                           Action action, Action previous) {
    auto statement = diplomacy::CreateStatement(type).value();
    statement.SetFromPlayer(from);
    statement.SetToPlayer(to);
    SetDeal(statement, proposal);
    SetDealAction(statement, action);
    SetRespondingToDealAction(statement, previous);
    return statement;
}
}

// Linux XP2 RVA 0x291b190
diplomacy::Statement CreateDeal(Int from, Int to, const deals::Instance& proposal,
                                Action action, Action previous) {
    return offer(make_deal, from, to, proposal, action, previous);
}

// Linux XP2 RVA 0x291b3a0
diplomacy::Statement CreateDemand(Int from, Int to, const deals::Instance& proposal,
                                  Action action, Action previous) {
    return offer(make_demand, from, to, proposal, action, previous);
}

// Linux XP2 RVA 0x291ade0
void SetResponse(diplomacy::Statement& reply, Action action, Action previous,
                 const deals::Instance& proposal, const diplomacy::Manager& game) {
    Id response = 0, subtype = 0xb6fa1284;
    const auto human = [&] { return game.players.contains(reply.from) && !game.IsAI(reply.from); };
    switch (action) {
    case Action::accepted:
        subtype = human() ? 0xc20ef7ff : 0x988a4fb4;
        response = diplomacy::positive;
        break;
    case Action::rejected:
    case Action::rejected_permanent:
        subtype = human() ? 0x374a9ab5 : 0x6dce22fe;
        response = 0x164480cd;
        break;
    case Action::adjusted:
        response = subtype = diplomacy::positive;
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
diplomacy::Statement MakeResponse(const diplomacy::Statement& prior, Action action, Action previous,
                                  const deals::Instance& proposal, const diplomacy::Manager& game) {
    auto reply = prior.MakeResponse(0, 0xb6fa1284);
    SetResponse(reply, action, previous, proposal, game);
    return reply;
}

// Linux XP2 RVA 0x291a980
void Process(const diplomacy::Statement& s, const diplomacy::Session* session,
             diplomacy::Manager& game, deals::Manager& deals) {
    const auto prepare = [&] {
        if (!s.terms.empty()) PrepareDealFromStatement(game, deals, s.from, s.to, s.terms);
    };
    if (s.GetResponseType() == diplomacy::initial) {
        if (game.IsAI(s.to)) {
            game.AddStatement(s.session, s.MakeResponse(0xcaff10c3));
        } else if (s.from == game.local_player || s.to == game.local_player) {
            prepare();
            diplomacy::Fields fields;
            s.DealToVariants(fields, session);
            if (game.deal_report) game.deal_report(0xfc731e25, fields);
        }
        return;
    }
    if (s.to == game.local_player) {
        prepare();
        const auto action = GetDealAction(s);
        const bool counter = action >= Action::adjusted && action <= Action::inspect;
        if (counter ? s.terms.empty() : game.players.contains(s.from) && !game.IsAI(s.from)) {
            game.CloseSession(s.session);
            return;
        }
    } else if (s.from != game.local_player) {
        return;
    } else if (s.GetResponseType() == diplomacy::positive) {
        if (game.IsAI(s.to)) game.AddStatement(s.session, s.MakeResponse(diplomacy::positive, 0xc20ef7ff));
        else game.CloseSession(s.session);
        return;
    } else if (s.GetResponseType() == 0x164480cd || s.GetResponseType() == 0x8fb405fd) {
        if (s.GetInitiatorType(game) == 0x58446a70)
            game.AddStatement(s.session, s.MakeResponse(s.GetResponseType(), 0x374a9ab5));
        else game.CloseSession(s.session);
        return;
    }
    diplomacy::ProcessBase(s, session, game, game.deal_report);
}

// Linux XP2 RVA 0x2c74aa0
Int Requests::SendWorkingDeal(Action action, Int from, Int to, Action responding_to) const {
    using enum Action;
    if (!diplomacy.IsActionAllowed(make_deal, 0)) return 0;
    auto* deal = deals.GetWorkingDeal(deals::Direction::outgoing, from, to);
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
                return deal->GetItemCount(a, b, deals::Instance::any_type, UINT32_MAX);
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
        DiplomacyDeal message{deal->context};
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
    std::optional<diplomacy::Statement> statement;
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

// Linux XP2 RVA 0x2722920
deals::Instance* Cache::GetWorkingDeal(deals::Direction direction, Int first, Int second) const {
    return requests.deals.GetWorkingDeal(direction, first, second);
}

// Linux XP2 RVA 0x2722930
void Cache::CopyIncomingToOutgoingWorkingDeal(Int first, Int second) const {
    requests.deals.CopyIncomingToOutgoingWorkingDeal(first, second);
}

// Linux XP2 RVA 0x2722940
Int Cache::SendWorkingDeal(Action action, Int from, Int to, Action responding_to) const {
    return requests.SendWorkingDeal(action, from, to, responding_to);
}

// Linux XP2 RVA 0x2722980
void Cache::ClearWorkingDeal(deals::Direction direction, Int first, Int second) const {
    requests.deals.ClearWorkingDeal(direction, first, second);
}

} // namespace c6::deal_messages

#if 0 // XP2 scaffold
// GameCore::Cache::Diplomacy::Deal::Manager
// XP2 pending 0x27228f0
void c6::deal_messages::Cache::Initialize() {
    throw "TODO: reconstruct 0x27228f0";
}
// XP2 pending 0x2722900
void c6::deal_messages::Cache::Uninitialize() {
    throw "TODO: reconstruct 0x2722900";
}
// XP2 pending 0x2722910
const GameCore::Cache::Diplomacy::Deal::DealArray & c6::deal_messages::Cache::GetPlayerDeals(GameCore::PlayerTypes ePlayer) {
    throw "TODO: reconstruct 0x2722910";
}
// XP2 pending 0x2722950
GameCore::Cache::Diplomacy::Deal::DealRef c6::deal_messages::Cache::CreateDeal(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer) {
    throw "TODO: reconstruct 0x2722950";
}
// XP2 pending 0x2722960
GameCore::Cache::Diplomacy::Deal::ItemRef c6::deal_messages::Cache::CreateDealItem(GameCore::Diplomacy::Deal::Item::Types eType) {
    throw "TODO: reconstruct 0x2722960";
}
// XP2 pending 0x2722970
void c6::deal_messages::Cache::GetPossibleDealItems(GameCore::PlayerTypes eThisPlayer, GameCore::PlayerTypes eOtherPlayer, GameCore::Diplomacy::Deal::Item::Types eType, GameCore::Cache::Diplomacy::Deal::ItemArray & kItems) {
    throw "TODO: reconstruct 0x2722970";
}
// XP2 pending 0x2722990
bool c6::deal_messages::Cache::ViewPendingDeal(GameCore::PlayerTypes eThisPlayer, GameCore::PlayerTypes eOtherPlayer) {
    throw "TODO: reconstruct 0x2722990";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Diplomacy::Statement::MakeDeal
// XP2 pending 0x291b2b0
GameCore::Diplomacy::Statement::MakeDeal::~MakeDeal() {
    throw "TODO: reconstruct 0x291b2b0";
}
// XP2 pending 0x291b2e0
GameCore::Diplomacy::Statement::MakeDeal::~MakeDeal() {
    throw "TODO: reconstruct 0x291b2e0";
}
// XP2 pending 0x291afc0
bool GameCore::Diplomacy::Statement::MakeDeal::GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const {
    throw "TODO: reconstruct 0x291afc0";
}
// XP2 pending 0x2722de0
const Data::TypedVariantVectorMap & GameCore::Diplomacy::Statement::MakeDeal::GetDealData() const {
    throw "TODO: reconstruct 0x2722de0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Diplomacy::Statement::MakeDemand
// XP2 pending 0x291b460
c6::deal_messages::MakeDemand::~MakeDemand() {
    throw "TODO: reconstruct 0x291b460";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::DiplomacyDeal
// XP2 pending 0x2c76110
c6::deal_messages::DiplomacyDeal::~DiplomacyDeal() {
    throw "TODO: reconstruct 0x2c76110";
}
// XP2 pending 0x2d227b0
c6::deal_messages::DiplomacyDeal::~DiplomacyDeal() {
    throw "TODO: reconstruct 0x2d227b0";
}
// XP2 pending 0x2d22730
void c6::deal_messages::DiplomacyDeal::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    throw "TODO: reconstruct 0x2d22730";
}
#endif // XP2 scaffold
