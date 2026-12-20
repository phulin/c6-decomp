#include "GameCore/City/Transfer.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/AI/TradeKnowledge.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "Simulation/Diplomacy/ProposalEffects.hpp"
#include "Simulation/Diplomacy/WarContext.hpp"
#include "GameCore/Trade/MovementPathFinder.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/AI/GlobalAi.hpp"

// XP2 test 0x2000360 TradeKnowledge::toString

#include "ConstructionFixture.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Trade/TradeAiRecruiter.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Trade/Movement.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Signals/Collectors.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "Serialization/TradeGraphStream.hpp"
#include <sstream>
#include <stdexcept>

namespace Simulation::Test {
void SeedTradeValue(GameCore::AI::CityTradeInfo&);
void CheckClearedTradeValue(const GameCore::AI::CityTradeInfo&);
}

namespace GameCore::AI {
struct TradeKnowledgeTest {
    static PlayerTypes Owner(const TradeKnowledge& trade) { return trade.m_owner; }
    static void CheckTurn(TradeKnowledge& trade, const Simulation::Initialization::Initializer& game) {
        trade.Initialize(PlayerTypes{3});
        if (trade.m_owner != PlayerTypes{3}) throw std::runtime_error("trade initialization");
        Simulation::Test::SeedTradeValue(trade.m_bestTradeCity);
        trade.CalculateBestTradeRouteValue(game);
        Simulation::Test::CheckClearedTradeValue(trade.m_bestTradeCity);
        Simulation::Test::SeedTradeValue(trade.m_bestTradeCity);
        trade.Uninitialize();
        if (trade.m_owner != PlayerTypes{-1} || !trade.GetBestTradeCity().m_xTotalValue.raw)
            throw std::runtime_error("uninitialize changes only owner");
        trade.IncrementTurn(game);
        Simulation::Test::CheckClearedTradeValue(trade.m_bestTradeCity);
    }
    static void Summary(const TradeKnowledge& trade, std::array<int, 3> origin, std::array<int, 3> destination,
                        int bestOrigin, int bestDestination) {
        const auto& info = trade.GetBestTradeCity();
        if (&info != &trade.m_bestTradeCity || info.m_kFromCity.GetID() != UINT32_MAX ||
            info.m_kToCity.GetID() != UINT32_MAX || int(info.m_eBestYieldForOriginCity) != bestOrigin ||
            int(info.m_eBestYieldForDestinationCity) != bestDestination)
            throw std::runtime_error("trade winner identity and yield order");
        int total = 0;
        for (unsigned i = 0; i < 3; ++i) {
            if (info.m_kTradeYieldValuesForOriginCity[i].raw != origin[i] ||
                info.m_kTradeYieldValuesForDestinationCity[i].raw != destination[i])
                throw std::runtime_error("trade normalized yields");
            total += origin[i] + destination[i];
        }
        if (info.m_xTotalValue.raw != total) throw std::runtime_error("trade total");
    }
    static CityTradeInfo& BestCity(TradeKnowledge& trade) {
        if (trade.m_owner != PlayerTypes{-1}) throw std::runtime_error("trade knowledge owner");
        return trade.m_bestTradeCity;
    }
};
} // namespace GameCore::AI

