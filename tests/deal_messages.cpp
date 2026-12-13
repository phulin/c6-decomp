#include "c6/deal_messages.hpp"

#include "c6/plot_yield.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6::deal_messages;
using namespace c6::deals;
using enum Action;
using enum Direction;
using c6::diplomacy::Statement;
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
    c6::plot_yield::Definitions rows{{0,1,2,3,4,5}};
    rows.resources = {{0x12345678, 0, ""}, {iron, 0, ""}};
    Check(GetResourceTypeHash(rows, 1) == iron && GetResourceTypeHash(rows, iron) == iron &&
          GetResourceTypeHash(rows, 200) == UINT32_MAX, "resource hash or index");
    Gold gold{context, 0, 1, 0, 6};
    gold.id = 19;
    gold.parent_id = 2;
    gold.stored_type = 0x98abcdef;
    gold.subtype = 14;
    gold.from_renewed = gold.locked = true;
    gold.parameters[0xff000000] = {0xabcdef01, 3};
    gold.parameters[2] = {9};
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
    gold.Item::Write(item);
    gold.Write(term);
    Check(params.str() == map && item.str() == base && term.str() == base + Words({1, 6}),
          "ordered parameter keys, byte flags and gold tail");
    std::istringstream params_in(map), item_in(base), term_in(term.str());
    Gold loaded{context};
    loaded.ReadParameters(params_in);
    Check(loaded.parameters == gold.parameters, "base parameter reader");
    loaded.Item::Read(item_in);
    Check(loaded.id == 19 && loaded.parent_id == 2 && loaded.from_renewed && !loaded.to_renewed &&
          loaded.locked && !loaded.unacceptable && loaded.Item::IsEquivalent(gold) && !loaded.amount,
          "base item reader stops before amount");
    loaded.Read(term_in);
    Check(loaded.IsEquivalent(gold), "gold reader");

    Resources ore{context, 1, 0, 2, 5, 1};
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
    Resources decoded{context};
    std::istringstream resource_params(ore_map), resource_in(ore_term.str());
    decoded.ReadParameters(resource_params);
    Check(decoded.resource == 0 && decoded.parameters.empty(), "definition order changed");
    decoded.Read(resource_in);
    Check(decoded.resource == 0 && decoded.amount == 5 && decoded.duration == 2,
          "resource reader restores index and amount");
    const auto legacy = Words({1,3,5,UINT32_MAX,12,0,1}) + std::string("\1\0", 2) +
                        Words({1,20,0x12345678});
    std::istringstream old(legacy);
    decoded.parent_id = 42;
    decoded.locked = decoded.unacceptable = true;
    decoded.Read(old);
    Check(decoded.resource == 1 && decoded.id == 3 && decoded.amount == 20 && !decoded.parent_id &&
          decoded.locked && !decoded.unacceptable && decoded.from_renewed, "legacy item gates");
    std::istringstream malformed(Words({1,1,7,2,0x21000001,4,0}));
    Reject([&] { loaded.ReadParameters(malformed); }, "array parameter rejected");
    std::istringstream active(Words({5,0,0,0,0,1}));
    Reject([&] { decoded.Read(active); }, "resource proposal cannot carry enacted stamp");
    Check(!decoded.IsEnacted(), "failed decode cannot revoke stock");
}

