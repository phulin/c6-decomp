#include "Serialization/MemoryOStream.hpp"
#include "GameCore/Messages/DiplomacySession.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/Response.hpp"
#include "GameCore/Messages/DiplomacyStatement.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "Simulation/Diplomacy/MessageRegistry.hpp"
#include "GameCore/Messages/Factory.hpp"
#include "PlotRows.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Diplomacy/Deal/Item/TermSetup.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Reporting/Notification/PlayerNotifications.hpp"
#include "Simulation/TurnEffects.hpp"

#include "GameCore/Diplomacy/Statement/Instance.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation::DealMessages;
using namespace Simulation::Deals;
using enum Action;
using enum Direction;
constexpr Id iron = 0xa56789fe, deal_type = 0x84e9dc8a, demand_type = 0x134ca13e;

void Check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

template<class F>
void Reject(F f, const char* why) {
    try { f(); } catch (const std::exception&) { return; }
    throw std::runtime_error(why);
}

std::string Words(std::initializer_list<Id> fields) {
    std::string out;
    for (Id field : fields)
        for (int shift = 0; shift < 32; shift += 8) out += char(field >> shift);
    return out;
}

void TestTermStream() {
    Context context;
    GameCore::AI::ValueManager rows{{0,1,2,3,4,5}};
    rows.resources = PlotRows::resources({{0x12345678, 0, ""}, {iron, 0, ""}});
    Check(GetResourceTypeHash(rows, 1) == iron && GetResourceTypeHash(rows, iron) == iron &&
          GetResourceTypeHash(rows, 200) == UINT32_MAX, "resource hash or index");
    GameCore::Diplomacy::Deal::Item::Gold gold{context};
    DealTermSetup::ConfigureAmount(gold, 0, 1, 0, 6);
    gold.id = 19;
    gold.parent_id = 2;
    gold.stored_type = 0x98abcdef;
    gold.subtype = 14;
    gold.from_renewed = gold.locked = true;
    gold.parameters[0xff000000] = {3, 0xabcdef01};
    gold.parameters[2] = {2, 9};
    const auto map = Words({1, 2, 2, 2, 0, 0, 9, 0xff000000, 3, 0, 0, 0xabcdef01});
    const auto base = Words({5,19,2,0x98abcdef,14,UINT32_MAX,0,0,1,0x00010001}) + map;
    std::ostringstream fields;
    WriteAction(fields, Action(-7));
    WriteItemType(fields, gold.stored_type);
    std::istringstream raw(fields.str());
    Check(fields.str() == Words({0xfffffff9, 0x98abcdef}) && Int(ReadAction(raw)) == -7 &&
          ReadItemType(raw) == gold.stored_type, "raw enum words");
    std::ostringstream params, item, term;
    gold.WriteParameters(params);
    gold.Instance::Write(item);
    gold.Write(term);
    Check(params.str() == map && item.str() == base && term.str() == base + Words({1, 6}),
          "ordered parameter keys, byte flags and gold tail");
    std::istringstream params_in(map), item_in(base), term_in(term.str());
    GameCore::Diplomacy::Deal::Item::Gold loaded{context};
    loaded.ReadParameters(params_in);
    Check(loaded.parameters == gold.parameters, "base parameter reader");
    loaded.Instance::Read(item_in);
    Check(loaded.id == 19 && loaded.parent_id == 2 && loaded.from_renewed && !loaded.to_renewed &&
          loaded.locked && !loaded.unacceptable && loaded.Instance::IsEquivalent(gold) && !loaded.GetAmount(),
          "base item reader stops before amount");
    loaded.Read(term_in);
    Check(loaded.IsEquivalent(gold), "gold reader");

    GameCore::Diplomacy::Deal::Item::Resources ore{context};
    DealTermSetup::ConfigureAmount(ore, 1, 0, 2, 5);
    ore.resource = 1;
    std::ostringstream ore_params, ore_term;
    Reject([&] { ore.WriteParameters(ore_params); }, "resource definitions required");
    context.definitions = &rows;
    ore.WriteParameters(ore_params);
    ore.Write(ore_term);
    const auto ore_map = Words({1,1,0x234988cf,2,0,0,iron});
    Check(ore_params.str() == ore_map && ore.parameters.empty() && ore.resource == 1 &&
          ore_term.str() == Words({5,0,0,0,0,UINT32_MAX,2,1,0,0}) + ore_map + Words({2,5}),
          "resource index translated on a copy, version two omits trailing hash");
    std::swap(rows.resources[0], rows.resources[1]);
    GameCore::Diplomacy::Deal::Item::Resources decoded{context};
    std::istringstream resource_params(ore_map), resource_in(ore_term.str());
    decoded.ReadParameters(resource_params);
    Check(decoded.resource == 0 && decoded.parameters.empty(), "definition order changed");
    decoded.Read(resource_in);
    Check(decoded.resource == 0 && decoded.GetAmount() == 5 && decoded.duration == 2,
          "resource reader restores index and amount");
    const auto legacy = Words({1,3,5,UINT32_MAX,12,0,1}) + std::string("\1\0", 2) +
                        Words({1,20,0x12345678});
    std::istringstream old(legacy);
    decoded.parent_id = 42;
    decoded.locked = decoded.unacceptable = true;
    decoded.Read(old);
    Check(decoded.resource == 1 && decoded.id == 3 && decoded.GetAmount() == 20 && !decoded.parent_id &&
          decoded.locked && !decoded.unacceptable && decoded.from_renewed, "legacy item gates");
    GameCore::Diplomacy::Deal::Item::Gold extended{context};
    extended.parameters.SetVariant(1, true);
    extended.parameters.SetVariant(2, 1.5f);
    extended.parameters.SetVariant(3, "ok");
    auto nested = std::make_shared<Parameters>();
    nested->SetVariant(9, -3);
    extended.SetValueType({10, 0, 0x05000000, nested});
    nested->clear();
    const auto expected = Words({1,4, 1,1,0,0,1, 2,4,0,0,0x3fc00000, 3,5,0x21000003,1}) +
        std::string("ok\0", 3) + Words({GameCore::Diplomacy::Deal::Item::Instance::value_key,10,0x05000000,0, 1,9,2,0,0,0xfffffffd});
    std::stringstream encoded;
    extended.WriteParameters(encoded);
    Check(encoded.str() == expected, "boolean, float, terminated string and nested map bytes");
    loaded.ReadParameters(encoded);
    Check(loaded.parameters == extended.parameters && encoded.peek() == EOF, "typed map reader");
    std::istringstream malformed(Words({1,1,7,2,0x21000002,4,0}));
    Reject([&] { loaded.ReadParameters(malformed); }, "truncated array parameter rejected");
    std::istringstream active(Words({5,0,0,0,0,1}));
    Reject([&] { decoded.Read(active); }, "truncated item after enactment stamp");
    Check(!decoded.IsEnacted(), "failed decode cannot revoke stock");
}

