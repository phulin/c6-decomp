#include "c6/deals.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <tuple>

namespace {
using namespace c6::deals;
using Kind = c6::ResourceOwnership;
using enum Direction;
constexpr Int q = 256;

void Check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

struct Game {
    std::vector<std::optional<c6::ResourceConsumption>> rules{
        std::nullopt, c6::ResourceConsumption{true, 0, 1, 10},
        c6::ResourceConsumption{false, 0, 0, 0}};
    c6::PlayerResources stock0{c6::Economic{100}, rules};
    c6::PlayerResources stock1{c6::Economic{100}, rules};
    c6::Treasury treasury0{0}, treasury1{1};
    c6::TreasuryInputs gold0, gold1;
    Context context;
    Manager manager{context};

    Game() {
        context.consumption = rules;
        context.players.emplace(0, Player{treasury0, gold0, stock0});
        context.players.emplace(1, Player{treasury1, gold1, stock1});
        context.turn = 7;
    }
};

void TestItem() {
    Game g;
    auto& c = g.context;
    Gold item{c, 0, 1, 3, 4};
    Instance deal{c, 0, 1};
    Check(!item.IsEnacted() && item.GetEndTurn() == 2, "initial enacted turn -1");
    Check(item.Item::IsValid(nullptr) == 1, "living pair");
    item.to = 0;
    Check(item.Item::IsValid(nullptr) == 0, "self trade");
    item.to = 1;
    c.players.at(0).alive = false;
    Check(!item.Item::IsValid(nullptr), "dead sender");
    c.players.at(0).alive = true;
    c.players.at(1).alive = false;
    Check(!item.Item::IsValid(nullptr), "dead receiver");
    c.players.at(1).alive = true;
    item.Item::Enact(99);
    item.PostEnact(99);
    item.OnRemoveFromDeal(deal);
    Check(item.IsEnacted() && item.enacted_turn == 7 && item.GetEndTurn() == 10,
          "stamp and default no-op hooks");
    int queries = 0;
    c.at_war = [&](Int a, Int b) { ++queries; return a == 0 && b == 1 && c.turn == 8; };
    Check(!item.IsExpired(), "normal term");
    c.turn = 8;
    Check(item.IsExpired(), "war");
    c.turn = 10;
    Check(item.IsExpired() && queries == 2, "end turn inclusive and skips war query");
    item.enacted_turn = std::numeric_limits<Int>::max();
    Check(item.GetEndTurn() == std::numeric_limits<Int>::min() + 2, "wrapped signed end");
}

void TestGold() {
    Game g;
    auto& c = g.context;
    std::vector<Reason> reasons;
    c.reject = [&](Reason r) { reasons.push_back(r); };
    Gold gold{c, 0, 1, 0, 5};
    auto& a = g.treasury0;
    auto& b = g.treasury1;
    a.SetGoldBalance(5 * q - 1);
    Check(gold.GetMaxAmount() == 4 && !gold.IsValid(nullptr) && reasons.back() == Reason::gold,
          "lump limit floors balance");
    c.players.at(0).alive = false;
    gold.DoTransfer();
    Check(gold.IsValid(nullptr) == 1 && reasons.back() == Reason::players,
          "gold override returns success on base failure");
    c.players.at(0).alive = true;
    c.players.at(1).alive = false;
    gold.DoTransfer();
    Check(a.GetGoldBalance() == 5 * q - 1 && b.GetGoldBalance() == 0, "both must live to transfer");
    c.players.at(1).alive = true;
    gold.DoTransfer();
    Check(a.GetGoldBalance() == q - 1 && b.GetGoldBalance() == 4 * q, "payment capped at whole balance");
    a.SetGoldBalance(6 * q);
    gold.Enact(8);
    Check(a.GetGoldBalance() == q && b.GetGoldBalance() == 9 * q && gold.IsExpired(),
          "one-time payment in full");
    gold.DoTurn(8);
    Check(g.gold0.deal_items.empty() && g.gold1.deal_items.empty(), "never registered");

    const c6::UnitUpkeep units[]{{2, 1, 0, 0}};
    g.gold0.units = units;
    g.gold0.beliefs_q8 = 7 * q - 1;
    Gold timed{c, 0, 1, 2, 5};
    timed.id = 42;
    Check(timed.GetMaxAmount() == 4 && !timed.IsValid(nullptr) &&
          reasons.back() == Reason::gold_per_turn, "net yield, not balance");
    c.players.at(0).valid = false;
    Check(timed.GetMaxAmount() == 0, "invalid sender");
    c.players.at(0).valid = true;
    g.gold0.beliefs_q8++;
    Check(timed.IsValid(nullptr) == 1, "exact income accepted");
    timed.Enact(9);
    Check(a.GetGoldBalance() == q && b.GetGoldBalance() == 9 * q, "no up-front payment");
    Check(g.gold0.deal_items.at({9, 42}).gold == 5 && g.gold1.deal_items.at({9, 42}).from_player == 0,
          "full amount despite low balance");
    Check(a.GetTotalMaintenance(g.gold0) == 7 * q && b.GetGoldYield(g.gold1) == 5 * q &&
          a.GetLastIncomeExcludingTrade() == 12 * q, "both keys registered and cache refreshed");
    c.turn = 8;
    timed.DoTurn(9);
    Check(b.GetGoldYield(g.gold1) == 5 * q, "early upkeep leaves recurring transfer");
    c.turn = 9;
    timed.DoTurn(9);
    Check(a.GetTotalMaintenance(g.gold0) == 2 * q && b.GetGoldYield(g.gold1) == 0 &&
          a.GetLastIncomeExcludingTrade() == 7 * q, "sender deregisters both keys");
}

void TestImports() {
    using Event = std::tuple<Int, Kind, Int>;
    std::vector<Event> events;
    Game g;
    auto& a = g.context.players.at(0);
    auto& b = g.context.players.at(1);
    a.effects.amount_changed = [&](Int r, Kind k, Int d) { events.emplace_back(r, k, d); };
    b.effects.amount_changed = a.effects.amount_changed;
    b.import_started = [&](Int r, Int n) {
        events.emplace_back(-1, Kind::Imported, n);
        Check(b.resources.GetResourceAmount(r, Kind::Imported) == 0, "signal precedes import");
    };
    a.resources.ChangeResourceAmount(0, Kind::Owned, 3);
    a.BeginExportResource(0, 2);
    b.BeginImportResource(0, 2);
    Check(a.resources.GetAvailableResourceAmount(0) == 1 && b.resources.GetAvailableResourceAmount(0) == 2,
          "temporary transfer");
    a.EndExportResource(0, 2);
    b.EndImportResource(0, 2);
    Check(events == std::vector<Event>{{0, Kind::Owned, -2}, {0, Kind::Exported, 2},
                                      {-1, Kind::Imported, 2}, {0, Kind::Imported, 2},
                                      {0, Kind::Exported, -2}, {0, Kind::Owned, 2},
                                      {0, Kind::Imported, -2}}, "stock mutation order");
    Check(a.resources.GetAvailableResourceAmount(0) == 3 && !b.resources.HasResource(0, Kind::Imported),
          "temporary transfer reversed");
}

void TestResourceQuotes() {
    Game g;
    auto& c = g.context;
    g.stock0.ChangeResourceAmount(0, Kind::Owned, 6);
    g.stock0.ChangeReservedResourceAmount(0, 2);
    g.stock0.ChangeResourceAmount(0, Kind::Imported, 5);
    g.stock0.ChangeResourceAmount(1, Kind::Owned, 20);
    g.stock1.ChangeResourceAmount(1, Kind::Owned, 8);
    Instance proposal{c, 0, 1};
    auto& item = proposal.Append<Resources>(0, 1, 3, 2, 0);
    proposal.Append<Resources>(1, 0, 2, 8, 0);
    proposal.Append<Resources>(0, 1, 5, 1, 0);
    proposal.Append<Gold>(0, 1, 3, 100);
    Check(Resources::GetRemainingResourceAmount(c, 0, 0, &proposal) == 1 &&
          Resources::GetRemainingResourceAmount(c, 0, 1, &proposal) == 10 &&
          Resources::GetRemainingResourceAmount(c, 4, 0, nullptr) == 0,
          "owned net of reservations, capped before matching proposals");
    Check(item.GetMaxAmount() == 3 && item.IsValid(&proposal), "own term added back");
    Resources extra{c, 0, 1, 4, 2, 0};
    Check(extra.IsValid(nullptr) && !extra.IsValid(&proposal), "another offer uses remaining stock");
    extra.parent_id = 4;
    Check(extra.IsValid(&proposal), "child bypass");
    extra.parent_id = 0;
    extra.enacted_turn = 1;
    Check(extra.IsValid(&proposal), "enacted bypass");
    extra.to = 0;
    Check(!extra.IsValid(&proposal), "base failure takes precedence");
    Resources instant{c, 0, 1, 0, 7, 1};
    Check(instant.GetMaxAmount() == 2 && instant.IsValid(nullptr),
          "instant validation checks only positive recipient space");
    g.stock1.ChangeResourceAmount(1, Kind::Owned, 2);
    Check(!instant.IsValid(nullptr), "recipient full");
    g.stock1.ChangeReservedResourceAmount(1, 1);
    Check(instant.GetMaxAmount() == 1 && instant.IsValid(nullptr), "receiver reservations counted");
}

void TestResources() {
    Game g;
    auto& c = g.context;
    g.stock0.ChangeResourceAmount(0, Kind::Owned, 3);
    g.stock0.ChangeResourceAmount(1, Kind::Owned, 2);
    {
        Resources item{c, 0, 1, 0, 5, 1};
        item.Enact(123);
        Check(g.stock0.GetAvailableResourceAmount(1) == 0 && g.stock1.GetAvailableResourceAmount(1) == 5,
              "stockpile delta is not limited to sender balance");
        item.Revoke();
        Check(!item.IsEnacted() && g.stock1.GetAvailableResourceAmount(1) == 5, "instant grant permanent");
        Resources other{c, 0, 1, 0, 2, 2};
        other.Enact(123);
        Check(g.stock0.GetAvailableResourceAmount(2) == 0 && g.stock1.GetAvailableResourceAmount(2) == 0,
              "non-accumulating instant ignored");
    }
    {
        Resources item{c, 0, 1, 2, 1, 0};
        item.Enact(5);
        item.DoTurn(5);
        Check(item.enacted_turn == 7 && g.stock1.GetAvailableResourceAmount(0) == 1, "live import");
        c.turn = 9;
        c.initialized = false;
        item.Revoke();
        Check(item.IsEnacted(), "uninitialized game preserves stamp");
        c.initialized = true;
        c.players.at(1).alive = false;
        item.DoTurn(5);
        item.Revoke();
        Check(!item.IsEnacted() && g.stock0.GetAvailableResourceAmount(0) == 3 &&
              g.stock1.GetAvailableResourceAmount(0) == 0, "valid dead participant still revoked once");
    }
    c.players.at(1).alive = true;
    {
        Resources item{c, 0, 1, 2, 2, 0};
        item.Enact(5);
        Check(g.stock0.GetAvailableResourceAmount(0) == 1, "export applied");
    }
    Check(g.stock0.GetAvailableResourceAmount(0) == 3 && g.stock1.GetAvailableResourceAmount(0) == 0,
          "resource destruction revokes live term");
    Resources invalid{c, 0, 1, 2, 2, -1};
    invalid.Enact(8);
    invalid.Revoke();
    Check(!invalid.IsEnacted(), "invalid resource clears stamp");
    c.players.at(1).alive = false;
    c.players.at(1).valid = false;
    Resources skipped{c, 0, 1, 2, 2, 0};
    skipped.Enact(8);
    Check(skipped.IsEnacted() && g.stock0.GetAvailableResourceAmount(0) == 3, "stamp before alive gate");
    skipped.Revoke();
    Check(!skipped.IsEnacted() && g.stock0.GetAvailableResourceAmount(0) == 3, "invalid player skips reversal");
}

// An injected item exercises the virtual call boundaries and non-Boolean failures.
struct Probe final : Item {
    std::vector<Int>& events;
    Int code;
    Int status = 1;
    Probe(Context& c, Int sender, Int duration, std::vector<Int>& events, Int code)
        : Item(c, sender, 1 - sender, duration, 0), events(events), code(code) {}
    Int IsValid(const Instance* proposal) const override {
        Check(proposal == deal, "owner passed to validation");
        events.push_back(code);
        return status;
    }
    void Enact(Id owner) override {
        Check(owner == deal->id && deal->enacted, "enact after flag");
        Item::Enact(owner);
        events.push_back(10 + code);
    }
    void PostEnact(Id owner) override {
        Check(owner == deal->id, "post-enact owner");
        events.push_back(20 + code);
    }
    void DoTurn(Id owner) override {
        Check(owner == deal->id, "turn owner");
        events.push_back(30 + code);
    }
    void OnRemoveFromDeal(Instance& old) override {
        Check(!deal && !old.GetItemByID(id), "remove after erasure and unlink");
        events.push_back(40 + code);
    }
};

void TestInstance() {
    std::vector<Int> events;
    Game g;
    auto& c = g.context;
    Instance deal{c, 0, 1};
    Check(deal.IsExpired() && deal.GetNextItemID() == 1 && deal.IsValid() == 1, "empty proposal");
    Check(deal.GetOtherPlayer(0) == 1 && deal.GetOtherPlayer(1) == 0 && deal.GetOtherPlayer(9) == 0,
          "non-first maps to first");
    deal.id = 31;
    deal.demand = deal.gift = true;
    auto& one = deal.Append<Probe>(0, 2, events, 1);
    auto& two = deal.Append<Probe>(1, 0, events, 2);
    auto& three = deal.Append<Probe>(1, 3, events, 3);
    Check(one.id == 2 && two.id == 3 && deal.GetNextItemID() == 5 &&
          deal.GetItemByID(4) == &three && !deal.GetItemByID(1), "new IDs scan after append");
    one.status = 0;
    two.status = 7;
    Check(deal.IsValid() == 7 && events == std::vector<Int>{1, 2, 3}, "last failure, all visited");
    events.clear();
    c.players.at(1).alive = false;
    Check(!deal.IsValid() && events.empty(), "invalid participants skip item checks");
    c.players.at(1).alive = true;
    deal.DoTurn(0);
    Check(events.empty() && deal.items.size() == 3, "inactive guard");
    c.enacted = [&](Int a, Int b, const Instance& d) {
        Check(a == 0 && b == 1 && d.items.size() == 3, "enact signal before cleanup");
        events.push_back(50);
    };
    c.demand = [&](Int a, Int b) {
        Check(a == 0 && b == 1 && deal.items.size() == 2, "demand after cleanup");
        events.push_back(51);
    };
    deal.Enact();
    deal.Enact();
    Check(events == std::vector<Int>{11, 12, 13, 21, 22, 23, 50, 42, 51}, "two passes and repeat guard");
    events.clear();
    c.turn = 9;
    Check(!deal.IsExpired(), "partially expired");
    deal.DoTurn(1);
    Check(events == std::vector<Int>{33, 41}, "only active sender ticks, all terms swept");
    Check(deal.RemoveItem(0) == 0 && events.back() == 43 && deal.IsExpired(), "explicit remove");
    deal.Append<Gold>(0, 1, 1, 1);
    deal.ClearItems();
    Check(deal.items.empty() && !deal.enacted && !deal.gift && !deal.demand && !deal.id &&
          deal.first == 0 && deal.second == 1, "clear preserves participants");
}

void TestWar() {
    Game g;
    auto& c = g.context;
    Instance deal{c, 0, 1};
    int reports = 0, war_queries = 0;
    c.at_war = [&](Int, Int) { ++war_queries; return true; };
    c.started_war = [](Int sender, Int) { return sender == 1; };
    c.war_expiration = [&](Int a, Int b, const Item& item) {
        Check(a == 1 && b == 0 && &item == deal.items.front().get(), "initiator first, item still linked");
        ++reports;
    };
    deal.Append<Gold>(0, 1, 30, 1);
    deal.Append<Gold>(1, 0, 30, 1);
    deal.RemoveExpiredItems();
    Check(reports == 1 && deal.items.empty() && war_queries == 4, "one signal, repeated war queries");
    deal.Append<Gold>(1, 0, 30, 1);
    deal.RemoveExpiredItems();
    Check(reports == 2, "sender initiated second cancellation");
}

void TestRegistry() {
    Game g;
    auto& m = g.manager;
    Check(!m.EditPlayerDeals(-1) && m.GetPlayerDeals(0).empty(), "missing lists");
    auto* list = m.EditPlayerDeals(0);
    Check(list && list == m.EditPlayerDeals(0), "reuse player list");
    auto deal = m.CreateDeal(0, 1);
    Check(deal->first == 0 && deal->second == 1 && !deal->id && !deal->enacted, "new deal");
    deal->id = 81;
    auto* entry = deal.get();
    auto& term = deal->Append<Gold>(0, 1, 20, 4);
    m.AddDeal(nullptr);
    m.AddDeal(std::move(deal));
    Check(!deal && m.GetDealByID(81) == entry && !m.GetDealByID(80), "manager ownership");
    Check(m.GetDealItemByID(81, 2) == &term && !m.GetDealItemByID(81, 99) &&
          !m.GetDealItemByID(82, 2), "compound keys");
    Check(m.PlayersHaveDeal(1, 0) && !m.PlayersHaveDeal(0, 2) && m.GetPlayerDeals(0).front() == entry,
          "both indexed");
    m.EditPlayerDeals(2)->push_back(entry);
    m.RemoveDealFromPlayers(entry);
    Check(!m.PlayersHaveDeal(1, 0) && m.GetPlayerDeals(2).empty() && m.GetDealByID(81),
          "unlink all indexes without destroying");
    m.AddDeal(m.CreateDeal(1, 2));
    Check(m.RemoveDeal(0) == 0 && !m.GetDealByID(81) && m.PlayersHaveDeal(2, 1), "stable erase");
    m.AddDeal(m.CreateDeal(-1, 2));
    Check(m.GetPlayerDeals(2).size() == 2, "negative party skipped");
    m.RemoveExpiredDeals();
    Check(m.GetPlayerDeals(2).empty() && !m.GetDealByID(0), "adjacent expirations");
}

void TestWorking() {
    std::vector<Int> events;
    Game g;
    auto& m = g.manager;
    auto& c = g.context;
    Check(!m.EditPlayerWorkingDeals(-1) && !m.EditPlayerWorkingDeals(-1, 1) &&
          !m.GetWorkingDeal(outgoing, 4, 0) && !m.RemoveWorkingDeal(incoming, -1, 0), "invalid slots");
    auto* pairs = m.EditPlayerWorkingDeals(0);
    auto* pair = m.EditPlayerWorkingDeals(0, 1);
    Check(pairs->size() == 1 && pair == m.EditPlayerWorkingDeals(0, 1), "pair reuse");
    auto* offer = m.GetWorkingDeal(outgoing, 0, 1);
    auto* opposite = m.GetWorkingDeal(incoming, 0, 1);
    Check(offer == m.GetWorkingDeal(outgoing, 0, 1) && offer != opposite, "directional slots");
    auto saved = m.RemoveWorkingDeal(incoming, 0, 1);
    Check(saved.get() == opposite && !pair->incoming && pair->outgoing.get() == offer, "ownership transfer");
    offer->Append<Gold>(0, 1, 0, 5);
    m.ClearWorkingDeal(outgoing, 0, 1);
    Check(offer->items.empty(), "clear retains working slot");
    m.ClearWorkingDeal(outgoing, 0, -1);
    auto& term = offer->Append<Gold>(0, 1, 0, 5);
    m.GetWorkingDeal(incoming, 1, 0)->Append<Gold>(1, 0, 0, 1);
    Check(!m.EnactWorkingDeal(0, 9) && !m.EnactWorkingDeal(0, 1) && m.next_id == 1000 &&
          !m.GetDealByID(1000) && m.EditPlayerWorkingDeals(1, 0)->incoming &&
          &term == offer->items.front().get(), "failed validation preserves both proposals");
    g.treasury0.SetGoldBalance(6 * q);
    c.evaluate_q8 = [&](Int player, const Instance& d) {
        Check(m.GetDealByID(1000) == &d && !d.enacted &&
              !m.EditPlayerWorkingDeals(1, 0)->incoming, "registered and counterpart removed before AI");
        events.push_back(10 + player);
        return 0;
    };
    c.enacted = [&](Int, Int, const Instance& d) {
        Check(m.GetDealItemByID(d.id, 2) == &term && g.treasury1.GetGoldBalance() == 5 * q,
              "payment precedes signal");
        events.push_back(20);
    };
    c.recheck_visibility = [&](Int a, Int b) { events.push_back(30 + a * 2 + b); };
    c.report_enacted = [&](Int a, Int b) { events.push_back(40 + a * 2 + b); };
    c.report_expired = [&](Int a, Int b, Id id) {
        Check(a == 0 && b == 1 && id == 1000 && m.GetDealByID(id) == offer, "report before erase");
        events.push_back(50);
    };
    Check(m.EnactWorkingDeal(0, 1) == 1 && m.next_id == 1001 && !m.GetDealByID(1000) &&
          !m.PlayersHaveDeal(0, 1), "instant deal expired immediately");
    Check(events == std::vector<Int>{10, 11, 20, 31, 32, 41, 50}, "acceptance order");
}

void TestModifiers() {
    Game g;
    auto& c = g.context;
    Instance d{c, 0, 1};
    std::vector<Int> events;
    c.find_item_by_type = [&](const Instance& source, Int a, Int b, Id type, Id sub) {
        Check(&source == &d && a == 0 && b == 1 && type == 0x8bbf84cc && sub == 0x209afa81,
              "exclusion lookup");
        return true;
    };
    c.evaluate_q8 = [&](Int player, const Instance&) {
        events.push_back(player);
        return player == 0 ? 11 * q : 11 * q - 1;
    };
    c.change_one_sided_value = [&](Int a, Int b, Int value) {
        Check(a == 1 - b, "counterparty blackboard");
        events.push_back(a * 100 + value);
    };
    g.manager.UpdateDiploModifiers(d, 0, 1);
    Check(events.empty(), "exempt item bypass");
    c.find_item_by_type = {};
    g.manager.UpdateDiploModifiers(d, 0, 1);
    Check(events == std::vector<Int>{0, 1, 111}, "both valuations first, strict threshold");
    c.lopsided_threshold = 9;
    events.clear();
    g.manager.UpdateDiploModifiers(d, 0, 1);
    Check(events == std::vector<Int>{0, 1, 111, 10}, "floor and cross-apply both valuations");
}

void TestUpkeep() {
    for (Int active : {0, 1, 2, -1}) {
        Game g;
        auto& m = g.manager;
        auto& c = g.context;
        g.stock0.ChangeResourceAmount(0, Kind::Owned, 2);
        g.gold0.beliefs_q8 = 6 * q;
        auto* d = m.GetWorkingDeal(outgoing, 0, 1);
        d->Append<Gold>(0, 1, 2, 4);
        d->Append<Resources>(0, 1, 2, 1, 0);
        Check(m.EnactWorkingDeal(0, 1) == 1 && g.stock1.GetAvailableResourceAmount(0) == 1 &&
              m.PlayersHaveDeal(1, 0), "live mixed deal");
        c.turn = 8;
        m.DoTurn(0);
        Check(m.GetDealByID(1000) && g.gold1.deal_items.size() == 1, "not yet expired");
        c.turn = 9;
        (void)g.treasury0.DoTaxForGold(g.gold0);
        (void)g.treasury1.DoTaxForGold(g.gold1);
        Check(g.treasury0.GetGoldBalance() == 2 * q && g.treasury1.GetGoldBalance() == 4 * q,
              "tax sees face value before deal tick");
        int reports = 0;
        c.report_expired = [&](Int, Int, Id id) {
            Check(id == 1000 && m.PlayersHaveDeal(0, 1), "still linked at report");
            Check(m.GetDealByID(id)->items.size() == (active == 0 || active == 1 ? 0u : 2u),
                  "nonparticipants skip instance cleanup");
            ++reports;
        };
        m.DoTurn(active);
        Check(reports == 1 && !m.PlayersHaveDeal(0, 1) && !m.GetDealByID(1000), "global sweep");
        Check(g.stock0.GetAvailableResourceAmount(0) == 2 && g.stock1.GetAvailableResourceAmount(0) == 0,
              "resource restored once on every path");
        Check(g.gold0.deal_items.empty() && g.gold1.deal_items.empty() &&
              g.treasury1.GetGoldYield(g.gold1) == 0 && g.treasury0.GetTotalMaintenance(g.gold0) == 0,
              "removed items cannot pay");
        Check(g.treasury0.GetLastIncomeExcludingTrade() == (active == 0 ? 6 : 10) * q,
              "only sender tick refreshes treasury cache");
        (void)g.treasury0.DoTaxForGold(g.gold0);
        Check(g.treasury0.GetGoldBalance() == 8 * q, "next collection omits expired transfer");
    }
}
}  // namespace

int main() {
    try {
        TestItem();
        TestGold();
        TestImports();
        TestResourceQuotes();
        TestResources();
        TestInstance();
        TestWar();
        TestRegistry();
        TestWorking();
        TestModifiers();
        TestUpkeep();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