void TestMessageStream() {
    Context context;
    Instance offer{context, 3, 4};
    offer.id = 0x12345678;
    offer.demand = true;
    auto& term = offer.Append<Gold>(3, 4, 0, 17);
    term.to_renewed = term.unacceptable = true;
    const auto body = Words({5,0x12345678,3,4}) + std::string("\0\1\0", 3) +
        Words({1,0x05eb0df7,5,2,0,0,0,UINT32_MAX,0,3,4,0x01000100,1,0,1,17});
    std::ostringstream out;
    Check(&WriteDeal(out, offer) == &out && out.str() == body, "deal stream with unaligned item count");
    Instance loaded{context};
    std::istringstream in(body + "x");
    Check(&ReadDeal(in, loaded) == &in && in.get() == 'x' && loaded.items.size() == 1 &&
          loaded.items.front()->deal == &loaded && loaded.items.front()->IsEquivalent(term),
          "reader owns term and leaves next byte");
    DiplomacyDeal blank{context};
    auto message = DiplomacyDeal::CreateMessage(context);
    Check(blank.name == "DiplomacyDeal" && message->name == DiplomacyDeal::GetInstanceName() &&
          message->type == 0xf06250e4 && !message->GetUnreadiesTurn() &&
          message->proposal.items.empty() && message->proposal.first == -1, "message factory");
    DiplomacyDeal constructed{accepted, 4, 3, offer};
    blank.Init(accepted, 4, 3, offer);
    offer.ClearItems();
    const auto packet = Words({0xf06250e4,1,4,3}) + body;
    std::ostringstream encoded;
    constructed.PutInBufferBody(encoded);
    Check(encoded.str() == packet.substr(4) && c6::messages::Encode(blank) == packet &&
          blank.proposal.items[0].get() != constructed.proposal.items[0].get(),
          "message owns a copy, envelope participants independent of proposal");
    std::istringstream decoded(encoded.str());
    message->SetFromBufferBody(decoded);
    Check(message->from == 4 && message->to == 3 && message->action == accepted &&
          message->proposal.first == 3 && message->proposal.demand &&
          message->proposal.items.at(0)->amount == 17, "sender and recipient precede deal");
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
    Reject([&] { ReadDeal(bad, loaded); }, "unsupported item class");
    std::istringstream short_body(packet.substr(4, packet.size() - 5));
    Reject([&] { blank.SetFromBufferBody(short_body); }, "short amount");
}

struct Effects : c6::TurnEffects {
    std::string events;
    int unready = 0;
    bool EngineWantsUnready(Int) override { ++unready; return true; }
    void BeginPlayerTurn(Int) override {}
    void BeginWorldTurn(Int) override {}
    void BeginPhase(Int) override {}
    void DoTurnActivate(Int, bool) override {}
    void DoTurn(Int) override { events += 't'; }
    void DoInactiveAITurn(Int) override {}
    void ReportTurn(c6::TurnReport) override {}
    Int EndTurnBlockingState(Int, bool) override { return -1; }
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
    void ProcessPendingDiplomacy() override { events += 'p'; }
};

struct Game {
    c6::Treasury first{0}, second{1};
    c6::TreasuryInputs a, b;
    std::vector<std::optional<c6::ResourceConsumption>> rules{std::nullopt};
    c6::PlayerResources sender{c6::Economic{100}, rules}, recipient{c6::Economic{100}, rules};
    c6::plot_yield::Definitions rows{{0,1,2,3,4,5}};
    Context context;
    Manager deals{context};
    c6::diplomacy::Manager sessions;
    c6::Processor turns;
    Effects effects;
    c6::messages::Manager queue;
    c6::messages::Context messages{queue, turns, effects};
    Requests requests{messages, sessions, deals};
    Cache cache{requests};
    Action last = none, previous = none;
    Id statement_type = 0;

    Game() {
        context.players.emplace(0, Player{first, a, sender});
        context.players.emplace(1, Player{second, b, recipient});
        context.definitions = &rows;
        context.turn = 7;
        rows.resources = {{iron,0,""}};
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
        requests.statements.create = [&](Id type, Int from, Int to, const Instance&,
                                         Action action, Action responding) {
            effects.events += 'c';
            statement_type = type;
            last = action;
            previous = responding;
            return Statement{from, to, type};
        };
        requests.statements.set_response = [&](Statement&, Action, Action, const Instance&) {
            effects.events += 'r';
        };
        requests.statements.make_response = [&](const Statement& prior, Action, Action, const Instance&) {
            effects.events += 'm';
            return Statement{prior.to, prior.from, prior.type};
        };
    }
};

