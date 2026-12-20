#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "Simulation/Diplomacy/WarContext.hpp"
#include "PlotRows.hpp"
#include "GameCore/Diplomacy/Deal/Item/TermSetup.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "GameCore/Player/SpyRecords.hpp"
#include "GameCore/Diplomacy/Deal/Item/Terms.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Player/Elimination.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "ConstructionFixture.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
using namespace Simulation::Deals;

void Check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

struct Game {
    GameCore::Player::Treasury money{0};
    Simulation::TreasuryInputs gold;
    GameCore::Player::Resources stock{Simulation::Economic{100}, {}};
    Context c;
    GameCore::Diplomacy::Deal::Manager manager{c};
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
    Check(GameCore::Diplomacy::Deal::Item::Gold::Create(c)->GetType() == GameCore::Diplomacy::Deal::Item::Gold::type && GameCore::Diplomacy::Deal::Item::Resources::Create(c)->resource == -1,
          "gold and resource creators");
    GameCore::Diplomacy::Deal::Instance offer{c, 0, 1};
    for (Id hash : {GameCore::Diplomacy::Deal::Item::Favor::type, GameCore::Diplomacy::Deal::Item::Gold::type, GameCore::Diplomacy::Deal::Item::Resources::type, GameCore::Diplomacy::Deal::Item::Cities::type,
                    GameCore::Diplomacy::Deal::Item::Agreements::type, GameCore::Diplomacy::Deal::Item::Captive::type, GameCore::Diplomacy::Deal::Item::GreatWork::type}) {
        auto item = GameCore::Diplomacy::Deal::Manager::CreateDealItem(c, hash);
        Check(item && item->GetType() == hash && !item->deal && !item->id && !item->stored_type,
              "registered term");
        item->from = 0;
        item->to = 1;
        offer.AddItem(item);
    }
    Check(!GameCore::Diplomacy::Deal::Manager::CreateDealItem(c, GameCore::Diplomacy::Deal::Instance::any_type), "unregistered class");
    offer.enacted = offer.demand = offer.gift = true;
    offer.items[1]->enacted_turn = 11;
    offer.items[2]->parent_id = offer.items[1]->id;
    GameCore::Diplomacy::Deal::Instance copy{c};
    copy.Assign(offer);
    Check(copy.items.size() == 7 && copy.enacted && copy.gift && copy.demand &&
          copy.IsEquivalent(offer) && copy.items[1]->enacted_turn == 11 &&
          copy.items[2]->GetParent() == copy.items[1].get() &&
          copy.items[2]->GetParentType() == GameCore::Diplomacy::Deal::Item::Gold::type && !copy.items[0]->GetParent() &&
          copy.items[0]->GetParentType() == 0, "all registered terms copied to new owner");
    for (const auto& item : copy.items)
        Check(item->deal == &copy && item.get() != offer.GetItemByID(item->id), "independent terms");
    Check(copy.items[0]->GetValueType() == Parameter{2, UINT32_MAX} &&
          copy.items[3]->GetValueType() == Parameter{3, UINT32_MAX}, "typed value and missing key");
}

void TestFavor() {
    Game game;
    auto& c = game.c;
    GameCore::Player::Congress a{}, b{};
    a.id = 0;
    b.id = 1;
    a.favor = 9;
    b.favor = 4;
    c.players.at(0).congress = &a;
    c.players.at(1).congress = &b;
    Items options;
    GameCore::Diplomacy::Deal::Item::Favor::CreatePossible(game.manager, nullptr, 0, 1, 0, options);
    Check(options.size() == 1 && options.front()->GetAmount() == 9 && !options.front()->duration,
          "offer all favor");
    auto term = GameCore::Diplomacy::Deal::Item::Favor::Create(c);
    Check(term->GetType() == 0x89431d84 && !term->GetAmount() && !term->GetMaxAmount(), "favor defaults");
    GameCore::Diplomacy::Deal::Item::Favor other{c};
    DealTermSetup::ConfigureAmount(other, 0, 1, 0, 10);
    term->Assign(other);
    term->Assign(GameCore::Diplomacy::Deal::Item::Gold{c});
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
    other.SetAmount(0);
    Check(!term->IsEquivalent(other) && other.IsValid(nullptr) == 1, "amount comparison");
}

