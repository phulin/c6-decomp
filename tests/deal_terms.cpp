#include "c6/deal_terms.hpp"
#include "c6/deal_messages.hpp"
#include "c6/city_transfer.hpp"
#include "c6/congress.hpp"
#include "c6/elimination.hpp"
#include "c6/espionage.hpp"
#include "c6/relics.hpp"
#include "c6/treaty_terms.hpp"
#include "construction_fixture.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
using namespace c6::deals;

void Check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

struct Game {
    c6::Treasury money{0};
    c6::TreasuryInputs gold;
    c6::PlayerResources stock{c6::Economic{100}, {}};
    Context c;
    Manager manager{c};
    std::vector<Reason> failures;

    Game() {
        c.turn = 12;
        for (Int id : {0, 1}) c.players.emplace(id, Player{money, gold, stock});
        c.reject = [&](Reason reason) { failures.push_back(reason); };
    }
};

void Factory() {
    Game game;
    auto& c = game.c;
    Check(Gold::Create(c)->GetType() == Gold::type && Resources::Create(c)->resource == -1,
          "gold and resource creators");
    Instance offer{c, 0, 1};
    for (Id hash : {Favor::type, Gold::type, Resources::type, Cities::type,
                    Agreements::type, Captive::type, GreatWork::type}) {
        auto item = Manager::CreateDealItem(c, hash);
        Check(item && item->GetType() == hash && !item->deal && !item->id && !item->stored_type,
              "registered term");
        item->from = 0;
        item->to = 1;
        offer.AddItem(item);
    }
    Check(!Manager::CreateDealItem(c, Instance::any_type), "unregistered class");
    offer.enacted = offer.demand = offer.gift = true;
    offer.items[1]->enacted_turn = 11;
    offer.items[2]->parent_id = offer.items[1]->id;
    Instance copy{c};
    copy.Assign(offer);
    Check(copy.items.size() == 7 && copy.enacted && copy.gift && copy.demand &&
          copy.IsEquivalent(offer) && copy.items[1]->enacted_turn == 11 &&
          copy.items[2]->GetParent() == copy.items[1].get() &&
          copy.items[2]->GetParentType() == Gold::type && !copy.items[0]->GetParent() &&
          copy.items[0]->GetParentType() == 0, "all registered terms copied to new owner");
    for (const auto& item : copy.items)
        Check(item->deal == &copy && item.get() != offer.GetItemByID(item->id), "independent terms");
    Check(copy.items[0]->GetValueType() == Parameter{UINT32_MAX} &&
          copy.items[3]->GetValueType() == Parameter{UINT32_MAX, 3}, "typed value and missing key");
}

void TestFavor() {
    Game game;
    auto& c = game.c;
    c6::congress::Player a{}, b{};
    a.id = 0;
    b.id = 1;
    a.favor = 9;
    b.favor = 4;
    c.players.at(0).congress = &a;
    c.players.at(1).congress = &b;
    auto term = Favor::Create(c);
    Check(term->GetType() == 0x89431d84 && !term->amount && !term->GetMaxAmount(), "favor defaults");
    Favor other{c, 0, 1, 0, 10};
    term->Assign(other);
    term->Assign(Gold{c});
    Check(term->IsEquivalent(other) && term->GetMaxAmount() == 9 && term->IsValid(nullptr) == 0 &&
          game.failures.back() == Reason::favor, "insufficient favor");
    c.players.at(1).alive = false;
    Check(term->IsValid(nullptr) == 1 && game.failures.back() == Reason::players,
          "base rejection leaves native success register");
    term->DoTransfer();
    Check(a.favor == 9 && b.favor == 4, "dead receiver");
    c.players.at(1).alive = true;
    std::vector<Int> order;
    a.favor_changed = b.favor_changed = [&](Int id, Int delta, Int reason) {
        Check(reason == 11 && !c.players.at(0).traded_favor, "transfer reason and tracking order");
        order.push_back(id);
        order.push_back(delta);
    };
    term->Enact(7);
    term->DoTurn(7);
    Check(term->enacted_turn == 12 && a.favor == 0 && b.favor == 13 && b.favor_earned == 9 &&
          c.players.at(0).traded_favor == 9 && order == std::vector<Int>({0,-9,1,9}),
          "bounded payment, signal order and no repeat");
    other.amount = 0;
    Check(!term->IsEquivalent(other) && other.IsValid(nullptr) == 1, "amount comparison");
}