namespace Simulation::Test {
void CheckCityTradeInfo(GameCore::AI::CityTradeInfo&, GameCore::Definition::Repository&);

GameCore::PlayerTypes TradeOwner(const GameCore::AI::TradeKnowledge& trade) {
    return GameCore::AI::TradeKnowledgeTest::Owner(trade);
}

void CheckTradeKnowledge(GameCore::Definition::Repository& repo, const Initialization::Initializer& game) {
    GameCore::AI::TradeKnowledge trade;
    CheckCityTradeInfo(GameCore::AI::TradeKnowledgeTest::BestCity(trade), repo);
    GameCore::AI::TradeKnowledgeTest::CheckTurn(trade, game);
}

namespace {
void CheckTradeOrders(ConstructionFixture& world, GameCore::Trade::Manager& routes, GameCore::AI::CityManager& builds) {
    using GameCore::Unit::Operations::MakeTradeRoute;
    using Unit = GameCore::Unit::Instance;
    auto& owner = world.game.players[0];
    auto& roster = *owner.roster;
    auto& control = owner.GetAiControlManager();
    auto& config = world.config.slots[0];
    const auto level = std::exchange(config.level, Religion::minor_level);
    const auto status = std::exchange(config.status, 1);
    auto& source = routes.players.at(0);
    source.major = false;
    source.city_state = true;
    source.roster = &roster.grants;
    source.capacity = 1;
    source.met.insert(1);
    source.ChangeYieldPerPathTile(2, -999);
    constexpr unsigned id = 0x10017;
    auto& types = world.grants.types;
    const int trader = int(types.size());
    types.emplace_back().trader = true;
    auto& unit = roster.grants.units.try_emplace(id, 0, trader, id).first->second;
    unit.operations.location = world.city.GetLocation();
    unit.operations.timer = 1; // Inspect the request after insertion, before activation.
    auto& mover = roster.grants.movement.units[id];
    mover.formation.reset();
    NpcUnit view{.record = &unit};
    auto savedUnits = std::exchange(control.units, {&view});

    struct Events final : SkipTurn::Effects {
        std::vector<int> order;
        std::optional<bool> CanStartOperation(int, int, int) override { return {}; }
        void Send(int, unsigned, SkipTurn::Event event) override {
            if (event.type == SkipTurn::EventType::inserted) order.push_back(2);
            if (event.type == SkipTurn::EventType::started) order.push_back(5);
        }
        void ProcessPending() override {}
        void UpdateEndTurnBlockingState(int) override {}
    } events;
    auto processed = std::exchange(roster.processed, [&](unsigned key) {
        if (key != id) throw std::runtime_error("processed another unit");
        events.order.push_back(3);
    });
    auto offered = owner.GetSignals().request_units.Subscribe([&](auto priority, int value, bool overrideLocks, unsigned controller) {
        if (int(priority) != 1 || value || overrideLocks || controller || unit.GetAiController() != 0)
            throw std::runtime_error("economic recruitment priority or handoff");
        events.order.push_back(1);
        return GameCore::IdList{};
    });
    GameCore::Congress::Manager congress;
    TradeOperations::World state{routes, world.cities, congress, world.defs};
    UnitOperations::Definitions operations{{{SkipTurn::skip_hash}, {TradeOperations::make_route, true}}};
    UnitOperations::Registry registry{operations};
    GameCore::XP2::Unit::Commands::Manager commands;
    registry.Initialize();
    commands.Initialize();
    if (!state.Register(registry, commands)) throw std::runtime_error("missing trade handler");
    SkipTurn::Context context{0, id, -1, -1, 1, -1, -1, true, true, false, false, false, true, false, 1, 1};
    context.map = &world.map;
    context.makes_trade_routes = true;
    registry.Bind(context);
    GameCore::Unit::Operations::Manager actor{mover, unit.operations, nullptr, context, events};
    GameCore::Unit::Manager lifetime{world.cities};
    FormationCommands::State formations{lifetime, {}, [&](Unit& selected) -> auto& {
        if (&selected != &unit) throw std::runtime_error("trade actor");
        return actor;
    }, {}};
    auto* saved = std::exchange(world.grants.formations, &formations);
    auto& economy = builds.economy;
    GameCore::Game::GreatPeople people;
    economy.bindSavings({1, 1, 1, 1}, GameCore::YieldTypes{2}, people);
    if (!economy.Initialize(&owner)) throw std::runtime_error("trade economic activation");
    const auto activate = [&] { owner.GetSignals().turn_activate.Emit(3, true); };
    const auto& city = world.city.GetCityBuildAI().GetTrade();
    const auto from = world.city.key;
    const WorkerCityID local{0, 43}, foreign{1, 43};
    const auto* handler = dynamic_cast<const MakeTradeRoute*>(registry.GetHandler(1));
    const auto requested = [&] {
        const auto* node = unit.operations.GetAt(0);
        const auto* parameters = node && handler ? handler->GetParameters(node->parameters.get()) : nullptr;
        if (!parameters || parameters->GetResource() != -1 || parameters->AsLocation1() != unit.GetLocation())
            throw std::runtime_error("missing trade request or invalid origin");
        return parameters->AsLocation0();
    };
    auto ai = std::make_unique<GameCore::AI::GlobalAi>();
    GameCore::Game::Instance active;
    active.global_ai = ai.get();
    using Globals = GameCore::Context::Globals;
    auto* prior = std::exchange(Globals::ms_pkCurrentGame, &active);
    ai->indices.ROUTE_RAILROAD = GameCore::RouteTypes{4};
    ai->indices.events.AI_EVENT_NEEDS_RAILROAD = GameCore::AI::AiEvent{7};
    economy.UnlockNewTradeRoute(GameCore::RouteTypes{4});
    int railRequests = 0;
    auto rail = owner.GetSignals().unit_event.SubscribeHandle([&](auto event, const auto* analysis) {
        if (event != ai->indices.events.AI_EVENT_NEEDS_RAILROAD || analysis->City != &world.city ||
            analysis->CityId.GetID() != local.id || analysis->Count != 900 || !unit.HasProcessedTurn())
            throw std::runtime_error("railroad request payload or ordering");
        ++railRequests;
    });
    // Unconnected domestic yields score 4 * 3. A new foreign post scores 8 * 2.
    activate();
    if (railRequests != 1 || events.order != std::vector{1, 2, 3} || requested() != PlotCoord{5, 7} || city.currentRoutes() ||
        !unit.HasProcessedTurn() || view.controller || owner.GetDiplomaticAI().WantsToBefriend(GameCore::PlayerTypes{1}))
        throw std::runtime_error("ranked trade order");
    if (routes.CountTempRoutes() != 2 || !routes.GetTempRoute(from, local) || !routes.GetTempRoute(from, foreign))
        throw std::runtime_error("trade ranking previews");
    const std::array<std::uint32_t, 3> yieldHashes{101, 102, 103};
    std::stringstream beforeStart;
    Serialization::OStream before{beforeStart, world.defs, yieldHashes};
    before << city;
    routes.effects.started = [&](const auto&) {
        if (city.currentRoutes() != 1) throw std::runtime_error("trade start callback order");
        events.order.push_back(4);
    };
    SkipTurn::StartData data;
    handler->Start(actor, unit.operations.queue.front(), data);
    if (!data.action || events.order != std::vector{1, 2, 3, 4, 5} || !routes.HasOutgoingRoute(from, foreign, unit.trade.key))
        throw std::runtime_error("trade route activation");
    unit.operations.queue.clear();
    roster.manager.SetProcessedTurn(id, false);
    events.order.clear();
    activate();
    if (events.order != std::vector{1} || unit.HasProcessedTurn()) throw std::runtime_error("active trader reused");

    GameCore::AI::Trade::TradeAiRecruiter recruit;
    recruit.grants = &world.grants;
    recruit.routes = &routes;
    Unit ordinary{0, 0, 19}, idle{0, trader, 20}, another{0, trader, 21};
    idle.trade.SetActiveRoute(from, foreign, {}); // Stale endpoints belong to a different trader.
    std::vector<Unit*> pool{&ordinary, &idle, &unit, &another};
    if (!recruit.ChooseUnitsFrom(pool) || pool != std::vector<Unit*>{&idle, &another})
        throw std::runtime_error("trade recruiter stable filter");
    pool = {&ordinary, &unit};
    if (recruit.ChooseUnitsFrom(pool) || !pool.empty()) throw std::runtime_error("empty trade offer");
    // The city and graph have independent archive payloads. Loading an edge
    // must neither replay a start signal nor replace the saved city count.
    auto& build = world.city.EditCityBuildAI();
    auto* edge = routes.graph.EditEdge(from, foreign);
    auto header = edge->GetAutoArchive().getHeader();
    std::stringstream payload;
    Serialization::OStream output{payload, world.defs, yieldHashes};
    output << city;
    const auto field = payload.str();
    if (field.size() != 62 || field[0] != 3 || field[12] != 1 || field[16] || field[20] != 2 ||
        field[24] != 1 || field[41] != 1 || field[58])
        throw std::runtime_error("city trade archive field order");
    edge->Write(output);
    if (!routes.DestroyEdge(header) || city.currentRoutes() != 1 || routes.HasOutgoingRoute(from, foreign))
        throw std::runtime_error("graph archive destruction changed city trade count");
    Serialization::IStream initial{beforeStart, world.defs, yieldHashes, &roster.player.world};
    build.loadTradeArchive(initial);
    if (city.currentRoutes()) throw std::runtime_error("city trade count overwrite");
    Serialization::IStream input{payload, world.defs, yieldHashes, &roster.player.world};
    build.loadTradeArchive(input);
    build.BindCity(world.city);
    if (city.currentRoutes() != 1 || payload.tellg() != std::streampos(field.size()))
        throw std::runtime_error("city trade archive restore before route");
    payload.seekg(4, std::ios::cur); // Edge archive fields follow its stream version.
    if (!routes.CreateEdge(header, input) || !routes.HasOutgoingRoute(from, foreign, unit.trade.key) ||
        !routes.graph.Validate() || city.currentRoutes() != 1 || events.order != std::vector{1})
        throw std::runtime_error("trade archive reattachment or actor");
    build.BindCity(world.city);
    std::ostringstream restored;
    Serialization::OStream loaded{restored, world.defs, yieldHashes};
    loaded << city;
    if (restored.str() != field) throw std::runtime_error("trade paths or count changed across rebind");
    routes.effects.ended = [&](const auto&, bool completed) {
        if (city.currentRoutes() || !completed) throw std::runtime_error("trade expiry callback order");
    };
    routes.ExpireRoute(from, foreign);
    if (city.currentRoutes() || !world.cities.players.at(1).cities.at(43).GetTrade().HasActiveTradingPost(0, routes)) throw std::runtime_error("trade expiry");

    // A post removes the new-partner bonus. Reject the higher domestic score on the next pass.
    events.order.clear();
    activate();
    if (requested() != PlotCoord{6, 6}) throw std::runtime_error("domestic route priority");
    unit.operations.queue.clear();
    roster.manager.SetProcessedTurn(id, false);
    source.domestic_disabled = 1;
    // Force ASL partitioning with a block of equal scores ahead of the one legal city.
    auto& observations = owner.external_targets->EditKnowledgeBase().m_knownCities;
    const auto count = observations.size();
    for (int i = 0; i < 32; ++i) observations.emplace_back(observations[0]);
    activate();
    while (observations.size() > count) observations.erase(observations.end() - 1);
    if (requested() != PlotCoord{5, 7}) throw std::runtime_error("fallback to lower legal destination");
    source.domestic_disabled = 0;
    unit.operations.queue.clear();
    roster.manager.SetProcessedTurn(id, false);
    source.capacity = 0;
    events.order.clear();
    activate();
    if (!unit.HasProcessedTurn() || events.order != std::vector{1, 3} || !unit.operations.queue.empty())
        throw std::runtime_error("trade capacity rejection still processes trader");
    source.capacity = 1;
    routes.effects.started = {};
    routes.effects.ended = {};
    if (!routes.StartRoute(idle.trade, local, foreign, -1) || city.currentRoutes())
        throw std::runtime_error("another origin must not increment the city");
    routes.CancelRoute(local, foreign);
    if (city.currentRoutes() || !routes.StartRoute(unit.trade, from, local, -1) || city.currentRoutes() != 1)
        throw std::runtime_error("domestic route start");
    routes.CancelRoute(from, local);
    if (city.currentRoutes() || railRequests != 1 || world.gameplay.GetCallCount()) throw std::runtime_error("trade cancellation or RNG");

    // Ranking creates previews with the same ID. Starting a previewed route removes the first matching ID,
    // leaving the domestic preview after the final start. Isolate the next knowledge check.
    const auto* preview = routes.GetTempRoute(from, local);
    if (!preview || routes.CountTempRoutes() != 1) throw std::runtime_error("remaining trade order preview");
    routes.DestroyTempRoute(*preview);

    Globals::ms_pkCurrentGame = prior;
    economy.Uninitialize();
    world.grants.formations = saved;
    roster.processed = std::move(processed);
    control.units = std::move(savedUnits);
    roster.grants.movement.units.erase(id);
    roster.grants.units.erase(id);
    types.pop_back();
    config.status = status;
    config.level = level;
}
} // namespace

void CheckLiveTrade(ConstructionFixture& world, GameCore::AI::Targets& targets, DistrictConstruction::World& sites,
                    const CityRangeAttack::DistrictStrength& strength) {
    using GameCore::AI::TradeKnowledgeTest;
    using GameCore::PlayerTypes;
    auto& game = world.game;
    auto& player = game.players[0];
    auto& valid = game.turn_state(0).valid;
    const auto previous = valid;
    valid = true;
    auto& knowledge = targets.EditKnowledgeBase();
    knowledge.m_knownCities.clear();
    auto& trade = knowledge.m_tradeKnowledge;
    if (&trade != &knowledge.GetTradeKnowledge()) throw std::runtime_error("trade knowledge ownership");
    auto& sight = game.visibility->EditVisibility(0);
    auto& state = world.grants.State(0);
    GameCore::Player::Influence influence;
    GameCore::Player::Resources stock{Economic{100}, {}};
    PlayerUpkeep upkeep{world.techs, state.techs, state.treasury, world.culture, state.culture, influence, stock};
    GameCore::Trade::Manager rules{world.map};
    rules.yield_count = 3;
    rules.base_range = 6;
    for (int id : {0, 1}) rules.players[id].Initialize(id, true, {3, 2, 1});
    auto& config = world.config.slots[0];
    const auto level = std::exchange(config.level, Religion::minor_level);
    const auto origin = world.map.GetPlotIndex(world.city.GetLocation());
    sight.SetGroupRevealed(Visibility::combined, origin, true);
    // A live route needs terrain along its path, including unexplored plots.
    world.defs.terrains[0].movement_cost = 1;
    for (auto& plot : world.yields.plots)
        if (plot.terrain == -1) plot.terrain = 0;
    rules.Bind(world.cities);
    world.city.EditTrade().plot = world.map.GetPlotIndex(world.city.GetLocation());
    upkeep.trade.emplace(rules, 0);
    auto* saved = std::exchange(player.roster->manager.upkeep, &upkeep);
    GameCore::AI::GrandStrategic strategy;
    strategy.bind(player);
    auto& priority = strategy.GetYieldPriorityBoosts();
    priority.resize(3);
    priority[1].raw = 128;
    priority[2].raw = 3000;
    using GameCore::AI::ValueManager;
    if (ValueManager::NormalizeYields(FixedPointT<8>::FromRaw(-257), GameCore::YieldTypes{0}, nullptr).raw != -129 ||
        ValueManager::NormalizeYields(FixedPointT<8>{1}, GameCore::YieldTypes{2}, &player).raw != 2560 ||
        ValueManager::NormalizeYields(FixedPointT<8>{1}, GameCore::YieldTypes{-1}, &player).raw)
        throw std::runtime_error("trade Q8 normalization");
    priority[2].raw = 0;
    GameCore::AI::CityManager builds{*player.roster};
    builds.tech_ready = builds.policy_ready = builds.diplomacy_ready = true;
    auto& build = builds.state(world.city.GetID());
    if (&world.city.GetCityBuildAI() != &build) throw std::runtime_error("city trade binding");
    const auto& paths = build.GetTrade();
    auto observe = [&](int owner, unsigned id, PlotCoord location) {
        WorkerCityID key{owner, id};
        auto& city = world.cities.players.at(owner).cities.try_emplace(id, key, world.grants.State(owner).religion).first->second;
        city.identity.location = location;
        const auto index = world.map.GetPlotIndex(location);
        sight.SetGroupRevealed(Visibility::combined, index, true);
        city.EditTrade().plot = index;
        auto& known = knowledge.m_knownCities.emplace_back();
        known.m_location = location;
        known.m_expectedYield = {0, 0, 0};
        known.m_id = GameCore::Player::CityID(PlayerTypes(owner), id);
        return known.GetId();
    };
    const auto domestic = observe(0, 43, {6, 6});
    const auto foreign = observe(1, 43, {5, 7});
    const auto hidden = observe(1, 44, {6, 7});
    sight.SetGroupRevealed(Visibility::combined, world.map.GetPlotIndex({6, 7}), false);
    {
        auto& other = game.turn_state(1);
        const auto allocated = std::exchange(other.valid, true);
        const auto alive = std::exchange(other.alive, true);
        GameCore::Player::Diplomacy diplomacy;
        diplomacy.player = 0;
        upkeep.diplomacy = &diplomacy;
        const auto allowed = [&] { return rules.IsRouteAllowed(world.city.key, {1, 44}, true); };
        rules.players[0].met.insert(1);
        if (allowed()) throw std::runtime_error("live contact required");
        diplomacy.met[1] = true;
        if (!allowed()) throw std::runtime_error("minor may trade with unrevealed destination");
        rules.players[0].revealed = {origin, world.map.GetPlotIndex({6, 7})};
        sight.SetGroupRevealed(Visibility::combined, origin, false);
        if (allowed()) throw std::runtime_error("live origin visibility required");
        sight.SetGroupRevealed(Visibility::combined, origin, true);
        config.level = Initialization::major;
        if (allowed()) throw std::runtime_error("major requires revealed destination");
        config.level = Religion::minor_level;
        diplomacy.at_war[1] = true;
        if (allowed()) throw std::runtime_error("live war blocks route");
        GameCore::Game::DiplomaticRelations relations{2};
        GameCore::Player::Diplomacy participants[2];
        for (int id : {0, 1}) {
            participants[id].player = id;
            relations.players[id] = &participants[id];
        }
        GameCore::Diplomacy::Manager sessions;
        Contact::Manager contacts{game, relations, sessions, 0};
        Deals::Context context;
        Diplomacy::WarContext wars{context};
        Diplomacy::ProposalEffects proposals{wars};
        Diplomacy::DiplomacyState lifecycle{contacts, proposals};
        auto* previousDiplomacy = std::exchange(game.player_lifecycle.diplomacy, &lifecycle);
        diplomacy.at_war[1] = false;
        if (allowed()) throw std::runtime_error("relation table overrides stale contact");
        relations.SetHasMet(0, 1, 1);
        if (!allowed()) throw std::runtime_error("live contact permits route");
        relations.war_types[0] = 0;
        if (allowed()) throw std::runtime_error("relation table overrides stale peace");
        auto& movement = rules.PathFinders();
        const auto status = std::exchange(config.status, 3);
        movement.TestPath(rules, 0, world.city.GetLocation(), {5, 7}, 0, nullptr);
        const auto& cache = movement.finders.front()->cache;
        if (!cache.war[1] || cache.war[0] || cache.major || !cache.human || cache.visibility != &sight)
            throw std::runtime_error("path reads live diplomacy, level, control and visibility");
        other.alive = false;
        movement.TestPath(rules, 0, world.city.GetLocation(), {5, 7}, 0, nullptr);
        if (cache.war[1]) throw std::runtime_error("dead opponent retained in trade war cache");
        config.status = status;
        other.valid = allocated;
        other.alive = alive;
        game.player_lifecycle.diplomacy = previousDiplomacy;
        upkeep.diplomacy = nullptr;
        rules.players[0].met.clear();
        rules.players[0].revealed.clear();
    }
    rules.EditCityTrade({0, 43})->districts[1] = 1;
    rules.EditCityTrade({0, 43})->hexspace = {{{0, 43}, -1, 1}};
    rules.EditCityTrade({1, 43})->districts[2] = 1;
    rules.EditCityTrade({1, 44})->districts[2] = 10;
    rules.district_rows = {{1, 0, 0, 3, 0}, {1, 1, 0, 1, 0}, {2, 2, 0, 0, 4}};
    rules.players[0].ChangeDestinationYieldPerImprovementAtDestination(2, 1, 256);
    rules.players[0].ChangeYieldPerPathTile(2, 999);
    const auto refresh = [&] {
        build.setDoneOffTurn(false);
        build.DoOffTurn(builds.check_time);
    };
    trade.IncrementTurn(game);
    CheckClearedTradeValue(trade.GetBestTradeCity());
    refresh();
    if (!paths.HasTradePathTo(domestic) || !paths.HasTradePathTo(foreign) || paths.HasTradePathTo(hidden))
        throw std::runtime_error("off-turn revealed trade paths");
    Movement::Relations peace{3, {-1, -1, -1}};
    const auto* war = std::exchange(knowledge.relations, &peace);
    // Equal totals keep the first route. Equal best yields take the later definition.
    trade.DoTurnActivate(game);
    TradeKnowledgeTest::Summary(trade, {384, 384, 0}, {0, 0, 256}, 1, 2);
    const auto firstValue = ValueManager::GetBestTradeRouteValue(&player);
    rules.EditCityTrade({1, 43})->districts[2] = 2;
    trade.IncrementTurn(game);
    TradeKnowledgeTest::Summary(trade, {0, 0, 2048}, {}, 2, -1);
    if (firstValue.raw != 1024 || ValueManager::GetBestTradeRouteValue(&player).raw != 2048)
        throw std::runtime_error("barbarian valuation copies current best route");
    trade.Reset();
    if (ValueManager::GetBestTradeRouteValue(&player).raw)
        throw std::runtime_error("barbarian route valuation after reset");
    CheckClearedTradeValue(trade.GetBestTradeCity());
    knowledge.m_knownCities[0].m_population = 9;
    refresh();
    if (!rules.temporary.empty() || game.gameplay.GetCallCount()) throw std::runtime_error("trade valuation side effects");
    CheckTradeOrders(world, rules, builds);
    knowledge.relations = war;
    trade.IncrementTurn(game);
    TradeKnowledgeTest::Summary(trade, {384, 384, 0}, {0, 0, 256}, 1, 2);

    // On a warm cache, one failure and one success exhaust the two checks.
    const auto blocked = observe(1, 45, {7, 6});
    const auto reachable = observe(1, 46, {7, 7});
    const auto deferred = observe(1, 47, {7, 5});
    auto& barrier = world.yields.plots.at(world.map.GetPlotIndex({7, 6}));
    barrier.impassable = true;
    refresh();
    if (paths.HasTradePathTo(blocked) || !paths.HasTradePathTo(reachable) || paths.HasTradePathTo(deferred))
        throw std::runtime_error("warm trade path budget");
    std::stringstream pending;
    Serialization::OStream failedOut{pending, world.defs, {}};
    failedOut << paths;
    GameCore::AI::Trade::City snapshot;
    if (&(snapshot = paths) != &snapshot || snapshot.begin() == paths.begin())
        throw std::runtime_error("trade copy aliases the live connection vector");
    std::stringstream archived;
    Serialization::OStream copyOut{archived, world.defs, {}};
    copyOut << snapshot;
    if (archived.str() != pending.str()) throw std::runtime_error("trade copy lost rail state or failure IDs");
    GameCore::AI::Trade::CityTradeConnection moved;
    GameCore::AI::Trade::CityTradeConnection first{*snapshot.begin()};
    if (&(moved = std::move(first)) != &moved) throw std::runtime_error("connection assignment result");
    std::stringstream beforeMove, afterMove;
    Serialization::OStream oldOut{beforeMove, world.defs, {}}, newOut{afterMove, world.defs, {}};
    oldOut << *snapshot.begin();
    newOut << moved;
    if (beforeMove.str() != afterMove.str()) throw std::runtime_error("connection move lost ID or rail value");
    Serialization::IStream failedIn{pending, world.defs, {}, &player.roster->player.world};
    build.loadTradeArchive(failedIn);
    barrier.impassable = false;
    refresh();
    if (paths.HasTradePathTo(blocked) || !paths.HasTradePathTo(deferred))
        throw std::runtime_error("trade failure remembered through deferred checks");
    refresh();
    if (paths.HasTradePathTo(blocked)) throw std::runtime_error("failure cleared too early");
    refresh();
    if (!paths.HasTradePathTo(blocked)) throw std::runtime_error("failed trade path did not expire");

    if (snapshot.HasTradePathTo(blocked) || snapshot.HasTradePathTo(deferred) || !snapshot.HasTradePathTo(reachable))
        throw std::runtime_error("later updates changed the copied paths");
    auto& absent = knowledge.m_knownCities.emplace_back();
    absent.m_id = GameCore::Player::CityID(PlayerTypes{1}, 48);
    refresh();
    if (paths.HasTradePathTo(absent.GetId()) || !paths.HasTradePathTo(domestic) || !paths.HasTradePathTo(foreign))
        throw std::runtime_error("missing city cleanup removed a different connection");
    knowledge.m_knownCities.erase(knowledge.m_knownCities.end() - 1);

    // A revealed ownership change expires the domestic observation before scoring.
    targets.DoTurnActivate(GameCore::AI::Control::ControlPriority{4}, true, player, sites, strength);
    if (knowledge.GetKnownCity(domestic) || !paths.HasTradePathTo(domestic))
        throw std::runtime_error("expired trade destination");
    CheckClearedTradeValue(trade.GetBestTradeCity());
    if (!rules.temporary.empty() || game.gameplay.GetCallCount()) throw std::runtime_error("trade preview side effects");
    for (const auto& key : {domestic, foreign, hidden, blocked, reachable, deferred}) world.cities.players.at(int(key.GetOwner())).cities.erase(key.GetID());
    player.grand_strategic_ai = nullptr;
    player.roster->manager.upkeep = saved;
    config.level = level;
    valid = previous;
}
} // namespace Simulation::Test