void TestMessageStream() {
    Context context;
    GameCore::Diplomacy::Deal::Instance offer{context, 3, 4};
    offer.id = 0x12345678;
    offer.demand = true;
    auto& term = DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(offer, 3, 4, 0, 17);
    term.to_renewed = term.unacceptable = true;
    const auto body = Words({5,0x12345678,3,4}) + std::string("\0\1\0", 3) +
        Words({1,0x05eb0df7,5,2,0,0,0,UINT32_MAX,0,3,4,0x01000100,1,0,1,17});
    std::ostringstream out;
    Check(&WriteDeal(out, offer) == &out && out.str() == body, "deal stream with unaligned item count");
    GameCore::Diplomacy::Deal::Instance loaded{context};
    std::istringstream in(body + "x");
    Check(&ReadDeal(in, loaded) == &in && in.get() == 'x' && loaded.items.size() == 1 &&
          loaded.items.front()->deal == &loaded && loaded.items.front()->IsEquivalent(term),
          "reader owns term and leaves next byte");
    GameCore::Messages::DiplomacyDeal blank{context};
    auto message = Simulation::Test::CreateMessage(GameCore::Messages::DiplomacyDeal{context});
    Check(std::string_view(blank.name) == "DiplomacyDeal" && std::string_view(message->name) == GameCore::Messages::DiplomacyDeal::GetInstanceName() &&
          message->type == 0xf06250e4 && !message->GetUnreadiesTurn() &&
          message->proposal.items.empty() && message->proposal.first == -1, "message factory");
    GameCore::Messages::DiplomacyDeal constructed{accepted, 4, 3, offer};
    blank.Init(accepted, 4, 3, offer);
    offer.ClearItems();
    const auto packet = Words({0xf06250e4,1,4,3}) + body;
    std::ostringstream encoded;
    constructed.PutInBufferBody(encoded);
    Check(encoded.str() == packet.substr(4) && Simulation::Messages::Encode(blank) == packet &&
          blank.proposal.items[0].get() != constructed.proposal.items[0].get(),
          "message owns a copy, envelope participants independent of proposal");
    std::istringstream decoded(encoded.str());
    message->SetFromBufferBody(decoded);
    Check(message->from == 4 && message->to == 3 && message->action == accepted &&
          message->proposal.first == 3 && message->proposal.demand &&
          message->proposal.items.at(0)->GetAmount() == 17, "sender and recipient precede deal");
    for (Id v : {1u,2u,3u,4u,5u}) {
        const auto fields = Words({v}) + (v == 2 || v == 3 ? Words({99}) : "") +
            Words({7,3,4}) + char(0) + (v >= 3 ? "\1" : "") + (v >= 5 ? "\1" : "") + Words({0});
        std::istringstream old(fields);
        ReadDeal(old, message->proposal);
        Check(message->proposal.id == 7 && message->proposal.items.empty() &&
              message->proposal.demand == (v >= 3) && message->proposal.gift == (v >= 5),
              "old versions consume obsolete word, clear prior terms and flags");
    }
    std::istringstream bad(body.substr(0,23) + Words({0xbad}));
    ReadDeal(bad, loaded);
    Check(loaded.items.empty(), "unregistered hash consumes only the type word");
    std::istringstream short_body(packet.substr(4, packet.size() - 5));
    Reject([&] { blank.SetFromBufferBody(short_body); }, "short amount");
}

struct Effects : Simulation::TurnEffects {
    std::string events;
    int unready = 0;
    bool EngineWantsUnready(Int) override { ++unready; return true; }
    void BeginPlayerTurn(Int) override {}
    void BeginWorldTurn(Int) override {}
    void BeginPhase(Int) override {}
    void DoTurnActivate(Int, bool) override {}
    void DoTurn(Int) override { events += 't'; }
    void DoInactiveAITurn(Int) override {}
    void ReportTurn(Simulation::TurnReport) override {}
    Int EndTurnBlockingState(Int, bool) override { return -1; }
    bool IsDoneTurn(Int) override { return false; }
    void DoSetTurnComplete(Int, Id) override {}
    bool DoAutomation(Int) override { return false; }
    void DoTurnDeactivate(Int) override {}
    void EndPhase(Int) override {}
    void EndPlayerTurn(Int) override {}
    void StartEndTurnTimer() override {}
    double EndTurnSeconds() const override { return 0; }
    void ReportRound(Simulation::RoundReport) override {}
    void BroadcastGameTurnComplete(GameCore::Messages::GameTurnComplete) override {}
    void EndWorldTurn(Int) override {}
    bool TestAutoPlayEndTurn() override { return false; }
    void ProcessPendingDiplomacy() override { events += 'p'; }
};