void TestCaptive() {
    Game game;
    auto& c = game.c;
    Simulation::Elimination::Captivity prison;
    prison.spies = {SpyRecords::Captive(0, 4, 3, 1), SpyRecords::Captive(1, 5, 3, 2, {8}),
                    SpyRecords::Captive(1, 5, 6, 2)};
    GameCore::Player::Espionage spies{1};
    spies.off_map = {SpyRecords::Traveler(8, 3), SpyRecords::Traveler(4, 9), SpyRecords::Traveler(1, 3)};
    c.players.at(0).captivity = &prison;
    c.players.at(1).espionage = &spies;
    Items options;
    GameCore::Diplomacy::Deal::Item::Captive::CreatePossible(game.manager, nullptr, 0, 1, 0, options);
    PossibleTable row;
    row.citizen_name = [](Int player, Int name) {
        Check(player == 1 && name == 6, "recipient citizen names");
        return "Agent";
    };
    options.back()->SetPossibleTableItems(row);
    Check(row.for_type_name == "Agent", "capture name resolved from the recipient");
    Check(options.size() == 2 && options.front()->GetValueType().bits == 3 &&
          row.for_type == 6 && row.valid, "captives in roster order by owner and name");
    auto offer = GameCore::Diplomacy::Deal::Item::Captive::Create(c);
    Check(offer->GetType() == 0x9cadb110 && offer->GetCapturedSpyIndex() == -1, "captive defaults");
    GameCore::Diplomacy::Deal::Item::Captive term{c};
    term.from = 0;
    term.to = 1;
    term.SetCapturedSpyIndex(3);
    offer->Assign(term);
    offer->Assign(GameCore::Diplomacy::Deal::Item::Gold{c});
    Check(offer->IsEquivalent(term) && term.IsValid(nullptr) == 1, "match by name and owner");
    term.SetCapturedSpyIndex(4);
    Check(!offer->IsEquivalent(term) && !term.IsValid(nullptr) &&
          game.failures.back() == Reason::captive, "missing captive");
    term.SetPossibleTableItems(row);
    Check(!row.for_type_name && row.for_type == 4, "missing capture clears name");
    prison.spies.push_back(SpyRecords::Captive(1, 5, -1, 2));
    term.SetCapturedSpyIndex(-1);
    term.SetPossibleTableItems(row);
    Check(row.valid && !row.for_type_name && row.for_type == UINT32_MAX, "unnamed capture");
    prison.spies.pop_back();
    term.SetCapturedSpyIndex(6);
    c.players.at(0).alive = c.players.at(0).valid = false;
    term.SetPossibleTableItems(row);
    Data::TypedVariantMap results;
    Check(!term.IsValid(nullptr, &results) && results.at(0x87150719).entries->GetSize() == 2 &&
          std::string_view(results.at(0x87150719).entries->at(0).AsString()) == "LOC_DEAL_INVALID_PLAYER" &&
          std::string_view(results.at(0x87150719).entries->at(1).AsString()) == "LOC_DEAL_SPY_NOT_FOUND",
          "captive appends after base failure");
    Check(!row.for_type_name && !row.valid && row.validation_messages ==
          std::vector<std::string>{"LOC_DEAL_INVALID_PLAYER", "LOC_DEAL_SPY_NOT_FOUND"},
          "invalid captor skips the name search but preserves both rejections");
    c.players.at(0).alive = c.players.at(0).valid = true;
    spies.capital = [] { return std::optional<Simulation::PlotCoord>{}; };
    offer->Enact(4);
    Check(offer->IsEnacted() && offer->GetCapturedSpyIndex() == 3 && prison.spies.size() == 3,
          "missing capital preserves capture");
    spies.capital = [] { return std::optional{Simulation::PlotCoord{2, 4}}; };
    Int calls = 0;
    spies.init_unit = [&](Int owner, Simulation::PlotCoord location, Id hash, bool returning) -> Simulation::SpyUnit* {
        Check(owner == 1 && location == Simulation::PlotCoord{2, 4} && hash == 5 && returning &&
              spies.off_map.size() == 3 && prison.spies.size() == 3, "return precedes both removals");
        ++calls;
        return nullptr;
    };
    offer->Enact(4);
    offer->DoTurn(4);
    Check(calls == 1 && offer->GetCapturedSpyIndex() == -1 && prison.spies.size() == 2 &&
          !prison.GetCapturedSpy(1,3) && prison.GetCapturedSpy(0,3) &&
          spies.off_map.size() == 1 && spies.off_map[0].m_iNameIndex == 9, "failed spawn still releases spy");
    auto missing = SpyRecords::Traveler(4, 11);
    spies.RemoveOffMapSpy(&missing);
    Check(spies.off_map.size() == 1, "same unit type with different name survives");
    auto returned = SpyRecords::Traveler(14, 9);
    spies.RemoveOffMapSpy(&returned);
    Check(spies.off_map.empty(), "off-map removal uses name alone");
}

