#include "GameCore/Game/Instance/ComponentEntry.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Game/Religion.hpp"
#include "PlotRows.hpp"
#include "Simulation/Religion/City.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "Simulation/Religion/Types.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Factories/EffectFactory.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameComponentFixture.hpp"
#include "GameCore/City/ProjectProduction.hpp"
#include "GameCore/City/ProductionDiagnostics.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/City/Founding.hpp"
#include "MapComponentFixture.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "Simulation/Components/Context.hpp"
#include "ResearchFixture.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameEffects/Effects/Economic.hpp"

#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Trade.hpp"

#include <iostream>
#include <stdexcept>
#include <tuple>
#include <utility>

namespace {

using namespace Simulation;
using namespace Simulation::Monopolies;
namespace init = Simulation::Initialization;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture : init::Effects, Simulation::Religion::FaithEffects, Simulation::Religion::Effects, Simulation::Movement::Reporter {
    GameCore::Configuration::Game::Instance config;
    GameCore::Phase::Processor processor;
    GameCore::Random gameplay, map_rng;
    Simulation::Map::LiveCityMap map{16, 12, true, false};
    init::Initializer game{config, processor, gameplay, map_rng, *this, &map};
    GameCore::Game::Techs techs;
    GameCore::Game::Culture culture;
    Policies::Rules policies;
    World::Religion faith;
    init::StartingGrants grants{game, techs, culture, policies, faith, *this, *this};
    GameCore::Game::Religion religions{map, *this};
    GameCore::City::Placement cities{grants, religions};
    CityTransfer::World transfers{cities};
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    GameCore::Map::Improvement::Yields yields{map, defs};
    PlotYield::Player viewers[5]{};
    GameCore::Map::Improvement::Builder world{cities, yields};
    GameCore::Trade::Manager routes{map};
    GameCore::Game::Economic::Manager manager;
    bool active = true;
    Int checks = 0;
    Int allowance = 1;
    std::vector<Int> permissions;
    using Event = std::tuple<char, Int, Int, Int, Int>;
    std::vector<Event> events;

    Fixture() {
        game.allocation = {1, 0, 2, 3, 4};
        for (Int id : game.allocation) {
            config.slots[id].level = id < 3 ? init::major : Simulation::Religion::minor_level;
            config.slots[id].status = id == 0 ? 3 : 1;
            processor.players[id].valid = processor.players[id].alive = true;
            game.players[id].city_order = {0x10000};
            yields.players.slots[id] = {id, &viewers[id]};
            viewers[id].unlocked = std::vector<bool>(4);
        }
        game.InitializeLists();
        gameplay.Initialize(44);
        map_rng.Initialize(56);
        cities.plots.resize(map.GetPlotCount());
        constexpr Hash luxury = 0xa9f06a65;
        defs.resources = PlotRows::resources({{100, luxury, "A"}, {101, luxury, "B"},
                          {102, 0x5001, "C"}, {103, luxury, "D"}});
        world.definitions.resize(1);
        world.definitions[0].resources = {{0}, {1}, {2}, {3}};
        manager.world = &world;
        manager.cities = &transfers;
        manager.trade = &routes;
        manager.capability = [&](Hash hash) {
            check(hash == 0x10c40410, "mode hash");
            ++checks;
            return active;
        };
        manager.allowance = [&](Int player, Hash hash) {
            check(hash == 0x10c40410, "allowance hash");
            permissions.push_back(player);
            return allowance;
        };
        manager.gained = [&](Int player, Int type) { record('G', player, type); };
        manager.lost = [&](Int player, Int type) { record('L', player, type); };
        manager.Reset();
    }

    void record(char signal, Int player, Int type) {
        std::vector<GameCore::Game::Economic::ResourceMonopolySummary> snapshot;
        manager.GetResourceMonopolies(snapshot);
        events.emplace_back(signal, player, type, snapshot.at(type).player, snapshot.at(type).count);
    }