struct Game {
    GameCore::Player::Treasury first{0}, second{1};
    Simulation::TreasuryInputs a, b;
    std::vector<std::optional<GameCore::Definition::Resource_Consumption>> rules{std::nullopt};
    GameCore::Player::Resources sender{Simulation::Economic{100}, rules}, recipient{Simulation::Economic{100}, rules};
    GameCore::AI::ValueManager rows{{0,1,2,3,4,5}};
    Context context;
    GameCore::Diplomacy::Deal::Manager deals{context};
    GameCore::Diplomacy::Manager sessions;
    GameCore::Phase::Processor turns;
    Effects effects;
    Simulation::Messages::Manager queue;
    GameCore::Exports::Context messages{queue, turns, effects};
    Requests requests{messages, sessions, deals};
    GameCore::Cache::Diplomacy::Deal::Manager cache{requests};
    Action last = none, previous = none;
    Id statement_type = 0;

    Game() {
        context.players.emplace(0, Player{first, a, sender});
        context.players.emplace(1, Player{second, b, recipient});
        context.definitions = &rows;
        context.turn = 7;
        rows.resources = PlotRows::resources({{iron,0,""}});
        first.SetGoldBalance(10 * 256);
        sessions.players[0].active = true;
        sessions.players[1].active = false;
        sessions.local_player = 0;
        turns.players[0] = turns.players[1] = {.valid=true,.alive=true,.human=true,.major=true};
        turns.BeginTurn(effects);
        effects.events.clear();
        queue.Initialize();
        Bind(messages, sessions, deals);
        messages.broadcast = [&](std::string_view packet) {
            Check(!sessions.pending_deals.empty(), "pending pair before broadcast");
            effects.events += 'b';
            messages.QueueMessage(59, packet);
        };
        queue.signal = [&](Id id) {
            Check(id == 0x9ea4c222 && !queue.IsExecutingMessage(), "signal follows execution");
            effects.events += 's';
        };
        requests.statements.create = [&](Id type, Int from, Int to, const GameCore::Diplomacy::Deal::Instance&,
                                         Action action, Action responding) {
            effects.events += 'c';
            statement_type = type;
            last = action;
            previous = responding;
            return Simulation::Diplomacy::CreateStatement(type, from, to);
        };
        requests.statements.set_response = [&](GameCore::Diplomacy::Statement::Instance&, Action, Action, const GameCore::Diplomacy::Deal::Instance&) {
            effects.events += 'r';
        };
        requests.statements.make_response = [&](const GameCore::Diplomacy::Statement::Instance& prior, Action, Action, const GameCore::Diplomacy::Deal::Instance&) {
            effects.events += 'm';
            return Simulation::Diplomacy::CreateStatement(prior.type, prior.to, prior.from);
        };
    }
};

void TestActiveStream() {
    Game g;
    auto deal = g.deals.CreateDeal(0, 1);
    deal->id = g.deals.next_id++;
    deal->enacted = true;
    auto& payment = DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(*deal, 0, 1, 5, 3);
    payment.enacted_turn = 4;
    auto& shipment = DealTermSetup::AppendResource(*deal, 0, 1, 5, 2, 0);
    shipment.enacted_turn = 4;
    g.context.initialized = false;
    g.deals.AddDeal(std::move(deal));
    DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(*g.deals.GetWorkingDeal(outgoing, 1, 0), 1, 0, 0, 10);
    std::stringstream stream;
    Check(g.deals.Write(stream) && stream.str().substr(0,12) == Words({2,1001,1}),
          "only active deals are serialized");
    Game loaded;
    loaded.sender.ChangeResourceAmount(0, Simulation::ResourceOwnership::Owned, 3);
    loaded.context.players.at(0).BeginExportResource(0, 2);
    loaded.context.players.at(1).BeginImportResource(0, 2);
    Check(loaded.deals.Read(stream) && loaded.deals.next_id == 1001 &&
          stream.peek() == std::char_traits<char>::eof(), "manager stream round trip");
    const auto* live = loaded.deals.GetDealByID(1000);
    Check(live && live->enacted && live->items.size() == 2 && live->items[1]->deal == live &&
          live->items[0]->enacted_turn == 4 && live->items[1]->enacted_turn == 4 &&
          loaded.deals.GetPlayerDeals(1).front() == live && loaded.a.deal_items.at({1000,2}).gold == 3 &&
          loaded.b.deal_items.at({1000,2}).enacted_turn == 4 && loaded.sender.GetAvailableResourceAmount(0) == 1,
          "active stamps and gold lookup restored without replaying exports");
    loaded.context.turn = 9;
    loaded.deals.DoTurn(0);
    Check(loaded.sender.GetAvailableResourceAmount(0) == 3 &&
          loaded.recipient.GetAvailableResourceAmount(0) == 0 && loaded.b.deal_items.empty() &&
          !loaded.deals.GetDealByID(1000), "normal expiry after reload");
    std::istringstream old(Words({1,0}));
    Check(loaded.deals.Read(old) && loaded.deals.next_id == 1001, "old version retains next ID");
    loaded.deals.AddDeal(loaded.deals.CreateDeal(0,1));
    std::istringstream future(Words({3,56}));
    Check(!loaded.deals.Read(future) && loaded.deals.GetPlayerDeals(0).empty() &&
          future.tellg() == 4, "unsupported version clears before rejecting");
}