void TestCaptive() {
    Game game;
    auto& c = game.c;
    c6::elimination::Captivity prison;
    prison.spies = {{0,4,3,1}, {1,5,3,2,{8}}, {1,5,6,2}};
    c6::PlayerEspionage spies{1};
    spies.off_map = {{8,3}, {4,9}, {1,3}};
    c.players.at(0).captivity = &prison;
    c.players.at(1).espionage = &spies;
    auto offer = Captive::Create(c);
    Check(offer->GetType() == 0x9cadb110 && offer->GetCapturedSpyIndex() == -1, "captive defaults");
    Captive term{c};
    term.from = 0;
    term.to = 1;
    term.SetCapturedSpyIndex(3);
    offer->Assign(term);
    offer->Assign(Gold{c});
    Check(offer->IsEquivalent(term) && term.IsValid(nullptr) == 1, "match by name and owner");
    term.SetCapturedSpyIndex(4);
    Check(!offer->IsEquivalent(term) && !term.IsValid(nullptr) &&
          game.failures.back() == Reason::captive, "missing captive");
    spies.capital = [] { return std::optional<c6::PlotCoord>{}; };
    offer->Enact(4);
    Check(offer->IsEnacted() && offer->GetCapturedSpyIndex() == 3 && prison.spies.size() == 3,
          "missing capital preserves capture");
    spies.capital = [] { return std::optional{c6::PlotCoord{2, 4}}; };
    Int calls = 0;
    spies.init_unit = [&](Int owner, c6::PlotCoord location, Id hash, bool returning) -> c6::SpyUnit* {
        Check(owner == 1 && location == c6::PlotCoord{2, 4} && hash == 5 && returning &&
              spies.off_map.size() == 3 && prison.spies.size() == 3, "return precedes both removals");
        ++calls;
        return nullptr;
    };
    offer->Enact(4);
    offer->DoTurn(4);
    Check(calls == 1 && offer->GetCapturedSpyIndex() == -1 && prison.spies.size() == 2 &&
          !prison.GetCapturedSpy(1,3) && prison.GetCapturedSpy(0,3) &&
          spies.off_map.size() == 1 && spies.off_map[0].name == 9, "failed spawn still releases spy");
    RemoveOffMapSpy(spies, c6::OffMapSpy{14, 9});
    Check(spies.off_map.empty(), "off-map removal uses name alone");
}

