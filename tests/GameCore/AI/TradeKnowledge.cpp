#include "GameCore/AI/TradeKnowledge.hpp"

// XP2 test 0x2000360 TradeKnowledge::toString
// XP2 test 0x21b1070 TradeKnowledge::operator=

#include "ConstructionFixture.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include <stdexcept>

namespace Simulation::Test {
void SeedTradeValue(GameCore::AI::CityTradeInfo&);
void CheckClearedTradeValue(const GameCore::AI::CityTradeInfo&);
}

namespace GameCore::AI {
struct TradeKnowledgeTest {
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

void CheckTradeKnowledge(GameCore::Definition::Repository& repo, const Initialization::Initializer& game) {
    GameCore::AI::TradeKnowledge trade;
    CheckCityTradeInfo(GameCore::AI::TradeKnowledgeTest::BestCity(trade), repo);
    GameCore::AI::TradeKnowledgeTest::CheckTurn(trade, game);
}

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
    for (unsigned index = 0; index < world.map.GetPlotCount(); ++index) rules.players[0].revealed.insert(index);
    rules.cities.push_back({world.city.key, world.map.GetPlotIndex(world.city.GetLocation())});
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
        rules.cities.push_back({key, index});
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
    rules.cities[1].districts[1] = 1;
    rules.cities[1].hexspace = {{{0, 43}, -1, 1}};
    rules.cities[2].districts[2] = 1;
    rules.cities[3].districts[2] = 10;
    rules.district_rows = {{1, 0, 0, 3, 0}, {1, 1, 0, 1, 0}, {2, 2, 0, 0, 4}};
    rules.players[0].ChangeDestinationYieldPerImprovementAtDestination(2, 1, 256);
    rules.players[0].ChangeYieldPerPathTile(2, 999);
    const auto refresh = [&] {
        build.done_off_turn = false;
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
    rules.cities[2].districts[2] = 2;
    trade.IncrementTurn(game);
    TradeKnowledgeTest::Summary(trade, {0, 0, 2048}, {}, 2, -1);
    if (firstValue.raw != 1024 || ValueManager::GetBestTradeRouteValue(&player).raw != 2048)
        throw std::runtime_error("barbarian valuation copies current best route");
    trade.Reset();
    if (ValueManager::GetBestTradeRouteValue(&player).raw)
        throw std::runtime_error("barbarian route valuation after reset");
    CheckClearedTradeValue(trade.GetBestTradeCity());
    knowledge.relations = war;
    trade.IncrementTurn(game);
    TradeKnowledgeTest::Summary(trade, {384, 384, 0}, {0, 0, 256}, 1, 2);

    // On a warm cache, one failure and one success exhaust the two checks.
    const auto blocked = observe(1, 45, {7, 6});
    const auto reachable = observe(1, 46, {7, 7});
    const auto deferred = observe(1, 47, {7, 5});
    auto& barrier = rules.plots[world.map.GetPlotIndex({7, 6})];
    barrier.impassable = true;
    refresh();
    if (paths.HasTradePathTo(blocked) || !paths.HasTradePathTo(reachable) || paths.HasTradePathTo(deferred))
        throw std::runtime_error("warm trade path budget");
    barrier.impassable = false;
    refresh();
    if (paths.HasTradePathTo(blocked) || !paths.HasTradePathTo(deferred))
        throw std::runtime_error("trade failure remembered through deferred checks");
    refresh();
    if (paths.HasTradePathTo(blocked)) throw std::runtime_error("failure cleared too early");
    refresh();
    if (!paths.HasTradePathTo(blocked)) throw std::runtime_error("failed trade path did not expire");

    // A revealed ownership change expires the domestic observation before scoring.
    targets.DoTurnActivate(GameCore::AI::Control::ControlPriority{4}, true, player, sites, strength);
    if (knowledge.GetKnownCity(domestic) || !paths.HasTradePathTo(domestic))
        throw std::runtime_error("expired trade destination");
    CheckClearedTradeValue(trade.GetBestTradeCity());
    if (!rules.temporary.empty() || game.gameplay.GetCallCount()) throw std::runtime_error("trade preview side effects");
    for (const auto& key : {domestic, foreign, hidden, blocked, reachable, deferred}) world.cities.players.at(key.GetOwner()).cities.erase(key.GetID());
    player.grand_strategic_ai = nullptr;
    player.roster->manager.upkeep = saved;
    valid = previous;
}
} // namespace Simulation::Test