void TestOfferFactories() {
    GameCore::Diplomacy::Statement::MakeDeal deal{deal_type};
    GameCore::Diplomacy::Statement::MakeDemand demand{demand_type};
    Simulation::Diplomacy::StatementRegistry registry;
    GameCore::Diplomacy::Statement::MakeDemand::Register(registry);
    Check(registry.at(demand_type)(41)->type == 41 && GameCore::Diplomacy::Statement::MakeDeal::GetActionType() == deal_type &&
          GameCore::Diplomacy::Statement::MakeDeal::IsValid() && deal.terms.empty() && demand.terms.empty() &&
          !deal.deal_action && !demand.responding_to && GameCore::Diplomacy::Statement::MakeDeal::Create(5)->type == 5 &&
          GameCore::Diplomacy::Statement::MakeDemand::Create(7)->type == 7, "empty offer defaults and demand registration");
    const auto& fields = GetDealData(deal);
    deal.terms.emplace_back(iron, Int{-7});
    Check(&fields == &deal.terms && std::get<Int>(fields.at(0).second) == -7 &&
          &GetDealData(demand) == &demand.terms && GetDealData(demand).empty(), "borrow each offer's live fields");
    auto a = GameCore::Diplomacy::Statement::MakeDeal::Create(deal_type, 0, 1);
    auto b = GameCore::Diplomacy::Statement::MakeDemand::Create(demand_type, 1, 0);
    Check(a.from == 0 && a.to == 1 && b.from == 1 && b.to == 0 && a.initiator == -1 &&
          b.session == UINT32_MAX, "directed factories leave session state unset");
    GameCore::Diplomacy::Manager m;
    GameCore::Reporting::Notification::PlayerNotifications notices;
    m.players[0].notifications = &notices;
    m.players[1].ai = true;
    b.deal_action = 5;
    notices.records.emplace_back().type = 0xe661da67;
    notices.records.front().id = 9;
    m.players[0].notices[9] = {8, 0};
    int count = 0;
    m.send_notice = [&](Int player, Id kind, const Simulation::Diplomacy::Fields& fields) {
        Check(player == 0 && kind == 0xe661da67 && fields == GameCore::Messages::DiplomacyStatement{b}.fields,
              "deal uses base notification fields");
        m.players[0].notice_statements[9] = fields;
        ++count;
    };
    GameCore::Diplomacy::Statement::MakeDeal::SendNotification(b, nullptr, false, m);
    Check(count == 1 && m.HasPendingDealBetween(1, 0), "derive demand action from notice fields");
    GameCore::Diplomacy::Statement::MakeDeal::SendNotification(b, nullptr, true, m);
    Check(count == 1 && notices.records.front().dismissed && !m.HasPendingDealBetween(1, 0),
          "already delivered deal removes notifications");
}

void TestMemoryStream() {
    using Stream = Serialization::HeapMemoryOStream<Platform::c_eMPoolGameCore, 0, 1024>;
    std::unique_ptr<Serialization::MemoryOStream> stream = std::make_unique<Stream>();
    Check(stream->IsMemoryStream() && !stream->GetOffset() && stream->GetBytes(), "open heap stream");
    *stream << 0x12345678u;
    const std::string fill(1020, 'x');
    stream->bytes.write(fill.data(), fill.size());
    const auto* start = stream->GetBytes();
    Check(stream->GetOffset() == 1024 && !stream->Write("!", 1) && start != stream->GetBytes(),
          "heap stream grows after initial capacity");
    Check(std::string(reinterpret_cast<const char*>(stream->GetBytes()), stream->GetOffset()) ==
          std::string("\x78\x56\x34\x12") + fill + "!", "primitive and block writes survive growth");
    Serialization::MemoryOStream closed;
    Check(closed.Write("x", 1) == 1 && !closed.GetOffset(), "unallocated stream rejects growth");
}