void TestWorks() {
    Game game;
    auto& c = game.c;
    c6::Map map{12, 8, true, false};
    c6::Random rng;
    c6::relics::Rules rules;
    rules.definitions = {{5}, {4}};
    rules.valid = {{8,4}, {8,5}, {9,4}};
    rules.buildings.resize(1);
    c6::relics::Culture culture{rng, rules, 12};
    culture.works.emplace_back(0, 0, "one", 1);
    culture.works.emplace_back(1, 1, "two", 2);
    culture.works.emplace_back(-1, 1, "unknown", 3);
    c6::City a{3,0}, b{2,0};
    c6::identity::CulturalIdentity first{a,0,{0,1}}, second{b,1,{3,4}};
    c6::CityBuildings buildings{{{7}}};
    c6::relics::Buildings x{first, buildings, {{0, {{8,0}}}}}, y{second, buildings, {{0, {{8,1}}}}};
    c6::religion::PlayerReligion owner0{0}, owner1{1};
    c6::relics::Player left{owner0,map,culture,{&x,1}}, right{owner1,map,culture,{&y,1}};
    c.players.at(0).culture = &left;
    c.players.at(1).culture = &right;
    const Int one[]{1}, zero[]{0};
    Check(IsInCity(x,0) && !IsInCity(y,0) && !ReceiveGreatWork(right,0) &&
          !HasSlotsForGreatWorks(right,{}, {},0) && HasSlotsForGreatWorks(right,{},one,0) &&
          HasSlotsForGreatWorks(right,{}, {},2), "outgoing work frees slot, unknown type skipped");
    y.works[0].slots.push_back({9});
    Check(!HasSlotsForGreatWorks(right,one,one,0) && HasSlotsForGreatWorks(right,zero,one,1),
          "greedy placement in city order");
    y.works[0].slots.pop_back();
    auto term = GreatWork::Create(c);
    Check(term->GetType() == 0x7b595c2d && term->GetGreatWorkIndex() == -1 && term->retry == -1,
          "work defaults");
    Instance offer{c,0,1};
    auto& send = offer.Append<GreatWork>();
    send.from = 0;
    send.to = 1;
    send.SetGreatWorkIndex(0);
    term->Assign(send);
    term->Assign(Gold{c});
    Check(term->IsEquivalent(send) && send.IsValid(&offer) == 2 &&
          game.failures.back() == Reason::slots, "missing recipient slot is status two");
    term->SetGreatWorkIndex(1);
    Check(!term->IsEquivalent(send) && !term->IsValid(nullptr) &&
          game.failures.back() == Reason::great_work, "sender ownership required");
    auto& receive = offer.Append<GreatWork>();
    receive.from = 1;
    receive.to = 0;
    receive.SetGreatWorkIndex(1);
    Check(offer.IsValid() == 1, "two-way exchange frees both slots");
    send.Enact(2);
    Check(send.retry == 0 && send.GetGreatWorkIndex() == -1 && !IsInCity(x,0), "removal before retry");
    term->Assign(send);
    Check(term->retry == -1, "transient retry excluded from assignment");
    receive.Enact(2);
    send.PostEnact(2);
    receive.PostEnact(2);
    send.DoTurn(2);
    Check(IsInCity(x,1) && IsInCity(y,0) && first.great_works == 1 && second.great_works == 1,
          "second pass completes full-slot swap");
    auto& city = offer.Append<Cities>();
    send.parent_id = city.id;
    send.SetGreatWorkIndex(1);
    Check(send.IsValid(nullptr) == 1, "city child skips slot check");
    send.Enact(9);
    send.PostEnact(9);
    Check(send.GetGreatWorkIndex() == 1 && IsInCity(x,1), "city child defers to transfer");
}