void TestDispatch() {
    Game g;
    auto& time = g.effects.events;
    Instance offer{g.context, 0, 1};
    offer.Append<Gold>(0, 1, 0, 11);
    g.sessions.pending_deals.emplace_back(0, 1);
    g.context.reject = [&](Reason reason) {
        Check(reason == Reason::gold && g.sessions.pending_deals.empty(), "validation after removal");
        time += 'v';
    };
    const auto count = g.turns.players[0].turn_updates;
    DiplomacyDeal refused{accepted, 0, 1, offer};
    refused.Execute(g.sessions, g.deals, g.turns, g.effects);
    Check(time == "vtp" && g.turns.players[0].turn_updates == count + 1 &&
          g.deals.next_id == 1000 && !g.second.GetGoldBalance(),
          "failed enactment still updates game and pending diplomacy");
    time.clear();
    g.sessions.players[1].ai = true;
    g.sessions.ai_process_deal = [&](Int action, const Instance& deal, bool flag) {
        Check(action == 2 && !flag && deal.items[0]->amount == 11, "message passes false");
        time += 'a';
        return 31;
    };
    DiplomacyDeal{rejected, 0, 1, offer}.Execute(g.sessions, g.deals, g.turns, g.effects);
    Check(time == "atp", "external disposition and one unconditional update");
    g.sessions.players[1].ai = false;
    time.clear();
    auto* outgoing_deal = g.cache.GetWorkingDeal(outgoing, 0, 1);
    outgoing_deal->items.at(0)->amount = 4;
    outgoing_deal->Append<Resources>(0, 1, 2, 2, 0);
    g.sender.ChangeResourceAmount(0, c6::ResourceOwnership::Owned, 3, {});
    g.context.enacted = [&](Int from, Int to, const Instance& live) {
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
    replay.sender.ChangeResourceAmount(0, c6::ResourceOwnership::Owned, 3, {});
    replay.effects.diplomacy = &replay.sessions;
    replay.sessions.process_statement = [&](const Statement&, c6::diplomacy::Session*) {
        replay.effects.events += 'd';
    };
    // Replay in the same human game. A third controller supplies an independent
    // pending statement so GameUpdate exercises the live diplomacy manager.
    replay.sessions.players[2].ai = true;
    replay.sessions.ever_alive = {0, 1, 2};
    replay.sessions.open.push_back({2, 0});
    replay.sessions.open.front().pending.push_back({2, 0, 123});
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
    g.messages.BroadcastMessage(DiplomacyDeal{closed, 1, 0, Instance{g.context, 1, 0}});
    g.messages.ProcessMessages();
    Check(time == "btps" && g.sessions.pending_deals.empty() && g.deals.next_id == 1001,
          "reused receiver consumes empty close packet");
}

void TestRequests() {
    Game g;
    auto& sessions = g.sessions;
    auto& requests = g.requests;
    auto& events = g.effects.events;
    auto& pending_pairs = sessions.pending_deals;
    sessions.deals_enabled = false;
    Check(!requests.SendWorkingDeal(proposed, 0, 1), "disabled");
    sessions.deals_enabled = true;
    Check(!requests.SendWorkingDeal(closed, 0, 99), "no working deal");
    auto* offer = g.cache.GetWorkingDeal(outgoing, 0, 1);
    auto& payment = offer->Append<Gold>(0, 1, 0, 12);
    Check(!requests.SendWorkingDeal(demanded, 0, 1) && !offer->demand &&
          events.empty() && pending_pairs.empty(), "invalid request precedes flag changes");
    Check(requests.SendWorkingDeal(closed, 0, 1) == 1 && events == "bc" &&
          sessions.open.size() == 1 && pending_pairs.size() == 1, "close skips validation");
    payment.amount = 3;
    events.clear();
    Check(requests.SendWorkingDeal(proposed, 0, 1) == 1 && offer->gift && !offer->demand &&
          events == "cr" && pending_pairs.size() == 2 && sessions.open.front().pending.size() == 2,
          "one-sided sender gift, duplicate pending pair, create and set response");
    offer->Append<Gold>(1, 0, 0, 0);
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
    session.history.push_back({1,0,demand_type});
    session.history.push_back({0,1,0x123});
    events.clear();
    sessions.process_statement = [&](const Statement& s, c6::diplomacy::Session* owner) {
        Check(s.session == session.id && owner == &session && s.type == demand_type, "session id");
        events += 'p';
    };
    Check(requests.SendWorkingDeal(rejected, 0, 1, inspect) == 1 && events == "bmp",
          "local sender broadcasts before immediate response");
    session.history.push_back({1,0,0xabcd});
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
    offer->Append<Gold>(0,1,0,2);
    bool direct = true;
    sessions.ai_process_deal = [&](Int action, const Instance& proposal, bool flag) {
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

int main() {
    try {
        TestTermStream();
        TestMessageStream();
        TestDispatch();
        TestRequests();
        TestExternalChoices();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