void TestOfferFields() {
    Game g;
    auto& game = g.sessions;
    GameCore::Diplomacy::Deal::Instance proposal{g.context, 0, 1};
    proposal.id = 77;
    proposal.demand = true;
    DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(proposal, 0, 1, 0, 3);
    Simulation::Diplomacy::DealFields terms;
    ToVariants(proposal, terms);
    std::ostringstream body;
    WriteDeal(body, proposal);
    Check(terms == Simulation::Diplomacy::DealFields{{0x197b3dfc, Id(77)}, {0x8edea579, Int(0)},
              {0x17d7f4c3, Int(1)}, {0xe1b900b5, false}, {0x856cee00, true},
              {0xfd1276c8, false}, {0x9740dd19, body.str()}}, "ordered deal summary and bytes");
    GameCore::Diplomacy::Deal::Instance restored{g.context, 1, 0};
    FromVariants(restored, {{0x197b3dfc, Id(77)}});
    Check(!restored.id && restored.first == 1, "summary alone leaves deal unchanged");
    terms[0].second = Id(42);
    terms[1].second = Int(1);
    terms[4].second = false;
    FromVariants(restored, terms);
    Check(restored.id == 77 && restored.first == 0 && restored.demand &&
          restored.items.front()->GetAmount() == 3, "binary terms override summary");
    game.pending_deals = {{0, 1}, {1, 0}};
    PrepareDealFromStatement(game, g.deals, 0, 1, terms);
    auto* out = g.cache.GetWorkingDeal(outgoing, 0, 1);
    auto* in = g.cache.GetWorkingDeal(incoming, 1, 0);
    Check(game.pending_deals == decltype(game.pending_deals){{1, 0}} && out->demand &&
          in->IsEquivalent(*out) && in->items.front().get() != out->items.front().get(),
          "remove pending pair and own both copies");

    auto request_owner = CreateDemand(0, 1, proposal, demanded, proposed);
    auto& request = *request_owner;
    Check(request.type == demand_type && GetDealAction(request) == demanded &&
          request.responding_to == Id(proposed) && request.session == UINT32_MAX, "demand factory");
    request.SetFromPlayer(1);
    request.SetToPlayer(0);
    request.SetResponseType(123);
    request.SetSubType(456);
    SetDealAction(request, adjusted);
    SetRespondingToDealAction(request, demanded);
    SetDeal(request, proposal);
    Check(request.from == 1 && request.to == 0 && request.GetResponseType() == 123 &&
          request.subtype == 456 && GetDealAction(request) == adjusted &&
          request.responding_to == Id(demanded) && request.terms.size() == 7, "statement setters");
    Simulation::Diplomacy::Fields fields;
    request.DealToVariants(fields);
    Check(fields.size() == 14 && fields[11].first == 0x26f0905f && fields[12].first == 0x3c255a0b &&
          fields[13].first == 0xfe1e2e5d, "statement appends nested terms and actions");
    GameCore::Diplomacy::Statement::MakeDeal decoded{-1, -1, 0};
    decoded.DealFromVariants(fields);
    decoded.DealFromVariants({});
    Check(decoded.terms == request.terms && decoded.type == demand_type &&
          GetDealAction(decoded) == adjusted && decoded.responding_to == Id(demanded),
          "absent fields preserve values");
    const auto packet = Simulation::Messages::Encode(GameCore::Messages::DiplomacyStatement{request});
    Check(packet.find(Words({0x26f0905f, 22, 0x41000000, 0, 7})) != std::string::npos &&
          packet.find(Words({0x9740dd19, 5, 0x21000000u | Id(body.str().size()), 1}) + body.str())
              != std::string::npos, "nested vector map and binary term header");
    std::istringstream wire(packet);
    GameCore::Messages::DiplomacyStatement message;
    Simulation::MessageStream::SetFromBuffer(wire, Simulation::Messages::Codec{}, message);
    Check(message.fields == fields, "nested demand round trip");

    auto prior_owner = CreateDeal(0, 1, proposal, proposed, none);
    auto& prior = *prior_owner;
    Check(prior.type == deal_type && prior.GetInitiator() == -1 &&
          prior.GetInitiatorType(game) == UINT32_MAX, "deal factory has no initiator");
    prior.session = 1;
    prior.initiator = 0;
    auto reply_owner = MakeResponse(prior, accepted, proposed, proposal, game);
    const auto& reply = *reply_owner;
    Check(reply.from == 1 && reply.to == 0 && reply.session == 1 && reply.GetInitiator() == 0 &&
          reply.GetInitiatorType(game) == 0xadc9e8ba && reply.response == 0x7332f7d6 &&
          reply.subtype == 0xc20ef7ff && reply.terms == prior.terms, "human acceptance reverses players");
    for (bool external : {false, true}) {
        game.players[0].ai = external;
        Check(prior.GetInitiatorType(game) == (external ? 0x58446a70u : 0xadc9e8bau), "initiator control");
        for (auto choice : {none, accepted, adjusted, rejected, rejected_permanent, proposed, closed}) {
            SetResponse(prior, choice, demanded, proposal, game);
            const bool refused = choice == rejected || choice == rejected_permanent;
            const Id response = refused ? 0x164480cd : choice == accepted || choice == adjusted ? 0x7332f7d6 : 0;
            const Id sub = refused ? (external ? 0x6dce22fe : 0x374a9ab5) :
                choice == accepted ? (external ? 0x988a4fb4 : 0xc20ef7ff) :
                choice == adjusted ? 0x7332f7d6 : 0xb6fa1284;
            Check(prior.response == response && prior.subtype == sub && GetDealAction(prior) == choice &&
                  prior.responding_to == Id(demanded), "decision subtype and previous action");
        }
    }
}