    PlotYield::Plot& deposit(Int index, Int player, Int resource, Hash city = 0x10000) {
        cities.plots.at(index).purchased = WorkerCityID{player, city};
        auto& plot = yields.plots.at(index);
        plot.owner = player;
        plot.resource = resource;
        plot.improvement = 0;
        world.tiles.at(index).resource_count = 5;
        return plot;
    }
    void Run(init::Step, Int, Int) override {}
    bool AIActive() const override { return false; }
    std::uint32_t ComponentCount() const override { return 0; }
    Int EngineLocalPlayer() const override { return 0; }
    Int HistoricalAgenda(Int) const override { return -1; }
    void SelectRandomAgendas(const init::RandomAgenda&, Int) override {}
    init::Script ResolveScriptPath() override { return init::Script::lua; }
    bool GenerateRandomMap() override { return true; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(init::Error, Hash) override { throw std::runtime_error("setup"); }
    void Send(Simulation::Movement::Event) override {}
    bool CanTrain(Hash, Int) override { return false; }
    bool CanConstruct(Hash, Int) override { return false; }
    Int PurchaseCost(Hash, Simulation::Religion::FaithItem, Int, Int) override { return 0; }
    void NotifyPurchase(Int, Simulation::Religion::FaithItem, Int) override {}
    void Notify(Int, Simulation::Religion::FaithNotice) override {}
    void PurchaseSignal(Int, Int, Int) override {}
    void BalanceSignal(Int, Int) override {}
    void Report(Int, Simulation::Religion::FaithReport) override {}
    void GiveFreeTokenToPlayer(Int, Int) override {}
    void CityChangedReligion(GameCore::City::Religion&, Int, Int) override {}
    void ReportReligion(const GameCore::City::Religion&, Int) override {}
    void PlayerSignal(Int, Int, Int) override {}
    void SetHasCityConvertedBy(Int, Int, const GameCore::City::Religion&) override {}
    void ReportFollowers(const GameCore::City::Religion&) override {}
    bool ReligiousAlliance(Int, Int) const override { return false; }
    Int TradePressure(const GameCore::City::Religion&, const GameCore::City::Religion&, Int, bool) const override {
        return 0;
    }
};

void TestComponent() {
    Fixture f;
    auto& signals = f.game.GetSignals();
    {
        Components::Context context;
        GameCore::XP2::Game::Instance game{context, [](auto, auto) -> Components::Factory {
            return [] { return std::make_unique<Components::Component>(); };
        }};
        game.resolve_game = Simulation::Test::GameFactory;
        game.RegisterComponents();
        check(game.economic_hash == GameCore::Utilities::MakeHash("GameEconomic") && game.economic_index == 31 &&
              !GameCore::Game::Economic::Manager::Get(game) && !GameCore::Game::Economic::Manager::Edit(game), "economic registration before creation");
        GameCore::Game::Economic::Manager::RegisterComponent(game, "GameEconomic", [&] {
            auto result = GameCore::Game::Economic::Manager::CreateComponent();
            result->world = &f.world;
            result->cities = &f.transfers;
            result->capability = f.manager.capability;
            result->allowance = f.manager.allowance;
            return result.release();
        });
        game.resolve_map = Simulation::Test::MapFactory;
        game.CreateComponents();
        auto* m = GameCore::Game::Economic::Manager::Edit(game);
        check(m && m == GameCore::Game::Economic::Manager::Get(game) && m->archive_id == 0x56ffff &&
              game.m_kComponentRegistry.size() == 34 && m->map_resources.empty(), "economic component identity");
        m->Initialize(&game);
        f.deposit(1, 1, 0);
        signals.tile_resource_visibility_changed.Emit(&f.game.players[1], 0);
        check(m->GetNumControlledResources(1, 0) == 1, "resource revealed to live component");
        m->industries = {{0, 0}};
        f.world.definitions[0].mode = Builder::Mode::industry;
        auto& city = f.cities.players[1].cities.try_emplace(
            0x10000, WorkerCityID{1, 0x10000}, f.grants.State(1).religion).first->second;
        city.identity.location = f.map.GetPlotXY(1);
        signals.city_transferred.Emit(&city, 0, 0xd3fb88ac);
        check(f.yields.plots[1].improvement == -1, "transfer prunes duplicate on old owner's land");
    }
    check(signals.city_transferred.Empty() && signals.tile_resource_visibility_changed.Empty() &&
          signals.improvement_constructed.Empty() && signals.tech_researched.Empty(),
          "destruction releases default subscriptions without explicit uninitialization");
    std::vector<int> released;
    {
        auto m = GameCore::Game::Economic::Manager::CreateComponent();
        m->capability = f.manager.capability;
        m->subscribe = [&](Signal event, GameCore::Game::Economic::Manager&) {
            return [&, event] { released.push_back(static_cast<int>(event)); };
        };
        m->SubscribeToSignals();
    }
    check(released == std::vector<int>{7, 6, 5, 4, 3, 2, 1, 0}, "reverse handle destruction");
}

void TestLifecycle() {
    Fixture f;
    auto& m = f.manager;
    std::vector<Signal> added, removed;
    const std::vector<Signal> order{Signal::constructed, Signal::pillaged, Signal::repaired,
        Signal::destroyed, Signal::destroyed_by_unit, Signal::technology_researched,
        Signal::city_transferred, Signal::tile_resource_visibility_changed};
    m.subscribe = [&](Signal event, GameCore::Game::Economic::Manager& owner) {
        check(&owner == &m && m.industries.size() == 2, "subscribe before reset");
        added.push_back(event);
        return [&, event] {
            check(m.map_resources.empty() && m.industries.empty() && m.corporations.empty(),
                  "clear before releasing signal");
            removed.push_back(event);
        };
    };
    m.industries = {{2, 3, true}, {1, 2}};
    std::vector<GameCore::Game::Economic::PlayerIndustry> copy{{4, 3}};
    m.GetPlayerIndustries(copy);
    check(copy.size() == 2 && copy.front().player == 2 && copy.front().deactivated &&
          copy.back().resource == 2 && !copy.back().deactivated, "replace industry snapshot in order");
    m.Initialize();
    check(added == order && m.industries.empty() && m.map_resources.size() == 4, "startup");
    m.corporations.push_back({1, 2});
    m.Uninitialize();
    check(removed == order, "ordered shutdown");
    f.active = false;
    m.SubscribeToSignals();
    m.UnsubscribeFromSignals();
    check(added == order && removed == order, "inactive subscriptions and repeated release");
}

void TestRestore() {
    Fixture f;
    auto& m = f.manager;
    f.active = false;
    check(!m.RestoreVisualState(1), "inactive restoration");
    f.active = true;
    check(m.RestoreVisualState(0) && !m.GetNumResourceType(0), "other sequence skips map");
    Wonders::World land{f.world};
    GameCore::Map::Instance instance{f.map, land};
    auto& harvest = instance.GetTerrainBuilder().world;
    f.game.map_instance = &instance;
    harvest.resource_count = {3, 0, 5, 2};
    check(m.InitializeVisualState(1) && m.map_resources == harvest.resource_count,
          "map cache includes non-luxury and zero counts");
    instance.ChangeResourceCount(0, 1);
    check(m.RestoreVisualState(2) && m.GetNumResourceType(0) == 3 &&
          m.RestoreVisualState(1) && m.GetNumResourceType(0) == 4, "first sequence refreshes totals");
}

void TestCorporations() {
    Fixture f;
    auto& m = f.manager;
    auto& signals = f.game.GetSignals();
    signals.build = &f.world;
    m.Initialize();
    const GameCore::Game::Economic::PlayerIndustry empty;
    const GameCore::Game::Economic::PlayerCorporation corp;
    check(empty.player == -1 && empty.resource == -1 && !empty.deactivated &&
          corp.player == -1 && corp.resource == -1 && !corp.deactivated &&
          !corp.location.IsValid() && corp.name.empty(), "business defaults");
    f.world.definitions[0].mode = Builder::Mode::corporation;
    const auto* old = f.map.GetPlot(1);
    const auto* site = f.map.GetPlot(3);
    f.deposit(1, 1, 0).improvement = -1;
    f.deposit(3, 0, 0).improvement = -1;
    using Event = std::tuple<Hash, PlotCoord, Int, Int, Int>;
    std::vector<Event> events;
    m.corporation_report = [&](Hash h, PlotCoord p, Int id, Int type, Int count) {
        events.emplace_back(h, p, id, type, count);
        check(m.HasCorporationOf(id, type) == (h == 0xe5612b81), "synchronous corporation event");
    };
    m.rename_report = [&](Hash h, PlotCoord p, Int id, Int type) {
        events.emplace_back(h, p, id, type, -1);
        check(m.GetCorporationName(id, type) == "Blue", "new name visible at report");
    };
    m.business_notice = [&](Hash h, Int id, Int type, PlotCoord p) {
        events.emplace_back(h, p, id, type, -2);
    };
    m.FoundCorporation(-1, old->location);
    m.FoundCorporation(0, PlotCoord::Default());
    m.FoundCorporation(0, f.map.GetPlotXY(2));
    check(events.empty() && m.corporations.empty(), "reject invalid founding");
    f.world.SetImprovementType(old, 0, 1, -1, false);
    m.SetCorporationName(1, 1, "wrong resource");
    m.SetCorporationName(0, 0, "wrong owner");
    check(m.GetCorporationName(1, 0).empty() && events.size() == 1, "unmatched rename");
    m.SetCorporationName(1, 0, "Blue");
    m.corporations.front().deactivated = true;
    std::vector<GameCore::Game::Economic::PlayerCorporation> copy(2);
    m.GetPlayerCorporations(copy);
    const GameCore::Game::Economic::PlayerCorporation saved(copy.at(0));
    copy.front().name.assign(96, 'C');
    GameCore::Game::Economic::PlayerCorporation assigned;
    check(&(assigned = copy.front()) == &assigned && assigned.name.data() != copy.front().name.data(),
          "corporation assignment owns a distinct name");
    GameCore::Game::Economic::PlayerCorporation moved(std::move(assigned));
    check(&(assigned = std::move(moved)) == &assigned && assigned.name == copy.front().name &&
          assigned.player == 1 && assigned.resource == 0 && assigned.deactivated &&
          assigned.location == old->location && moved.location == old->location,
          "corporation moves retain the founding plot and owner");
    copy.front().name.clear();
    check(copy.size() == 1 && saved.name == "Blue" && saved.deactivated &&
          saved.player == 1 && saved.resource == 0 && saved.location == old->location &&
          m.GetCorporationName(1, 0) == "Blue", "independent name and location snapshot");
    f.world.SetImprovementType(site, 0, 0, -1, false);
    check(events == std::vector<Event>{{0xe5612b81, old->location, 1, 0, 1},
                                       {0xd924d25e, old->location, 1, 0, -1},
                                       {0x92fe2b1f, old->location, 1, 0, 0},
                                       {0x4e8a93d6, old->location, 1, 0, -2},
                                       {0xe5612b81, site->location, 0, 0, 1}},
          "takeover removes previous site before notification and new report");
    check(f.yields.plots[1].improvement == -1 && m.corporations.size() == 1 &&
          m.corporations.front().location == site->location && !m.corporations.front().deactivated &&
          m.GetCorporationName(0, 0).empty(), "new corporation has fresh state");
    m.corporation_report = {};
    m.FoundCorporation(1, old->location);
    m.FoundCorporation(0, site->location);
    check(m.corporations.size() == 2 && events.size() == 6, "skip previous site with no improvement");
    m.Uninitialize();
}

void TestOpportunities() {
    Fixture f;
    auto& m = f.manager;
    auto& signals = f.game.GetSignals();
    m.Initialize();
    f.game.players[0].id = 0;
    f.techs.definitions = {{20}, {30}};
    f.techs.definitions[0].hash = GameCore::Utilities::MakeHash("TECH_CURRENCY");
    f.techs.definitions[1].hash = GameCore::Utilities::MakeHash("TECH_ECONOMICS");
    Simulation::Test::SetResearchNodes(f.techs, {{0}, {1}});
    f.grants.State(0).techs.acquired = {true, true};
    const auto& currency = f.techs.definitions[0];
    auto& economics = f.techs.definitions[1];
    check(GameCore::Game::Economic::Manager::IndustryTechMatches(currency, currency.hash) &&
          !GameCore::Game::Economic::Manager::IndustryTechMatches(economics, currency.hash) &&
          GameCore::Game::Economic::Manager::CorporationTechMatches(economics, economics.hash) &&
          !GameCore::Game::Economic::Manager::CorporationTechMatches(currency, economics.hash), "business technology keys");
    economics.present = false;
    m.BindBusinessRules(1, 2);
    check(f.world.economy->currency == 0 && f.world.economy->economics == -1, "absent economics");
    economics.present = true;
    m.BindBusinessRules(1, 2);
    check(f.world.economy->economics == 1, "bound economics");
    m.map_resources = {3, 2, 1, 2};
    for (Int i : {0, 1, 2, 3}) f.deposit(i, 0, i);
    f.deposit(4, 0, 0);
    f.deposit(5, 1, 0);
    const auto* rival = f.map.GetPlot(5);
    using Notice = std::tuple<Hash, Int, Int, PlotCoord>;
    std::vector<Notice> notices;
    m.business_notice = [&](Hash h, Int id, Int type, PlotCoord p) {
        notices.emplace_back(h, id, type, p);
    };
    m.OnImprovementConstructed(rival, {-1, 0, -1, false});
    check(notices.empty() && m.GetNumControlledResources(0, 0) == 2, "recalculate before invalid type");
    m.OnImprovementConstructed(rival, {0, 0, -1, false});
    f.world.definitions[0].mode = Builder::Mode::industry;
    signals.improvement_constructed.Emit(f.map.GetPlot(0), {0, 0, -1, false});
    check(m.HasIndustryOf(0, 0), "constructed industry uses parameter owner");
    f.world.definitions[0].mode = Builder::Mode::ordinary;
    signals.improvement_constructed.Emit(rival, {0, 0, -1, false});
    m.corporations = {{1, 0}};
    signals.improvement_constructed.Emit(rival, {0, 0, -1, false});
    const auto none = PlotCoord::Default();
    check(notices == std::vector<Notice>{{0xa31cad92, 1, 0, rival->location},
                                         {0x9f2162f6, 1, 0, rival->location},
                                         {0x013eb5b8, 0, 0, none}}, "plot owner vs takeover recipient");
    notices.clear();
    m.OnTechResearched(nullptr, 0);
    m.OnTechResearched(&f.game.players[0], -1);
    signals.tech_researched.Emit(0, 1);
    check(notices.empty(), "Economics alone does not trigger either pass");
    signals.tech_researched.Emit(0, 0);
    check(notices == std::vector<Notice>{{0xa31cad92, 0, 1, none}, {0xa31cad92, 0, 3, none},
                                         {0x9f2162f6, 0, 0, none}}, "Currency passes in luxury collection order");
    m.Uninitialize();
    check(signals.improvement_constructed.Empty() && signals.tech_researched.Empty(), "listeners released");
}

void TestIndustryChanges() {
    Fixture f;
    auto& m = f.manager;
    auto& signals = f.game.GetSignals();
    m.Initialize();
    f.world.definitions[0].mode = Builder::Mode::industry;
    auto& tile = f.deposit(1, 2, 0);
    auto& adjacent = f.deposit(2, 2, 0);
    auto& own = f.deposit(3, 1, 0);
    const auto* plot = f.map.GetPlot(1);
    m.OnPlotAnnexed(1, plot);
    check(tile.improvement == 0, "first industry retained");
    m.industries = {{1, 0}};
    m.OnPlotAnnexed(-1, plot);
    m.OnPlotAnnexed(1, nullptr);
    m.OnPlotAnnexed(2, plot);
    check(tile.improvement == 0, "annexation guards");
    m.OnPlotAnnexed(1, plot);
    check(tile.improvement == -1, "annexation removes duplicate through builder");
    auto& city = f.cities.players[1].cities.try_emplace(
        0x10000, WorkerCityID{1, 0x10000}, f.grants.State(1).religion).first->second;
    city.identity.location = f.map.GetPlotXY(2);
    own.pillaged = true;
    check(m.CityHasImprovementType(&city, 0) && !m.CityHasImprovementType(&city, -1) &&
          !m.CityHasImprovementType(&city, 1) && !m.CityHasImprovementType(nullptr, 0),
          "hexspace ignores missing plots and the absent improvement sentinel");
    own.improvement = 1;
    check(m.CityHasImprovementType(&city, 1), "a pillaged improvement on another owner's tile counts");
    own.improvement = 0;
    own.pillaged = false;
    m.OnCityTransferred(nullptr, 1);
    m.OnCityTransferred(&city, -1);
    check(adjacent.improvement == 0, "city transfer guards");
    m.OnCityTransferred(&city, 1);
    check(adjacent.improvement == -1 && own.improvement == 0, "city scan skips current owner");
    GameCore::Unit::Instance unit{1, 0, 0};
    unit.operations.location = plot->location;
    m.OnImprovementDestroyedByUnit(0, nullptr);
    check(m.industries.size() == 1, "absent destroyer");
    m.OnImprovementDestroyedByUnit(0, &unit);
    check(m.industries.empty(), "industry removal uses unit owner and resource at its location");
    f.world.definitions[0].mode = Builder::Mode::corporation;
    m.corporations = {{1, 0}};
    signals.improvement_destroyed_by_unit.Emit(0, &unit);
    check(m.corporations.empty(), "live destruction signal");
    m.Uninitialize();
    check(signals.improvement_destroyed_by_unit.Empty() && signals.improvement_destroyed.Empty() &&
          signals.improvement_pillaged.Empty() && signals.improvement_repaired.Empty(), "listeners released");
}

void TestProducts() {
    Fixture f;
    Components::Context context;
    GameCore::XP2::Game::Instance game{context, [](auto, auto) -> Components::Factory {
        return [] { return std::make_unique<Components::Component>(); };
    }};
    game.resolve_game = Simulation::Test::GameFactory;
    game.RegisterComponents();
    GameCore::Game::Economic::Manager::RegisterComponent(game, "GameEconomic", [&] {
        auto result = GameCore::Game::Economic::Manager::CreateComponent();
        result->world = &f.world;
        result->cities = &f.transfers;
        result->capability = f.manager.capability;
        result->allowance = f.manager.allowance;
        return result.release();
    });
    game.resolve_map = Simulation::Test::MapFactory;
    game.CreateComponents();
    auto& m = *GameCore::Game::Economic::Manager::Edit(game);
    auto& transfers = f.transfers;
    Relics::Rules rules;
    rules.definitions = {{4}, {7}, {7}, {7}, {7}, {7}};
    rules.valid = {{9, 7}};
    Relics::Culture culture{f.gameplay, rules};
    culture.objects.emplace().product = 7;
    culture.slots.emplace().product = 9;
    transfers.culture = &culture;
    const GameCore::Game::GreatWork empty;
    check(empty.type == -1 && empty.turn == -1 && empty.player == -1 && empty.name.empty(),
          "default work sentinels");
    culture.current_turn = 8;
    check(culture.FindOrAddGreatWork(1) == 0 && culture.works[0].turn == 8, "new work");
    culture.current_turn = 12;
    check(culture.FindOrAddGreatWork(1) == 0 && culture.works.size() == 1 &&
          culture.works[0].turn == 8, "existing work keeps turn");
    m.product_resources = {{0, 100}, {1, 100}, {2, 101}, {3, 100}, {4, 100}};
    m.corporation_improvement = 2;
    auto create = [&](Hash id) -> GameCore::City::Instance& {
        return f.cities.players[0].cities.try_emplace(id, WorkerCityID{0, id},
                                                     f.grants.State(0).religion).first->second;
    };
    auto& first = create(0x10000);
    auto& other = create(0x10001);
    f.game.players[0].city_order.push_back(0x10001);
    auto& local = transfers.GreatWorks(first);
    auto& next = transfers.GreatWorks(other);
    local.works = {{1, {{5}, {9}}}};
    next.works = {{2, {{9}}}};
    check(!m.HasAvailableBuildingForProduct(-1) && m.HasAvailableBuildingForProduct(0) &&
          m.CanCreateNewProduct(0, 0) && m.CanCreateNewProduct(-1, 1) && !m.CanCreateNewProduct(1, 2),
          "global product pool and player building availability");
    auto& tile = f.deposit(3, 0, 0);
    tile.improvement = m.corporation_improvement;
    check(!m.CityHasResourceCorporation(nullptr, 0, false, nullptr) &&
          !m.CityHasResourceCorporation(&first, -1, false, nullptr) &&
          !m.CityHasResourceCorporation(&other, 0, false, nullptr) &&
          m.CityHasResourceCorporation(&first, 0, true, nullptr), "resource on purchased city plot");
    ProjectDefinition def;
    def.product_resource = 0;
    ProjectStats stats{};
    ProjectProduction project{{&def, 1}, stats};
    m.BindProducts(first, project);
    first.queue.effects.projects = &project;
    ProductionDiagnostics diagnostics;
    tile.pillaged = true;
    check(first.queue.CanAdvance(0, false, true) && !first.queue.CanAdvance(0, false, false, &diagnostics) &&
          std::get<ProductionDiagnostics::Messages>(diagnostics.values.at(ProductionDiagnostics::failure))
              .back().key == "LOC_PROJECT_FAILED_PRODUCT_CORPORATION_PILLAGED", "final check only");
    tile.pillaged = false;
    check(first.queue.CanAdvance(0), "live corporation project");
    std::vector<Int> trace;
    m.work_added = [&](const auto& city, Int type) {
        check(culture.HasGreatWorkBeenCreated(type), "registered before signaling");
        trace.push_back(city.GetID());
    };
    m.report = [&](Hash event, Int player, const auto&, Int building, Int work) {
        check(event == 0x1a71e9f0 && player == 0 && building == work, "report payload");
        trace.push_back(-1);
    };
    m.notify = [&](Hash notice, const auto&, Int, Int) {
        check(notice == 0x3fa86954, "notification type");
        trace.push_back(-2);
    };
    const auto before = f.gameplay.calls;
    GameCore::Random expected;
    expected = f.gameplay;
    const Int chosen = 3 + expected.Get(2);
    check(!m.GrantRandomProduct(0, nullptr, 0) && !m.GrantRandomProduct(0, &first, 2) &&
          f.gameplay.calls == before, "empty and absent origin preserve RNG");
    check(m.GrantRandomProduct(0, &first, 0) && culture.works.at(1).type == chosen &&
          culture.works.at(1).player == 0 && culture.works.at(1).turn == 12 &&
          local.GetGreatWorkInSlot(1, 0) == 1 && local.GetGreatWorkInSlot(1, 1) == -1 &&
          f.gameplay.calls == before + 1, "compatible building then first vacant slot");
    local.works[0].slots[1].work = 0;
    check(m.GrantRandomProduct(0, &first, 0) && next.GetGreatWorkInSlot(2, 0) == 2 &&
          culture.works.at(2).player == -1 && culture.works.at(2).type != chosen &&
          trace == std::vector<Int>{0x10000, -1, -2, 0x10001, -1, -2} &&
          !m.HasAvailableBuildingForProduct(0) && !m.CanCreateNewProduct(0, 0),
          "alternate city retains default work owner");
    check(!m.GrantRandomProduct(0, &first, 1) && culture.works.size() == 4 &&
          culture.works.back().type == 2 && !m.CanCreateNewProduct(0, 1) &&
          f.gameplay.calls == before + 3 && trace.size() == 6, "no slot leaves unplaced product registered");

    auto defn = std::make_shared<GameEffects::SimpleModifierDefinition>();
    auto catalog = std::make_unique<Test::DefinitionContext>(f.game);
    catalog->context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    auto& resources = const_cast<GameCore::Definition::ResourceCollection&>(GameCore::Definitions::GetResourceDefinitions());
    for (unsigned i : {0u, 1u}) {
        auto row = std::make_unique<GameCore::Definition::Resource>();
        row->SetResourceType("RESOURCE_A");
        row->collection_index = i;
        resources.push_back(std::move(row));
    }
    defn->arguments = {{"ResourceType", "resource_a"}};
    Modifiers::Events::Objects objects{f.cities, f.yields, {}};
    auto subject = objects.MakeObject(&first);
    GameEffects::Instance effects{objects.pool};
    GameEffects::EffectParameters params{effects, std::make_shared<Modifiers::DefinitionRef>(defn), subject};
    using Product = GameEffects::Effects::CityGrantRandomResourceProduct;
    GameEffects::Factories::EffectFactory<Product> factory;
    auto* previous = GameCore::Context::Globals::ms_pkCurrentGame;
    GameCore::Context::Globals::ms_pkCurrentGame = &game;
    auto effect = factory.Create(params);
    check(effect && !effect->Apply(subject, 0) && f.gameplay.calls == before + 3, "resource names are case sensitive");
    defn->arguments[0].value = "RESOURCE_A";
    check(effect->Initialize(params) && !std::static_pointer_cast<Product>(effect)->Apply(nullptr) &&
          f.gameplay.calls == before + 3, "first matching resource and null city");
    defn->arguments.clear();
    m.product_resources[5] = 100;
    local.works.push_back({4, {{9}}});
    check(!effect->Apply(subject, 0) && local.GetGreatWorkInSlot(4, 0) == 4 &&
          culture.works.back().type == 5 && !effect->SupportsRemove() && !effect->Remove(subject, 0) &&
          f.gameplay.calls == before + 4, "one-shot product grant returns false even when placed");
    GameCore::Context::Globals::ms_pkCurrentGame = previous;
}

void TestGate() {
    Fixture f;
    auto& m = f.manager;
    check(m.IsActive() && m.IsAllowedToUse(0) && m.IsAllowedToUse(1) && m.IsAllowedToUse(64) &&
          f.permissions == std::vector<Int>{0}, "multiplayer only queries human allowances");
    f.allowance = 2;
    check(m.IsAllowedToUse(0), "second multiplayer allowance");
    f.allowance = 3;
    check(!m.IsAllowedToUse(0), "multiplayer denial");
    f.config.game_mode = 0xe9685ee7;
    f.permissions.clear();
    check(m.IsAllowedToUse(0) && f.permissions.empty(), "no local player");
    f.processor.local_player = 2;
    f.allowance = 2;
    check(!m.IsAllowedToUse(1) && f.permissions == std::vector<Int>{2}, "single player uses local ID");
    f.allowance = 1;
    check(m.IsAllowedToUse(0), "single player allowance");
    f.active = false;
    f.permissions.clear();
    check(!m.IsActive() && !m.IsAllowedToUse(1) && f.permissions.empty(), "inactive gate");
    GameCore::Game::Economic::Manager inactive;
    inactive.RecalculateValues();
    check(!inactive.IsActive(), "absent mode can run without initialized managers");
}

void TestControl() {
    Fixture f;
    auto& m = f.manager;
    f.game.players[0].city_order.push_back(0x20001);
    f.deposit(0, 0, 0);
    f.deposit(1, 0, 0).pillaged = true;
    f.deposit(2, 0, 0, 0x20001).improvement = -1;
    PlotYield::DistrictState district{2, true, false};
    f.yields.plots[2].district = &district;
    f.deposit(3, 0, 0, 0x30001);
    f.deposit(4, 0, 2);
    f.deposit(5, 0, 0).owner = 1;
    f.deposit(6, 0, -1);
    f.deposit(7, 0, 0);
    f.world.tiles[7].resource_count = 0;
    f.deposit(8, 3, 0).improvement = -1;
    f.deposit(9, 3, 1);
    f.deposit(10, 3, 2).pillaged = true;
    f.deposit(11, 4, 0);
    f.deposit(12, 1, 0);
    f.viewers[3].suzerain = 0;
    check(IsResourceExtractableAt(f.world, 0, f.map.GetPlot(0)) &&
          !IsResourceExtractableAt(f.world, 0, f.map.GetPlot(1)) &&
          !IsResourceExtractableAt(f.world, 0, nullptr), "extraction follows live tile and owner");
    m.CalculatePlayerControlledResources();
    check(m.GetNumControlledResources(0, 0) == 3 && m.GetNumControlledResources(0, 1) == 0 &&
          m.GetNumControlledResources(0, 2) == 2 && m.GetNumControlledResources(1, 0) == 1 &&
          m.GetNumControlledResources(3, 0) == 0, "one per deposit, plus visible minor copies");
    f.allowance = 0;
    f.yields.plots[0].pillaged = true;
    f.yields.plots[12].pillaged = true;
    district.pillaged = true;
    m.CalculatePlayerControlledResources();
    check(m.GetNumControlledResources(0, 0) == 3 && m.GetNumControlledResources(1, 0) == 0,
          "denied row stays untouched, other rows cleared");
    f.allowance = 1;
    f.viewers[3].suzerain = 1;
    m.CalculatePlayerControlledResources();
    check(m.GetNumControlledResources(0, 0) == 0 && m.GetNumControlledResources(0, 2) == 1 &&
          m.GetNumControlledResources(1, 0) == 0, "minor deposits alone cannot establish control");
    f.defs.conditions.push_back(PlotYield::Condition{102, true});
    m.CalculatePlayerControlledResources();
    check(m.GetNumControlledResources(0, 2) == 0, "hidden resource");
    f.viewers[0].unlocked[2] = true;
    m.CalculatePlayerControlledResources();
    check(m.GetNumControlledResources(0, 2) == 1, "visibility change");
}

void TestThresholds() {
    Fixture f;
    auto& m = f.manager;
    f.deposit(0, 1, 0);
    f.deposit(1, 1, 2);
    m.CalculatePlayerControlledResources();
    check(!m.HasResourceMonopoly(1) && !m.HasResourceMonopolyOf(1, 0), "zero total");
    m.map_resources[0] = 3;
    check(m.HasResourceMonopoly(1) && !m.HasResourceMonopolyOf(1, 0), "floor vs ceiling");
    m.map_resources = {0, 0, 1, 0};
    check(m.HasResourceMonopoly(1) && !m.HasResourceMonopolyOf(1, 2), "broad query includes other classes");
    m.map_resources[0] = 1;
    m.parameters.required = 200;
    check(m.HasResourceMonopolyOf(1, 0) && !m.HasResourceMonopolyOf(0, 0), "one copy special case");
    m.parameters.required = 60;
    m.map_resources[0] = 256;
    for (Int i = 2; i < 154; ++i) f.deposit(i, 1, 0);
    m.CalculatePlayerControlledResources();
    check(m.HasResourceMonopolyOf(1, 0), "60 percent converts to 153/256 before multiplication");
    f.yields.plots[2].pillaged = true;
    m.CalculatePlayerControlledResources();
    check(!m.HasResourceMonopolyOf(1, 0), "one below Q8 threshold");
    check(!m.HasResourceMonopoly(-1) && !m.HasResourceMonopoly(64) && !m.HasResourceMonopolyOf(-1, 0) &&
          !m.HasResourceMonopolyOf(64, 0) && !m.HasResourceMonopolyOf(0, -1) &&
          !m.HasResourceMonopolyOf(0, 4), "invalid indices");
}

void TestTurn() {
    Fixture f;
    auto& m = f.manager;
    m.map_resources = {3, 1, 0, 0};
    f.deposit(0, 0, 0);
    f.deposit(1, 0, 0);
    f.deposit(2, 1, 1);
    m.RecalculateValues();
    using Events = std::vector<Fixture::Event>;
    check(f.events == Events{{'G', 0, 0, 0, 2}, {'G', 1, 1, 1, 1}} &&
          m.GetResourceMonopolyPlayer(0) == 0 && m.IsResourceMonopoly(1), "resource order and gain");
    check(m.GetResourceMonopolyPlayer(-1) == -1 && m.GetResourceMonopolyPlayer(4) == -1 &&
          !m.IsResourceMonopoly(-1) && !m.IsResourceMonopoly(4), "summary bounds");
    f.events.clear();
    f.deposit(3, 0, 0);
    m.CalculatePlayerControlledResources();
    m.CalculateResourceMonopolies();
    std::vector<GameCore::Game::Economic::ResourceMonopolySummary> snapshot(1);
    m.GetResourceMonopolies(snapshot);
    check(snapshot.size() == 5 && snapshot[0].player == -1 && snapshot[1].count == 3 && f.events.empty(),
          "same owner updates amount without signal, snapshot appends");
    f.deposit(0, 1, 0);
    f.deposit(1, 1, 0);
    f.yields.plots[2].pillaged = true;
    f.active = false;
    const auto checks = f.checks;
    m.RecalculateValues();
    check(f.checks == checks + 1 && f.events.empty() && m.GetNumControlledResources(0, 0) == 3 &&
          m.GetResourceMonopolyPlayer(1) == 1, "inactive skips both updates");
    f.active = true;
    m.OnResourceVisibilityChanged(nullptr, 0);
    m.OnResourceVisibilityChanged(&f.game.players[1], -1);
    check(f.checks == checks + 1, "visibility change preconditions");
    m.OnResourceVisibilityChanged(&f.game.players[1], 0);
    check(f.events == Events{{'L', 0, 0, 0, 3}, {'G', 1, 0, 1, 2}, {'G', 1, 1, -1, 0}},
          "transfer signals bracket write, outright loss uses gain slot after clear");
    f.events.clear();
    f.game.lists.majors = {0, 2};
    m.RecalculateValues();
    check(m.GetResourceMonopolyPlayer(0) == 1 && f.events.empty(), "absent owners are not swept");
    f.game.lists.majors = {1, 0, 2};
    m.parameters.required = 25;
    m.RecalculateValues();
    check(m.GetResourceMonopolyPlayer(0) == 0 && f.events == Events{{'L', 1, 0, 1, 2}, {'G', 0, 0, 0, 1}},
          "last qualifying player wins in roster order");
    check(f.gameplay.seed == 44 && f.gameplay.calls == 0 && f.map_rng.seed == 56 && f.map_rng.calls == 0,
          "no random draws");
}

void TestBusinesses() {
    Fixture f;
    auto& m = f.manager;
    m.industries = {{0, 2}, {0, 3, true}, {1, 2}};
    m.corporations = {{0, 2}, {1, 2}, {1, 3, true}};
    check(m.HasIndustry(0) && !m.HasIndustry(2) && !m.HasIndustry(-1) && m.HasIndustryOf(0, 3) &&
          !m.HasIndustryOf(1, 3) && !m.HasIndustryOf(-1, 3), "industry by owner and type");
    check(m.HasCorporation(1) && !m.HasCorporation(2) && !m.HasCorporation(-1) &&
          m.HasCorporationOf(1, 3) && !m.HasCorporationOf(0, 3) && !m.HasCorporationOf(-1, 3),
          "corporation by owner and type");
    check(m.GetCorporationPlayer(2) == 1 && m.GetCorporationPlayer(1) == -1, "last corporation match");
    check(m.GetNumIndustries(0, true) == 2 && m.GetNumIndustries(0, false) == 2 &&
          m.GetNumCorporations(1, true) == 2 && m.GetNumCorporations(1, false) == 2, "ignored filters");
}

void TestImprovements() {
    Fixture f;
    auto& m = f.manager;
    auto& data = f.deposit(0, 1, 0);
    data.improvement = -1;
    const auto* plot = f.map.GetPlot(0);
    const auto location = plot->location;
    m.map_resources[0] = 1;
    f.world.definitions[0].mode = Builder::Mode::industry;
    f.world.calculate_monopolies = [&] { m.RecalculateValues(); };
    f.world.destroyed = [&](const GameCore::Map::IInstance::Plot& p, Int owner, Int type, bool pillaged) {
        m.OnImprovementDestroyed(&p, owner, type, pillaged);
    };
    f.world.SetImprovementType(plot, 0, 1, -1, false);
    check(m.IsResourceMonopoly(0), "builder completion refreshes monopoly");
    m.EstablishIndustry(-1, location);
    m.EstablishIndustry(1, init::invalid);
    m.EstablishIndustry(1, f.map.GetPlotXY(5));
    check(m.industries.empty(), "invalid owner, location, or resource");
    m.EstablishIndustry(1, location);
    m.EstablishIndustry(1, location);
    m.corporations = {{1, 0}, {1, 0, true}, {0, 0}};
    m.DeactivateIndustry(1, location);
    m.DeactivateCorporation(1, location);
    check(m.industries.size() == 2 && !m.industries[0].deactivated && !m.corporations[0].deactivated,
          "no persistent deactivation");
    m.industries[0].deactivated = m.corporations[0].deactivated = true;
    m.ReactivateIndustry(1, location);
    m.ReactivateCorporation(1, location);
    check(m.industries[0].deactivated && m.corporations[0].deactivated, "no persistent reactivation");
    data.pillaged = true;
    m.OnImprovementPillaged(plot, 0);
    check(!m.IsResourceMonopoly(0) && m.HasIndustryOf(1, 0), "pillaged extraction");
    data.pillaged = false;
    m.OnImprovementRepaired(plot, 0);
    check(m.IsResourceMonopoly(0) && m.HasIndustryOf(1, 0), "repaired extraction");
    m.RemoveIndustry(1, location);
    check(m.industries.size() == 1 && !m.industries[0].deactivated, "only first matching industry removed");
    f.world.SetImprovementType(plot, -1, -1, -1, false);
    check(!m.IsResourceMonopoly(0) && !m.HasIndustry(1), "removal after builder cleared tile");
    f.world.definitions[0].mode = Builder::Mode::corporation;
    data.improvement = 0;
    m.OnImprovementRepaired(plot, 0);
    data.pillaged = true;
    m.OnImprovementPillaged(plot, 0);
    m.RemoveCorporation(1, location);
    check(m.corporations.size() == 2 && m.HasCorporation(1), "only first matching corporation removed");
    m.OnImprovementDestroyed(plot, 0, 0, true);
    check(!m.HasCorporation(1) && m.HasCorporation(0), "destroy uses plot owner");
    data.pillaged = false;
    m.OnImprovementPillaged(nullptr, -1);
    check(m.IsResourceMonopoly(0), "refresh precedes validation");
}

void TestBonuses() {
    Fixture f;
    auto& m = f.manager;
    m.map_resources = {5, 4, 0, 1};
    for (Int i = 0; i < 3; ++i) {
        f.deposit(i, 1, 0);
        f.deposit(i + 3, 1, 1);
    }
    f.deposit(6, 1, 3);
    f.deposit(7, 0, 1);
    m.RecalculateValues();
    check(m.GetGoldFromMonopolies(1) == 40 && m.GetGoldFromMonopolies(-1) == 0, "base, medium, maximum");
    check(m.GetTourismFromMonopolies(1) == 11 && m.GetTourismFromMonopolies(0) == 0 &&
          m.GetTourismFromMonopolies(-1) == 0, "foreign majors with zero control");
    m.industries = {{1, 0}};
    m.corporations = {{1, 0}, {1, 1, true}};
    check(m.GetTourismFromMonopolies(1) == 41, "independent industry and corporation bonuses");
    const WorkerCityID from{1, 1}, second{1, 2}, to{2, 3}, foreign{0, 4};
    f.routes.cities = {{from}, {second}, {to}, {foreign}};
    auto connect = [&](WorkerCityID start, WorkerCityID end) {
        f.routes.graph.AddPath(start, end, {0, 1});
        f.routes.graph.AddRoute(start, end, {});
    };
    connect(from, to);
    connect(second, to);
    connect(foreign, from);
    check(HasRouteTo(f.routes, 1, 2) && !HasRouteTo(f.routes, 2, 1), "route direction");
    check(m.GetGoldFromMonopolies(1) == 45 && m.GetGoldFromMonopolies(0) == 0,
          "once per outgoing partner, requires positive monopoly gold");
    m.map_resources[3] = 0;
    check(m.GetGoldFromMonopolies(1) == 20, "nonpositive map count skipped");
}

void TestReset() {
    Fixture f;
    auto& m = f.manager;
    GameCore::Game::Economic::ResourceMonopolySummary empty;
    check(empty.player == -1 && empty.count == 0, "default summary");
    m.map_resources = {1, 0, 0, 0};
    f.deposit(0, 1, 0);
    m.RecalculateValues();
    m.industries = {{1, 0}};
    m.corporations = {{1, 0}};
    std::vector<Int> totals{9};
    m.GetMapResources(totals);
    check(totals == std::vector<Int>{9, 1, 0, 0, 0} && m.GetNumResourceType(0) == 1, "map appends");
    std::vector<std::vector<Int>> counts{{9}};
    m.GetPlayerControlledResources(counts);
    check(counts.size() == 64 && counts[0].size() == 4 && counts[1][0] == 1, "control replaces output");
    m.Reset();
    check(m.GetNumResourceType(0) == 0 && !m.IsResourceMonopoly(0) && counts[1][0] == 1 &&
          m.GetNumControlledResources(1, 0) == 0 && m.industries.empty() && m.corporations.empty(),
          "reset clears every cache, copies independent");
}

} // namespace

int main() {
    try {
        TestComponent();
        TestLifecycle();
        TestRestore();
        TestCorporations();
        TestOpportunities();
        TestIndustryChanges();
        TestProducts();
        TestGate();
        TestControl();
        TestThresholds();
        TestTurn();
        TestBusinesses();
        TestImprovements();
        TestBonuses();
        TestReset();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// XP2 test 0x26471e0 Manager::HandleLogging

// XP2 test 0x264d140 PlayerCorporation::toString

// XP2 test 0x264d0c0 PlayerIndustry::toString

// XP2 test 0x264d060 ResourceMonopolySummary::toString