void TestCities() {
    Game game;
    auto& c = game.c;
    c6::test::ConstructionFixture f;
    c6::city_transfer::World world{f.cities};
    CityTrade trade{world};
    c.city_trade = &trade;
    auto term = Cities::Create(c);
    Check(term->GetType() == 0xd384eeb7 && term->GetCityID() == UINT32_MAX && !term->GetCity(),
          "city defaults");
    term->from = 0;
    term->to = 1;
    term->SetCityID(42);
    f.city.identity.original_owner = 0;
    f.city.identity.owner_before_occupation = 1;
    f.city.original_capital = true;
    Check(term->GetCityComponentID() == f.city.key && term->GetCity() == &f.city &&
          term->EditCity() == &f.city && !term->IsValid(nullptr), "major original capital blocked");
    f.city.identity.occupied = true;
    Cities reverse{c};
    reverse.Assign(*term);
    reverse.Assign(Gold{c});
    reverse.from = 1;
    reverse.to = 0;
    reverse.subtype = Cities::cede;
    Check(reverse.IsEquivalent(*term) && reverse.IsValid(nullptr) && term->IsValid(nullptr),
          "occupied original capital and reverse cession");
    f.city.identity.owner_before_occupation = 0;
    Check(!reverse.IsValid(nullptr), "cession checks previous owner");
    f.city.identity.owner_before_occupation = 1;
    Instance offer{c,0,1};
    offer.Append<Cities>().Assign(*term);
    Check(!reverse.IsValid(&offer) && game.failures.back() == Reason::duplicate_city,
          "same city in another term");
    offer.ClearItems();
    term->OnRemoveFromDeal(offer);
    Check(offer.items.size() == 1 && offer.items.front()->subtype == 1 &&
          offer.items.front()->IsEquivalent(reverse), "occupied city automatically replaced by cession");
    offer.RemoveItem(0);
    Check(offer.items.size() == 1 && offer.items.front()->subtype == 0 &&
          offer.items.front()->IsEquivalent(*term), "removing cession restores transfer");
    bool ceded = false;
    trade.ceded = [&](Int player, const auto& city) {
        Check(player == 1 && !city.identity.occupied, "cleared before signal");
        ceded = true;
    };
    reverse.Enact(5);
    reverse.DoTurn(5);
    Check(ceded && reverse.GetCityID() == 42 && reverse.IsEnacted(), "cession retains ID");
    term->subtype = 7;
    Check(!term->GetCity() && !term->IsValid(nullptr) && game.failures.back() == Reason::city,
          "unknown subtype");
    term->subtype = 2;
    term->id = 6;
    c.definitions = &f.defs;
    f.defs.resources = {{400,0xa9f06a65,""}, {401,0xc163880a,""}, {402,4,""}};
    Check(Resources::CanTrade(f.defs,0) && Resources::CanTrade(f.defs,1) &&
          !Resources::CanTrade(f.defs,2) && !Resources::CanTrade(f.defs,42), "resource classes");
    trade.extraction = [](auto) { return std::vector<std::pair<Int,Int>>{{0,5},{2,1},{1,2}}; };
    trade.works = [](auto) { return std::vector<Int>{7}; };
    std::vector<std::unique_ptr<Item>> children;
    reverse.MakeAssociated(children);
    Check(children.empty(), "cession has no children");
    term->MakeAssociated(children);
    Check(children.size() == 3 && children[0]->amount == 5 && children[1]->amount == 2 &&
          children[2]->GetType() == GreatWork::type && children[2]->GetValueType().bits == 7 &&
          children[2]->locked && children[2]->parent_id == 6, "resources followed by works");
    children[0]->locked = false;
    Check(term->ValidateAssociated(*children[0]) && children[0]->locked &&
          !term->ValidateAssociated(reverse), "only own children are locked");
}

void TestCityTransfer() {
    Game game;
    auto& c = game.c;
    c6::test::ConstructionFixture f;
    c6::city_transfer::World world{f.cities};
    CityTrade trade{world};
    c.city_trade = &trade;
    f.game.lists.alive = f.game.lists.ever_alive = f.game.lists.majors = {1, 0};
    for (Int id : {0, 1}) {
        f.config.slots[id].level = c6::initialization::major;
        f.processor.players[id].major = f.processor.players[id].alive = true;
    }
    f.game.players.at(0).city_order = {42};
    f.cities.center_district = 0;
    f.cities.workers = [](auto& city) {
        c6::WorkerInputs inputs{city.key};
        inputs.food_surplus_q8 = [] { return 0; };
        return inputs;
    };
    f.city.identity.original_owner = 0;
    f.city.identity.owner_before_occupation = 1;
    f.city.city.population = 3;
    world.RefreshViews();
    std::vector<Int> steps;
    trade.penalty = [&](const auto& city, Int id) {
        Check(city.key.owner == 0, "penalties read before transfer");
        steps.push_back(id);
        return id + 10;
    };
    trade.set_penalty = [&](auto& city, Int player, Int amount) {
        Check(city.key.owner == 1, "restore on new city");
        steps.push_back(amount ? amount : 30 + player);
    };
    world.effects.notify = [&](Int to, Id type, const auto& city) {
        if (type == 0xdac0133b) {
            Check(to == 1 && world.state(city).activation.GetJustConqueredFrom() == 0,
                  "conquered marker before notification");
            steps.push_back(5);
        }
    };
    world.effects.placement = [&](auto key, Int reason) {
        Check(key.owner == 1 && reason == 5, "placement target");
        steps.push_back(20);
    };
    trade.transferred = [&](Int from, const auto& city) {
        Check(from == 0 && city.city.population == 3 && city.transfer == 0x9368ee51,
              "transfer preserves population");
        steps.push_back(21);
    };
    Cities term{c};
    term.from = 0;
    term.to = 1;
    term.SetCityID(42);
    term.Enact(6);
    Check(term.GetCityID() == UINT32_MAX && term.enacted_turn == 12 &&
          steps == std::vector<Int>({1,0,5,11,10,20,21,31,30}), "transfer callback order");
}