void TestOfferDelivery() {
    Game g;
    auto& game = g.sessions;
    g.requests.statements = {};
    Simulation::Messages::BindDiplomacy(g.queue, game, g.turns, g.effects);
    auto* terms = g.cache.GetWorkingDeal(outgoing, 0, 1);
    DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(*terms, 0, 1, 0, 3);
    std::vector<std::unique_ptr<GameCore::Diplomacy::Statement::Instance>> reports;
    game.deal_report = [&](Id type, const auto& fields) {
        Check(type == 0xfc731e25, "deal report id");
        reports.push_back(Simulation::Diplomacy::CreateNoticeStatement(fields));
    };
    Check(g.requests.SendWorkingDeal(proposed, 0, 1) == 1 && g.queue.HasPendingMessages() &&
          reports.empty(), "send human proposal through diplomacy queue");
    terms->items.front()->SetAmount(7);
    g.queue.ProcessMessages();
    auto* received = g.cache.GetWorkingDeal(incoming, 1, 0);
    Check(game.pending_deals.empty() && reports.size() == 1 && reports.front()->type == deal_type &&
          received->gift && received->items.front()->GetAmount() == 3 && terms->items.front()->GetAmount() == 3 &&
          !g.second.GetGoldBalance(), "statement restores original proposal without enacting");
    auto* session = game.FindOpenSession(0, 1);
    Check(session && session->history.size() == 1, "proposal entered shared session");
    game.local_player = 1;
    g.cache.CopyIncomingToOutgoingWorkingDeal(1, 0);
    Check(g.requests.SendWorkingDeal(accepted, 1, 0, proposed) == 1, "accept human offer");
    g.queue.ProcessMessages();
    Check(!game.HasOpenSession(0, 1) && g.second.GetGoldBalance() == 3 * 256 &&
          g.first.GetGoldBalance() == 7 * 256, "deliver acceptance once before session close");

    Game another;
    auto& host = another.sessions;
    host.local_player = 1;
    host.open.push_back({0, 1});
    auto& owner = host.open.front();
    std::vector<Id> actions;
    host.broadcast_command = [&](Id, Id command, Int) { actions.push_back(command); };
    host.deal_report = [&](Id type, const auto&) { actions.push_back(type); };
    GameCore::Diplomacy::Deal::Instance amount{another.context, 0, 1};
    DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(amount, 0, 1, 0, 1);
    auto s_owner = CreateDeal(0, 1, amount, adjusted, proposed);
    auto& s = *s_owner;
    s.session = owner.id;
    Process(s, &owner, host, another.deals);
    s.terms.clear();
    Process(s, &owner, host, another.deals);
    Check(actions == std::vector<Id>{0xfc731e25, Simulation::Diplomacy::close_command},
          "recipient reports counteroffer and closes empty adjustment");
    host.local_player = 0;
    host.players[1].ai = true;
    s.response = Simulation::Diplomacy::initial;
    Process(s, &owner, host, another.deals);
    Check(owner.pending.back()->response == 0xcaff10c3, "opening protocol acknowledgment");
    s.response = Simulation::Diplomacy::positive;
    Process(s, &owner, host, another.deals);
    Check(owner.pending.back()->subtype == 0xc20ef7ff, "positive acknowledgment");
    s.response = 0x164480cd;
    s.initiator = 1;
    Process(s, &owner, host, another.deals);
    Check(owner.pending.back()->subtype == 0x374a9ab5 && owner.pending.size() == 3,
          "decline acknowledgment follows initiator");
    s.initiator = 0;
    Process(s, &owner, host, another.deals);
    Check(actions.size() == 3 && actions.back() == Simulation::Diplomacy::close_command, "close local decline");
}

void TestTreatyDelivery() {
    GameCore::Player::Diplomacy players[2];
    GameCore::Game::DiplomaticRelations relations{2};
    const Int alive[]{0, 1};
    for (Int id : alive) {
        players[id].player = id;
        players[id].alive_majors = {0, 1};
        relations.players[id] = &players[id];
    }
    Treaties treaties{relations, {}, {}, alive};
    Game g;
    g.context.treaties = &treaties;
    g.requests.statements = {};
    Simulation::Messages::BindDiplomacy(g.queue, g.sessions, g.turns, g.effects);
    auto* offer = g.cache.GetWorkingDeal(outgoing, 0, 1);
    DealTermSetup::AppendAgreement(*offer, 0, 1, 3, GameCore::Diplomacy::Deal::Item::Agreements::open_borders);
    Check(g.requests.SendWorkingDeal(proposed, 0, 1) == 1, "propose open borders");
    g.queue.ProcessMessages();
    Check(!players[1].open_borders_from[0], "proposal alone grants no access");
    g.sessions.local_player = 1;
    g.cache.CopyIncomingToOutgoingWorkingDeal(1, 0);
    Check(g.requests.SendWorkingDeal(accepted, 1, 0, proposed) == 1, "accept open borders");
    g.queue.ProcessMessages();
    Check(players[1].open_borders_from[0] == 1 && !players[0].open_borders_from[1] &&
          GameCore::Diplomacy::Deal::Item::Agreements::Find(g.deals, 0, 1, GameCore::Diplomacy::Deal::Item::Agreements::open_borders), "one-way access after delivery");
    g.context.turn += 3;
    g.deals.DoTurn(1);
    Check(!players[1].open_borders_from[0] && players[1].borders_closed_turn[0] == g.context.turn,
          "receiver upkeep expires the delivered agreement");
}