void TestWorks() {
    Game game;
    auto& c = game.c;
    Simulation::Map::LiveCityMap map{12, 8, true, false};
    GameCore::Random rng;
    Simulation::Relics::Rules rules;
    rules.definitions = {{5}, {4}};
    rules.valid = {{8,4}, {8,5}, {9,4}};
    rules.buildings.resize(1);
    Simulation::Relics::Culture culture{rng, rules, 12};
    culture.works.emplace_back(0, 0, "one", 1);
    culture.works.emplace_back(1, 1, "two", 2);
    culture.works.emplace_back(-1, 1, "unknown", 3);
    Simulation::City a{3,0}, b{2,0};
    GameCore::City::CulturalIdentity first{a,0,{0,1}}, second{b,1,{3,4}};
    GameCore::City::Buildings buildings{{{7}}}, other{{{7}}};
    Simulation::Relics::Buildings x{first, buildings, {{0, {{8,0}}}}}, y{second, other, {{0, {{8,1}}}}};
    GameCore::Player::Religion owner0{0}, owner1{1};
    Simulation::Relics::Player left{owner0,map,culture,{&x,1}}, right{owner1,map,culture,{&y,1}};
    c.players.at(0).culture = &left;
    c.players.at(1).culture = &right;
    Items options;
    x.works[0].slots.push_back({8, -1});
    x.works[0].slots.push_back({8, 2});
    GameCore::Diplomacy::Deal::Item::GreatWork::CreatePossible(game.manager, nullptr, 0, 1, 0, options);
    PossibleTable row;
    row.work_name = [](Int definition) {
        Check(definition == 0, "definition index");
        return "LOC_ART";
    };
    std::vector<std::string_view> fields;
    row.set_field = [&](std::string_view key, PossibleTable::Field) { fields.push_back(key); };
    options.front()->SetPossibleTableItems(row);
    Check(row.for_type_name == "LOC_ART" && fields.at(7) == "ForType" &&
          fields.at(8) == "ForTypeName" && fields.at(9) == "ForTypeDescriptionID",
          "work name is from the definition and precedes its ID");
    Check(options.size() == 2 && options.back()->GetValueType().bits == 2 && row.for_type == 0 &&
          row.description_id == 0 && row.validation_result == 2 && row.reason == Reason::slots,
          "occupied slots in order, full receiver still gets candidate");
    row.culture = &culture;
    options.back()->SetPossibleTableItems(row);
    Check(!row.for_type_name && row.description_id == -1 && row.for_type == 2,
          "unknown work clears name and still writes definition sentinel");
    x.works[0].slots.resize(1);
    const Int one[]{1}, zero[]{0};
    Check(IsInCity(x,0) && !IsInCity(y,0) && !ReceiveGreatWork(right,0) &&
          !HasSlotsForGreatWorks(right,{}, {},0) && HasSlotsForGreatWorks(right,{},one,0) &&
          HasSlotsForGreatWorks(right,{}, {},2), "outgoing work frees slot, unknown type skipped");
    y.works[0].slots.push_back({9});
    Check(!HasSlotsForGreatWorks(right,zero,{},-1) && HasSlotsForGreatWorks(right,one,{},-1) &&
          !HasSlotsForGreatWorks(right,{}, {},0) && HasSlotsForGreatWorks(right,{}, {},1),
          "incoming and candidate queries both reject an incompatible open slot");
    Check(!HasSlotsForGreatWorks(right,one,one,0) && HasSlotsForGreatWorks(right,zero,one,1),
          "greedy placement in city order");
    y.works[0].slots.pop_back();
    auto term = GameCore::Diplomacy::Deal::Item::GreatWork::Create(c);
    Check(term->GetType() == 0x7b595c2d && term->GetGreatWorkIndex() == -1,
          "work defaults");
    GameCore::Diplomacy::Deal::Instance offer{c,0,1};
    auto& send = offer.Append<GameCore::Diplomacy::Deal::Item::GreatWork>();
    send.from = 0;
    send.to = 1;
    send.SetGreatWorkIndex(0);
    term->Assign(send);
    term->Assign(GameCore::Diplomacy::Deal::Item::Gold{c});
    Data::TypedVariantMap results;
    Check(offer.IsValid(&results) == 2 &&
          std::string_view(results.at(0x87150719).entries->at(0).AsString()) == "LOC_DEAL_NO_SLOT_TO_RECEIVE_WORK",
          "proposal preserves status two and the slot report");
    Check(term->IsEquivalent(send) && send.IsValid(&offer) == 2 &&
          game.failures.back() == Reason::slots, "missing recipient slot is status two");
    term->SetGreatWorkIndex(1);
    Check(!term->IsEquivalent(send) && !term->IsValid(nullptr) &&
          game.failures.back() == Reason::great_work, "sender ownership required");
    auto& receive = offer.Append<GameCore::Diplomacy::Deal::Item::GreatWork>();
    receive.from = 1;
    receive.to = 0;
    receive.SetGreatWorkIndex(1);
    Check(offer.IsValid() == 1, "two-way exchange frees both slots");
    send.Enact(2);
    Check(send.GetGreatWorkIndex() == -1 && !IsInCity(x,0), "removal before retry");
    term->Assign(send);
    y.works[0].slots.push_back({8, -1});
    term->PostEnact(2);
    Check(!IsInCity(y, 0), "copy omits transient held work");
    receive.Enact(2);
    send.PostEnact(2);
    receive.PostEnact(2);
    send.DoTurn(2);
    Check(IsInCity(x,1) && IsInCity(y,0) && first.great_works == 1 && second.great_works == 1,
          "second pass completes full-slot swap");
    auto& city = offer.Append<GameCore::Diplomacy::Deal::Item::Cities>();
    send.parent_id = city.id;
    send.SetGreatWorkIndex(1);
    Check(send.IsValid(nullptr) == 1, "city child skips slot check");
    send.Enact(9);
    send.PostEnact(9);
    Check(send.GetGreatWorkIndex() == 1 && IsInCity(x,1), "city child defers to transfer");
}

