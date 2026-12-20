#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/AI/BoostSupportFunctions.hpp"
#include "PlotRows.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Trade/Manager.hpp"
#include <stdexcept>
#include <utility>

namespace GameCore::AI {
using BoostPredicate = std::function<bool(const Definition::Boost&, const Player::Instance&)>;

void checkBoostSupport(Player::Instance& player, BoostPredicate (*lookup)(BoostSupportFunctions&, const char*)) {
    auto check = [](bool result, const char* message) {
        if (!result) throw std::runtime_error(message);
    };
    BoostSupportFunctions functions;
    check(!lookup(functions, "HasUnit"), "empty predicate map");
    functions.Initialize();
    auto any = lookup(functions, "HasAnyUnit");
    auto enough = lookup(functions, "HasUnit");
    auto scout = lookup(functions, "HasScout");
    auto route = lookup(functions, "HasTradeRoute");
    auto deploy = lookup(functions, "CannotDeployUnit");
    auto camps = lookup(functions, "NoCampKnowledge");
    auto improve = lookup(functions, "NoResourceToImprove");
    auto specific = lookup(functions, "NoSpecificResource");
    auto tech = lookup(functions, "NoTechFor");
    check(any && enough && scout && route && deploy && camps && improve && specific && tech &&
          !lookup(functions, "unknown"), "nine registered boost filters");
    functions.Uninitialize();
    check(!lookup(functions, "HasUnit"), "uninitialize clears lookup but copies still dispatch");

    Definition::Boost boost{};
    check(tech(boost, player) && camps(boost, player), "missing building and no known camps");
    auto& world = player.roster->player.world.cities;
    auto& cities = world.players[player.GetID()].cities;
    Player::Cities::CityList held;
    held.Swap(cities.Slots());
    check(scout(boost, player) && any(boost, player) && enough(boost, player), "no city rejects unit goals");
    held.Swap(cities.Slots());
    check(!scout(boost, player), "scout type missing");
    auto& definitions = const_cast<Definition::UnitCollection&>(Definitions::GetUnitDefinitions());
    auto append = [&](const char* name, const char* domain) {
        auto row = std::make_unique<Definition::Unit>();
        const int index = definitions.GetCount();
        row->SetCollectionIndex(index);
        row->SetUnitType(name);
        row->SetDomain(domain);
        definitions.push_back(std::move(row));
        return index;
    };
    boost.unit1 = append("UNIT_SCOUT", "DOMAIN_LAND");
    boost.num_items = 2;
    auto& city = cities.begin()->second;
    auto& queue = city.queue;
    check(!scout(boost, player) && !any(boost, player) && !enough(boost, player), "trainable unit still needed");
    queue.entries.emplace(queue.entries.begin(), Simulation::ProductionItem{Simulation::ProductionKind::unit, boost.unit1});
    check(scout(boost, player) && any(boost, player), "current production without stored progress counts");
    queue.units_q8.at(boost.unit1) = 1;
    check(scout(boost, player) && any(boost, player) && !enough(boost, player), "one city counts only once");
    queue.entries.erase(queue.entries.begin());
    check(scout(boost, player) && any(boost, player), "stored progress alone counts");
    auto& units = player.roster->grants.units;
    units.try_emplace(1, player.GetID(), boost.unit1, 1u);
    check(enough(boost, player), "owned and in production satisfy two");
    queue.units_q8.at(boost.unit1) = 0;
    boost.num_items = 0;
    check(scout(boost, player) && enough(boost, player), "default threshold is one owned unit");
    units.erase(1);
    auto* training = queue.effects.units;
    queue.effects.units = nullptr;
    check(any(boost, player) && enough(boost, player) && !scout(boost, player), "untrainable goal rejected");
    queue.effects.units = training;

    check(deploy(boost, player), "non-air domain");
    boost.unit1 = append("UNIT_PLANE", "DOMAIN_AIR");
    check(!deploy(boost, player), "inland air unit");
    auto& map = *world.grants.game.map;
    auto& neighbor = world.plots.at(map.GetAdjacentPlot(city.GetLocation(), 0)->index);
    const auto originalNeighbor = neighbor;
    neighbor.water = true;
    neighbor.landmass = 445;
    world.landmass_sizes[445] = 10;
    check(deploy(boost, player), "coastal city permits air predicate");
    neighbor = originalNeighbor;
    world.landmass_sizes.erase(445);

    boost.improvement = 0;
    boost.resource = 1;
    auto& build = city.EditCityBuildAI();
    check(improve(boost, player) && specific(boost, player), "no improvement sites");
    auto& site = const_cast<CityPlotInfo&>(build.evaluators.at(1).GetEvaluation());
    FixedPointT<8> bid{10};
    const auto bids = std::exchange(site.ImprovementPresentValue, &bid);
    const auto resource = std::exchange(site.Resource, ResourceTypes{2});
    const bool owned = std::exchange(site.Owned, false);
    const bool buildable = std::exchange(site.CanBuildImprovement, true);
    check(improve(boost, player), "foreign site excluded");
    site.Owned = true;
    check(!improve(boost, player) && specific(boost, player), "available site with different resource");
    boost.resource = 2;
    check(!specific(boost, player), "matching resource");
    boost.requires_resource = true;
    site.Resource = ResourceTypes{0};
    ValueManager values{{0, 1, 2, 3, 4, 5}};
    values.terrains = PlotRows::terrains({{111}});
    values.resources = PlotRows::resources({{400, 500, "RESOURCECLASS_BONUS"}});
    values.conditions.push_back(Simulation::PlotYield::Condition{400, true});
    Map::Improvement::Yields yields{map, values};
    Simulation::PlotYield::Player viewer;
    viewer.unlocked = {false};
    yields.players.slots[player.GetID()] = {player.GetID(), &viewer};
    auto& tile = yields.plots.at(map.GetPlotIndex(site.Location));
    tile.owner = player.GetID();
    tile.terrain = tile.resource = 0;
    Map::Improvement::Builder builder{world, yields};
    builder.definitions.resize(1);
    builder.definitions[0].terrains = {{0}};
    builder.definitions[0].resources = {{0}};
    builder.players[player.GetID()].allowed.insert(0);
    auto& game = world.grants.game;
    auto* previousMap = std::exchange(game.map_instance, nullptr);
    auto* previousBuilder = std::exchange(game.GetSignals().build, &builder);
    check(city.GetCityBuildAI().GetBestLocationFor(0, -1, true) && improve(boost, player),
          "hidden resource does not qualify even on a buildable plot");
    viewer.unlocked[0] = true;
    check(!improve(boost, player), "owner unlock makes the selected resource eligible");
    game.GetSignals().build = previousBuilder;
    game.map_instance = previousMap;
    site.ImprovementPresentValue = bids;
    site.Resource = resource;
    site.Owned = owned;
    site.CanBuildImprovement = buildable;

    GameCore::Trade::Manager manager{map};
    auto& trade = manager.players[player.GetID()];
    trade.Initialize(player.GetID(), true, {3, 2, 1});
    auto& upkeep = *player.active_upkeep();
    upkeep.trade.emplace(manager, player.GetID());
    check(!route(boost, player), "capacity equal to outgoing routes");
    trade.capacity = 1;
    check(route(boost, player), "spare outgoing route capacity");
    const Simulation::Trade::CityID home{player.GetID(), 7}, other{1, 9};
    manager.cities.emplace_back(home, 0);
    manager.cities.emplace_back(other, 1);
    manager.graph.AddPath(other, home, {1, 0});
    manager.graph.AddRoute(other, home, {});
    check(route(boost, player), "incoming foreign route leaves capacity");
    manager.graph.AddPath(home, other, {0, 1});
    manager.graph.AddRoute(home, other, {});
    check(!route(boost, player), "outgoing owner route fills capacity");
    upkeep.trade.reset();
}
} // namespace GameCore::AI