void TestTradeStream() {
    Game game;
    auto& c = game.c;
    c6::elimination::Captivity prison;
    prison.spies = {{1, 10, 5, 2}};
    c.players.at(0).captivity = &prison;
    Favor favor{c,0,1,0,6}, coins{c};
    Cities city{c}, place{c};
    Captive spy{c}, returned{c};
    GreatWork work{c}, art{c};
    city.SetCityID(0x90000001);
    work.SetGreatWorkIndex(3);
    spy.SetCapturedSpyIndex(0);
    spy.from = 0;
    std::stringstream stream;
    favor.Write(stream);
    city.Write(stream);
    spy.Write(stream);
    work.Write(stream);
    coins.Read(stream);
    place.Read(stream);
    returned.Read(stream);
    art.Read(stream);
    Check(coins.amount == 6 && place.GetCityID() == 0x90000001 && place.GetValueType().tag == 3 &&
          returned.GetCapturedSpyIndex() == 0 && art.GetGreatWorkIndex() == 3 &&
          stream.peek() == std::char_traits<char>::eof(), "class tails and value parameter kinds");
    std::ostringstream out;
    spy.Write(out);
    auto old = out.str();
    Check(old.at(old.size() - 4) == 2, "captive current version");
    old.at(old.size() - 4) = 1;
    std::istringstream legacy(old);
    returned.Read(legacy);
    Check(returned.GetCapturedSpyIndex() == 5, "legacy index resolves to veteran name");
}

void TestActiveLookup() {
    Game game;
    auto& manager = game.manager;
    auto d = manager.CreateDeal(0,1);
    d->Append<Gold>(0,1,3,1);
    auto& expired = d->Append<Gold>(0,1,1,3);
    expired.enacted_turn = 10;
    auto& live = d->Append<Gold>(0,1,3,2);
    live.enacted_turn = 11;
    live.subtype = 2;
    Check(d->FindEnactedItemByType(0,1,Gold::type) == &live &&
          !d->FindEnactedItemByType(0,1,Gold::type,3), "skip unstamped and expired terms");
    manager.AddDeal(std::move(d));
    Check(manager.FindDealItemByType(0,1,Gold::type,2) == &live &&
          !manager.FindDealItemByType(1,0,Gold::type), "directional lookup");
    game.c.turn = 14;
    Check(!manager.FindDealItemByType(0,1,Gold::type), "expires before sweep");
    auto* entry = manager.GetDealByID(0);
    Instance missing{game.c};
    Check(manager.EraseOwnedDeal(&missing) == 1 && manager.GetDealByID(0) == entry,
          "pointer miss returns end");
    manager.RemoveDealFromPlayers(entry);
    manager.RemoveDealByPointer(entry);
    Check(!manager.GetDealByID(0) && manager.GetPlayerDeals(1).empty(), "pointer removal after unlink");
    manager.AddDeal(manager.CreateDeal(0,1));
    entry = manager.GetDealByID(0);
    manager.RemoveDealFromPlayers(entry);
    Check(manager.EraseOwnedDeal(entry) == 0 && !manager.GetDealByID(0), "pointer erase index");
}

} // namespace

int main() {
    try {
        Factory();
        TestFavor();
        TestCaptive();
        TestWorks();
        TestCities();
        TestCityTransfer();
        TestTradeStream();
        TestActiveLookup();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
