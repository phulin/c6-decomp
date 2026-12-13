#include "c6/movement_effects.hpp"

#include "c6/plot_yield.hpp"
#include "c6/routes.hpp"
#include "c6/map_instance.hpp"
#include "c6/trade.hpp"
#include "c6/unit_activation.hpp"
#include "c6/visibility.hpp"
#include "unit_owner_fixture.hpp"

#include <algorithm>
#include <iostream>

namespace {
using namespace c6;
using owner_tests::Fixture;
using owner_tests::warrior;
using owner_tests::check;
using owner_tests::center;
namespace mv = c6::movement;

void mobility() {
    Fixture f;
    auto& player = f.grants.State(0);
    auto& unit = *f.grants.InitUnit(0, warrior, center);
    auto& move = f.moving(unit);
    auto& group = player.movement.formations.at(*move.formation);
    const auto initial = move.remaining_q8;
    move.embarked = move.can_embark = true;
    move.modifiers.embarked_base = 4;
    mv::AdjustEmbarkedUnitMovement embarked;
    check(embarked.Initialize(767) && embarked.amount == 2 && embarked.Apply(player)
          && move.GetBaseMoves() == 6 && group.GetMaxMoves(player.movement.units) == 6,
          "roster unit reads live owner embark bonus");
    auto& next = f.moving(*f.grants.Create(0, 0x10002));
    next.can_embark = true;
    next.modifiers.embarked_base = 3;
    check(next.GetBaseMoves(0) == 5 && next.GetBaseMoves() == 2, "future units borrow the same bonus");
    move.fight_while_embarked = true;
    check(move.GetMaxMoves() == 2 && embarked.Remove(player) && next.GetBaseMoves(0) == 3,
          "fighting while embarked keeps base moves");
    move.fight_while_embarked = false;
    mv::AdjustUnitSeaMovement naval;
    check(naval.Initialize(-1) && naval.amount == -1 && naval.Apply(move) && move.GetMaxMoves() == 4,
          "embarkation does not change the domain test");
    move.embarked = false;
    move.domain = 0;
    check(naval.Apply(move) && move.GetMaxMoves() == 1, "sea movement rounds down");
    move.domain = 2;
    check(naval.Remove(move) && move.modifiers.extra_moves == -1, "removal checks current domain");
    move.domain = 0;
    check(naval.Remove(move) && move.GetMaxMoves() == 2 && move.remaining_q8 == initial,
          "sea removal leaves movement balance alone");

    mv::Placement rules{f.map, group, player.movement.units, 0, 0};
    rules.zoc = [&](const auto&) { return unit.zoc; };
    mv::AdjustUnitExertZoc exert;
    check(exert.Initialize(true) && exert.Apply(unit) && rules.ExertsZOC(move), "start exerting control");
    move.embarked = true;
    check(!rules.ExertsZOC(move) && exert.Remove(unit) && !unit.zoc, "exertion stored while embarked");
    move.embarked = false;
    check(exert.Initialize() && exert.Apply(unit) && !unit.zoc && exert.Remove(unit) && unit.zoc,
          "exert removal inverts the argument");
    mv::AdjustUnitIgnoreZoc ignore;
    check(ignore.Initialize(true) && ignore.Apply(move) && move.IgnoresZOC() && !group.IgnoresZOC(),
          "unit change precedes formation refresh");
    player.movement.UpdateAttributes(*move.formation, f);
    check(group.IgnoresZOC() && ignore.Remove(move) && !move.IgnoresZOC(), "formation reads immunity");
    check(ignore.Initialize() && ignore.Apply(move) && ignore.Remove(move) && move.IgnoresZOC(),
          "false immunity removal enables");
    mv::AdjustUnitMoveAndAttack attack;
    mv::AdjustUnitAttackAndMove after;
    check(attack.Initialize() && attack.Apply(unit) && !unit.attack_after_moving &&
          attack.Remove(unit) && unit.attack_after_moving, "attack permission is a flag");
    check(after.Initialize(true) && after.Apply(move) && after.Apply(move) && after.Remove(move)
          && move.move_after_attacking == 1, "movement permission stacks");
    check(after.Initialize() && after.Apply(move) && after.Apply(move) && move.move_after_attacking == 0
          && after.Remove(move) && move.move_after_attacking == 1, "negative permission floors");
    f.unchanged_rng();
}

void immunity() {
    mv::AdjustUnitTradeRoutePlunderImmunity immunity;
    trade::Unit unit{{2, 0}};
    check(immunity.Initialize("DOMAIN_LAND") && immunity.domain == 2 &&
          immunity.Apply(unit) && immunity.Apply(unit) && immunity.Remove(unit) &&
          unit.IsImmuneToPlunder(2) && !unit.IsImmuneToPlunder(0), "plunder immunity by domain");
    check(immunity.Remove(unit) && immunity.Remove(unit) && !unit.IsImmuneToPlunder(2),
          "removing past zero");
    check(immunity.Initialize() && immunity.domain == -1, "unknown domain still initializes");
}

void terrain_costs() {
    plot_yield::Definitions defs{};
    defs.terrains = {{.hash = 1, .name = "SHARED"}, {.hash = 2, .hills = true, .name = "RIDGE"},
                     {.hash = 1, .name = "SHARED"}};
    defs.features = {{.hash = 3, .name = "SHARED"}, {.hash = 4, .name = "GROVE", .forest = true},
                     {.hash = 5, .name = "MARSH"}};
    mv::Units units;
    auto& unit = units[1];
    unit.ignore_feature.resize(3);
    unit.ignore_terrain.resize(3);
    unit.invalid_terrain.resize(3);
    const mv::Formation group{{1}};
    const Map map{3, 3, false, false};
    mv::Placement rules{map, group, units, 0, 0};
    mv::Plot dest{};
    dest.terrain = 1;
    dest.location = {1, 1};
    rules.plot = [&](PlotCoord) -> const auto& { return dest; };
    rules.occupants = [](PlotCoord, int) { return mv::Occupants{}; };
    mv::AdjustUnitValidTerrain valid;
    check(!valid.Initialize(-1, true) && valid.valid && valid.Initialize(1)
          && valid.Apply(unit) && !rules.IsValidLocation(unit, dest.location, 1), "validity veto");
    check(valid.Remove(unit) && rules.IsValidLocation(unit, dest.location, 1)
          && valid.Remove(unit) && unit.GetInvalidTerrain(1), "remove toggles actual invalid bit");
    check(valid.Initialize(1, true) && valid.Apply(unit) && !unit.GetInvalidTerrain(1)
          && valid.Remove(unit) && unit.GetInvalidTerrain(1), "valid grants clear invalid bits");

    mv::AdjustUnitIgnoreTerrainCost cost{defs};
    check(std::string_view(defs.terrains[1].GetTerrainType()) == "RIDGE"
          && std::string_view(defs.features[1].GetFeatureType()) == "GROVE"
          && defs.features[1].IsForest() && !defs.features[2].IsForest(), "loaded flags and names");
    check(cost.MatchesTerrain("RIDGE", defs.terrains[1]) && !cost.MatchesTerrain("ridge", defs.terrains[1])
          && cost.MatchesFeature("GROVE", defs.features[1]) && !cost.MatchesFeature("GRO", defs.features[1]),
          "exact case and length");
    check(cost.Initialize(true, "absent") && !cost.Apply(unit) && !cost.Remove(unit),
          "unknown name with ordinary index has no target");
    check(cost.Initialize(true, "SHARED") && cost.Apply(unit) && unit.GetIgnoreTerrain(0)
          && !unit.GetIgnoreTerrain(2) && !unit.GetIgnoreFeature(0) && cost.Remove(unit)
          && !unit.GetIgnoreTerrain(0), "first terrain wins over features");
    check(cost.Initialize(false, "MARSH") && cost.Apply(unit) && !unit.GetIgnoreFeature(2)
          && cost.Remove(unit) && unit.GetIgnoreFeature(2), "false feature removal sets bit");
    check(cost.Initialize(true, "HILLS") && cost.Apply(unit) && unit.GetIgnoreTerrain(1)
          && !unit.GetIgnoreTerrain(0) && cost.Remove(unit) && !unit.GetIgnoreTerrain(1), "only hills");
    check(cost.Initialize(true, "FOREST") && cost.Apply(unit) && !unit.GetIgnoreFeature(0)
          && unit.GetIgnoreFeature(1) && cost.Remove(unit) && !unit.GetIgnoreFeature(1), "only forests");
    check(cost.Initialize(true, "ALL") && cost.Apply(unit)
          && group.GetIgnores(units, 2, 0) == mv::Ignores{true, true, false, false}, "all costs");
    check(cost.Remove(unit) && group.GetIgnores(units, 0, 0) == mv::Ignores{false, true, false, false}
          && unit.GetIgnoreFeature(1) && !unit.GetIgnoreTerrainCost(), "ALL removal keeps features");
    check(cost.Initialize(false, "missing") && cost.index == -1 && cost.Apply(unit)
          && !unit.GetIgnoreFeature(1), "unmatched reinitialization retains special index");
    cost.index = -4;
    check(cost.Apply(unit) && cost.Remove(unit) && !unit.GetIgnoreTerrain(0), "other negative index");
}

struct Sight : Fixture {
    plot_yield::Definitions defs{};
    plot_yield::Rules tiles{map, defs};
    visibility::Manager vis{game};
    unit_sight::Manager sight{grants, tiles, vis};