void TestAllCandidates() {
    Simulation::Test::ConstructionFixture f;
    Simulation::CityTransfer::World transfers{f.cities};
    CityTrade trade{transfers};
    f.game.players.at(0).city_order = {42};
    Simulation::PlotYield::DistrictState center{0, true};
    Simulation::DistrictWork town{center, f.map.GetPlotIndex(f.city.identity.location)};
    GameCore::Player::Districts districts{};
    GameCore::City::Districts production{districts, f.yields, {&town}};
    f.city.queue.effects.districts = &production;
    Simulation::Elimination::Captivity prison;
    prison.spies = {SpyRecords::Captive(1, 3, 4, 1)};
    GameCore::Player::Congress congress;
    Simulation::Relics::Rules works;
    Simulation::Relics::Culture culture{f.gameplay, works, 3};
    Simulation::Relics::Buildings slots{f.city.identity, f.city.buildings, {{0, {{8, 0}}}}};
    Simulation::Relics::Player author{f.grants.State(0).religion, f.map, culture, {&slots, 1}};
    GameCore::Player::Resources resources{Simulation::Economic{100}, {std::nullopt}};
    resources.ChangeResourceAmount(0, Simulation::ResourceOwnership::Owned, 1);
    f.defs.resources = PlotRows::resources({{0xa0123456, 0xa9f06a65, ""}});
    Game g;
    auto& c = g.c;
    c.players.erase(0);
    auto& owner = c.players.emplace(0, Player{g.money, g.gold, resources}).first->second;
    owner.congress = &congress;
    owner.captivity = &prison;
    owner.culture = &author;
    c.city_trade = &trade;
    c.definitions = &f.defs;
    c.resource_duration = true;
    GameCore::Player::Diplomacy actor;
    GameCore::Game::DiplomaticRelations relations{2};
    relations.players[0] = &actor;
    Simulation::Diplomacy::WarContext actions{c};
    actions.rules[GameCore::Diplomacy::Deal::Item::Agreements::open_borders].index = 5;
    actions.action_valid = [](Int, Int index, Int, bool, bool, bool, auto*, bool) { return index == 5; };
    Treaties treaties{relations};
    const Id types[]{GameCore::Diplomacy::Deal::Item::Agreements::open_borders};
    treaties.agreement_actions = types;
    treaties.actions = &actions;
    c.treaties = &treaties;

    const auto calls = f.gameplay.GetCallCount();
    Items out;
    g.manager.GetPossibleDealItems(nullptr, 0, 1, GameCore::Diplomacy::Deal::Instance::any_type, out);
    const Id expected[]{GameCore::Diplomacy::Deal::Item::Agreements::type, GameCore::Diplomacy::Deal::Item::Favor::type, GameCore::Diplomacy::Deal::Item::Captive::type, GameCore::Diplomacy::Deal::Item::Cities::type,
                        GameCore::Diplomacy::Deal::Item::Gold::type, GameCore::Diplomacy::Deal::Item::GreatWork::type, GameCore::Diplomacy::Deal::Item::Resources::type};
    Check(out.size() == 7 && transfers.states[0].empty(), "seven categories without transfer mutations");
    for (Id i = 0; i < out.size(); ++i)
        Check(out[i]->GetType() == expected[i] && !out[i]->id && !out[i]->deal &&
              out[i]->from == 0 && out[i]->to == 1, "ordered, detached wildcard candidates");
    g.manager.GetPossibleDealItems(nullptr, 0, 1, GameCore::Diplomacy::Deal::Instance::any_type, GameCore::Diplomacy::Deal::Item::Agreements::open_borders, out);
    Check(out.size() == 13 && out[7]->GetType() == GameCore::Diplomacy::Deal::Item::Favor::type, "wildcard forwards explicit subtype");
    c.players.at(1).alive = false;
    g.manager.GetPossibleDealItems(nullptr, 0, 1, GameCore::Diplomacy::Deal::Instance::any_type, out);
    Check(out.size() == 13, "all creators skip dead recipient");
    Check(f.gameplay.GetCallCount() == calls, "candidate queries consume no gameplay draws");
}