void TestDispatch() {
    Game g;
    auto& time = g.effects.events;
    GameCore::Diplomacy::Deal::Instance offer{g.context, 0, 1};
    DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(offer, 0, 1, 0, 11);
    g.sessions.pending_deals.emplace_back(0, 1);
    g.context.reject = [&](Reason reason) {
        Check(reason == Reason::gold && g.sessions.pending_deals.empty(), "validation after removal");
        time += 'v';
    };
    const auto count = g.turns.players[0].turn_updates;
    GameCore::Messages::DiplomacyDeal refused{accepted, 0, 1, offer};
    refused.Execute(g.sessions, g.deals, g.turns, g.effects);
    Check(time == "vtp" && g.turns.players[0].turn_updates == count + 1 &&
          g.deals.next_id == 1000 && !g.second.GetGoldBalance(),
          "failed enactment still updates game and pending diplomacy");
    time.clear();
    g.sessions.players[1].ai = true;
    g.sessions.ai_process_deal = [&](Int action, const GameCore::Diplomacy::Deal::Instance& deal, bool flag) {
        Check(action == 2 && !flag && deal.items[0]->GetAmount() == 11, "message passes false");
        time += 'a';
        return 31;
    };
    GameCore::Messages::DiplomacyDeal{rejected, 0, 1, offer}.Execute(g.sessions, g.deals, g.turns, g.effects);
    Check(time == "atp", "external disposition and one unconditional update");
    g.sessions.players[1].ai = false;
    time.clear();
    auto* outgoing_deal = g.cache.GetWorkingDeal(outgoing, 0, 1);
    outgoing_deal->items.at(0)->SetAmount(4);
    DealTermSetup::AppendResource(*outgoing_deal, 0, 1, 2, 2, 0);
    g.sender.ChangeResourceAmount(0, Simulation::ResourceOwnership::Owned, 3, {});
    g.context.enacted = [&](Int from, Int to, const GameCore::Diplomacy::Deal::Instance& live) {
        Check(from == 0 && to == 1 && live.id == 1000 && g.queue.IsExecutingMessage() &&
              g.messages.HasPendingMessages() && g.sessions.pending_deals.empty() &&
              g.sender.GetAvailableResourceAmount(0) == 1 && g.recipient.GetAvailableResourceAmount(0) == 2,
              "live effects while front packet remains pending");
        time += 'e';
    };
    g.messages.SetMessageRecording(true);
    Check(g.cache.SendWorkingDeal(accepted, 0, 1) == 1 && g.messages.HasPendingMessages() &&
          time == "bc" && !g.effects.unready && g.deals.next_id == 1000,
          "deal broadcast before statement creation and separate from execution");
    g.cache.ClearWorkingDeal(outgoing, 0, 1);
    Check(outgoing_deal->items.empty(), "cache clears working terms after encoding");
    g.messages.ProcessMessages();
    auto* live = g.deals.GetDealByID(1000);
    Check(time == "bcetps" && g.first.GetGoldBalance() == 6 * 256 &&
          g.second.GetGoldBalance() == 4 * 256 && live && live->items.size() == 1 &&
          live->items[0]->enacted_turn == 7 && !g.messages.HasPendingMessages(),
          "sender independent, gold and timed resources dispatched before update");
    std::ostringstream recording;
    Check(g.queue.WriteRecordQueue(recording), "recorded accepted deal");
    Game replay;
    replay.sender.ChangeResourceAmount(0, Simulation::ResourceOwnership::Owned, 3, {});
    replay.effects.diplomacy = &replay.sessions;
    replay.sessions.process_statement = [&](const GameCore::Diplomacy::Statement::Instance&, GameCore::Diplomacy::Session::Instance*) {
        replay.effects.events += 'd';
    };
    // Replay in the same human game. A third controller supplies an independent
    // pending statement so GameUpdate exercises the live diplomacy manager.
    replay.sessions.players[2].ai = true;
    replay.sessions.ever_alive = {0, 1, 2};
    replay.sessions.open.push_back({2, 0});
    replay.sessions.open.front().pending.push_back(GameCore::Diplomacy::Statement::Response{2, 0, 123});
    std::istringstream saved(recording.str());
    Check(replay.messages.LoadMessageRecorderState(saved), "load recorded proposal");
    replay.messages.SetMessagePlayback(true);
    replay.messages.ProcessMessages();
    Check(replay.first.GetGoldBalance() == g.first.GetGoldBalance() &&
          replay.second.GetGoldBalance() == g.second.GetGoldBalance() &&
          replay.recipient.GetAvailableResourceAmount(0) == 2 &&
          replay.deals.GetDealByID(1000) && replay.effects.events == "tds",
          "recorded packet drives gameplay then pending diplomacy before signal");
    g.context.turn = 9;
    g.deals.DoTurn(0);
    Check(!g.deals.GetDealByID(1000) && g.sender.GetAvailableResourceAmount(0) == 3 &&
          !g.recipient.GetAvailableResourceAmount(0), "enacted term expires through existing upkeep");
    time.clear();
    g.sessions.pending_deals.emplace_back(1, 0);
    auto& slot = g.queue.GetMessage<GameCore::Messages::DiplomacyDeal>(GameCore::Messages::DiplomacyDeal::type);
    Check(&slot.proposal.context == &g.context, "registered receiver uses live deal context");
    Bind(g.messages, g.sessions, g.deals);
    Check(&slot == &g.queue.GetMessage<GameCore::Messages::DiplomacyDeal>(GameCore::Messages::DiplomacyDeal::type),
          "binding the same manager retains the registered instance");
    g.messages.BroadcastMessage(GameCore::Messages::DiplomacyDeal{closed, 1, 0, GameCore::Diplomacy::Deal::Instance{g.context, 1, 0}});
    g.messages.ProcessMessages();
    Check(slot.action == closed && slot.from == 1 && slot.to == 0 && slot.proposal.items.empty(),
          "close packet decoded into the registered receiver");
    Check(time == "btps" && g.sessions.pending_deals.empty() && g.deals.next_id == 1001,
          "reused receiver consumes empty close packet");
}