    Sight() {
        game.visibility = &vis;
        game.SetLocalPlayer(0);
        game.allocation = game.lists.alive = game.lists.ever_alive = {0, 1};
        grants.State(1);
        vis.Initialize(map.GetGridWidth(), map.GetGridHeight(), true, false);
        vis.effects.team_visibility = [](const TurnUnit&) { return false; };
    }
};

void concealment() {
    Sight f;
    auto& unit = *f.grants.Create(1, 0x10002);
    TurnUnit turn{f.moving(unit), unit.health, unit.operations};
    UnitMaintenance record{turn};
    mv::AdjustUnitHiddenVisibility hide;
    check(hide.Initialize(true) && hide.Apply(f.game, nullptr), "null unit succeeds");
    mv::SetHiddenVisibility(f.game, &record, true);
    check(record.HasHiddenVisibility() && hide.Remove(f.game, &record)
          && !turn.movement.hidden_visibility, "unplaced unit changes immediately");
    turn.location = center;
    const auto index = f.map.GetPlotIndex(center);
    f.vis.ChangeVisibilityCount(0, index, 1);
    std::vector<visibility::State> states;
    f.vis.effects.report = [&](const visibility::Report& event) {
        check(event.event == 0xc1300ee7 && event.target == NotificationTarget{1, 1, unit.id}
              && event.location == center, "unit sight report identity");
        states.push_back(event.state);
    };
    check(hide.Apply(f.game, &record) && hide.Apply(f.game, &record)
          && !f.vis.GetVisibility(0).IsVisible(&turn)
          && states == std::vector{visibility::State::unknown}, "only report visibility loss once");
    check(hide.Remove(f.game, &record) && states.size() == 2 && states.back() == visibility::State::visible,
          "visibility restored");
    f.game.visibility_disabled = true;
    mv::SetHiddenVisibility(f.game, &record, true);
    check(record.HasHiddenVisibility() && states.size() == 2, "mute reports only");
    f.game.visibility_disabled = false;
    f.vis.EditVisibility(1).AddOutgoingVisibility(0);
    mv::SetHiddenVisibility(f.game, &record, true);
    check(states.size() == 3 && states.back() == visibility::State::visible,
          "owner shares visibility with local player");
    record.SetForfeitHiddenVisibility();
    check(hide.Initialize() && hide.Apply(f.game, &record) && hide.Remove(f.game, &record)
          && record.hidden_visibility && !turn.movement.hidden_visibility, "forfeit persists");
    f.unchanged_rng();
}

void sight() {
    Sight f;
    auto& unit = *f.grants.Create(0, 0x10002);
    unit.operations.location = {5, 4};
    f.defs.terrains = {{.hash = 1, .sight_through_modifier = 2}};
    f.defs.features = {{.hash = 2, .sight_through_modifier = 2}};
    f.tiles.plots.at(f.map.GetPlotIndex(4, 4)).terrain = 0;
    f.tiles.plots.at(f.map.GetPlotIndex(6, 4)).feature = 0;
    const auto& view = f.vis.GetVisibility(0);
    mv::AdjustUnitSeeHidden hidden;
    check(hidden.Initialize() && !hidden.see_hidden && hidden.Apply(f.sight, unit)
          && unit.vision.see_hidden == 0, "false argument still grants detection");
    mv::AdjustUnitSight range;
    check(range.Initialize(767) && range.Apply(f.sight, unit) && unit.sight == 2
          && !view.IsVisible(3, 4) && !view.IsVisible(7, 4)
          && view.IsLayerVisible({5, 6}, f.vis.GetHiddenVisibilityLayerID(0)), "blocked range and detection");
    mv::AdjustUnitSeeThroughFeatures features;
    mv::AdjustUnitSeeThroughTerrain terrain;
    check(features.Initialize(true) && features.Apply(f.sight, unit) && view.IsVisible(7, 4)
          && !view.IsVisible(3, 4), "see through feature");
    check(terrain.Initialize(true) && terrain.Apply(f.sight, unit) && view.IsVisible(3, 4),
          "see through terrain");
    check(terrain.Remove(f.sight, unit) && !view.IsVisible(3, 4) && features.Remove(f.sight, unit)
          && !view.IsVisible(7, 4), "remove both sight overrides");
    check(hidden.Remove(f.sight, unit) && unit.vision.see_hidden == -1 && range.Remove(f.sight, unit)
          && unit.GetSightPlots().empty() && !view.IsVisible(5, 4), "withdraw sight");
    check(range.Initialize(-1) && range.Apply(f.sight, unit) && !unit.GetSightRange(),
          "negative result rejected by sight manager");
    f.unchanged_rng();
}

void portals() {
    Fixture f;
    plot_yield::Definitions defs{};
    plot_yield::Rules tiles{f.map, defs};
    const auto* mountain = f.map.GetPlot(center);
    tiles.plots.at(mountain->index).terrain = 2;
    const auto* coast = f.map.GetAdjacentPlot(center, 0);
    const auto* peak = f.map.GetAdjacentPlot(center, 1);
    const auto* land = f.map.GetAdjacentPlot(center, 2);
    const auto* opposite = f.map.GetAdjacentPlot(center, 5);
    tiles.plots.at(coast->index).terrain = 15;
    tiles.plots.at(peak->index).terrain = 8;
    const routes::Area area{.mountains = true};
    routes::Manager routes{f.map, {[&](const auto&) { return &area; }}};
    routes.Initialize(f.map, [](auto) {});
    mv::AddMountainPortal portal{tiles, routes};
    portal.AddAt(center, *coast);
    portal.AddAt(center, *peak);
    check(!routes.GetIndexedPortal(0), "water and mountains cannot be entrances");
    portal.AddAt(center, *land);
    check(routes.GetPortalAtPlot(land)->HasSourceAt(center), "source stored at neighboring entrance");
    tiles.plots.at(land->index).terrain = 2;
    portal.RemoveAt(center, *land);
    check(routes.GetPortalAtPlot(land), "removal skips current mountain");
    tiles.plots.at(land->index).terrain = 15;
    portal.RemoveAt(center, *land);
    check(!routes.GetPortalAtPlot(land), "removal includes water");
    tiles.plots.at(land->index).terrain = 0;
    check(!portal.Apply({}) && !routes.GetIndexedPortal(0) && !portal.Apply(center)
          && routes.GetIndexedPortal(3) && !routes.GetIndexedPortal(4)
          && !routes.GetPortalAtPlot(coast) && !routes.GetPortalAtPlot(peak), "four eligible entrances");
    mv::PathQueries queries;
    routes.BindExits(queries);
    const auto exits = queries.portal_exits(land->location);
    check(std::ranges::find(exits, opposite->location) != exits.end(), "new link available to pathfinder");
    check(!portal.Remove({}) && routes.GetPortalAtPlot(land) && !portal.Remove(center)
          && queries.portal_exits(land->location).empty() && !routes.GetIndexedPortal(0),
          "removal updates bound path query");
    f.unchanged_rng();
}

void yields() {
    Fixture f;
    auto& unit = *f.grants.InitUnit(0, warrior, center);
    plot_yield::Definitions defs{};
    defs.types = {0, 1, 2, 3, 4, 5};
    defs.features = {{.hash = 1}, {.hash = 2, .natural_wonder = true}};
    plot_yield::Rules tiles{f.map, defs};
    mv::UnitYield world{f.grants, tiles};
    auto& treasury = f.grants.State(0).treasury;
    auto& origin = tiles.plots.at(f.map.GetPlotIndex(center));
    const auto adjacent = [&](int dir) -> auto& {
        return tiles.plots.at(f.map.GetAdjacentPlot(center, dir)->index);
    };
    origin.feature = 1;
    adjacent(1).feature = 1;
    std::vector<int> signals;
    treasury.gold_signal = [&](int player, int whole) {
        check(player == 0, "grant owner");
        signals.push_back(whole);
        if (signals.size() == 1) adjacent(0).feature = 1;
        if (signals.size() == 2) adjacent(1).feature = 0;
    };
    mv::GrantUnitFeatureYield feature;
    check(feature.Initialize(1, 2, 511) && feature.amount == 1 && !feature.Apply(world, unit)
          && !feature.Remove(unit) && signals == std::vector{1, 2} && treasury.GetGoldBalance() == 512,
          "grant center first then read adjacent features in direction order");
    origin.terrain = adjacent(5).terrain = 3;
    adjacent(4).terrain = 3;
    mv::GrantUnitTerrainYield terrain;
    check(terrain.Initialize(3, 2, 512) && !terrain.Apply(world, unit) && !terrain.Remove(unit)
          && signals == std::vector{1, 2, 4, 6, 8}, "one grant per matching terrain");
    adjacent(2).feature = 1;
    mv::GrantUnitNaturalWonderYield wonder;
    check(wonder.Initialize(2, -1) && wonder.amount == -1 && !wonder.SupportsRemove()
          && !wonder.Apply(world, unit) && !wonder.Remove(unit) && treasury.GetGoldBalance() == 5 * 256
          && signals == std::vector{1, 2, 4, 6, 8, 7, 6, 5}, "each natural wonder tile counts");
    const initialization::StartingUnit missing{-1, 0, 0};
    check(!feature.Apply(world, missing) && !terrain.Apply(world, missing)
          && !wonder.Apply(world, missing) && signals.size() == 8, "owner veto precedes plot lookup");
    unit.operations.location = {1, 0};
    for (auto& tile : tiles.plots) tile.terrain = 3;
    check(!terrain.Apply(world, unit) && signals.size() == 13, "skip missing neighbors at map edge");
    check(feature.Initialize() && feature.feature == -1 && feature.yield == -1
          && terrain.Initialize() && terrain.terrain == -1 && terrain.amount == 0
          && wonder.Initialize() && wonder.yield == -1, "default inputs still initialize");
    f.unchanged_rng();
}

} // namespace

