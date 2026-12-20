#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "Simulation/FoundCity/Parameters.hpp"
#include "Simulation/Religion/City.hpp"
#include "PlotRows.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "GameEffects/Effects/Growth.hpp"
#include "AmountEffectFixture.hpp"
#include "YieldEffectFixture.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "Simulation/FoundCity/CityConstruction.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/Manager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "Serialization/PlayerCitiesStream.hpp"
#include "Serialization/TradeGraphStream.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameEffects/Validation.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "Serialization/PlayerStream.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "Serialization/MessageStream.hpp"
#include "GameCore/City/Gold.hpp"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace {
using namespace Simulation;
namespace init = Initialization;
using init::Id;
using init::Hash;
using init::none;
using Ids = std::vector<Id>;
using Pairs = std::vector<PlayerCitiesStream::Pair>;
constexpr Hash buildings[]{0x81345671, 0x82345672, 0x83345673}, districts[]{0x84345674, 0x85345675};
constexpr Hash projects[]{0x86345676}, units[]{0x87345677}, features[]{0x88345678};
constexpr Hash continents[]{0xd6058dc5, 0x89345679};
constexpr Hash yields[]{0x24f057ec, 0xbb19ce0a, 0xb761634a, 0x3a81f8ab, 0xeb3f55e8, 0x7f0f8e76};
constexpr Hash levels[]{0xaabbccdd, 0xaabbccde, 0xaabbccdf, 0x97585242};
constexpr Id bases[]{-1, 0, 2};

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

template<class Exception = std::invalid_argument>
void rejects(auto action) {
    try { action(); }
    catch (const Exception&) { return; }
    throw std::runtime_error("expected rejection");
}

std::string words(std::initializer_list<Hash> values) {
    std::string bytes;
    for (Hash value : values)
        for (int i = 0; i < 4; ++i) bytes.push_back(char(value >> (i * 8)));
    return bytes;
}

struct Fixture : init::Effects, Simulation::Religion::Effects, Simulation::Religion::FaithEffects, Simulation::Movement::Reporter {
    GameCore::Configuration::Game::Instance config;
    GameCore::Phase::Processor turns;
    GameCore::Random gameplay, map_rng;
    Simulation::Map::LiveCityMap map{44, 26, true, false};
    init::Initializer game{config, turns, gameplay, map_rng, *this, &map};
    GameCore::Game::Techs techs;
    GameCore::Game::Culture culture;
    Policies::Rules policies;
    World::Religion faith;
    init::StartingGrants grants{game, techs, culture, policies, faith, *this, *this};
    GameCore::Game::Religion religions{map, *this};
    GameCore::City::Placement cities{grants, religions};
    GameCore::AI::ValueManager defs{{0,1,2,3,4,5}};
    GameCore::Map::Improvement::Yields plots{map, defs};
    CityTransfer::World transfer{cities};
    PlayerBuildingProduction production;
    GameCore::Player::Districts zoning{};
    std::vector<BuildingDefinition> rows;
    CityTransfer::BuildingOverrides overrides;
    Tourism::Rules tourism{cities};
    CityStream city{{map, {buildings}, {units}, {districts}, {projects}, features}, yields, {}, {}};
    PlayerCitiesStream codec{city, overrides, continents, &tourism};
    GameCore::Player::Instance& player = game.players[0];
    FoundCity::Player& roster = cities.players[0];
    CityTransfer::CityRules& rules = transfer.city_rules[0];

    explicit Fixture(std::size_t count = 3)
        : rows(count), overrides(transfer, 0, rows, {.leader = std::span<const Id>{}}) {
        config.slots[0] = GameCore::Configuration::Player::Instance{3, 1, 2, init::major};
        player.id = 0;
        player.game = &game;
        player.districts = &zoning;
        zoning.owner = &player;
        game.lists.alive = game.lists.ever_alive = {0};
        cities.plots.resize(map.GetPlotCount());
        cities.yield_rules = &plots;
        rules.buildings = &production;
        roster.owner = &player;
        if (count == 3) rows[1].replaces = bases;
        gameplay.Initialize(123);
        map_rng.Initialize(321);
    }

    void no_draws() const {
        check(gameplay.seed == 123 && !gameplay.calls && map_rng.seed == 321 && !map_rng.calls,
              "city archive changed RNG");
    }

    GameCore::City::Instance& add(Hash id) {
        auto& r = *roster.CreateAt(id, grants.State(0).religion);
        r.identity.location = {18 + Id(id & 7), 11};
        r.city.population = 3;
        r.yields.emplace(CityYields{r.city, r.citizens, r.queue, plots, r.plot_state});
        r.resources.Initialize(r, cities.plots);
        r.citizens.Initialize(r, 6);
        r.queue.Reset({3, 1, 2, 1, 1});
        r.buildings.entries.resize(3);
        r.gold.unit_discount = r.gold.unit_faith = {0};
        r.gold.building_discount = r.gold.building_faith = {0, 0, 0};
        r.gold.district_discount = {0, 0};
        r.per_unit = r.per_building = r.per_wonder = r.per_terrain_class = r.plot_state.per_flood = Ids(6);
        return r;
    }

    std::string save(bool container = false) {
        std::ostringstream out;
        auto& result = container ? codec.WriteContainer(out) : codec.Write(out);
        check(&result == &out, "writer stream identity");
        return out.str();
    }