void TestRequests() {
    Game g;
    // Isolate request ordering with the statement callbacks below. The live
    // receiver and the built-in statement factories run in TestOfferDelivery.
    g.sessions.deal_manager = nullptr;
    auto& sessions = g.sessions;
    auto& requests = g.requests;
    auto& events = g.effects.events;
    auto& pending_pairs = sessions.pending_deals;
    sessions.deals_enabled = false;
    Check(!requests.SendWorkingDeal(proposed, 0, 1), "disabled");
    sessions.deals_enabled = true;
    Check(!requests.SendWorkingDeal(closed, 0, 99), "no working deal");
    auto* offer = g.cache.GetWorkingDeal(outgoing, 0, 1);
    auto& payment = DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(*offer, 0, 1, 0, 12);
    Check(!requests.SendWorkingDeal(demanded, 0, 1) && !offer->demand &&
          events.empty() && pending_pairs.empty(), "invalid request precedes flag changes");
    Check(requests.SendWorkingDeal(closed, 0, 1) == 1 && events == "bc" &&
          sessions.open.size() == 1 && pending_pairs.size() == 1, "close skips validation");
    payment.SetAmount(3);
    events.clear();
    Check(requests.SendWorkingDeal(proposed, 0, 1) == 1 && offer->gift && !offer->demand &&
          events == "cr" && pending_pairs.size() == 2 && sessions.open.front().pending.size() == 2,
          "one-sided sender gift, duplicate pending pair, create and set response");
    DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(*offer, 1, 0, 0, 0);
    Check(requests.SendWorkingDeal(inspect, 0, 1) == 1 && !offer->gift && !offer->demand,
          "two-sided inspection");
    Check(requests.SendWorkingDeal(demanded, 0, 1) == 1 && !offer->gift && offer->demand &&
          g.statement_type == demand_type, "demand flags");
    Check(requests.SendWorkingDeal(gifted, 0, 1) == 1 && offer->gift && !offer->demand &&
          g.last == proposed && g.statement_type == deal_type, "explicit gift remaps to proposed");
    Check(requests.SendWorkingDeal(adjusted, 0, 1, demanded) == 1 &&
          g.statement_type == demand_type && g.previous == demanded && offer->gift,
          "responding to a demand retains demand statement kind");
    auto& session = sessions.open.front();
    session.history.push_back(GameCore::Diplomacy::Statement::MakeDemand::Create(demand_type, 1, 0));
    session.history.push_back(GameCore::Diplomacy::Statement::Response{0,1,0x123});
    events.clear();
    sessions.process_statement = [&](const GameCore::Diplomacy::Statement::Instance& s, GameCore::Diplomacy::Session::Instance* owner) {
        Check(s.session == session.id && owner == &session && s.type == demand_type, "session id");
        events += 'p';
    };
    Check(requests.SendWorkingDeal(rejected, 0, 1, inspect) == 1 && events == "bmp",
          "local sender broadcasts before immediate response");
    session.history.push_back(GameCore::Diplomacy::Statement::Response{1,0,0xabcd});
    events.clear();
    Check(requests.SendWorkingDeal(rejected_permanent, 0, 1) == 1 && events == "b",
          "unrelated prior statement suppresses response after broadcast");
    sessions.local_player = 1;
    events.clear();
    const auto count = pending_pairs.size();
    Check(requests.SendWorkingDeal(demanded, 0, 1) == 1 && offer->demand && events.empty() &&
          pending_pairs.size() == count, "remote human sender updates flags only");

    auto* in = g.cache.GetWorkingDeal(incoming, 1, 0);
    in->Assign(*offer);
    g.cache.CopyIncomingToOutgoingWorkingDeal(1, 0);
    auto* reverse = g.cache.GetWorkingDeal(outgoing, 1, 0);
    Check(reverse->first == 0 && reverse->second == 1 && reverse->demand,
          "cache forwards incoming copy");
    reverse->RemoveItem(0);
    Check(requests.SendWorkingDeal(proposed, 1, 0) == 1 && reverse->gift,
          "one-sided reverse offer with original party order");
}

void TestExternalChoices() {
    Game g;
    auto& sessions = g.sessions;
    auto& events = g.effects.events;
    sessions.players[1].ai = true;
    auto* offer = g.cache.GetWorkingDeal(outgoing, 0, 1);
    DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(*offer, 0, 1, 0, 2);
    bool direct = true;
    sessions.ai_process_deal = [&](Int action, const GameCore::Diplomacy::Deal::Instance& proposal, bool flag) {
        Check(&proposal == offer && flag == direct && action == Int(proposed), "external request");
        events += 'a';
        return 19;
    };
    Check(g.requests.SendWorkingDeal(proposed, 0, 1) == 1 && events == "a" &&
          sessions.pending_deals.empty() && !g.queue.HasPendingMessages(), "human proposal direct");
    sessions.players[0].ai = true;
    direct = false;
    Check(g.requests.SendWorkingDeal(proposed, 0, 1) == 1 && events == "aa",
          "two external controllers process without human flag");
    sessions.players[1].ai = false;
    sessions.local_player = 1;
    events.clear();
    Check(g.requests.SendWorkingDeal(rejected, 0, 1, equalize) == 1 && events == "c" &&
          !g.queue.HasPendingMessages(), "local recipient suppresses equalize broadcast");
    events.clear();
    Check(g.requests.SendWorkingDeal(rejected, 0, 1) == 1 && events == "bcr",
          "local recipient broadcasts standard rejection");
    sessions.local_player = -1;
    events.clear();
    Check(g.requests.SendWorkingDeal(accepted, 0, 1) == 1 && events == "cr",
          "nonlocal recipient skips broadcast only");
    sessions.players[0].ai = false;
    sessions.players[1].ai = true;
    events.clear();
    Check(g.requests.SendWorkingDeal(accepted, 0, 1) == 1 && events == "bcr",
          "human answer to external controller broadcast without local test");
}

} // namespace

void diplomacy_deal_functions_tests();

int main() {
    try {
        TestTermStream();
        TestMessageStream();
        TestActiveStream();
        TestOfferFactories();
        TestMemoryStream();
        TestOfferFields();
        TestOfferDelivery();
        TestTreatyDelivery();
        TestDispatch();
        TestRequests();
        TestExternalChoices();
        diplomacy_deal_functions_tests();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// XP2 test 0x27228f0 Manager::Initialize
// XP2 test 0x2722900 Manager::Uninitialize
// XP2 test 0x2722910 Manager::GetPlayerDeals
// XP2 test 0x2722950 Manager::CreateDeal
// XP2 test 0x2722960 GameCore::Diplomacy::Deal::Manager::CreateDealItem
// XP2 test 0x2722970 Manager::GetPossibleDealItems
// XP2 test 0x2722990 Manager::ViewPendingDeal

// XP2 test 0x291afc0 MakeDeal::GetNotificationText

// XP2 test 0x2d22730 DiplomacyDeal::DebugPrintBody