void TestCityCandidates() {
    Game g;
    auto& c = g.c;
    Simulation::Test::ConstructionFixture f;
    Simulation::CityTransfer::World world{f.cities};
    CityTrade trade{world};
    c.city_trade = &trade;
    f.game.players.at(0).city_order = {42};
    f.game.players.at(1).city_order = {9};
    auto& reverse = f.cities.players[1].cities.try_emplace(9, Simulation::WorkerCityID{1, 9},
                                                         f.grants.State(1).religion).first->second;
    reverse.identity.occupied = true;
    reverse.identity.owner_before_occupation = 0;
    auto& city = f.city;
    city.identity.owner_before_occupation = 0;
    Simulation::PlotYield::DistrictState center{0, true}, outer{1, true};
    Simulation::DistrictWork town{center, f.map.GetPlotIndex(city.identity.location)}, fort{outer, f.p->index};
    GameCore::District::Combat defense{0, 3, 0};
    fort.defenses = &defense;
    GameCore::Player::Districts player{};
    GameCore::City::Districts districts{player, f.yields, {&town, nullptr, &fort}};
    city.queue.effects.districts = &districts;
    GameCore::Diplomacy::Deal::Instance proposal{c, 0, 1};
    auto& peace = DealTermSetup::AppendAgreement(proposal, 1, 0, 10, GameCore::Diplomacy::Deal::Item::Agreements::peace);
    Items terms;
    auto list = [&] {
        terms.clear();
        GameCore::Diplomacy::Deal::Item::Cities::CreatePossible(g.manager, &proposal, 0, 1, 0, terms);
        Check(!terms.empty() && terms.back()->subtype == GameCore::Diplomacy::Deal::Item::Cities::cede && terms.back()->GetValueType().bits == 9,
              "receiver occupation follows sender cities, no district requirement");
        return terms.size();
    };
    Check(list() == 2 && terms.front()->subtype == 2, "undamaged with zero-hp outer district");
    PossibleTable row;
    city.name = "Home";
    reverse.name = "Away";
    std::vector<std::string_view> fields;
    row.set_field = [&](std::string_view key, PossibleTable::Field) { fields.push_back(key); };
    terms.front()->SetPossibleTableItems(row);
    Check(row.for_type_name == "Home" && !row.tooltip && fields.at(7) == "ForType" &&
          fields.at(8) == "ForTypeName" && fields.at(9) == "ForTypeNameToolTip",
          "ordinary city writes a literal name and nil tooltip");
    Check(row.for_type == 42 && row.valid && row.type == GameCore::Diplomacy::Deal::Item::Cities::type, "live city table");
    row.leader_name = [](Int player) {
        Check(player == 1, "recipient leader");
        return "Leader";
    };
    row.localize = [](std::string_view key, auto args) {
        std::string result(key);
        for (const auto argument : args) result += " " + std::string(argument);
        return result;
    };
    terms.back()->SetPossibleTableItems(row);
    Check(row.for_type_name == "LOC_DIPLOMACY_DEAL_CEDE_CITY Away" &&
          row.tooltip == "LOC_DIPLOMACY_DEAL_CEDE_CITY_TOOLTIP Away Leader",
          "cession label and tooltip");
    terms.front()->SetSubType(0);
    city.name.clear();
    terms.front()->SetPossibleTableItems(row);
    Check(!row.for_type_name && !row.tooltip, "empty literal city name clears both fields");
    city.name = "Home";
    defense.hit_points = 100;
    Check(list() == 1, "damaged district blocks offer");
    peace.locked = true;
    Check(list() == 2, "reverse locked peace bypasses damage check");
    city.identity.capital = true;
    Check(list() == 1, "capital blocked");
    city.identity.occupied = true;
    city.identity.owner_before_occupation = 1;
    Check(list() == 2, "return occupied capital to previous owner");
    terms.front()->SetPossibleTableItems(row);
    Check(row.for_type_name == "LOC_DIPLOMACY_DEAL_RETURN_CITY Home" &&
          row.tooltip == "LOC_DIPLOMACY_DEAL_RETURN_CITY_TOOLTIP Home Leader",
          "occupied transfer uses the return keys");
    fields.clear();
    terms.front()->SetSubType(3);
    terms.front()->SetPossibleTableItems(row);
    terms.front()->SetSubType(2);
    c.players.at(1).valid = false;
    terms.front()->SetPossibleTableItems(row);
    c.players.at(1).valid = true;
    Check(fields.empty() && row.for_type == 42, "missing city or invalid recipient writes nothing");
    world.state(city).transferring = true;
    Check(list() == 1, "ongoing transfer");
    world.state(city).transferring = false;
    trade.delayed_death = [](const auto&) { return true; };
    Check(list() == 1, "delayed sender death");
    trade.delayed_death = {};
    city.identity.capital = city.identity.occupied = false;
    city.identity.owner_before_occupation = 0;
    peace.locked = false;
    defense.damage = 0;
    world.state(city).outer_damage = 1;
    Check(list() == 1, "damaged center");
    world.state(city).outer_damage = 0;
    districts.districts.clear();
    Check(list() == 1, "empty sender district roster");
    c.players.at(0).valid = false;
    PossibleTable untouched;
    terms.back()->SetPossibleTableItems(untouched);
    Check(!untouched.type && !untouched.for_type, "invalid city table remains untouched");
}