    void load(const std::string& bytes, bool container = false) {
        std::istringstream in(bytes + "!");
        auto& result = container ? codec.ReadContainer(in) : codec.Read(in);
        check(&result == &in && in.get() == '!', "reader stream identity and alignment");
    }
    void Run(init::Step, Id, Id) override {}
    bool AIActive() const override { return false; }
    Hash ComponentCount() const override { return 0; }
    Id EngineLocalPlayer() const override { return -1; }
    Id HistoricalAgenda(Id) const override { return -1; }
    void SelectRandomAgendas(const init::RandomAgenda&, Id) override {}
    init::Script ResolveScriptPath() override { return init::Script::missing; }
    bool GenerateRandomMap() override { return false; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(init::Error, Hash) override {}
    void Send(Simulation::Movement::Event) override {}
    bool CanTrain(Hash, Id) override { return false; }
    bool CanConstruct(Hash, Id) override { return false; }
    Id PurchaseCost(Hash, Simulation::Religion::FaithItem, Id, Id) override { return 0; }
    void NotifyPurchase(Id, Simulation::Religion::FaithItem, Id) override {}
    void Notify(Id, Simulation::Religion::FaithNotice) override {}
    void PurchaseSignal(Id, Id, Id) override {}
    void BalanceSignal(Id, Id) override {}
    void Report(Id, Simulation::Religion::FaithReport) override {}
    void GiveFreeTokenToPlayer(Id, Id) override {}
    void CityChangedReligion(GameCore::City::Religion&, Id, Id) override {}
    void ReportReligion(const GameCore::City::Religion&, Id) override {}
    void PlayerSignal(Id, Id, Id) override {}
    void SetHasCityConvertedBy(Id, Id, const GameCore::City::Religion&) override {}
    void ReportFollowers(const GameCore::City::Religion&) override {}
    bool ReligiousAlliance(Id, Id) const override { return false; }
    Id TradePressure(const GameCore::City::Religion&, const GameCore::City::Religion&, Id, bool) const override {
        return 0;
    }
};

void archive_city() {
    using GameCore::City::Manager;
    constexpr Hash id = 0x90003;
    const ComponentID target{PlayerTypes(0), id, ComponentID::CITY};
    FAutoArchiveHeader header{target.GetBits(), "City", 2};
    Fixture source;
    auto& city = source.add(id);
    auto& codec = source.city;
    city.city.growth.food_q8 = 3456;
    city.turn.culture.stored_q8 = 678;
    city.properties[0x81234567].Set(13);
    Relics::Buildings works{city.identity, city.buildings};
    CityStream::State state{city, source.transfer.state(city), works};

    // Full archive in registration order, with distinctive adjacent fields
    // and a stale inner archive ID that PostAutoArchiveCreate must replace.
    std::ostringstream out;
    const auto put = [&](auto... values) { (MessageStream::Write(out, values), ...); };
    put(ComponentID{PlayerTypes(0), 7, ComponentID::CITY}, std::uint8_t{2});
    codec.Write(out, std::string("City"));
    const auto idOffset = static_cast<std::size_t>(out.tellp());
    put(id, city.GetLocation(), 0, 4);
    MessageStream::WriteAttributes(out, city.attributes, city.attribute_arrays);
    MessageStream::WriteProperties(out, city.properties, MessageStream::PropertyKeys::hashes);
    put(false, 3, -1);
    const auto aiOffset = static_cast<std::size_t>(out.tellp());
    put(none, 9, true, false, true, 0x61723064u, 3, -1, 27, true);
    for (Id i = 0; i != 64; ++i) put(-i);
    put(10, 11, 12, 13);
    for (Id i = 1; i <= 13; ++i) put(1, yields[2], i);
    put(0, 0, 0, 0, none, 5, 0, 0, 2, 384);
    codec.Write(out, std::string("Harbor"));
    codec.Write(out, city.gold);
    codec.WriteGrowth(out, state);
    codec.Write(out, city.turn.combat);
    codec.Write(out, city.faith);
    codec.Write(out, city.districts);
    codec.WriteCulture(out, state);
    codec.Write(out, city.citizens);
    codec.WriteBuildings(out, state);
    codec.WriteResources(out, city);
    codec.Write(out, city.GetTrade());
    codec.production.Write(out, city.queue);
    put(0x84563211u, 23, 2, 42, true, 1, yields[2], 22, 0, 1, -2, 1, yields[2], 39);
    put(7, true, 1, 2);
    codec.Write(out, city.turn.power);

    Fixture f;
    std::istringstream in(out.str() + "!");
    FAutoArchiveHeader wrong{ComponentID{PlayerTypes(1), id, ComponentID::CITY}.GetBits(), "City", 2};
    check(!Manager::CreateCity(f.codec, wrong, in) && !f.roster.Size() && in.tellg() == 0,
          "another player's archive is not consumed");
    std::istringstream short_body(out.str().substr(0, 55));
    rejects<std::runtime_error>([&] { Manager::CreateCity(f.codec, header, short_body); });
    check(!f.roster.Size() && f.transfer.states[0].empty() && f.player.city_order.empty(),
          "failed archive releases the unpublished slot and state");
    auto* archive = Manager::CreateCity(f.codec, header, in);
    auto* live = f.transfer.Find({0, id});
    check(archive && live && archive == &live->GetAutoArchive() && archive->GetID() == target.GetBits() &&
          archive->owner == live && in.get() == '!' && !f.roster.cities.Slots().Generation() && f.roster.GetAtIndex(3) == live &&
          f.player.city_order == Ids{id} && f.player.capital == city.GetLocation() &&
          f.production.cities.size() == 1 && f.production.cities.front() == &live->queue,
          "one live city, owner, production queue and archive");
    const auto& flags = f.transfer.state(*live);
    check(live->identity.original_owner == 4 && live->identity.owner_before_occupation == 3 &&
          live->identity.occupied && flags.transferring && flags.activation.just_conquered_from == 3 &&
          live->last_warmonger_penalty.back() == -63 && live->city.population == 9 &&
          live->city.growth.food_q8 == 3456 && live->turn.culture.stored_q8 == 678 &&
          live->properties.at(0x81234567).AsInt() == 13 && live->name == "Harbor" &&
          live->GetAiController() == 0x84563211u && !live->HasCityBuildAI() && live->founded == 23,
          "archive restores ownership, activation and components");
    const auto& effect = live->yields->effects.at(2);
    check(effect.change == 4 && live->per_unit[2] == 6 && effect.from_faith_percent == 9 &&
          effect.project_q8 == 13 && live->plot_state.per_flood[2] == 22 && effect.powered_row_bonus == 39 &&
          live->population_unit_created == Ids{-2} && live->prevent_melee == 2, "archive yield order and tail");
    FAutoArchiveHeader stale{ComponentID{PlayerTypes(0), 0x80003, ComponentID::CITY}.GetBits(), "City", 2};
    constexpr Hash newer = 0xf0010003;
    f.turns.players[0].valid = true;
    GameCore::Player::Influence influence;
    GameCore::Player::Resources resources{Economic{100}, {}};
    auto& grants = f.grants.State(0);
    PlayerUpkeep active{f.techs, grants.techs, grants.treasury, f.culture, grants.culture, influence, resources};
    GameCore::Player::Diplomacy diplomacy;
    diplomacy.EditAllocatedWeariness().push_back({newer, 3});
    active.diplomacy = &diplomacy;
    f.player.upkeep = &active;
    const auto loss = [&] {
        return GameCore::City::Growth::GetAmenitiesLostFromWarWeariness(live->growth.amenities);
    };
    check(!loss(), "same slot with a different generation has no deduction");
    auto changed = out.str();
    changed.replace(idOffset, 4, words({newer}));
    std::istringstream truncated(changed.substr(0, aiOffset));
    rejects<std::runtime_error>([&] { Manager::CreateCity(f.codec, stale, truncated); });
    check(f.transfer.Find({0, id}) == live && archive->GetID() == target.GetBits() &&
          f.player.city_order == Ids{id} && f.transfer.states[0].size() == 1,
          "truncated replacement keeps the published generation reachable");
    auto* worksBefore = &f.transfer.GreatWorks(*live);
    std::istringstream replace(changed + "!");
    check(Manager::CreateCity(f.codec, stale, replace) == archive && replace.get() == '!' &&
          !f.transfer.Find({0, id}) && f.transfer.Find({0, newer}) == live &&
          &f.transfer.state(*live) == &flags && !f.transfer.states[0].contains(id) &&
          &f.transfer.GreatWorks(*live) == worksBefore && live->loaded->tourism->buildings == worksBefore &&
          f.player.city_order == Ids{Id(newer)} && f.plots.cities.size() == 1 &&
          f.plots.cities.front().key == live->key && live->GetTrade().key == live->key &&
          live->queue.effects.buildings->city_id == newer && live->growth.amenities.city_id == newer &&
          archive->GetID() == ComponentID{PlayerTypes(0), newer, ComponentID::CITY}.GetBits() &&
          !f.roster.cities.Slots().Generation(), "body generation rekeys live views without replacing storage");
    check(loss() == 3, "archive replacement uses the full new ID for diplomacy");
    std::istringstream again(out.str());
    check(Manager::CreateCity(f.codec, header, again) == archive && f.roster.Size() == 1 &&
          f.transfer.Find({0, id}) == live && f.player.city_order == Ids{id},
          "the same slot can return to its earlier full ID");
    check(!loss(), "restoring the earlier generation releases the deduction");
    f.player.upkeep = nullptr;
    CityTransfer::Player owner{f.transfer, 0};
    CityTransfer::Roster roster{owner};
    GameCore::AI::Control::Manager control;
    GameCore::AI::CityManager manager{roster};
    check(!manager.IsInitialized() && !manager.Create(), "uninitialized manager allocates nothing");
    manager.Initialize(control);
    auto* ai = manager.Create();
    check(ai && !ai->GetCity(), "AI can precede its city in archive order");
    // Load the AI field before the city archive binds the pool slot. No
    // graph is present here and no route messages have fired.
    const auto tradeField = words({3, 0x20000, id, 2, 7, 0, 1, 0x20001, 0x50009});
    std::istringstream tradeBytes(tradeField);
    Serialization::IStream tradeIn{tradeBytes, f.defs, yields, &f.transfer};
    ai->loadTradeArchive(tradeIn);
    auto& signals = f.game.GetSignals();
    check(ai->GetTrade().currentRoutes() == 2 && !ai->GetAutoArchive().variables.at(18).dirty &&
          signals.route_started.Empty() && signals.route_ended.Empty(), "loading the trade field only reads the AI state");
    const auto aiID = ai->GetComponentID().GetID();
    check(aiID == 0x10000 && manager.Find(aiID) == ai && manager.Find(0) == ai &&
          !manager.Find(none) && !manager.Find(1), "independent AI generation and slot lookup");
    auto bytes = out.str();
    bytes.replace(aiOffset, 4, words({aiID}));
    ai->setThreatState(GameCore::AI::Control::ControlPriority{2}, false);
    std::istringstream restore(bytes);
    check(Manager::CreateCity(f.codec, header, restore) == archive && live->HasCityBuildAI() &&
          &live->EditCityBuildAI() == ai && ai->GetCity() == live && ai->yields == &*live->yields &&
          ai->GetComponentID() == ComponentID{PlayerTypes(0), aiID, ComponentID::AI_CITYBUILD} &&
          &manager.state(id) == ai && !ai->DefensiveBuildsOnly(), "attach without resetting the AI");
    auto& aiArchive = ai->GetAutoArchive();
    check(aiArchive.GetID() == ai->GetComponentID().GetBits() && aiArchive.getHeader().m_priority == 6 &&
          aiArchive.debug_full_payload_delta_union && aiArchive.variables[18].value == &ai->GetTrade(),
          "city restore activates its existing build archive using the pool generation");
    f.transfer.state(*live).garrison_damage = 1;
    live->PostAutoArchiveCreate();
    check(live->GetCityBuildAI().DefensiveBuildsOnly() && manager.m_cityAis.size() == 1,
          "repeated attachment reads the live city's garrison through the back pointer");
    std::ostringstream tradeRoundTrip;
    Serialization::OStream tradeOut{tradeRoundTrip, f.defs, yields};
    tradeOut << ai->GetTrade();
    check(tradeRoundTrip.str() == tradeField && !signals.route_started.Empty() && !signals.route_ended.Empty(),
          "repeated attachment preserves the city ID, both trade counts and failed connections");
    changed.replace(aiOffset, 4, words({aiID}));
    std::istringstream rebind(changed);
    check(Manager::CreateCity(f.codec, header, rebind) == archive &&
          &manager.state(newer) == ai && ai->GetCity() == live && ai->GetTrade().currentRoutes() == 2 &&
          manager.m_cityAis.size() == 1, "rekey keeps the independently archived AI and route state");
    auto& other = f.add(0x90004);
    other.districts.Initialize(other, f.cities);
    other.city_build_ai_id = aiID;
    other.PostAutoArchiveCreate();
    check(!other.HasCityBuildAI() && ai->GetCity() == live, "a repeated AI slot cannot steal another city's AI");
    f.roster.Remove(newer);
    check(!manager.Find(aiID) && manager.m_cityAis.empty() && signals.route_started.Empty() && signals.route_ended.Empty(),
          "roster release destroys the AI and disconnects its two game subscriptions");
    auto* replacement = manager.Create();
    check(replacement && replacement->GetComponentID().GetID() == 0x20000 &&
          manager.Find(aiID) == replacement && !replacement->GetCity() && !replacement->IsUnderThreat() &&
          !replacement->GetAutoArchive().GetID() && !replacement->GetAutoArchive().debug_full_payload_delta_union &&
          replacement->GetAutoArchive().variables[18].value == &replacement->GetTrade() &&
          !replacement->GetTrade().currentRoutes(),
          "the recycled AI slot starts with no borrowed city or prior state");
    manager.Destroy(nullptr);
    manager.Destroy(replacement);
    other.PostAutoArchiveCreate();
    check(!other.HasCityBuildAI() && manager.m_cityAis.empty(), "archive lookup never creates a missing AI");
    f.no_draws();
}

void city_build_lifetime() {
    Fixture f;
    f.turns.players[0].valid = true;
    CityTransfer::Player owner{f.transfer, 0};
    GameCore::AI::Control::Manager control;
    GameCore::City::Instance* live;
    {
        GameCore::AI::CityManager manager{&f.player};
        check(!f.player.roster && !manager.IsInitialized() && !manager.Create(),
              "player construction can precede the activation roster");
        CityTransfer::Roster roster{owner};
        f.player.ai_control = &control;
        manager.Initialize(&f.player);
        auto* first = manager.Create();
        live = f.cities.Create(0, {});
        check(live && live->HasCityBuildAI() && live->city_build_ai_id != live->GetID() &&
              manager.Find(live->city_build_ai_id) == &live->GetCityBuildAI() &&
              live->GetCityBuildAI().GetCity() == live, "founding allocates from the owner's separate AI pool");
        auto& build = live->EditCityBuildAI();
        build.defaultBuildValue().raw = 385;
        live->PostAutoArchiveCreate();
        check(&manager.state(live->GetID()) == &build && build.defaultBuildValue().raw == 385,
              "archive rebind preserves fractional production value");
        live->city_build_ai_id = first->GetComponentID().GetID();
        live->PostAutoArchiveCreate();
        check(first->GetCity() == live && manager.m_cityAis.size() == 1 && !first->defaultBuildValue().raw,
              "changing the saved AI releases the prior component");
        manager.Initialize(control);
        check(!live->HasCityBuildAI() && manager.m_cityAis.empty(), "manager reset clears the borrowed pointer");
        manager.state(live->GetID());
    }
    f.player.ai_control = nullptr;
    check(!live->HasCityBuildAI() && !f.player.GetCityManager(), "manager destruction disconnects both borrowers");
    f.no_draws();
}

void citizen_lifetime() {
    Fixture f;
    std::optional<GameCore::City::Citizens> value{std::in_place};
    value->Construct(7);
    check(!value->parent && !value->assigned && !value->unassigned && !value->pending_post_load &&
          value->plots.size() == 37 && std::ranges::all_of(value->plots, [](const PlotWorkers& p) {
              return !p.ordinary && !p.forced;
          }), "fresh citizens have no city or workers, including the center");
    rejects<std::logic_error>([&] { (void)value->GetCity(); });
    check(value->focus.size() == 7, "constructor takes the yield definition count");
    for (Id i = 0; i < 7; ++i)
        check(value->focus[i].index == i && !value->focus[i].favored && !value->focus[i].disfavored,
              "fresh focus has both flags clear");
    auto& city = f.add(0x30002);
    value->Initialize(&city, 7);
    value->plots[36] = {4, 3};
    value->focus[6].disfavored = true;
    value->pending_post_load = true;
    city.citizens.plots[36] = {1, 2};
    value.reset();
    check(!value && f.roster.GetAtIndex(2) == &city && city.citizens.GetPlotIndexWorkers(36) == 3 &&
          &city.GetCitizens().GetCity() == &city, "destroying a child leaves the borrowed city intact");
    value.emplace().Construct(0);
    check(value->focus.empty() && value->plots.size() == 37 && !value->parent,
          "zero definitions still allocate the city hexspace");
    f.no_draws();
}

void citizen_assignment() {
    Fixture f;
    auto& source = f.add(0x30002);
    auto& workers = source.EditCitizens();
    workers.plots[0] = {1, 0};
    workers.plots[36] = {-2, 5};
    workers.focus[1].favored = workers.focus[5].disfavored = true;
    workers.unassigned = -3;
    workers.assigned = 7;
    workers.pending_post_load = true;
    auto& other = f.add(0x40003);
    GameCore::City::Citizens copy;
    copy.Initialize(other, 1);
    check(&(copy = workers) == &copy && &copy.GetCity() == &source &&
          copy.plots.size() == 37 && copy.plots[36].ordinary == -2 && copy.plots[36].forced == 5 &&
          copy.focus.size() == 6 && copy.focus[1].favored && copy.focus[5].disfavored &&
          copy.unassigned == -3 && copy.assigned == 7 && copy.pending_post_load,
          "assignment copies the borrowed parent, both vectors and signed counters");
    copy.plots[36] = {};
    copy.focus[1].favored = false;
    workers.focus[5].disfavored = false;
    check(workers.plots[36].forced == 5 && workers.focus[1].favored && copy.focus[5].disfavored,
          "worker and focus storage are independent");
    check(&(workers = source.GetCitizens()) == &workers && &workers.GetCity() == &source &&
          workers.plots[36].forced == 5 && workers.focus[1].favored && workers.unassigned == -3 &&
          workers.pending_post_load, "self-assignment preserves state");
    f.no_draws();
}

void citizen_reset() {
    Fixture f;
    const auto& faith = f.grants.State(0).religion;
    auto* city = f.roster.AddAt(0x30002, faith, {.yield_count = 7});
    auto& workers = city->EditCitizens();
    workers.plots[36] = {1, 3};
    workers.focus[1].favored = workers.focus[6].disfavored = true;
    workers.unassigned = -3;
    workers.assigned = 7;
    workers.pending_post_load = true;
    check(f.roster.AddAt(0x40002, faith) == city && workers.plots[36].forced == 3 &&
          workers.focus.size() == 7 && workers.focus[6].disfavored && workers.pending_post_load &&
          &workers.GetCity() == city, "an occupied slot skips construction and archive reset");
    workers.ResetVariable(3);
    check(&city->turn.citizens == &workers && !workers.parent && !workers.pending_post_load &&
          !workers.unassigned && !workers.assigned && workers.plots.size() == 37 &&
          workers.plots[36].ordinary == 0 && workers.plots[36].forced == 0 &&
          workers.focus.size() == 3 && !workers.focus[1].favored && workers.focus[2].index == 2,
          "archive reset overwrites the focus prefix and nulls the parent");
    rejects<std::logic_error>([&] { (void)workers.GetCity(); });
    workers.Initialize(city, 3);
    workers.focus[1].disfavored = true;
    workers.plots[0] = {1, 0};
    f.roster.Remove(1);
    check(f.roster.GetAtIndex(2) == city && workers.focus[1].disfavored &&
          workers.plots[0].ordinary == 1, "removing a vacant slot leaves live citizens alone");
    f.roster.Remove(2);
    auto* next = f.roster.Add(0, faith, {.yield_count = 5});
    check(next && (next->key.id & 0xffff) == 2 && &next->GetCitizens().GetCity() == next &&
          &next->turn.citizens == &next->GetCitizens() && next->citizens.focus.size() == 5 &&
          !next->citizens.focus[1].disfavored && !next->citizens.GetPlotIndexWorkers(0),
          "recycled vacant slot constructs and binds fresh citizens");
    f.no_draws();
}

void citizen_load() {
    Fixture f;
    auto& city = f.add(0x30002);
    auto& live = city.EditCitizens();
    live.plots[36] = {2, 1};
    live.focus[4].favored = true;
    live.pending_post_load = true;
    GameCore::City::Citizens saved;
    saved.Construct(6);
    saved.plots.resize(2);
    saved.plots[1] = {3, 4};
    saved.focus[2].disfavored = true;
    saved.assigned = 3;
    saved.unassigned = -4;
    std::ostringstream out;
    f.city.Write(out, saved);
    const auto bytes = out.str();
    std::istringstream in(bytes + bytes + bytes + "!");
    f.city.DiscardCitizensDelta(in);
    check(live.focus[4].favored && !live.focus[2].disfavored && live.pending_post_load &&
          !live.GetPlotIndexWorkers(1), "discarding a delta consumes a temporary only");
    f.city.LoadCitizens(in, live);
    check(live.GetPlotIndexWorkers(1) == 7 && live.GetPlotIndexWorkers(36) == 3 &&
          !live.focus[4].favored && live.focus[2].disfavored && !live.pending_post_load &&
          live.assigned == 3 && live.unassigned == -4 && &live.GetCity() == &city,
          "in-place load preserves the parent and unlisted worker suffix");
    live.plots[1] = {};
    check(&f.city.ReadCitizens(in, city) == &in && in.get() == '!' &&
          &city.yields->citizens == &live && &city.turn.citizens == &live &&
          city.GetCitizens().GetPlotIndexWorkers(1) == 7, "archive reader edits the live component");
    const auto short_body = bytes.substr(0, bytes.size() - 1);
    std::istringstream discarded(short_body), truncated(short_body);
    live.pending_post_load = true;
    live.assigned = 42;
    rejects<std::runtime_error>([&] { f.city.DiscardCitizensDelta(discarded); });
    check(live.assigned == 42 && live.pending_post_load, "short discarded payload leaves the city intact");
    rejects<std::runtime_error>([&] { f.city.ReadCitizens(truncated, city); });
    check(live.assigned == 3 && live.pending_post_load && &live.GetCity() == &city,
          "truncated read preserves the old final flag after earlier writes");
    f.no_draws();
}

void resource_parent() {
    Fixture f;
    auto& source = f.add(0x10000);
    auto& dest = f.add(0x10001);
    dest.districts.Initialize(dest, f.cities);
    source.resources.harvest_bonus = 17;
    source.resources.by_type.values.at(2) = 23;
    std::stringstream data;
    f.city.WriteResources(data, source);
    source.resources.harvest_bonus = 31;
    f.city.ReadResources(data, dest);
    check(&dest.resources.GetCity() == &source && &dest.resources.area->city == &source &&
          dest.resources.harvest_bonus == 17 && dest.resources.by_type.values.at(2) == 23 &&
          source.resources.harvest_bonus == 31 && dest.yields->resources == &dest.resources,
          "resource parent resolves independently of the destination payload");

    auto stale = data.str();
    stale.at(10) = 2; // Same slot, different generation.
    std::istringstream input(stale);
    f.city.ReadResources(input, dest);
    check(dest.resources.parent == &source && input.peek() == EOF,
          "XP2 resolves a stale serial by the occupied slot");
    stale.at(8) = 7;
    std::istringstream missing(stale);
    f.city.ReadResources(missing, dest);
    check(!dest.resources.parent && !dest.resources.area && !dest.GetTrade().resources &&
          !dest.growth.amenities.area && dest.resources.harvest_bonus == 17 && missing.peek() == EOF,
          "unoccupied parent leaves the component detached");
}

void slots() {
    Fixture f;
    auto& roster = f.roster;
    const auto& faith = f.grants.State(0).religion;
    Id cursor = -1;
    check(!roster.Size() && !roster.Capacity() && !roster.GetLastIndex() &&
          !roster.BeginIndex(cursor) && cursor == 1 && roster.BeginFreeEntryIndex() == none &&
          roster.NextFreeEntryIndex(none) == none, "empty city container");
    roster.Reserve(9);
    roster.Reserve(3);
    check(roster.Capacity() == 16 && roster.FreeSize() == 16 &&
          roster.BeginFreeEntryIndex() == 0 && roster.NextFreeEntryIndex(15) == none, "reserve blocks");
    auto* high = roster.AddAt(0x5000f, faith);
    auto* low = roster.CreateAt(0x80002, faith);
    check(roster.CreateAt(2, faith) == low && roster.AddAt(0x9000f, faith) == high &&
          !roster.cities.Slots().Generation() && roster.Size() == 2 && roster.FreeSize() == 14, "reuse by low bits");
    check(roster.GetLastIndex() == 15 && roster.NextFreeEntryIndex(1) == 3 &&
          roster.NextFreeEntryIndex(14) == none && !roster.GetAtIndex(-1) &&
          !roster.GetAtIndex(16) && !roster.GetAtIndex(1) && roster.GetAtIndex(2) == low,
          "sparse lookup and free-list tail");
    check(roster.BeginIndex(cursor) == low && cursor == 3 && roster.NextIndex(cursor) == high &&
          cursor == 16 && !roster.NextIndex(cursor) && cursor == 16, "live index scan");
    roster.Remove(15);
    check(roster.GetLastIndex() == 15 && roster.BeginFreeEntryIndex() == 15 &&
          roster.NextFreeEntryIndex(15) == 0, "removal retains highest slot");
    for (Hash i = 0; i < 16; ++i) roster.AddAt(i, faith);
    check(roster.FreeSize() == 0 && roster.BeginFreeEntryIndex() == none, "all free slots consumed");
    check(roster.AddAt(31, faith) && roster.Capacity() == 32 && roster.BeginFreeEntryIndex() == 16,
          "reserve on explicit addition");
    rejects<std::length_error>([&] { roster.Reserve(65537); });
    rejects([&] { (void)roster.NextFreeEntryIndex(31); });
    roster.Destroy();
    check(!roster.Size() && !roster.Capacity() && !roster.GetLastIndex() &&
          !roster.FreeSize() && roster.BeginFreeEntryIndex() == none, "destroy releases blocks");
    f.no_draws();
}

void pairs() {
    Fixture f;
    std::stringstream wire;
    check(&f.codec.WritePair(wire, {0, 1}) == &wire && wire.str() == words({buildings[0], buildings[1]}),
          "replacement pair hashes");
    constexpr Hash swapped[]{buildings[1], buildings[0], buildings[2]};
    f.city.production.buildings.rows = swapped;
    PlayerCitiesStream::Pair pair;
    check(&f.codec.ReadPair(wire, pair) == &wire && pair == PlayerCitiesStream::Pair{1, 0},
          "replacement pair remap");
    wire.str(words({2, 0x12345678}));
    f.codec.ReadPair(wire, pair);
    check(pair == PlayerCitiesStream::Pair{2, -1}, "ordinal and unknown hash");
    f.no_draws();
}

void container() {
    Fixture a, b;
    auto& high = a.add(0x10005);
    auto& low = a.add(0x30000);
    high.name = "East";
    high.buildings.entries[0].location = 507;
    high.queue.entries.push_back({{ProductionKind::building, 2}});
    low.citizens.plots[12] = {2, 3};
    low.citizens.focus[1].favored = low.citizens.focus[3].disfavored = true;
    low.citizens.pending_post_load = true;
    low.name = "West";
    low.identity.capital = true;
    low.loaded = std::make_shared<FoundCity::LoadedCity>();
    low.turn.culture.expended_person_tiles = 4;
    low.turn.culture.plots_from_culture = 7;
    low.city.growth.universal_fresh_water = true;
    low.EditGold().ChangeBuildingCostModifier(1, 17);
    low.EditGold().SetUnitFaithPurchaseEnabled(0, true);
    low.EditGold().ChangeGoldFromCitizens(2);
    low.EditGold().ChangeSiphonedGold(19);
    auto& tourism = low.loaded->tourism.emplace(Simulation::Tourism::City{low, a.tourism});
    tourism.per_feature = 17;
    low.yields->great_work_source = &tourism;
    a.transfer.state(low).activation.just_rebelled_from = 7;
    a.transfer.GreatWorks(low).works.push_back({1, {{5, 8}}});
    a.roster.cities.Slots().Generation() = 0x30000;
    auto free = a.roster.cities.Slots().FreeIndices();
    std::swap(free.front(), free.back());
    a.roster.cities.Slots().RestoreFreeIndices(free);
    const auto wire = a.save(true);
    check(a.transfer.states[0].size() == 1, "save did not create missing transfer state");
    check(wire.starts_with(words({0x10001, 16, 8, 2, 0, 51, 0x30000})) &&
          wire.ends_with(words({0x30000, 6, 7, 1, 7, 2, 3, 4, 6, 1})), "sparse city slot stream");
    Fixture unbound;
    unbound.codec.tourism = nullptr;
    unbound.load(wire, true);
    const auto& local = unbound.roster.cities.at(0x30000);
    check(!local.yields->great_work_source && local.GetCulture().per_feature == 17 &&
          unbound.save(true) == wire, "culture modifiers survive a roster load without tourism rules");
    unbound.no_draws();
    b.roster.Reserve(17);
    b.load(wire, true);
    auto& r = b.roster.cities.at(0x30000);
    check(b.save(true) == wire && r.name == "West" && b.player.city_order == Ids{0x30000, 0x10005} &&
          b.player.capital == r.GetLocation() && b.roster.Capacity() == 8 &&
          b.transfer.state(r).activation.just_rebelled_from == 7 && b.transfer.GreatWorks(r).works.size() == 1 &&
          r.loaded->tourism->per_feature == 17 && r.turn.culture.plots_from_culture == 7 &&
          r.turn.culture.expended_person_tiles == 4 && r.city.growth.universal_fresh_water, "city and transfer maps");
    check(r.queue.parent == &r && r.yields->gold == &r.gold && r.yields->religion == &r.faith &&
          &r.view.owner == &b.grants.State(0).religion && r.queue.effects.buildings->player == &b.production &&
          &r.queue.effects.districts->Roster() == &b.zoning && b.production.cities[0] == &r.queue &&
          b.production.cities[1] == &b.roster.cities.at(0x10005).queue, "live production and yield references");
    check(b.production.GetNumBuildings(0) == 1 && b.production.GetNumBuildings(2) == 0,
          "counts use the loaded city buildings");
    b.production.SetCityProductionBanned(2, true);
    check(b.roster.cities.at(0x10005).queue.IsEmpty(), "new ban removes an order in a loaded city");
    const auto* production = r.queue.effects.buildings;
    const auto* state = &b.transfer.state(r);
    const auto* works = &b.transfer.GreatWorks(r);
    auto& live = r.EditCitizens();
    live.plots[12] = {};
    live.focus[1].favored = live.focus[3].disfavored = false;
    live.pending_post_load = false;
    b.load(wire, true);
    check(&live.GetCity() == &r && &r.yields->citizens == &live && &r.turn.citizens == &live &&
          live.GetPlotIndexWorkers(12) == 5 && live.GetPlotForcedWorkers(12) == 3 &&
          live.focus[1].favored && live.focus[3].disfavored && live.pending_post_load,
          "occupied slot reload restores workers and focus in place");
    auto& owner = b.grants.State(0);
    Simulation::Religion::FaithInputs faith{b.faith};
    CityPurchase purchase{r.queue, r.GetID(), owner.treasury, owner.religion, faith, b};
    check(purchase.GetBuildingCostModifier(1) == 17 && purchase.gold->IsUnitFaithPurchaseEnabled(0) &&
          r.yields->GetGoldFromCitizens() == 6 * 256, "loaded queue and yields read city gold");
    purchase.SetCanPurchaseDistricts(true);
    purchase.gold->ChangeBuildingCostModifier(1, -5);
    purchase.gold->ChangeSiphonedGold(-11);
    b.load(wire, true);
    check(&r.GetGold() == purchase.gold && &purchase.gold->GetCity() == &r && purchase.gold->rates == &*r.yields &&
          purchase.GetBuildingCostModifier(1) == 17 && !purchase.CanPurchaseDistricts() &&
          purchase.gold->GetSiphonedGold() == 19, "in-place load replaces purchase values and preserves bindings");
    check(&b.roster.cities.at(0x30000) == &r && &b.transfer.state(r) == state &&
          &b.transfer.GreatWorks(r) == works && r.queue.effects.buildings == production &&
          b.save(true) == wire, "occupied city and transfer nodes reused with stable child bindings");
    auto* added = b.roster.Add(0, b.grants.State(0).religion);
    check(added->key.id == 0x40007 && b.production.cities.size() == 3, "restored free order and serial");
    b.roster.Remove(added->key.id);
    check(b.production.cities.size() == 2, "queue span follows roster");
    const auto body = wire.substr(16, wire.size() - 16 - 40);
    Fixture legacy;
    legacy.load(words({2}) + body, true);
    check(!legacy.roster.cities.Slots().Generation() && legacy.roster.BeginFreeEntryIndex() == 1, "untagged city container");
    legacy.roster.Destroy();
    legacy.load(words({0x10000, 16, 2}) + body + words({0xa0000}), true);
    check(legacy.roster.cities.Slots().Generation() == 0xa0000 && legacy.roster.BeginFreeEntryIndex() == 1, "first tagged format");
    a.no_draws();
    b.no_draws();
    legacy.no_draws();
}

void release_city() {
    Fixture f;
    auto& signals = f.game.GetSignals();
    auto& city = *f.roster.CreateAt(0x40001, f.grants.State(0).religion,
                                   {.world = &f.cities, .production = {3, 1, 2, 1, 1}});
    city.resources.harvest_bonus = 15;
    FoundCity::UninitializeResources(city.resources);
    check(city.resources.harvest_bonus == 15, "resource teardown retains the component state");
    city.SetModifierObject(std::make_shared<GameEffects::Objects::ModifierObject>(4));
    city.queue.entries.push_back({{ProductionKind::project, 0}});
    city.has_city_build_ai = true;
    city.city_build_ai_id = 53;
    std::string trace;
    city.subscriptions[2] = [&] {
        check(city.GetModifierObject() && !city.queue.IsEmpty() && signals.gave_influence_token.Empty() &&
              signals.great_person_activated.Empty() && !signals.resource_traded.Empty(),
              "instance signals disconnect before resource events and modifiers");
        trace += 's';
    };
    f.cities.check_no_city_references = [&](const auto& subject) {
        check(&subject == &city && !city.GetModifierObject() && signals.resource_traded.Empty() &&
              city.has_city_build_ai && !city.queue.IsEmpty(), "validation sees a detached modifier");
        trace += 'v';
    };
    f.cities.destroy_city_build_ai = [&](Id owner, std::optional<Hash> id) {
        check(owner == 0 && id == 53 && !city.queue.IsEmpty(), "release component before queue");
        trace += 'd';
    };
    city.queue.effects.report = [&](QueueChange change) {
        if (change == QueueChange::cleared) trace += 'q';
    };
    f.roster.Remove(city.GetID());
    check(trace == "svdq" && !f.roster.Size(),
          "city destructor call order");
    f.no_draws();

    {
        auto heap = std::make_unique<GameCore::City::Instance>(WorkerCityID{0, 0x60002},
            f.grants.State(0).religion, FoundCity::CityConstruction{.world = &f.cities});
        trace.clear();
        f.cities.check_no_city_references = [&, expected = heap.get()](const auto& subject) {
            check(&subject == expected, "validation receives the deleted city");
            trace += 'v';
        };
        f.cities.destroy_city_build_ai = [&](Id, std::optional<Hash>) { trace += 'd'; };
        heap->queue.entries.push_back({{ProductionKind::project, 0}});
        heap->queue.effects.report = [&](QueueChange change) {
            if (change == QueueChange::cleared) trace += 'q';
        };
        heap.reset();
        check(trace == "vdq", "heap deletion releases gameplay bindings exactly once");
    }

    Fixture absent;
    auto& c = *absent.roster.Add(0, absent.grants.State(0).religion, {.world = &absent.cities});
    auto key = c.GetID();
    int calls = 0;
    absent.cities.destroy_city_build_ai = [&](Id owner, std::optional<Hash> id) {
        check(owner == 0 && !id && absent.roster.GetAtIndex(0) == &c,
              "owner manager receives a null component while the slot is live");
        ++calls;
    };
    absent.roster.Remove(key);
    absent.roster.Remove(key);
    check(calls == 1 && absent.roster.BeginFreeEntryIndex() == 0, "missing city has no teardown");
    absent.no_draws();
}

void loaded_subscriptions() {
    Fixture source, target;
    auto& saved = source.add(0x50003);
    saved.turn.culture.expended_person_tiles = 2;
    target.turns.players[0].valid = true;
    CityTransfer::Player owner{target.transfer, 0};
    CityTransfer::Roster roster{owner};
    GameCore::AI::Control::Manager control;
    GameCore::AI::CityManager manager{roster};
    manager.Initialize(control);
    auto* ai = manager.Create();
    saved.city_build_ai_id = ai->GetComponentID().GetID();
    const auto bytes = source.save(true);
    auto& signals = target.game.GetSignals();
    target.load(bytes, true);
    auto& city = target.roster.cities.at(saved.GetID());
    check(!signals.resource_traded.Empty() && !signals.gave_influence_token.Empty() &&
          !signals.great_person_activated.Empty() && city.events.parent == &city &&
          city.HasCityBuildAI() && ai->GetCity() == &city && &city.GetCityBuildAI() == ai,
          "restoration constructs live city listeners and binds the published node");
    auto& unit = target.grants.State(0).units.try_emplace(11, 0, 0, 11u).first->second;
    unit.operations.location = city.GetLocation();
    const auto index = target.map.GetPlotIndex(unit.operations.location);
    target.cities.plots.at(index).purchased = city.key;
    int queries = 0;
    target.cities.buyable = [&](const auto& current) {
        check(&current == &city, "subscription follows the surviving map node");
        ++queries;
        return Ids{};
    };
    signals.great_person_activated.Emit(&unit, 0);
    check(queries == 2, "the saved tile modifier is live on load");
    saved.turn.culture.expended_person_tiles = 1;
    target.load(source.save(true), true);
    signals.great_person_activated.Emit(&unit, 0);
    check(queries == 3, "reused city reads the new bonus exactly once");
    check(&manager.state(city.GetID()) == ai, "reused node retains its AI");
    {
        Fixture newer;
        auto& replacement = newer.add(0x60003);
        auto* next = manager.Create();
        replacement.city_build_ai_id = next->GetComponentID().GetID();
        target.load(newer.save(true), true);
        check(!manager.Find(saved.city_build_ai_id) && city.GetID() == replacement.GetID() &&
              city.HasCityBuildAI() && &city.GetCityBuildAI() == next && next->GetCity() == &city,
              "a new city generation releases the old AI before rebinding the same node");
    }
    Fixture empty;
    target.load(empty.save(true), true);
    signals.great_person_activated.Emit(&unit, 0);
    check(manager.m_cityAis.empty() && signals.gave_influence_token.Empty() &&
          signals.great_person_activated.Empty() && signals.resource_traded.Empty() && queries == 3,
          "capacity replacement releases restored component and listeners");
    target.no_draws();
    source.no_draws();
}

void external_production() {
    Fixture source, target;
    auto& city = target.add(0x20001);
    auto& saved = source.add(0x60001);
    source.transfer.GreatWorks(saved).works.push_back({1, {{5, 8}}});
    GameCore::City::Districts zones{source.zoning, source.plots, {}};
    zones.extra_districts = 7;
    saved.queue.effects.districts = &zones;
    auto wire = source.save(true);
    BuildingProduction production{target.rows};
    Relics::Buildings works{city.identity, city.buildings};
    GameCore::City::Districts districts{target.zoning, target.plots, {}};
    districts.can_zone = [](Id, Id) { return false; };
    production.city = &city;
    production.game = &target.cities;
    production.player = &target.production;
    production.great_works = &works;
    production.banned = [](Id index) { return index == 1; };
    auto& effects = city.queue.effects;
    effects.buildings = &production;
    effects.districts = &zones;
    rejects([&] { target.load(wire, true); });
    effects.districts = &districts;
    production.great_works = &source.transfer.GreatWorks(saved);
    rejects([&] { target.load(wire, true); });
    production.great_works = &works;
    production.city = &saved;
    rejects([&] { target.load(wire, true); });
    production.city = &city;
    target.load(wire, true);
    target.load(wire, true);
    check(&target.roster.cities.at(0x60001) == &city && effects.buildings == &production &&
          effects.districts == &districts && effects.buildings->banned(1) && !districts.can_zone(0, 0) &&
          districts.center == city.plot_state.center && districts.extra_districts == 7 &&
          &target.transfer.GreatWorks(city) == &works && works.works.size() == 1 &&
          city.loaded->tourism->buildings == &works && target.save(true) == wire,
          "external building, district and Great Work bindings survive rekey and reuse");
    Fixture empty;
    target.load(empty.save(true), true);
    source.load(empty.save(true), true);
    target.no_draws();
    source.no_draws();
}

void reload_cities() {
    Fixture source, target;
    auto& original = target.add(0x20001);
    auto& state = target.transfer.state(original);
    target.plots.cities.push_back(original.plot_state);
    target.roster.AddAt(6, target.grants.State(0).religion);
    target.roster.Remove(6);
    original.name = "Before";
    auto& saved = source.add(0x60001);
    saved.name = "After";
    saved.identity.capital = true;
    source.transfer.state(saved).activation.just_conquered_from = 4;
    source.add(0x30003);
    source.roster.cities.Slots().Generation() = 0x60000;
    target.load(source.save());
    check(&target.roster.cities.at(0x60001) == &original && original.name == "After" &&
          !target.roster.cities.contains(0x20001) && &target.transfer.state(original) == &state &&
          !target.transfer.states[0].contains(0x20001) && state.activation.just_conquered_from == 4 &&
          target.roster.GetLastIndex() == 6 && target.player.city_order == Ids{0x60001, 0x30003} &&
          target.production.cities[0] == &original.queue && target.player.capital == original.GetLocation() &&
          target.plots.cities[0].key == original.key && target.transfer.identities[0] == &original.identity &&
          target.religions.alive_cities[0] == &original.faith && original.events.parent == &original &&
          original.subscriptions[0] && original.subscriptions[1], "rekey and bind a live city, fill another slot");

    target.load(words({0}), true);
    check(target.roster.cities.Slots().Generation() == 0x60000 && target.roster.Size() == 2 && target.roster.GetLastIndex() == 6,
          "count-only read leaves omitted cities and allocation intact");
    target.load(words({0x10000, 16, 0, 0x80000}), true);
    check(target.roster.cities.Slots().Generation() == 0x80000 && target.roster.Size() == 2, "legacy serial replaces generation");
    rejects([&] { target.load(words({0x10001, 16, 8, 0}), true); });
    check(target.roster.Size() == 2 && target.production.cities[0] == &original.queue,
          "unsafe free chain cannot release live cities");

    bool disconnected = false;
    original.subscriptions[2] = [&] { disconnected = true; };
    Fixture larger;
    larger.add(0x5000b).name = "New";
    target.load(larger.save(true), true);
    auto& current = target.roster.cities.at(0x5000b);
    check(disconnected && target.roster.Capacity() == 16 && target.roster.Size() == 1 &&
          target.roster.GetLastIndex() == 11 && target.transfer.states[0].size() == 1 &&
          target.player.city_order == Ids{0x5000b} && !target.player.capital &&
          target.production.cities.size() == 1 && target.production.cities[0] == &current.queue &&
          target.religions.alive_cities.size() == 1 && target.religions.alive_cities[0] == &current.faith &&
          target.transfer.identities[0] == &current.identity && target.plots.cities.size() == 1 &&
          target.plots.cities[0].buildings == &current.buildings, "capacity growth rebuilds live views");
    Fixture empty;
    target.load(empty.save());
    check(!target.roster.Capacity() && target.roster.cities.empty() && target.transfer.states[0].empty() &&
          target.production.cities.empty() && target.player.city_order.empty() && target.transfer.identities.empty() &&
          target.religions.alive_cities.empty() && target.plots.cities.empty() &&
          target.game.GetSignals().resource_traded.Empty() && target.game.GetSignals().gave_influence_token.Empty() &&
          target.game.GetSignals().great_person_activated.Empty(), "zero capacity detaches old views and listeners");
    source.no_draws();
    target.no_draws();
    larger.no_draws();
    empty.no_draws();
}

void versions() {
    for (Hash v = 1; v <= 15; ++v) {
        Fixture f;
        f.roster.continents = {1};
        f.production.banned = {2};
        f.production.district_bans = {1};
        f.overrides.replacements = {{2, 0}};
        auto bytes = words({v, 0x10001, 16, 0, 0, 0, 0, none, none});
        if (v >= 3) bytes += '\1';
        if (v >= 6) bytes += words({70});
        if (v >= 4) bytes += words({continents[1], 2, continents[0], continents[1]});
        if (v >= 9) bytes += words({4});
        else if (v >= 5) bytes += '\1';
        if (v >= 7 && v <= 9) bytes += '\1';
        if (v >= 8) bytes += words({Hash(-7)});
        const auto conquestOffset = bytes.size();
        if (v >= 13) bytes += words({12});
        if (v >= 11) {
            bytes += words({2, buildings[1], buildings[1], 1, districts[1]});
            if (v >= 12) bytes += words({1, districts[0]});
            bytes += words({1, projects[0]});
        }
        if (v == 14) bytes += words({3, buildings[0], none, buildings[1]});
        if (v >= 15) bytes += words({2, buildings[0], buildings[1], buildings[0], buildings[1]});
        f.load(bytes);
        check(f.roster.fresh_water_housing == (v >= 3) && f.production.urban_defenses == (v >= 6 ? 70 : 0) &&
              f.roster.home_continent == (v >= 4 ? 1 : -1) &&
              f.roster.continents == (v >= 4 ? Ids{0, 1} : Ids{1}) &&
              f.roster.peak == (v >= 9 ? 4u : v >= 5 ? 1u : 0u) &&
              f.roster.extra_off_continent == (v >= 8 ? -7 : 0) &&
              f.rules.population_after_conquest == (v >= 13 ? 12 : 0), "historical city fields");
        check(f.production.banned == (v >= 11 ? Ids{1, 1} : Ids{2}) &&
              f.production.district_bans == (v >= 12 ? Ids{0} : Ids{1}) &&
              f.zoning.banned_districts == (v >= 11 ? Ids{1} : Ids{}) &&
              f.rules.IsProjectProductionBanned(0) == (v >= 11), "ban lists");
        const Pairs expected = v >= 15 ? Pairs{{0, 1}, {0, 1}} : v == 14 ? Pairs{{2, 0}, {0, 1}} : Pairs{{2, 0}};
        check(f.overrides.replacements == expected && f.production.GetBuildBuilding(0) == (v >= 14 ? 1 : 0),
              "override migration and construction table");
        if (v == 15) {
            check(f.save() == bytes, "current player city layout");
            CityTransfer::Player owner{f.transfer, 0};
            CityTransfer::Roster roster{owner};
            f.game.player_to_index[0] = f.game.player_to_id[0] = 0;
            f.turns.players[0].valid = true;
            Modifiers::Events::Objects objects{f.cities, f.plots, {}};
            Test::YieldEffectFixture args{};
            auto subject = objects.MakeObject(&f.player);
            auto effect = Test::CreateAmount<GameEffects::Effects::AdjustPopulationAfterConquest>(args, "35.75", "Percent");
            check(effect->Apply(subject, 0) && effect->Remove(subject, 0), "conquest override dispatch");
            auto revised = bytes;
            revised.replace(conquestOffset, 4, words({35}));
            check(f.save() == revised, "only the conquest field changes in the live city manager stream");
            f.overrides.RemoveBuildingReplacementOverride(0, 1);
            check(f.production.GetBuildBuilding(0) == 1, "duplicate override remains active");
            f.overrides.RemoveBuildingReplacementOverride(0, 1);
            check(f.production.GetBuildBuilding(0) == 0, "final override expiry");
        }
        f.no_draws();
    }
    Fixture a, b;
    a.add(0x20001);
    a.add(0x10000);
    b.load(words({1}) + a.save(true));
    check(b.roster.peak == 2 && b.transfer.identities.size() == 2 &&
          b.religions.alive_cities[0] == &b.roster.cities.at(0x10000).faith, "derive peak from loaded cities");
    a.no_draws();
    b.no_draws();
}

void malformed() {
    Fixture a, b;
    a.add(0x10001);
    const auto wire = a.save(true);
    for (auto [pos, value] : std::initializer_list<std::pair<std::size_t, Hash>>{
        {0, 0x10002}, {4, 15}, {8, 9}, {12, 9}, {16, 8}, {16, 2}, {24, 0x10002}, {36, 1},
        {wire.size() - 44, 1}, {wire.size() - 40, 6}, {wire.size() - 36, 5}, {wire.size() - 32, 4},
        {wire.size() - 24, 0}, {wire.size() - 24, 1}, {wire.size() - 24, 9}}) {
        auto bad = wire;
        bad.replace(pos, 4, words({value}));
        rejects([&] { b.load(bad, true); });
        const auto& signals = b.game.GetSignals();
        check(!b.roster.Size() && b.player.city_order.empty() && b.transfer.states[0].empty() &&
              signals.resource_traded.Empty() && signals.gave_influence_token.Empty() &&
              signals.great_person_activated.Empty(), "invalid container released staged listeners");
    }
    rejects<std::runtime_error>([&] { b.load(wire.substr(0, wire.size() - 2), true); });
    auto& slots = a.roster.cities.Slots();
    auto free = slots.FreeIndices();
    free.back() = 1;
    rejects([&] { slots.RestoreFreeIndices(free); });
    free.pop_back();
    rejects([&] { slots.RestoreFreeIndices(free); });
    check(a.save(true) == wire, "invalid free chains never replace the live links");
    b.rules.buildings = nullptr;
    rejects<std::logic_error>([&] { b.load(wire, true); });
    a.no_draws();
    b.no_draws();
}

void player_body() {
    Fixture a, b;
    a.add(0x10001).city.growth.food_q8 = 111;
    a.roster.cities.at(0x10001).buildings.entries[0].location = 503;
    Relics::Rules slots;
    slots.buildings.resize(3);
    Relics::Culture local{b.gameplay, slots};
    b.transfer.culture = &local;
    a.roster.peak = 5;
    using Part = init::PlayerPart;
    init::PlayerStream codec{a.config};
    GameCore::Player::Instance::Formations src(0), dst(0);
    init::PlayerRecords::Goodies goodies;
    GameCore::Player::Bonuses from{a.player}, to{b.player};
    init::PlayerRecords source{src, goodies, from, &a.codec}, target{dst, goodies, to, &b.codec};
    std::stringstream archive;
    std::vector<Part> parts;
    codec.WritePlayer(archive, a.player, source, [&](Part part, auto& out, const auto&) {
        parts.push_back(part);
        MessageStream::Write(out, part);
        return true;
    });
    check(parts[0] == Part::congress && parts[1] == Part::diplomacy &&
          std::ranges::find(parts, Part::cities) == parts.end(), "player writer binds the city component");
    codec.ReadPlayer(archive, b.player, target, [&](Part part, auto& in, auto&) {
        Part marker;
        MessageStream::Read(in, marker);
        if (part == Part::diplomacy) check(b.roster.peak == 5, "cities precede diplomacy");
        return part == marker && part != Part::cities;
    });
    check(archive.peek() == EOF && b.roster.cities.at(0x10001).city.growth.food_q8 == 111,
          "player body loads live city");
    b.overrides.AddBuildingReplacementOverride(0, 1);
    check(!b.production.GetNumBuildings(0) && b.production.GetNumBuildings(1) == 1 &&
          b.roster.cities.at(0x10001).buildings.HasBuilding(1), "live replacement after load");
    target.cities = &a.codec;
    rejects([&] { codec.WritePlayer(archive, b.player, target, {}); });
    a.no_draws();
    b.no_draws();
}

// The slice boundaries are from the archived player-zero streams. Infer
// definition order from the first Granary snapshot, as in the city body test.
void archived(const std::filesystem::path& root) {
    const auto capture = [&](std::string name, int offset, int size) {
        std::ifstream in(root / (name + "-player-0-0.bin"), std::ios::binary);
        std::string bytes(size, 0);
        if (!in.seekg(offset).read(bytes.data(), size)) throw std::runtime_error("cannot read " + name);
        Hash next;
        MessageStream::Read(in, next);
        check(next == 50, "expected next player component");
        return bytes;
    };
    const std::string granary = "linux-granary-growth/native-1/action/";
    std::istringstream sample(capture(granary + "before", 723, 18786));
    const auto catalog = [&](int offset, Hash count) {
        sample.seekg(offset - 723);
        Hash n;
        MessageStream::Read(sample, n);
        check(n == count, "archived definition count");
        std::vector<Hash> rows(n);
        for (auto& key : rows) {
            MessageStream::Read(sample, key);
            sample.ignore(4);
        }
        return rows;
    };
    const auto y = catalog(1080, 6), t = catalog(4416, 17), r = catalog(6837, 52);
    const auto b = catalog(3312, 109), u = catalog(2380, 116), d = catalog(4188, 28);
    const auto p = catalog(10539, 34), feat = catalog(7341, 31);
    // The recorded order locks the first ring plot at (19, 12). Replay
    // twice on the same roster so the second read must undo the first lock.
    {
        const std::string action = "native-small-citizen-assignment-1/action/";
        const auto before = capture(action + "before", 723, 18750);
        const auto after = capture(action + "after", 723, 18750);
        Fixture f(b.size());
        const CityStream city{{f.map, {b}, {u}, {d}, {p}, feat}, y, t, r, {}, {}, {}, {}, {}, levels};
        PlayerCitiesStream stream{city, f.overrides, continents, &f.tourism};
        std::ifstream rng(root / (action + "before-random.bin"), std::ios::binary);
        f.gameplay.Read(rng);
        std::ifstream expected(root / (action + "after-random.bin"), std::ios::binary);
        std::string random_bytes(18, 0);
        check(rng.peek() == EOF && expected.read(random_bytes.data(), 18) && expected.peek() == EOF,
              "citizen order RNG boundaries");
        const WorkerPlot plots[]{{{18, 11}}, {{19, 12}}, {.present = false}, {{19, 10}}};
        f.defs.yields = {{PlotYield::food}, {PlotYield::production}, {PlotYield::gold},
                         {PlotYield::science}, {PlotYield::culture}, {PlotYield::faith}};
        f.defs.terrains = PlotRows::terrains({{0x90000001}, {0x90000002}});
        f.defs.terrain_changes = {
            {0x90000001, {PlotYield::food, 2}}, {0x90000001, {PlotYield::production, 2}},
            {0x90000002, {PlotYield::food, 2}}, {0x90000002, {PlotYield::production, 2}},
            {0x90000002, {PlotYield::gold, 2}}};
        PlotYield::Player plot_player;
        f.plots.players.slots[0] = {0, &plot_player};
        for (auto& plot : f.plots.plots) plot.terrain = 0;
        for (int index : {1, 3}) {
            const auto* plot = f.map.GetPlot(plots[index].location);
            if (plot) f.plots.plots.at(plot->index).terrain = 1;
        }
        f.cities.workers = [&](GameCore::City::Instance&) {
            WorkerInputs inputs{.plots = plots};
            inputs.food_surplus_q8 = [] { return 0; };
            inputs.yield_rules = &f.plots;
            return inputs;
        };
        const GameCore::City::Citizens* first = nullptr;
        for (int pass = 0; pass < 2; ++pass) {
            std::istringstream input(before);
            stream.Read(input);
            auto& capital = f.roster.cities.at(0x10000);
            const auto& live = capital.GetCitizens();
            check(input.peek() == EOF && &live.GetCity() == &capital && (!pass || first == &live) &&
                  !live.GetPlotForcedWorkers(1) && live.GetPlotIndexWorkers(3) == 1 && live.assigned == 1,
                  "archived automatic worker on first load and reuse");
            first = &live;
            CityCommandContext context{f.transfer, capital};
            CityCommandManager commands{f.turns, nullptr, false, &context};
            CityCommand request;
            check(GameCore::City::Commands::ManageCitizen::MakeRequest(commands.handlers, {19, 12}, request) &&
                  commands.CanStart(request, true) && commands.Start(request) &&
                  live.GetPlotForcedWorkers(1) == 1 && !live.GetPlotIndexWorkers(3) && !live.assigned,
                  "recorded citizen order replaces the ordinary worker with a lock");
            std::ostringstream saved, random;
            stream.Write(saved);
            f.gameplay.Write(random);
            check(saved.str() == after && random.str() == random_bytes,
                  "recorded citizen order matches the full city component and gameplay RNG");
        }
        std::cout << "Matched archived citizen order and gameplay RNG on fresh and occupied slots\n";
    }
    int matched = 0;
    const auto compare = [&](std::string name, int start, int size, Hash count = 1, Hash serial = 1) {
        Fixture f(b.size());
        const CityStream city{{f.map, {b}, {u}, {d}, {p}, feat}, y, t, r, {}, {}, {}, {}, {}, levels};
        PlayerCitiesStream stream{city, f.overrides, continents, &f.tourism};
        auto bytes = capture(name, start, size);
        // These version 47 player records also have a fixed 98-byte prefix.
        std::ifstream player(root / (name + "-player-0-0.bin"), std::ios::binary);
        GameCore::Player::Instance::Formations groups(0);
        for (int pass = 0; pass < 2; ++pass) {
            player.seekg(98);
            init::PlayerStream::ReadFormations(player, groups);
            std::ostringstream saved;
            init::PlayerStream::WriteFormations(saved, groups);
            std::string original(std::size_t(player.tellg()) - 98, 0);
            player.seekg(98).read(original.data(), original.size());
            check(saved.str() == original, "archived formation bytes before and after reuse");
        }
        std::istringstream input(bytes);
        stream.Read(input);
        std::ostringstream output;
        stream.Write(output);
        if (input.peek() != EOF || output.str() != bytes) {
            const auto actual = output.str();
            const auto mismatch = std::ranges::mismatch(bytes, actual);
            throw std::runtime_error(name + " mismatch at " + std::to_string(start + (mismatch.in1 - bytes.begin())));
        }
        check(f.roster.Size() == count && f.roster.cities.Slots().Generation() == (serial << 16) && f.roster.GetPeakCities() == serial &&
              f.roster.home_continent == (count ? 0 : -1) && f.player.city_order.size() == count,
              "archived city roster");
        if (name.starts_with(granary)) {
            const auto& capital = f.roster.cities.at(0x10000);
            const bool first = name == granary + "before", middle = name == granary + "granary-round-1/after";
            check(capital.city.population == (first ? 1 : 2) &&
                  capital.city.growth.food_q8 == (first ? 3839 : middle ? 767 : 1535) &&
                  capital.queue.IsEmpty() == middle &&
                  (first ? capital.queue.buildings_q8[3] == 16639 : capital.buildings.entries[3].location == 502),
                  "Granary city from complete roster");
            auto snapshot = GameCore::City::Culture::Construct();
            snapshot = capital.GetCulture();
            check(&snapshot.GetCity() == &capital && snapshot.plots_acquired == 6 &&
                  !snapshot.plots_from_culture && snapshot.stored_q8 == (first ? 0 : middle ? 409 : 818) &&
                  snapshot.GetNextPlot() == (first ? -1 : 591), "copy of recorded Granary culture");
        }
        if (name.starts_with("linux-city-keep/") || name.starts_with("linux-city-raze/")) {
            const auto* captured = f.roster.GetAtIndex(1);
            if (count == 1) {
                check(!captured, "razed city released its culture");
            } else {
                check(captured && captured->GetID() == 0x20001, "captured city slot");
                const auto& culture = captured->GetCulture();
                check(&culture.GetCity() == captured && culture.plots_acquired == 6 &&
                      !culture.plots_from_culture && !culture.stored_q8 && culture.next_plot == -1 &&
                      culture.min_era == -1 && culture.great_work_yields.empty() &&
                      culture.tourism_modifiers.empty(), "recorded culture at the disposition boundary");
            }
        }
        std::istringstream replay(bytes);
        stream.Read(replay);
        std::ostringstream repeated;
        stream.Write(repeated);
        check(replay.peek() == EOF && repeated.str() == bytes, "archived city reload bytes");
        auto* next = f.roster.Add(0, f.grants.State(0).religion);
        check(next && next->GetID() == (((serial + 1) << 16) | count), "next ID after archived roster");
        f.no_draws();
        ++matched;
    };
    compare(granary + "before", 723, 18786);
    compare(granary + "granary-round-1/after", 667, 18750);
    compare(granary + "after", 667, 18786);
    const std::string founded =
        "linux-small-found-city/frozen-37ac623/source/artifacts/native-small-found-city-1/action/";
    compare(founded + "before", 723, 81, 0, 0);
    compare(founded + "after", 723, 18750);
    compare("linux-second-city/native-1/action/before", 779, 18750);
    compare("linux-second-city/native-1/action/after", 667, 37434, 2, 2);
    compare("linux-produced-settler-expansion/native-1/action/before", 723, 18790);
    compare("linux-produced-settler-expansion/native-1/action/after", 667, 37433, 2, 2);
    compare("linux-city-raze/native-city-raze-1/action/before", 779, 37358, 2, 2);
    compare("linux-city-raze/native-city-raze-1/action/after", 779, 18750, 1, 2);
    compare("linux-city-keep/native-city-keep-1/action/before", 779, 37358, 2, 2);
    compare("linux-city-keep/native-city-keep-1/action/after", 779, 37358, 2, 2);
    const std::string settler = "linux-settler-production/native-1/action/";
    compare(settler + "before", 723, 18790);
    compare(settler + "after", 723, 18750);
    for (const std::string order : {
        "linux-city-builder/frozen-26d65f2/source/artifacts/native-city-builder-1/action/city-builder-",
        "linux-city-scout/frozen-5963fb92/source/artifacts/native-city-scout-2/action/city-builder-",
        "linux-city-scout/frozen-5963fb92/source/artifacts/native-city-warrior-1/action/city-builder-"}) {
        compare(order + "selected", 723, 18790);
        compare(order + "completed", 779, 18750);
    }
    const std::string monument =
        "linux-city-production/frozen-0308dce/source/artifacts/native-city-production-1/action/city-monument-";
    compare(monument + "selected", 723, 18786);
    compare(monument + "progress", 723, 18786);
    compare(monument + "completed", 723, 18750);
    const std::string campus =
        "linux-small-city-campus/frozen-fc3f6b70/source/artifacts/native-small-city-campus-1/action/city-campus-";
    compare(campus + "selected", 723, 18790);
    compare(campus + "completed", 723, 18754);
    std::cout << "Matched " << matched << " archived player city and formation components on both reads\n";
}

} // namespace

int main(int argc, char** argv) {
    archive_city();
    city_build_lifetime();
    citizen_lifetime();
    citizen_assignment();
    citizen_reset();
    citizen_load();
    resource_parent();
    slots();
    pairs();
    container();
    release_city();
    loaded_subscriptions();
    reload_cities();
    external_production();
    versions();
    malformed();
    player_body();
    if (argc == 2) archived(argv[1]);
}