int main() {
    try {
        mobility();
        immunity();
        terrain_costs();
        concealment();
        sight();
        portals();
        yields();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameEffects::Effects::AddMountainPortal
// XP2 test 0x24372c0
void test_0x24372c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24372c0";
}
// XP2 test 0x25e1e40
void test_0x25e1e40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25e1e40";
}
// XP2 test 0x23cc990
void test_0x23cc990() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23cc990";
}
// XP2 test 0x23cc9a0
void test_0x23cc9a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23cc9a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustEmbarkedUnitMovement
// XP2 test 0x2431ac0
void test_0x2431ac0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431ac0";
}
// XP2 test 0x2487470
void test_0x2487470() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2487470";
}
// XP2 test 0x234b4e0
void test_0x234b4e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234b4e0";
}
// XP2 test 0x234b4f0
void test_0x234b4f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234b4f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitAttackAndMove
// XP2 test 0x2432b90
void test_0x2432b90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432b90";
}
// XP2 test 0x24b0680
void test_0x24b0680() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24b0680";
}
// XP2 test 0x2355330
void test_0x2355330() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2355330";
}
// XP2 test 0x2355340
void test_0x2355340() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2355340";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitExertZoc
// XP2 test 0x2432f10
void test_0x2432f10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432f10";
}
// XP2 test 0x24b7cf0
void test_0x24b7cf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24b7cf0";
}
// XP2 test 0x23573d0
void test_0x23573d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23573d0";
}
// XP2 test 0x23573e0
void test_0x23573e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23573e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitHiddenVisibility
// XP2 test 0x2433140
void test_0x2433140() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2433140";
}
// XP2 test 0x24bd2f0
void test_0x24bd2f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24bd2f0";
}
// XP2 test 0x2358680
void test_0x2358680() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2358680";
}
// XP2 test 0x2358690
void test_0x2358690() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2358690";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitIgnoreTerrainCost
// XP2 test 0x2433200
void test_0x2433200() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2433200";
}
// XP2 test 0x24bf330
void test_0x24bf330() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24bf330";
}
// XP2 test 0x2358c00
void test_0x2358c00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2358c00";
}
// XP2 test 0x2358c10
void test_0x2358c10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2358c10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitIgnoreZoc
// XP2 test 0x2433220
void test_0x2433220() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2433220";
}
// XP2 test 0x24bf8a0
void test_0x24bf8a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24bf8a0";
}
// XP2 test 0x2359240
void test_0x2359240() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2359240";
}
// XP2 test 0x2359250
void test_0x2359250() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2359250";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitMoveAndAttack
// XP2 test 0x2433330
void test_0x2433330() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2433330";
}
// XP2 test 0x24c1e40
void test_0x24c1e40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24c1e40";
}
// XP2 test 0x23598d0
void test_0x23598d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23598d0";
}
// XP2 test 0x23598e0
void test_0x23598e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23598e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitSeaMovement
// XP2 test 0x2433640
void test_0x2433640() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2433640";
}
// XP2 test 0x24c7ad0
void test_0x24c7ad0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24c7ad0";
}
// XP2 test 0x235b100
void test_0x235b100() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235b100";
}
// XP2 test 0x235b110
void test_0x235b110() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235b110";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitSeeHidden
// XP2 test 0x2433660
void test_0x2433660() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2433660";
}
// XP2 test 0x24c8030
void test_0x24c8030() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24c8030";
}
// XP2 test 0x235b220
void test_0x235b220() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235b220";
}
// XP2 test 0x235b230
void test_0x235b230() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235b230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitSeeThroughFeatures
// XP2 test 0x2433680
void test_0x2433680() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2433680";
}
// XP2 test 0x24c8590
void test_0x24c8590() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24c8590";
}
// XP2 test 0x235b2e0
void test_0x235b2e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235b2e0";
}
// XP2 test 0x235b2f0
void test_0x235b2f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235b2f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitSeeThroughTerrain
// XP2 test 0x24336a0
void test_0x24336a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24336a0";
}
// XP2 test 0x24c8af0
void test_0x24c8af0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24c8af0";
}
// XP2 test 0x235b3b0
void test_0x235b3b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235b3b0";
}
// XP2 test 0x235b3c0
void test_0x235b3c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235b3c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitSight
// XP2 test 0x24336c0
void test_0x24336c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24336c0";
}
// XP2 test 0x24c9050
void test_0x24c9050() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24c9050";
}
// XP2 test 0x235b480
void test_0x235b480() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235b480";
}
// XP2 test 0x235b490
void test_0x235b490() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235b490";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity
// XP2 test 0x24337c0
void test_0x24337c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24337c0";
}
// XP2 test 0x24cab60
void test_0x24cab60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24cab60";
}
// XP2 test 0x235bd10
void test_0x235bd10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235bd10";
}
// XP2 test 0x235bd20
void test_0x235bd20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235bd20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitValidTerrain
// XP2 test 0x2436660
void test_0x2436660() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436660";
}
// XP2 test 0x2596e50
void test_0x2596e50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2596e50";
}
// XP2 test 0x23a9cd0
void test_0x23a9cd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a9cd0";
}
// XP2 test 0x23a9ce0
void test_0x23a9ce0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a9ce0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantUnitFeatureYield
// XP2 test 0x2434970
void test_0x2434970() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2434970";
}
// XP2 test 0x24f0510
void test_0x24f0510() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24f0510";
}
// XP2 test 0x236dd80
void test_0x236dd80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x236dd80";
}
// XP2 test 0x236dd90
void test_0x236dd90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x236dd90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantUnitNaturalWonderYield
// XP2 test 0x24349b0
void test_0x24349b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24349b0";
}
// XP2 test 0x24f0fd0
void test_0x24f0fd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24f0fd0";
}
// XP2 test 0x236e390
void test_0x236e390() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x236e390";
}
// XP2 test 0x236e3a0
void test_0x236e3a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x236e3a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantUnitTerrainYield
// XP2 test 0x24349d0
void test_0x24349d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24349d0";
}
// XP2 test 0x24f1530
void test_0x24f1530() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24f1530";
}
// XP2 test 0x236e590
void test_0x236e590() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x236e590";
}
// XP2 test 0x236e5a0
void test_0x236e5a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x236e5a0";
}
#endif // XP2 scaffold