void TestCities() {
    Game game;
    auto& c = game.c;
    Simulation::Test::ConstructionFixture f;
    Simulation::CityTransfer::World world{f.cities};
    CityTrade trade{world};
    c.city_trade = &trade;
    auto term = GameCore::Diplomacy::Deal::Item::Cities::Create(c);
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
    GameCore::Diplomacy::Deal::Item::Cities reverse{c};
    reverse.Assign(*term);
    reverse.Assign(GameCore::Diplomacy::Deal::Item::Gold{c});
    reverse.from = 1;
    reverse.to = 0;
    reverse.subtype = GameCore::Diplomacy::Deal::Item::Cities::cede;
    Check(reverse.IsEquivalent(*term) && reverse.IsValid(nullptr) && term->IsValid(nullptr),
          "occupied original capital and reverse cession");
    f.city.identity.owner_before_occupation = 0;
    Check(!reverse.IsValid(nullptr), "cession checks previous owner");
    f.city.identity.owner_before_occupation = 1;
    GameCore::Diplomacy::Deal::Instance offer{c,0,1};
    offer.Append<GameCore::Diplomacy::Deal::Item::Cities>().Assign(*term);
    Data::TypedVariantMap results;
    Check(reverse.IsValid(nullptr, &results) && results.empty() && !reverse.IsValid(&offer, &results) &&
          std::string_view(results.at(0x87150719).entries->at(0).AsString()) == "LOC_DEAL_CITY_DUPLICATE" &&
          game.failures.back() == Reason::duplicate_city,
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
    f.defs.resources = PlotRows::resources({{400,0xa9f06a65,""}, {401,0xc163880a,""}, {402,4,""}});
    Check(GameCore::Diplomacy::Deal::Item::Resources::CanTrade(f.defs,0) && GameCore::Diplomacy::Deal::Item::Resources::CanTrade(f.defs,1) &&
          !GameCore::Diplomacy::Deal::Item::Resources::CanTrade(f.defs,2) && !GameCore::Diplomacy::Deal::Item::Resources::CanTrade(f.defs,42), "resource classes");
    trade.extraction = [](auto) { return std::vector<std::pair<Int,Int>>{{0,5},{2,1},{1,2}}; };
    trade.works = [](auto) { return std::vector<Int>{7}; };
    std::vector<std::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance>> children;
    reverse.MakeAssociated(children);
    Check(children.empty(), "cession has no children");
    term->MakeAssociated(children);
    Check(children.size() == 3 && children[0]->GetAmount() == 5 && children[1]->GetAmount() == 2 &&
          children[2]->GetType() == GameCore::Diplomacy::Deal::Item::GreatWork::type && children[2]->GetValueType().bits == 7 &&
          children[2]->locked && children[2]->parent_id == 6, "resources followed by works");
    children[0]->locked = false;
    Check(term->ValidateAssociated(*children[0]) && children[0]->locked &&
          !term->ValidateAssociated(reverse), "only own children are locked");
}

void TestCityTransfer() {
    Game game;
    auto& c = game.c;
    Simulation::Test::ConstructionFixture f;
    Simulation::CityTransfer::World world{f.cities};
    CityTrade trade{world};
    c.city_trade = &trade;
    f.game.lists.alive = f.game.lists.ever_alive = f.game.lists.majors = {1, 0};
    for (Int id : {0, 1}) {
        f.config.slots[id].level = Simulation::Initialization::major;
        f.processor.players[id].major = f.processor.players[id].alive = true;
    }
    f.game.players.at(0).city_order = {42};
    f.cities.center_district = 0;
    f.cities.workers = [](auto& city) {
        Simulation::WorkerInputs inputs{city.key};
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
    GameCore::Diplomacy::Deal::Item::Cities term{c};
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
    Simulation::Elimination::Captivity prison;
    prison.spies = {SpyRecords::Captive(1, 10, 5, 2)};
    c.players.at(0).captivity = &prison;
    GameCore::Diplomacy::Deal::Item::Favor favor{c}, coins{c};
    DealTermSetup::ConfigureAmount(favor, 0, 1, 0, 6);
    GameCore::Diplomacy::Deal::Item::Cities city{c}, place{c};
    GameCore::Diplomacy::Deal::Item::Captive spy{c}, returned{c};
    GameCore::Diplomacy::Deal::Item::GreatWork work{c}, art{c};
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
    Check(coins.GetAmount() == 6 && place.GetCityID() == 0x90000001 && place.GetValueType().type == 3 &&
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
    DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(*d, 0, 1, 3, 1);
    auto& expired = DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(*d, 0, 1, 1, 3);
    expired.enacted_turn = 10;
    auto& live = DealTermSetup::AppendAmount<GameCore::Diplomacy::Deal::Item::Gold>(*d, 0, 1, 3, 2);
    live.enacted_turn = 11;
    live.subtype = 2;
    Check(d->FindEnactedItemByType(0,1,GameCore::Diplomacy::Deal::Item::Gold::type) == &live &&
          !d->FindEnactedItemByType(0,1,GameCore::Diplomacy::Deal::Item::Gold::type,3), "skip unstamped and expired terms");
    manager.AddDeal(std::move(d));
    Check(manager.FindDealItemByType(0,1,GameCore::Diplomacy::Deal::Item::Gold::type,2) == &live &&
          !manager.FindDealItemByType(1,0,GameCore::Diplomacy::Deal::Item::Gold::type), "directional lookup");
    game.c.turn = 14;
    Check(!manager.FindDealItemByType(0,1,GameCore::Diplomacy::Deal::Item::Gold::type), "expires before sweep");
    auto* entry = manager.GetDealByID(0);
    GameCore::Diplomacy::Deal::Instance missing{game.c};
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
        TestAllCandidates();
        TestCityCandidates();
        TestCities();
        TestCityTransfer();
        TestTradeStream();
        TestActiveLookup();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2c6e390 Captive::GetValueTypeID
// XP2 test 0x2c6e450 Captive::GetValueTypeNameID
// XP2 test 0x2c6e460 Captive::ItemDescription

// XP2 test 0x2c6e970 Cities::ItemDescription
// XP2 test 0x2c6f800 Cities::GetValueTypeID
// XP2 test 0x2c6f830 Cities::GetValueTypeNameID

// XP2 test 0x2c702b0 Favor::GetValueTypeID
// XP2 test 0x2c702e0 Favor::GetValueTypeNameID
// XP2 test 0x2c70400 Favor::ItemDescription
// XP2 test 0x2c71b40 GreatWork::GetValueTypeID
// XP2 test 0x2c71bc0 GreatWork::GetValueTypeNameID
// XP2 test 0x2c71c30 GreatWork::ItemDescription
