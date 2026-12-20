#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/AI/Planning/PlotsOnly.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "Simulation/Movement/Player.hpp"
#include "Simulation/Movement/Reporter.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"

#include <bit>
#include <functional>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <thread>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace {

using namespace Simulation::Movement;
using Limits = std::numeric_limits<std::int32_t>;

void Check(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

GameCore::Rules::Movement::Instance PlainStep() {
    GameCore::Rules::Movement::Instance step{{1, 2, 2, 2}, {44, 26, true, false}, {}, {}, {}, true, false, false,
              {2, 768, 512}};
    step.from.location = {0, 3};
    step.to.location = {43, 3};
    step.to.terrain_cost = 1;
    return step;
}

PathSearch PlainSearch() {
    PathSearch search{{44, 26, true, false}, {0, 3}, {43, 3}, 0, 5, 2, -1,
                      true, false, false, true, false, 1, 512, 4, {}};
    search.base_moves = {4, 0, 2, 0, 0};
    auto& q = search.queries;
    q.visible = q.revealed = [](auto) { return true; };
    q.water = q.mountain = q.impassable = [](auto) { return false; };
    q.placement = [](auto, auto flags) { Check(flags == 1, "cache placement"); return 1; };
    q.friendly_count = [](auto p) { return p.x == 0 ? 1u : 0u; };
    q.occupants = [](auto) { return PathOccupants{-1, {}, false, false}; };
    q.feature = [](auto) { return std::nullopt; };
    q.edge = [](auto from, auto to) {
        auto step = PlainStep();
        step.from.location = from;
        step.to.location = to;
        return step;
    };
    q.slowed_by_zoc = q.renewal_zoc = [](auto, auto) { return false; };
    q.plot_owner = [](auto) { return -1; };
    return search;
}

struct Board {
    Simulation::Map::LiveCityMap map{5, 5, true, false};
    Player player, foreign, third;
    Unit& actor = player.units[1];
    Unit& other = foreign.units[1];
    Unit& friend_unit = player.units[2];
    Unit& rival = third.units[1];
    GameCore::Formation::Instance& group = player.formations[1];
    GameCore::Rules::Players::Shared::Instance rules{map, group, player.units, 0, 3};
    std::array<Plot, 25> tiles{};
    Plot& origin = tiles[10];
    Plot& target = tiles[14];
    std::vector<const Unit*> list{};
    const Unit* dead = nullptr;
    bool hidden = false, seen = true;
    int visits = 0;

    Board() {
        for (int i = 0; i < 25; ++i) {
            tiles[i].location = map.GetPlotXY(i);
            tiles[i].terrain = 1;
        }
        group.members = {1};
        actor.owner = actor.original_owner = 0;
        other.owner = other.original_owner = 1;
        rival.owner = rival.original_owner = 2;
        friend_unit.owner = 0;
        actor.layer = 3;
        actor.domain = 2;
        actor.type = other.type = rival.type = 0;
        friend_unit.type = 1;
        rules.definitions[0] = {"FOOT", 10, 5};
        rules.definitions[1] = {"SUPPORT", 10, 6};
        rules.relations = {3, {-1, -1, -1}, {-1, -1, -1}, {false, false, false}};
        rules.players[0].player = &player;
        rules.players[1].player = &foreign;
        rules.players[2].player = &third;
        for (auto& [id, state] : rules.players) {
            state.valid = state.alive = state.visibility = true;
            state.blocked_entry = {false, false};
        }
        rules.plot = [&](auto pos) -> const Plot& { return tiles.at(map.GetPlotIndex(pos)); };
        rules.occupants = [&](auto pos, auto layer) -> Occupants {
            ++visits;
            return pos == target.location && layer == 3 ? Occupants{list} : Occupants{};
        };
        rules.location = [&](const Unit& u) { return &actor == &u ? origin.location : target.location; };
        rules.delayed_death = [&](const Unit& u) { return &u == dead; };
        rules.visible = [&](auto, auto) { return seen; };
        rules.hidden_visible = [&](auto, auto) { return hidden; };
    }
};

void CheckIgnoreCost() {
    Board b;
    auto& g = b.group;
    auto& units = b.player.units;
    g.members = {99};
    Check(g.GetIgnoreCost(units), "missing members leave all-ignoring result set");
    g.members = {1, 99, 2, 1};
    b.friend_unit.ignore_terrain_cost = true;
    b.actor.ignore_terrain = {true};
    b.actor.escort_mobility = true;
    Check(!b.actor.GetIgnoreTerrainCost() && b.actor.HasEscortMobility() &&
          b.friend_unit.GetIgnoreTerrainCost() && !b.friend_unit.HasEscortMobility() &&
          !g.GetIgnoreCost(units), "unindexed cost ignore is separate and must belong to escort");
    b.friend_unit.escort_mobility = true;
    Check(g.GetIgnoreCost(units), "ignoring escort overrides earlier non-ignoring member");
    b.actor.escort_mobility = b.friend_unit.escort_mobility = false;
    b.actor.ignore_terrain_cost = true;
    Check(g.GetIgnoreCost(units), "all members ignore without an escort");
}

void CheckFormationControl() {
    Board b;
    auto& g = b.group;
    auto& rules = b.rules;
    g.members = {99, 1, 2};
    b.friend_unit.religion = 12;
    g.domain = 4;
    g.ignores_zoc = true;
    Check(g.GetDomain() == 4 && g.IgnoresZOC() && g.GetReligionType(rules.units()) == -1,
          "first resolved member determines religion even when unconverted");
    b.actor.religion = 3;
    Check(g.GetReligionType(rules.units()) == 3 && rules.GetLocationLayer(b.origin.location) == 3,
          "resolved first religion and layer");
    int calls = 0;
    rules.unit_layer = [&](int owner, Id id, auto pos) {
        ++calls;
        Check(owner == 0 && id == 99 && pos == b.origin.location, "layer uses first ID even if unresolved");
        return 7;
    };
    Check(rules.GetLocationLayer(b.origin.location) == 7 &&
          rules.GetLocationLayer({-9999, 1}) == -1, "invalid formation plot suppresses layer lookup");
    g.members.clear();
    Check(rules.GetLocationLayer(b.origin.location) == -1 && calls == 1 &&
          g.GetReligionType(rules.units()) == -1, "empty group has neither layer nor religion");
}

void CheckImprovementControl() {
    Board b;
    auto& r = b.rules;
    auto& t = b.target;
    const auto center = b.origin.location;
    bool found = false;
    const auto check = [&] { r.CheckImprovementZOC(found, 0, center, t.location); };
    check();
    t.improvement = 5;
    check();
    t.improvement_owner = 1;
    check();
    r.relations.war_types[2] = 0;
    check();
    Check(!found, "missing improvement, owner, war or definition never controls");
    r.improvements[5] = {9, -1};
    check();
    Check(!found, "neighbor reads signed adjacent property only");
    r.improvements[5] = {{}, 3};
    r.CheckImprovementZOC(found, 0, t.location, t.location);
    t.improvement_pillaged = true;
    check();
    Check(!found, "absent center property and pillaged neighbor");
    t.improvement_pillaged = false;
    check();
    Check(found && r.IsInEnemyZOC(0, 2, -1, {center, 0}, b.map.GetPlot(t.location), false) && b.visits == 0,
          "adjacent improvement uses improvement owner and overrides destination exception");
    r.improvements[5] = {1, 0};
    Check(r.IsInEnemyZOC(0, 2, -1, {t.location, 3}, nullptr, false) && !b.visits,
          "radius one includes center before district and unit queries");
    r.plot = {};
    check();
    Check(found, "subsequent improvement callbacks do not read the plot");
}

void CheckUnitControl() {
    Board b;
    auto& r = b.rules;
    auto& enemy = b.other;
    const auto center = b.origin.location;
    const auto exception = b.target.location;
    const auto slowed = [&](bool full = false) {
        return r.IsInEnemyZOC(0, 2, 8, {center, 0}, b.map.GetPlot(exception), full);
    };
    Check(TurnAround(-1) == -1 && TurnAround(6) == -1 && TurnAround(0) == 3 &&
          TurnAround(5) == 2 && TurnAround(4) == 1, "opposite direction with invalid sentinels");
    enemy.embarked = true;
    Check(!r.ExertsZOC(enemy), "embarkation bypasses exertion flag");
    enemy.embarked = false;
    r.zoc = [&](const Unit& u) { return &u == &enemy; };
    Check(r.ExertsZOC(enemy) && !r.ExertsZOC(b.actor), "live exertion flag");
    b.list = {nullptr, &b.actor, &enemy};
    r.occupants = [&](auto pos, int layer) -> Occupants {
        return pos == exception && layer == 0 ? Occupants{b.list} : Occupants{};
    };
    Check(!slowed(true), "ordinary layer checks war before health");
    r.relations.war_types[2] = 0;
    r.dead = [](const auto&) { return true; };
    r.delayed_death = {};
    Check(!slowed(true), "dead unit skips delayed death");
    r.dead = [](const auto&) { return false; };
    b.dead = &enemy;
    r.delayed_death = [&](const auto& u) { return &u == b.dead; };
    Check(!slowed(true), "delayed death excludes controller");
    b.dead = nullptr;
    Check(!slowed(true), "domain mismatch");
    enemy.domain = 2;
    enemy.hidden_visibility = true;
    Check(!slowed(true), "cannot detect hidden controller");
    b.hidden = true;
    b.seen = false;
    Check(!slowed(true), "hidden layer alone insufficient");
    b.seen = true;
    r.definitions[0].team_visibility = true;
    Check(!slowed(true), "owner-only controller");
    r.definitions[0].team_visibility = false;
    Check(slowed(true) && !slowed() && r.IsInEnemyZOC(0, 2, 8, {center, 0}, nullptr, false),
          "visible enemy across seam controls unless it is the destination with room to stop");
    b.target.river_crossings = 1 << 4;
    Check(slowed(true), "uses reversed direction on neighboring plot");
    b.target.river_crossings = 1 << 1;
    Check(!slowed(true), "river blocks unit");
    b.target.city = true;
    Check(slowed(true), "city projects unit control across river");
    b.target.city = false;
    b.target.district = PlacementDistrict{.owner = 1, .defensible = true};
    Check(!slowed(true), "district owner does not replace plot owner");
    b.target.owner = 1;
    b.seen = false;
    Check(slowed(true) && !slowed(), "unseen defensible district precedes river and unit gates");
    auto& earlier = b.tiles[b.map.GetAdjacentPlot(center, 0)->index];
    earlier.owner = 1;
    earlier.district = b.target.district;
    Check(!slowed(), "later excepted district cancels earlier control");
    b.target.district.reset();
    b.target.river_crossings = 0;
    Check(slowed(), "invisible exception cannot cancel earlier district");
    b.seen = true;
    Check(!slowed(), "later visible excepted unit cancels earlier control");
}

void CheckLayeredControl() {
    using namespace Simulation::Initialization;
    Board b;
    auto& r = b.rules;
    const auto center = b.origin.location;
    const auto west = b.target.location;
    const auto* dest = b.map.GetPlot(west);
    Check(!GameCore::Formation::Movement::ConsumesAllMoves(&b.group, b.map.GetPlot(center), dest, dest) &&
          !GameCore::Formation::Movement::CostsOnlyOne(&b.group, b.map.GetPlot(center), dest, dest) &&
          !GameCore::Formation::Movement::ConsumesAllMoves(nullptr, nullptr, nullptr, nullptr) &&
          !GameCore::Formation::Movement::CostsOnlyOne(nullptr, nullptr, nullptr, nullptr), "formation cost overrides");

    GameCore::Map::UnitContainer grid;
    grid.Initialize(5, 5);
    grid.AddUnit({PlayerTypes(0), 1, ComponentID::UNIT}, center, 0, b.map);
    grid.AddUnit({PlayerTypes(1), 1, ComponentID::UNIT}, west, 3, b.map);
    std::map<const Unit*, GameCore::Unit::Instance> records{
        {&b.actor, GameCore::Unit::Instance{0, 0, 1}}, {&b.other, GameCore::Unit::Instance{1, 0, 1}}};
    records.at(&b.actor).operations.location = center;
    auto& controller = records.at(&b.other);
    controller.operations.location = west;
    b.other.domain = b.group.domain = 2;
    b.other.religion = 9;
    GameCore::Map::Player::Visibility::Instance sight;
    sight.Initialize(nullptr, 0, 5, 5, true, false);
    r.visible = [&](auto observer, auto pos) {
        return observer == sight.GetPlayerID() && sight.IsVisible(pos);
    };
    r.location = [&](const Unit& unit) { return records.at(&unit).GetLocation(); };
    r.dead = [&](const Unit& unit) { return records.at(&unit).health.IsDead(); };
    r.delayed_death = [&](const Unit& unit) { return records.at(&unit).operations.IsDelayedDeath(); };
    r.zoc = [&](const Unit& unit) { return records.at(&unit).zoc; };
    r.unit_layer = [&](auto owner, auto id, auto p) {
        return grid.GetUnitLayerID({PlayerTypes(owner), id, ComponentID::UNIT}, p.x, p.y);
    };
    r.occupants = [&](auto pos, int layer) -> Occupants {
        b.list.clear();
        for (const auto& key : grid.GetUnitsByIndex(pos, grid.GetLayerIDIndex(layer))) {
            const auto& units = r.players.at(int(key.GetOwner())).player->units;
            const auto it = units.find(key.GetID());
            b.list.push_back(it == units.end() ? nullptr : &it->second);
        }
        return b.list;
    };
    const GameCore::LayeredPlotCoord religious{center, 3};
    const auto none = Simulation::PlotCoord::Default();
    Check(!r.IsInEnemyZOC(0, 2, 8, religious, none, false), "unseen religious controller");
    sight.SetGroupVisibilityCount(Simulation::Visibility::combined, dest->index, 1);
    Check(grid.GetLayerIDIndex(3) == 1 && r.IsInEnemyZOC(0, 2, 8, religious, none, false) &&
          !r.IsInEnemyZOC(0, 2, 9, religious, none, false) &&
          !r.IsInEnemyZOC(0, 2, 8, {center, 1}, none, false), "religion uses ID, not layer index");
    const Simulation::PlotCoord wrapped{-1, west.y};
    Check(!r.IsInEnemyZOC(0, 2, 8, religious, wrapped, false) &&
          r.IsInEnemyZOC(0, 2, 8, religious, wrapped, true) &&
          r.IsInEnemyZOC(0, 2, 8, religious, Simulation::PlotCoord{west.x, -1}, false),
          "wrapped exception, full stack and off-map destination");
    const auto detached = *dest;
    Check(r.IsInEnemyZOC(0, 2, 8, religious, &detached, false), "exception compares plot identity");

    grid.RemoveUnit({PlayerTypes(1), 1, ComponentID::UNIT}, west, 3);
    grid.AddUnit({PlayerTypes(1), 1, ComponentID::UNIT}, west, 0, b.map);
    r.relations.war_types[2] = 0;
    controller.SetExertsZOC(true);
    Check(!r.IsInEnemyZOC(0, 2, 8, religious, none, false), "layer change removes control");
    auto edge = PlainStep();
    edge.from.location = b.map.GetAdjacentPlot(center, 1)->location;
    edge.to.location = center;
    const auto cost = [&] {
        return edge.MovementCost(r.IsSlowedByZOC(center, center, west));
    };
    Check(cost() == 512, "live friendly stack removes the destination exception");
    r.plot_unit_limit = 2;
    Check(cost() == 256, "room for a stop restores ordinary cost");
    r.plot_unit_limit = 1;
    controller.health.damage = controller.health.max_damage;
    Check(cost() == 256, "dead controller does not slow movement");
}

void CheckSlowingQueries() {
    Board b;
    auto& r = b.rules;
    auto& group = b.group;
    auto& other = b.other;
    group.domain = other.domain = 2;
    b.actor.religion = 8;
    other.religion = 9;
    other.embarked = true;
    b.list = {&other};
    r.dead = [](auto&) { return false; };
    const auto to = b.origin.location;
    const auto dest = b.target.location;
    const auto live = [&] { return r.IsSlowedByZOC(to, to, {}); };
    Check(live(), "religious layer ignores war and exertion");
    other.religion = 8;
    Check(!live(), "same religion");
    other.religion = 9;
    other.owner = 0;
    Check(!live(), "own unit of another religion");
    other.owner = 1;
    other.domain = 1;
    Check(!live(), "religious layer still requires matching domain");
    other.domain = 2;
    std::vector<const Unit*> friends{&b.actor};
    r.occupants = [&](auto pos, int layer) -> Occupants {
        ++b.visits;
        if (layer != 3) return {};
        if (pos == to) return friends;
        return pos == dest ? Occupants{b.list} : Occupants{};
    };
    Check(r.IsSlowedByZOC(to, to, dest), "unadjusted friendly count includes moving unit at origin");
    r.plot_unit_limit = 2;
    Check(!r.IsSlowedByZOC(to, to, dest), "below limit exception lets unit stop");
    PathSearch s = PlainSearch();
    s.origin = to;
    s.destination = dest;
    r.BindPath(s);
    s.queries.is_automated = [](auto) { return false; };
    s.PathInitialize({&group, r.units(), 0, -1, true, 2});
    Check(!r.IsSlowedByZOC(to, dest, s) && s.layer == 3 && s.religion == 8 &&
          !s.queries.slowed_by_zoc(dest, to) && !s.queries.renewal_zoc(dest, to),
          "both path queries use final destination for exception");
    r.plot_unit_limit = 1;
    Check(r.IsSlowedByZOC(to, dest, s), "renewal uses current global limit");
    r.layer = 0;
    b.actor.religious_strength = other.religious_strength = 5;
    Check(s.queries.friendly_count(to) == 1 && s.queries.occupants(dest).enemy_unit,
          "path occupancy retains layer selected during initialization");
    b.actor.religion = 9;
    group.domain = 1;
    group.ignores_zoc = true;
    b.visits = 0;
    Check(!live() && !s.queries.slowed_by_zoc(dest, to) && !b.visits,
          "live immunity precedes any occupancy query");
    Check(s.queries.renewal_zoc(dest, to) && b.visits > 0,
          "renewal reads cached domain, layer, religion and immunity");
    GameCore::Pathfinder::WorkingNode parent{1, 2, nullptr, 0, 1}, child{0, 2};
    parent.cache.revealed = true;
    s.base_moves[2] = 3;
    s.CalculateMovementPoints(&parent, child);
    Check(s.last.turn == 2 && s.last.cost_q8 == 768 && !s.last.remaining_q8,
          "renewed preview consumes the cached ZOC minimum despite live immunity");
    s.ignores_zoc = true;
    r.occupants = {};
    Check(!r.IsSlowedByZOC(to, {}, s), "cached immunity bypasses occupancy");
}

void CheckPlacementRelations() {
    Board b;
    auto& r = b.rules;
    auto& d = r.relations;
    auto& a = r.players.at(0);
    auto& second = r.players.at(1);
    d.war_types = {0, -1, -2};
    Check(d.IsAtWar(0, 2) && d.IsAtWar(2, 0) && d.IsAtWar(1, 0) && !d.IsAtWar(2, 1)
        && !d.IsAtWar(-1, -1), "reverse triangular war types and equal-player exemption");
    Check(r.IsAtWarWith(0, 1) && !r.IsAtWarWith(0, -1), "living target");
    second.alive = false;
    Check(!r.IsAtWarWith(0, 1) && r.IsAtWarWith(1, 0), "only target has to be alive");
    second.player = nullptr;
    Check(!r.IsAtWarWith(0, 1) && !r.AreOnSameTeam(1, 1), "missing valid player");
    second.player = &b.foreign;
    Check(r.AreOnSameTeam(1, 1) && !r.AreOnSameTeam(0, 1), "distinct no-team players");
    second.team = a.team = 4;
    Check(r.AreOnSameTeam(0, 1), "same valid team");

    second.open_borders_from[0] = 1;
    Check(!r.HasOpenBordersFrom(0, 1) && r.HasOpenBordersFrom(1, 0), "directed borders");
    d.permanent[2] = true;
    Check(!d.IsPermanentlyAllied(0, 0) && d.IsPermanentlyAllied(1, 0)
          && r.HasOpenBordersFrom(0, 1), "permanent alliance grants entry");
    d.permanent.clear();
    d.alliance_types[2] = 0;
    Check(!d.IsAllied(1, 1) && d.IsAllied(1, 0) && r.HasOpenBordersFrom(0, 1),
          "ordinary alliance precedes permanent lookup");
    d.alliance_types.clear();
    a.open_borders_from[1] = -2;
    Check(r.HasOpenBordersFrom(0, 1), "negative count bypasses alliances");
    second.blocked_entry[1] = true;
    Check(second.IsBlockedEntry(1) && !second.IsBlockedEntry(0), "unit definition index block");
}

void CheckEmbarkGrants() {
    Board b;
    auto& r = b.rules;
    auto& u = b.actor;
    auto& a = r.players.at(0);
    r.unlock_embarkation = true;
    u.domain = 0;
    Check(!r.CanEmbark(u) && r.CanEmbark(0, 99), "naval veto before global unlock");
    b.player.civilization_level = 0xd959ec24;
    u.domain = 2;
    Check(!r.CanEmbark(u), "barbarian veto before global unlock");
    b.player.civilization_level = 0;
    r.unlock_embarkation = false;
    b.player.AddEmbarkUnitPass(-1);
    b.player.AddEmbarkUnitPass(99);
    b.player.AddEmbarkUnitPass(7);
    b.player.AddEmbarkUnitPass(99);
    Check(b.player.embark_passes == std::vector{99, 7, 99}, "skip only the invalid type and retain duplicates");
    b.player.RemoveEmbarkUnitPass(99);
    b.player.RemoveEmbarkUnitPass(6);
    Check(b.player.embark_passes == std::vector{7, 99} && r.CanEmbark(0, 99), "stable removal of first occurrence");
    b.player.RemoveEmbarkUnitPass(99);
    Check(!r.CanEmbark(0, 99), "last pass removed");
    b.player.embark_passes = {-1, 99};
    b.player.RemoveEmbarkUnitPass(-1);
    Check(b.player.HasEmbarkUnitPass(-1) && !b.player.HasEmbarkUnitPass(0) && r.CanEmbark(0, 99)
        && !r.CanEmbark(0, 100), "pass precedes definition");
    r.technologies = {{3, true, {}}, {5, false, "foot"}, {8, false, {}}};
    r.civics = {{4, false, "FOOT"}, {6, true, {}}};
    std::vector<int> queries;
    a.has_tech = [&](int id) { queries.push_back(id); return id != 3; };
    a.has_civic = [&](int id) { queries.push_back(-id); return true; };
    Check(r.CanEmbark(u) && queries == std::vector{3, 5, 8, -4},
          "acquired exact unit name and early civic exit");
    r.technologies[1].all = true;
    queries.clear();
    Check(r.CanEmbark(u) && queries == std::vector{3, 5}, "technology before civic");
    r.technologies.clear();
    r.civics.clear();
    u.original_owner = 1;
    b.foreign.embark_passes = {0};
    r.players.at(1).valid = false;
    Check(!r.CanEmbark(u), "invalid original owner");
    r.players.at(1).valid = true;
    Check(r.CanEmbark(u), "original owner pass");
}

void CheckStacking() {
    Board b;
    auto& r = b.rules;
    Check(!GameCore::Rules::Players::Shared::Instance::CanShareLocation(&b.actor, &b.friend_unit) &&
          !GameCore::Rules::Players::Shared::Instance::CanShareLocation(&b.actor, &b.actor) && !GameCore::Rules::Players::Shared::Instance::CanShareLocation(nullptr, nullptr),
          "constant sharing gate");
    Check(GameCore::Rules::Players::Shared::Instance::Validate(&b.actor, false) == 1 && GameCore::Rules::Players::Shared::Instance::Validate(nullptr, true) == 1 &&
          GameCore::Rules::Players::Shared::Instance::ValidateRange(&b.actor, 1, true) == 1 &&
          GameCore::Rules::Players::Shared::Instance::ValidateRange(nullptr, INT32_MIN, false) == 1 && !b.visits,
          "validation helpers accept without a placement search");
    auto& first = r.definitions.at(0);
    auto& second = r.definitions.at(1);
    Check(!AreSameFormationClass(&first, &second) && !AreSameFormationClass(nullptr, &first)
        && !r.AreTheSameType(0, 2) && !r.AreUnitsOfSameType(b.actor, b.friend_unit, false),
        "missing and unequal formation classes");
    second.formation_class_hash = first.formation_class_hash;
    second.domain_hash = 0x44c22cdb;
    Check(AreSameFormationClass(&first, &second) && r.AreTheSameType(0, 1)
        && r.AreUnitsOfSameType(b.friend_unit, b.actor, true), "wildcard in either direction");
    first.domain_hash = 0x5397d46f;
    Check(!r.AreTheSameType(0, 1) && !r.AreTheSameType(1, 0), "excluded domain");
    first.domain_hash = second.domain_hash = 10;
    second.trader = true;
    Check(!r.AreTheSameType(0, 1) && !b.actor.IsCargo(), "trade exclusion and cargo stub");
    second.trader = false;
    second.formation_class_hash = 6;
    b.list = {nullptr, &b.actor, &b.friend_unit, &b.friend_unit, &b.other, &b.rival};
    b.group.members = {1, 99, 2, 1};
    std::vector<const Unit*> members{nullptr};
    Check(b.group.GetUnits(b.player.units, members) == 3 &&
          members == std::vector<const Unit*>{&b.actor, &b.friend_unit, &b.actor},
          "formation skips missing and preserves duplicates");
    b.other.type = 1;
    b.rival.type = 99;
    b.dead = &b.friend_unit;
    Check(r.GetFriendlyUnitsOfTypeCount(b.actor, b.list, false) == 3 &&
          r.GetFriendlyUnitsOfTypeCount(b.list, true) == 3, "foreign any type, skip dead member");
    b.dead = &b.other;
    Check(r.GetFriendlyUnitsOfTypeCount(b.list, false) == 4,
          "maximum, no delayed death filter on occupants");
    second.spy = true;
    Check(r.GetFriendlyUnitsOfTypeCount(b.list, false) == 2, "spy candidate excluded");
    second.spy = false;
    r.relations.war_types[0] = 0;
    Check(r.GetFriendlyUnitsOfTypeCount(b.actor, b.list, true) == 2, "enemy excluded");
    b.actor.religious_strength = b.other.religious_strength = 1;
    b.actor.religion = 1;
    Check(r.AreRivalUnits(b.actor, b.other) &&
          r.GetFriendlyUnitsOfTypeCount(b.actor, b.list, false) == 1,
          "different religious rivals excluded for religious member");
    r.players.at(1).team = r.players.at(0).team = 5;
    Check(!r.AreRivalUnits(b.actor, b.other), "team nullifies religious rivalry");
}

void CheckVisibility() {
    Board b;
    auto& r = b.rules;
    auto& u = b.other;
    b.seen = false;
    u.hidden_visibility = true;
    Check(!r.IsUnitVisible(0, &u, 0) && r.IsUnitVisible(0, &u, 0x100),
          "placement bypasses plot visibility");
    b.seen = true;
    Check(!r.IsUnitVisible(0, &u, 0), "hidden unit needs layer visibility");
    r.definitions.at(0).team_visibility = true;
    Check(!r.IsUnitVisible(0, &u, 0x100) && r.IsUnitVisible(1, &u, 0x100),
          "team visibility still restricts owner");
    b.list = {nullptr, &b.actor, &u, &b.rival, &u};
    std::vector<const Unit*> out{nullptr};
    Check(r.GetVisibleOpposingUnits(0, b.list, out) == 1 && out[0] == &b.rival,
          "opposing list strips same owner, missing and hidden entries");
    std::vector<Unit*> residents{nullptr, &b.actor, &u, &b.rival, &u};
    std::vector<Unit*> editable{nullptr};
    Check(!r.GetVisibleOpposingUnits(64, residents, editable) && editable.empty() &&
          r.GetVisibleOpposingUnits(0, residents, editable) == 1 && editable.front() == &b.rival,
          "editable list clears before player validation and filters hidden units");
    b.hidden = true;
    Check(r.GetVisibleOpposingUnits(0, residents, editable) == 3 &&
          editable == std::vector<Unit*>{&u, &b.rival, &u}, "editable list retains aliases and order");
    Check(r.GetVisibleOpposingUnits(0, b.list, out) == 3 && out.front() == &u && out.back() == &u,
          "opposing list preserves order and aliases independently of team visibility");
    bool blocks = true;
    Check(!r.HasEnemyUnit(-1, out) && !r.HasEnemyUnit(0, out) && !r.HasRivalUnit(b.group, out) &&
          !r.HasVisibleEnemyUnit(nullptr, b.list) && !r.HasVisibleEnemyUnit(&b.group, {}),
          "no hostile units before the first rivalry");
    Check(!r.HasVisibleEnemyUnit(nullptr, b.list, &blocks) && blocks &&
          !r.HasVisibleEnemyUnit(&b.group, {}, &blocks) && blocks, "empty lookup preserves output");
    Check(!r.HasEnemyUnit(0, out, &blocks) && !blocks, "peaceful list resets obstruction");
    u.religious_strength = b.actor.religious_strength = 1;
    u.religion = 4;
    blocks = true;
    Check(!r.HasVisibleEnemyUnit(0, {}, &blocks) && !blocks &&
          !r.HasVisibleEnemyUnit(0, b.list) && !r.HasVisibleEnemyUnit(0, b.list, nullptr),
          "player checks reset even empty output and omit religious rivalry");
    const ComponentID ours[]{{PlayerTypes(0), 99, ComponentID::UNIT}, {PlayerTypes(0), 1, ComponentID::UNIT}};
    const ComponentID others[]{{PlayerTypes(3), 1, ComponentID::UNIT}, {PlayerTypes(1), 0x20001, ComponentID::UNIT}};
    Check(!r.HasRivalUnit(b.group, ours) && !r.HasRivalUnit(ours, ours) &&
          r.HasRivalUnit(b.group, others) && r.HasRivalUnit(ours, others),
          "rival lookup skips missing slots and resolves equal unit IDs by owner");
    Check(r.HasRivalUnit(b.group, out) && r.HasVisibleEnemyUnit(&b.group, b.list),
          "visible religious rival without obstruction query");
    Check(r.HasRivalUnit(b.group, out, &blocks) && blocks &&
          r.HasVisibleEnemyUnit(&b.group, b.list, nullptr), "rival obstructs");
    r.relations.war_types[0] = 1;
    Check(r.HasEnemyUnit(0, out) && r.HasVisibleEnemyUnit(&b.group, b.list), "visible civilian enemy");
    Check(r.HasVisibleEnemyUnit(&b.group, b.list, &blocks) && !blocks,
          "war with a civilian suppresses religious fallback");
    b.rival.bombard_combat = 1;
    Check(r.HasEnemyUnit(0, out, &blocks) && blocks, "combat enemy obstructs");
    blocks = false;
    Check(r.HasVisibleEnemyUnit(0, b.list) && r.HasVisibleEnemyUnit(0, b.list, &blocks) && blocks,
          "player queries find visible wartime opposition");
    b.rival.hidden_visibility = true;
    b.hidden = false;
    Check(!r.HasVisibleEnemyUnit(0, b.list) && !r.HasVisibleEnemyUnit(0, b.list, &blocks) && !blocks,
          "hidden opposition excluded before war check");
}

void CheckDefenders() {
    Board b;
    auto& r = b.rules;
    auto& a = b.actor;
    auto& u = b.other;
    auto& v = b.rival;
    const auto pos = b.target.location;
    const auto best = [&](unsigned flags) { return r.GetBestDefender(pos, -1, 0, &a, flags); };
    b.list = {nullptr, &a, &u, &v};
    Check(IsBetterDefenderThan(nullptr, nullptr) && !IsBetterDefenderThan(nullptr, &u)
        && !IsBetterDefenderThan(&v, &u) && best(0x108) == &u && !best(0x100),
        "first tie wins and bit three admits civilians");
    v.combat = 3;
    Check(IsBetterDefenderThan(&v, &u) && best(0x108) == &v && !best(0x109),
          "placement includes non-enemies unless requested");
    b.dead = &v;
    Check(best(0x108) == &u, "delayed death excluded");
    b.dead = nullptr;
    a.religious_strength = u.religious_strength = 2;
    Check(best(0x108) == &u, "religious priority");
    const ComponentID ids[]{{PlayerTypes(1), 88, ComponentID::UNIT}, {PlayerTypes(0), 1, ComponentID::UNIT}, {PlayerTypes(1), 1, ComponentID::UNIT}};
    Check(r.HasReligiousDefender(ids, -1, 0, 0) && !r.HasReligiousDefender(ids, 2, 0, 0) &&
          !r.HasReligiousDefender(ids, 1, 0, 4), "religious owner and movement checks");
    b.seen = false;
    Check(!r.HasReligiousDefender(ids, 1, 0, 0x100) && r.HasReligiousDefender(ids, 1, -1, 0),
          "only an absent observer skips visibility");
    b.seen = true;
    b.dead = &u;
    Check(!r.HasReligiousDefender(ids, -1, 0, 0), "delayed death and own unit skipped");
    b.dead = nullptr;
    a.religious_strength = 0;
    a.bypass_combat = true;
    u.formation_class = 1;
    Check(best(0x120) == &u, "bypass formation priority");
    u.formation_class = 2;
    u.embarked = true;
    Check(best(0x120) == &u && !best(0x124), "bypass embarked priority and movement filter");
    u.fight_while_embarked = true;
    v.remaining_q8 = 1;
    Check(best(0x124) == &v && r.GetBestDefender(pos, 1, 0, &a, 0x108) == &u
        && !r.GetBestDefender(pos, -1, 0, nullptr, 0x108), "owner and layer filters");
    r.relations.war_types[0] = 0;
    Check(r.IsEnemyAt(a, pos) && r.IsEnemyAt(a, pos.x, pos.y) && r.IsEnemyAt(a, b.map.GetPlot(pos)) &&
          !r.IsEnemyAt(a, nullptr), "enemy combat defender");
    v.domain = 1;
    Check(!best(0x111) && !r.IsEnemyAt(a, pos), "inactive air defender");
    v.activity = 0x5ff1bbdf;
    Check(r.IsEnemyAt(a, pos), "intercepting air defender");
    b.list.clear();
    b.target.city_owner = 2;
    b.target.district = PlacementDistrict{2, 0, true};
    auto& district = *b.target.district;
    Check(r.IsEnemyCity(pos, 0) && !r.IsEnemyCity(pos, 1) &&
          r.GetEnemyDistrict(pos, 0) == &district && !r.IsEnemyAt(a, pos), "unfinished district");
    district.complete = true;
    Check(r.IsEnemyAt(a, pos), "complete enemy district");
    district.pillaged = true;
    Check(!r.IsEnemyAt(a, pos), "pillaged enemy district");
    district.city_center = true;
    Check(r.IsEnemyAt(a, pos), "center bypasses condition");
}

void CheckUnitPlacement() {
    Board b;
    auto& r = b.rules;
    auto& u = b.actor;
    auto& p = b.target;
    auto& def = r.definitions.at(0);
    auto& foreign = r.players.at(1);
    const auto valid = [&](unsigned flags = 0) { return r.IsValidLocation(u, p.location, flags); };
    Simulation::PlotCoord out{-1, -1};
    Check(!r.IsValidLocation(u, {-1, -1}, 0, &out) && !b.visits &&
          r.IsValidLocation(u, p.location, 0, &out) == 1 && out == p.location, "plot and output");
    Check(u.GetInvalidTerrains().empty(), "empty terrain mask");
    u.invalid_terrain.assign(70, false);
    for (int index : {69, 0, 3, 64}) u.invalid_terrain[index] = true;
    const auto rejected = u.GetInvalidTerrains();
    u.RemoveInvalidTerrain(3);
    Check(rejected == std::vector<std::int32_t>{0, 3, 64, 69} &&
          u.GetInvalidTerrains() == std::vector<std::int32_t>{0, 64, 69}, "ordered independent terrain lists");
    u.invalid_terrain = {false, true};
    Check(!u.GetInvalidTerrain(-1) && !u.GetInvalidTerrain(2) && u.GetInvalidTerrain(1)
          && !valid(), "invalid terrain index and bounds");
    p.impassable = true;
    p.owner = 1;
    foreign.blocked_entry.clear();
    int before = b.visits;
    bool filtered = false;
    Check(!r.IsValidLocation(u, p.location, 1, &out, 0, [&](auto tile, auto unit, auto definition) {
        filtered = tile == &p && unit == &u && definition == &def && b.visits == before + 1;
        return false;
    }) && filtered, "rejection skips blocked-entry but still evaluates defender and filter");
    p.owner = -1;
    p.impassable = false;
    u.invalid_terrain.clear();
    p.water = true;
    Check(!valid(), "land unit cannot embark");
    p.has_city_attributes = true;
    p.city_domains = 4;
    Check(p.GetDomainMask(-1) == 8 && p.GetDomainMask(4) == 16 && p.IsDomainMaskValid(6)
        && p.IsDomainValid(2) && valid(), "water city with land domain");
    p.water = false;
    u.domain = 0;
    Check(!valid() && valid(128), "naval exception");
    p.city_domains = 1;
    Check(valid(), "naval city");
    u.domain = 2;
    b.list = {&b.other};
    Check(!valid() && valid(1) && valid(8), "defender flags and enemy-only option");
    u.embarked = b.other.embarked = true;
    Check(!valid(1), "embarked collision even for an attack");
    b.list.clear();
    u.embarked = false;
    p.owner = 1;
    foreign.blocked_entry = {true};
    def.trader = true;
    Check(!valid(), "trader still subject to type block");
    foreign.blocked_entry[0] = false;
    foreign.enforces_borders = true;
    Check(valid(), "trader bypasses borders");
    def.trader = false;
    def.spy = true;
    Check(!valid(), "spy needs district type");
    p.district_type = 5;
    Check(valid(), "spy with district");
    def.spy = false;
    Check(!valid() && !valid(2) && valid(3), "peaceful border bypass requires both bits");
    r.players.at(0).open_borders_from[1] = 1;
    Check(valid(), "directed border permission");
    p.district = PlacementDistrict{1, 1, true};
    Check(!valid(), "one raw Q8 defense rejects even with open borders");
    r.players.at(0).open_borders_from[1] = 0;
    u.enter_foreign = true;
    p.district->base_defense_q8 = 0;
    Check(valid(), "foreign ability and zero defense");
    r.relations.war_types[2] = 1;
    Check(valid() && !valid(0x41), "defensible enemy district with civilian");
    u.combat = 2;
    Check(!valid() && valid(1), "combat entry requires attack");
    u.ranged_combat = 3;
    Check(!valid(3), "ranged exceeds melee even with both bits");
    u.ranged_combat = 2;
    u.bombard_combat = 3;
    Check(!valid(1), "bombard exceeds melee");
    b.player.civilization_level = 0xd959ec24;
    u.tribe = 7;
    r.clans_active = true;
    int bribes = 0;
    r.bribe_turns = [&](int tribe, int owner) {
        Check(tribe == 7 && owner == 1, "bribe arguments");
        ++bribes;
        return 1;
    };
    r.clan_excludes = [](int) { return false; };
    Check(!valid(1) && bribes == 1, "clan lookup after district rejection");
    u.bombard_combat = 2;
    Check(!valid(1), "positive bribe");
    r.clan_excludes = [](int type) { return type == 0; };
    Check(valid(1), "excluded clan unit");
    int alternates = 0;
    r.find_alternate = [&](const Unit&, auto, auto range, bool skip, PlacementFilter filter) {
        Check(skip && range == (alternates ? -2 : 10) && bool(filter) == !alternates,
              "alternate policy and filter copy");
        ++alternates;
        return &b.origin;
    };
    Check(r.IsValidLocation(u, p.location, 0x11, &out, INT32_MAX,
          [](auto, auto, auto) { return true; }) == 2 && out == b.origin.location,
          "custom rejection enters alternate search");
    before = b.visits;
    Check(!r.IsValidLocation(u, p.location, 0x20, nullptr, -2) && alternates == 2 &&
          b.visits == before, "forced alternate runs without output and skips original check");
}

void CheckShorePlacement() {
    Board b;
    auto& r = b.rules;
    auto& p = b.origin;
    auto& dest = b.target;
    dest.water = true;
    b.group.can_embark = true;
    Check(!dest.IsShallowWater() && !r.IsAdjacentToShallowWater(p.location),
          "no shallow definition");
    dest.terrain_shallow = true;
    Check(dest.IsShallowWater() && r.IsAdjacentToShallowWater(p.location) &&
          r.IsAdjacentToLand(dest.location), "wrapped shore");
    const auto embark = [&](bool relaxed) { return r.CanEmbarkTo(p.location, dest.location, relaxed); };
    const auto disembark = [&](bool relaxed, bool naval) {
        return r.CanDisembarkTo(dest.location, p.location, relaxed, naval);
    };
    Check(!embark(false), "group capability still requires individual placement");
    r.unlock_embarkation = true;
    Check(embark(false) && !disembark(false, false) && disembark(true, false),
          "normal and preview entry");
    b.group.embarked = true;
    Check(!embark(false) && embark(true), "preview ignores current embarked flag");
    p.cliffs = -128;
    Check(!p.IsCliffCrossing(-1) && p.IsCliffCrossing(31) && p.IsCliffCrossing(39),
          "cliff sign extension and wrapped bit index");
    p.cliffs = 1 << b.map.GetDirectionToPlot(p.location, dest.location);
    Check(!embark(true) && disembark(false, false), "cliff is directional");
    p.city = true;
    Check(embark(true), "city cliff exemption");
    p.city = false;
    b.group.members = {1, 99, 2};
    b.friend_unit.ignore_cliffs = true;
    b.friend_unit.domain = 0;
    Check(!b.group.GetIgnoreCliffs(b.player.units) && !embark(true), "one non-ignoring member");
    b.friend_unit.escort_mobility = true;
    Check(b.group.GetIgnoreCliffs(b.player.units) && embark(true) &&
          !disembark(false, false) && disembark(false, true), "escort and naval separation option");
    b.group.can_embark = false;
    Check(!embark(true) && !disembark(true, true), "cached group gate");
}

void CheckFormationPlacement() {
    GameCore::Formation::Instance group{};
    Units units;
    const auto& first = units[7];
    const auto& second = units[3];
    const Simulation::PlotCoord target{8, 9};
    Check(group.IsValidLocation(units, target, 0, nullptr, 0, {}, {}) == 1, "empty formation");
    group.members = {9, 10};
    Check(group.IsValidLocation(units, target, 0, nullptr, 0, {}, {}) == 1, "all members missing");

    group.members = {9, 7, 7, 10, 3, 7};
    for (const auto status : {0, 2, Limits::min(), 1}) {
        Simulation::PlotCoord result{0, 0};
        std::vector<const Unit*> visits;
        PlacementFilter filter = [used = false](auto, auto, auto) mutable {
            if (used) return false;
            used = true;
            return true;
        };
        UnitPlacement validate = [&](const Unit& unit, const Simulation::PlotCoord& location,
                auto options, auto* out, auto range, PlacementFilter copy) {
            Check(&location == &target && options == 0x80000030u && out == &result && range == -4,
                "placement arguments");
            Check(copy(nullptr, &unit, nullptr), "each visit receives a fresh filter");
            visits.push_back(&unit);
            ++out->x;
            return &unit == &second ? status : 1;
        };
        Check(group.IsValidLocation(units, target, 0x80000030u, &result, -4, filter, validate)
            == status, "propagate exact placement status");
        std::vector<const Unit*> expected{&first, &first, &second};
        if (status == 1) expected.push_back(&first);
        Check(visits == expected && result.x == (status == 1 ? 4 : 3),
            "ordered duplicates, early exit and retained writes");
    }

    Simulation::PlotCoord written{};
    bool threw = false;
    try {
        (void)group.IsValidLocation(units, target, 0, &written, 0, {},
            [&](const Unit& unit, auto, auto, auto* out, auto, auto) {
                ++out->y;
                if (&unit == &second) {
                    throw std::runtime_error("placement unavailable");
                }
                return 1;
            });
    } catch (const std::runtime_error&) {
        threw = true;
    }
    Check(threw && written.y == 3, "placement exceptions propagate without rollback");

    auto search = PlainSearch();
    search.flags = 0x2010;
    search.queries.placement = [&](auto location, auto options) {
        return group.IsValidLocation(units, location, options, nullptr, Limits::max(), {},
            [&](const Unit& unit, auto p, auto bits, auto* out, auto range, PlacementFilter filter) {
                Check(p == target && bits == 129 && !out && range == Limits::max() && !filter,
                    "destination placement arguments");
                return &unit == &second ? 2 : 1;
            });
    };
    Check(!search.PathDestValid(target, true), "later member rejects destination");
}

void CheckPathDestination() {
    auto s = PlainSearch();
    Check(s.PathDest({43, 3}) && !s.PathDest({43, 4}) && !s.PathDest({-1, 3}), "exact target");
    Check(s.PathHeuristic({0, 3}, {42, 3}, -1) == 2000
        && s.PathHeuristic({0, 3}, {42, 3}, 511) == 2
        && s.PathHeuristic({0, 3}, {42, 3}, 256001) == 2000
        && s.PathHeuristic({0, 3}, {42, 3}, 255) == 0, "wrapped distance and Q8 scale");
    Check(MoveOptionsToPlacementValidateOptions(0x4) == 8
        && MoveOptionsToPlacementValidateOptions(0x10) == 1
        && MoveOptionsToPlacementValidateOptions(0x20) == 2
        && MoveOptionsToPlacementValidateOptions(0x2000) == 128
        && MoveOptionsToPlacementValidateOptions(~0u) == 139, "placement bits");
    s.queries.placement = {};
    Check(s.PathDestValid({3, 4}, false), "absent formation");
    s.flags = 0x6034;
    s.queries.visible = [](auto) { return false; };
    Check(s.PathDestValid({3, 4}, true), "hidden target bypass");
    s.queries.visible = [](auto) { return true; };
    s.queries.placement = [](auto p, auto bits) { return p.x == 3 && bits == 139 ? 1 : 2; };
    Check(s.PathDestValid({3, 4}, true) && !s.PathDestValid({2, 4}, true), "placement exact one");
}

void CheckPathCache() {
    auto s = PlainSearch();
    auto& q = s.queries;
    GameCore::Pathfinder::WorkingNode node{0, 3};
    q.friendly_count = [](auto) { return 0u; };
    q.mountain = q.impassable = q.water = [](auto) { return true; };
    q.occupants = [](auto) { return PathOccupants{7, 8, true, false}; };
    q.at_war = [](int owner, int other) { return owner == 5 && other == 7; };
    q.feature = [](auto) { return PathFeature{PathFeature::Movement{false, true}, 0}; };
    s.PathNodeInitializeCache(nullptr, node);
    const auto& c = node.cache;
    Check(c.initialized && c.visible && c.friendly == 65535 && c.full && c.mountain
        && !c.impassable && c.remembered_water && c.valid_location && c.valid_stop
        && c.enemy_city && !c.foreign_city && !c.enemy_district && c.foreign_district
        && c.enemy_unit && !c.enemy_obstructs && c.feature_blocks, "visible occupancy and feature");
    q.visible = {};
    s.PathNodeInitializeCache(nullptr, node);
    Check(c.visible, "initialized skips all queries");
    q.visible = [](auto) { return true; };
    GameCore::Pathfinder::WorkingNode target{43, 3};
    s.PathNodeInitializeCache(nullptr, target);
    Check(!target.cache.feature_blocks, "destination exception");
    q.feature = [](auto) { return PathFeature{{}, 2}; };
    s.automated = true;
    GameCore::Pathfinder::WorkingNode same_x{43, 5}, same_y{4, 3}, neither{4, 4};
    for (auto* n : {&same_x, &same_y, &neither}) {
        s.PathNodeInitializeCache(nullptr, *n);
    }
    Check(!same_x.cache.feature_blocks && !same_y.cache.feature_blocks
        && neither.cache.feature_blocks, "danger skips either shared axis");
    q.visible = q.revealed = q.water = [](auto) { return false; };
    q.occupants = {};
    q.feature = {};
    node.cache.initialized = false;
    s.PathNodeInitializeCache(&target, node);
    Check(!c.enemy_unit && !c.enemy_city && !c.foreign_district && !c.feature_blocks
        && !c.remembered_water, "hidden neighbor of revealed source");
    target.cache.revealed = node.cache.initialized = false;
    s.PathNodeInitializeCache(&target, node);
    Check(c.remembered_water, "inherit hidden water");
}

void CheckPathPreview() {
    auto s = PlainSearch();
    GameCore::Pathfinder::WorkingNode from{0, 3}, to{43, 3};
    s.CalculateMovementPoints(nullptr, from);
    Check(s.last == PathPreview{nullptr, &from, 0, 512, 0, 1}, "start preview");
    Check(s.PathAdd(nullptr, from, 0) && from.remaining_q8 == 512 && from.turn == 1, "add start");
    Check(s.PathAdd(&from, to, 5) && s.last.child == &from && !to.turn, "event five untouched");
    from.remaining_q8 = 0;
    from.cache.remembered_water = true;
    s.CalculateMovementPoints(&from, to);
    Check(s.last == PathPreview{&from, &to, 256, 768, 0, 2}, "hidden renewal");
    from.exit_q8 = 300;
    Check(s.PathAdd(&from, to, 1) && to.remaining_q8 == 768 && to.turn == 2, "identity memo hit");
    GameCore::Pathfinder::WorkingNode other = to;
    s.queries.renewal_zoc = [](auto, auto) { return true; };
    s.CalculateMovementPoints(&from, other);
    Check(s.last == PathPreview{&from, &other, 300, 212, 0, 2}, "ZOC uses actual source");
    from.cache.revealed = true;
    from.remaining_q8 = 512;
    s.CalculateMovementPoints(&from, to);
    Check(s.last == PathPreview{&from, &to, 556, 0, 0, 2}, "exit added before overspend");
    s.flags = 0x100;
    s.CalculateMovementPoints(&from, other);
    Check(s.last == PathPreview{&from, &other, 512, 0, 0, 1}, "starting cost clipped");
    from.remaining_q8 = 1024;
    from.exit_q8 = 0;
    s.queries.edge = [](auto, auto) { auto step = PlainStep(); step.from.water = true; return step; };
    Check(s.PathAdd(&from, to, 1) && to.remaining_q8 == 256 && to.exit_q8 == 512
        && to.turn == 1 && !to.parent, "shore exit copied without linking");
    from.remaining_q8 = -1;
    s.CalculateMovementPoints(&from, other);
    Check(s.last == PathPreview{&from, &other, 512, 0, 0, 2}, "renewal overspend clipped");
    from.remaining_q8 = 1024;
    s.queries.slowed_by_zoc = [](auto, auto) { return true; };
    s.CalculateMovementPoints(&from, to);
    Check(s.last == PathPreview{&from, &to, 1024, 0, 512, 1}, "exact exhaustion keeps exit");
    s.queries.slowed_by_zoc = {};
    s.flags = 0x800;
    s.CalculateMovementPoints(&from, other);
    Check(s.last.remaining_q8 == 256, "suppress ordinary ZOC query");
    from.cache.revealed = false;
    from.remaining_q8 = 0;
    from.turn = Limits::max();
    s.queries.renewal_zoc = [](auto, auto) { return false; };
    s.base_moves[0] = -2;
    from.exit_q8 = -1;
    s.CalculateMovementPoints(&from, to);
    Check(s.last == PathPreview{&from, &to, 256, 0, 0, Limits::min()},
          "wrapped turn and nonpositive fallback");
}

void CheckPathValid() {
    auto s = PlainSearch();
    GameCore::Pathfinder::WorkingNode root{0, 3}, child{43, 3};
    Check(s.PathValid(nullptr, root) && root.cache.initialized && s.last.turn == 1, "start valid");
    s.PathAdd(nullptr, root, 0);
    GameCore::Pathfinder::WorkingNode duplicate{0, 3};
    Check(!s.PathValid(&root, duplicate) && s.last.child == &duplicate, "reject after preview");
    s.queries.friendly_count = [](auto) { return 1u; };
    Check(!s.PathValid(&root, child) && s.abort && s.last.remaining_q8 == 256
        && !child.turn, "destination full aborts without adding");
    s.abort = false;
    child.cache.friendly = 0;
    child.cache.feature_blocks = true;
    Check(!s.PathValid(&root, child), "feature rejects");
    child.cache.feature_blocks = false;
    root.cache.friendly = 1;
    Check(s.PathValid(&root, child), "same turn skips parent occupancy");
    child.cache.enemy_unit = child.cache.enemy_obstructs = true;
    s.can_attack = true;
    s.flags = 0x10;
    Check(!s.PathValid(&root, child) && !s.abort, "enemy forces intermediate stop");
    root.cache.friendly = 0;
    root.cache.full = true;
    Check(!s.PathValid(&root, child), "wrapped adjacent obstructed attack from full node");
    root.cache.full = false;
    Check(s.PathValid(&root, child), "destination attack");
    s.destination = {41, 3};
    Check(!s.PathValid(&root, child), "cannot attack through target");
    s.destination.y = -9999;
    Check(s.PathValid(&root, child), "unset coordinate permits attack");
    child.cache.enemy_unit = child.cache.enemy_obstructs = false;
    s.destination = child.location();
    GameCore::Pathfinder::WorkingNode middle{1, 3, &root, 0, 1};
    middle.cache.visible = middle.cache.revealed = true;
    middle.cache.friendly = 1;
    child.parent = &root;
    Check(!s.PathValid(&middle, child) && !s.abort, "proposed parent takes priority");
    middle.cache.friendly = 0;
    root.turn = 0;
    root.cache.foreign_city = true;
    Check(!s.PathValid(&middle, child), "earlier turn foreign city");
    s.flags = 4;
    Check(s.PathValid(&middle, child), "option bypasses foreign city");
    s.flags = 0;
    root.cache.foreign_city = false;
    child.cache.mountain = true;
    s.human = false;
    Check(!s.PathValid(&middle, child), "automated mountain stop");
    s.human = true;
    Check(s.PathValid(&middle, child), "manual valid mountain stop");
    child.cache.mountain = false;
    child.cache.water = true;
    child.cache.valid_location = false;
    s.queries.can_embark = [](auto, auto) { return true; };
    Check(s.PathValid(&middle, child), "shore overrides placement");
    s.flags = 0x80;
    Check(!s.PathValid(&middle, child), "water stop flag");
    s.flags = 0x2000;
    child.cache.water = false;
    middle.cache.water = true;
    s.queries.can_disembark = [](auto, auto, bool option) { return option; };
    Check(s.PathValid(&middle, child), "disembark passes option");
    s.includes_land = false;
    s.includes_naval = true;
    Check(!s.PathValid(&middle, child), "naval placement");
    child.cache.valid_location = true;
    child.cache.friendly = 1;
    child.cache.enemy_district = true;
    s.can_attack = true;
    s.flags = 0x1000;
    Check(s.PathValid(&middle, child), "later turn permits occupied stop and district attack");
    s.flags = 0x1010;
    s.destination = {43, 4};
    Check(!s.PathValid(&middle, child), "explicit attack target takes priority");
    s.domain = 1;
    Check(s.PathValid(&middle, child), "air skips enemy check");
    s.domain = 2;
    s.destination = child.location();
    s.flags = 0x10;
    child.cache.enemy_city = true;
    Check(s.PathValid(&middle, child), "attacking enemy city bypasses friendly count");
    child.cache.impassable = true;
    child.cache.valid_stop = false;
    s.flags |= 4;
    Check(!s.PathValid(&middle, child), "invalid stop applies even with bypass flag");
}

void CheckPathTerritory() {
    auto s = PlainSearch();
    GameCore::Pathfinder::WorkingNode parent{1, 3, nullptr, 512, 1}, child{43, 3};
    parent.cache.revealed = true;
    s.queries.plot_owner = [](auto p) { Check(p.x == 1, "owner of parent"); return 3; };
    s.queries.at_war = [](int a, int b) { return a == 3 && b == 5; };
    s.flags = 2;
    Check(!s.PathValid(&parent, child), "war restriction");
    s.flags = 1;
    s.queries.enforces_borders = [](int) { return true; };
    Check(s.PathValid(&parent, child), "war allows border crossing");
    s.queries.at_war = [](int, int) { return false; };
    s.queries.open_borders_from = [](int a, int b) { return a == 5 && b == 3; };
    Check(s.PathValid(&parent, child), "open borders direction");
    s.queries.open_borders_from = [](int, int) { return false; };
    Check(!s.PathValid(&parent, child), "closed border rejects");
    s.queries.enforces_borders = [](int) { return false; };
    Check(s.PathValid(&parent, child), "unenforced border");
    parent.cache.revealed = false;
    Check(!s.PathValid(&parent, child), "unknown parent fails border check");
    s.flags = 0;
    s.tribe = 0;
    s.queries.clans_active = [] { return true; };
    s.queries.bribe_turns = [](int t, int p) { return t == 0 && p == 3 ? 1 : 0; };
    Check(!s.PathValid(&parent, child), "active tribe bribe");
    s.tribe = -1;
    s.automated = true;
    s.queries.influence = [](auto) { return 1; };
    Check(!s.PathValid(&parent, child), "automation checks influence without explicit flag");
    s.automated = false;
    s.flags = 0x8008;
    child.cache.water = true;
    s.includes_land = false;
    int calls = 0;
    s.queries.influence = [&](auto p) { Check(p.x == 43, "child influence"); return ++calls - 1; };
    Check(!s.PathValid(&parent, child) && calls == 2, "two independent influence checks");
    parent.turn = 2;
    Check(s.PathValid(&parent, child) && calls == 2, "late turns skip influence");
}

void CheckPathCost() {
    auto s = PlainSearch();
    auto& q = s.queries;
    q.canyon = [](auto) { return false; };
    GameCore::Pathfinder::WorkingNode from{0, 3, nullptr, 512, 1}, to{43, 3};
    to.cache.revealed = true;
    Check(s.PathCost(from, to) == 1002 * 256 && s.last.remaining_q8 == 256,
          "revealed edge bias is separate from movement");
    s.last = {};
    from.remaining_q8 = 256;
    Check(s.PathCost(from, to) == 1009 * 256 && !s.last.remaining_q8,
          "exhaustion and non-owner penalties");
    q.plot_owner = [](auto) { return 5; };
    q.friendly_count = [](auto) { return 65536u; };
    q.mountain = q.canyon = [](auto) { return true; };
    Check(s.PathCost(from, to) == 1001006 * 256, "full-width occupancy, human terrain exemption");
    s.automated = true;
    s.flags = 0x40;
    q.hills = [](auto) { return false; };
    q.adjacent_nonrevealed = [](auto) { return 4; };
    q.can_embark = [](auto, auto) { return false; };
    q.water = [](auto p) { return p.x == 43; };
    Check(s.PathCost(from, to) == 4002336 * 256, "shore, occupancy, terrain and exploration scores");
    s.flags = 0x2004;
    q.water = [](auto p) { return p.x == 0; };
    q.can_disembark = [](auto, auto, bool mixed) { return !mixed; };
    Check(s.PathCost(from, to) == 3001006 * 256, "mixed disembark query, bypass occupancy");
    to.cache.revealed = false;
    Check(s.PathCost(from, to) == 1007 * 256, "hidden exhaustion skips stop penalties");
    s.flags = 0x40;
    q.revealed = [](auto) { return false; };
    Check(s.PathCost(from, to) == 1026 * 256 && s.last.cost_q8 == 256,
          "exploration counts the hidden plot itself");
    s.last.cost_q8 = Limits::max();
    Check(s.PathCost(from, to) == 26 * 256 - 1000, "weighted cost wraps before penalties");
    bool overflow = false;
    Check(AddClamped(Limits::max(), 0, &overflow) == Limits::max() && !overflow &&
          AddClamped(Limits::max(), 1, &overflow) == Limits::max() && overflow &&
          AddClamped(-7, 8, &overflow) == 1 && overflow &&
          AddClamped(Limits::min(), -1) == Limits::min(), "clamped sum sets only on overflow");
}

struct RouteSearch {
    GameCore::Formation::Instance formation;
    Units units;
    PathFormation input{&formation, units, 5, -1, true, 1};
    GameCore::Pathfinder::TwoLayer finder;
    PathSearch& s = finder.path;

    explicit RouteSearch(Grid grid = {5, 5, false, false}) : finder(grid, {false, true}) {
        formation.members = {7};
        formation.remaining_q8 = 512;
        units[7].base_moves = 2;
        units[7].domain = 2;
        s.queries = PlainSearch().queries;
        auto& q = s.queries;
        q.placement = [](auto, auto) { return 1; };
        q.canyon = q.mountain;
        q.friendly_count = [this](auto p) { return unsigned(p == s.origin); };
        q.is_automated = [](auto) { return false; };
    }
};

void CheckScratchAccessors() {
    static_assert(std::is_base_of_v<GameCore::Pathfinder::Instance, GameCore::Formation::MovementPathFinder>);
    std::unique_ptr<GameCore::Pathfinder::Instance> finder = std::make_unique<GameCore::Formation::MovementPathFinder>();
    finder.reset();
    GameCore::Pathfinder::Instance base;
    Check(!base.is_path_dest && !base.dest_valid && !base.heuristic && !base.edge_cost && !base.valid &&
          !base.notify_child && !base.notify_list && !base.extra_count && !base.extra_child &&
          !base.initialize && !base.uninitialize && !base.last_node && !base.path.abort &&
          !base.scratch1 && !base.scratch2 && !base.force_reset && !base.reset_on_data_change,
          "fresh pathfinder delegates and scratch state");
    RouteSearch route;
    auto& f = route.finder;
    auto& s = f.GetScratchBuffer();
    Check(&s == &f.path && !f.GetScratchPointer1(), "finder owns one stable formation cache");
    f.SetScratchPointer1(&route);
    f.SetScratchPointer2(&s);
    s.destination = {3, 2};
    s.origin = {0, 1};
    s.flags = 0x80000102;
    f.SetWrap(false, true);
    Check(f.GetScratchPointer1() == &route && f.GetInfo() == 0x80000102 &&
          f.GetStartX() == 0 && f.GetStartY() == 1 && f.GetDestX() == 3 && f.GetDestY() == 2 &&
          !f.IsWrapX() && f.IsWrapY(), "independent scratch, coordinates, unsigned flags and wrap");
    f.SetAbort(true);
    Check(s.abort, "set abort");
    f.SetAbort(false);
    Check(!s.abort, "clear abort");
    route.input.tribe = 17;
    route.formation.remaining_q8 = 255;
    s.PathInitialize(route.input);
    Check(s.GetBarbarianTribeIndex() == 17 && s.GetStartingMovementRemaining() == 255 &&
          s.GetMaxMoves() == 0 && s.GetFinalDestination() == s.destination && !s.GetPlayerVisibility(),
          "formation cache holds start balance and resolved destination");
    s.base_moves = {-13, 255, -7, 20, INT32_MAX};
    for (int i = 0; i < 5; ++i) Check(s.GetBaseMoves(i) == s.base_moves[i], "five domain moves");
    Check(s.IncludesLandUnit() && !s.IncludesNavalUnit() && !s.IncludesAirUnit() &&
          !s.IncludesHoverUnit() && !s.CanAttack() && !s.IsAutomated() && s.IsHuman() &&
          !s.IsEmbarked(), "independent initialized movement flags");
    s.includes_land = s.human = false;
    s.includes_naval = s.can_attack = s.automated = s.embarked = true;
    s.includes_hover = s.includes_air = true;
    s.maximum = -101;
    s.final_destination.reset();
    GameCore::Map::Player::Visibility::Instance sight;
    s.sight = &sight;
    Check(!s.IncludesLandUnit() && s.IncludesNavalUnit() && s.IncludesAirUnit() &&
          s.IncludesHoverUnit() && s.CanAttack() && s.IsAutomated() && !s.IsHuman() &&
          s.IsEmbarked() && s.GetMaxMoves() == -101 && !s.GetFinalDestination() &&
          s.GetPlayerVisibility() == &sight, "cached flags and sight are independent of member edits");
    auto& start = f.normal(s.origin);
    s.last = {nullptr, &start, -5, INT32_MIN, 383, -2};
    Check(s.GetLastMovementCost() == -5 && s.GetLastMovementTurns() == -2 &&
          s.GetLastMovementRemaining() == INT32_MIN && s.GetLastMovementExitCost() == 383,
          "raw Q8 memo words and signed turns");
    start.cache.SetNumFriendlyUnitsOfType(0x1234ffff);
    Check(start.cache.GetNumFriendlyUnitsOfType() == 65535u, "friendly count keeps low sixteen bits");
    start.cache.SetNumFriendlyUnitsOfType(65536);
    Check(start.cache.GetNumFriendlyUnitsOfType() == 0, "friendly count truncation");
    GameCore::Pathfinder::PackedCoord edge{511, 384};
    Check(edge.value == 0xff80 && edge.GetX() == 255 && edge.GetY() == 128 &&
          edge.GetCoord() == Simulation::PlotCoord{255, 128}, "unsigned packed coordinate bytes");
}

void CheckFinderLifecycle() {
    using Simulation::PlotCoord;
    auto n = GameCore::Pathfinder::WorkingNode::MakeWorkingNode();
    Check(n.location() == PlotCoord{-1, -1} && !n.parent && !n.cache.initialized &&
          n.children.empty() && n.status == GameCore::Pathfinder::WorkingNode::Status::unseen && n.total_q8 == 0 &&
          !n.known_q8 && !n.turn && !n.exit_q8 && !n.heuristic && !n.remaining_q8,
          "working node initial state before assigning plot coordinates");
    GameCore::Pathfinder::TwoLayer f;
    InitializationParameters empty;
    Check(!empty.grid.width && !empty.grid.height && !empty.grid.wrap_x && !empty.grid.wrap_y &&
          !empty.data && !empty.delegates.notify_list && !empty.delegates.initialize &&
          !f.GetLastNode() && !f.GetInitializeDelegate() && !f.IsPathDest({0, 0}),
          "uninitialized finder and empty delegate slots");
    Simulation::Map::LiveCityMap map(4, 2, true, false);
    InitializationParameters init(map);
    Check(init.grid.width == 4 && init.grid.height == 2 && init.grid.wrap_x && !init.grid.wrap_y &&
          !init.delegates.edge_cost && !init.data, "map initialization parameters");
    init.data = &map;
    init.delegates.is_path_dest = [&](PlotCoord p, const void* data, GameCore::Pathfinder::TwoLayer& current) {
        return data == &map && p == current.path.destination;
    };
    f.InitializeInstance(init);
    f.path.map = &map;
    const PlotCoord from{0, 0}, end{3, 1};
    Check(f.path.origin == PlotCoord{-1, -1} && f.path.destination == f.path.origin &&
          !f.GetInfo() && f.normal(end).location() == end && !f.GetPathEndTurnPlot(),
          "normal layer and invalid start and end before first generation");
    init.delegates.is_path_dest = nullptr;
    Check(f.GenerateInstancePath(nullptr, from, end, 24, false) &&
          f.GetLastNode() == &f.normal(end), "initializer copies the callback and data");
    auto& last = f.normal(end);
    auto& first = f.normal(from);
    auto& middle = f.normal({1, 0});
    last.parent = &middle;
    middle.parent = &first;
    last.turn = 4;
    middle.turn = first.turn = 1;
    Check(f.GetPathEndTurnPlot() == map.GetPlot(1, 0), "nearest turn-one parent");
    last.turn = 1;
    Check(f.GetPathEndTurnPlot() == map.GetPlot(end), "endpoint on turn one");
    last.turn = middle.turn = first.turn = 2;
    Check(!f.GetPathEndTurnPlot(), "nontrivial path without turn one");
    last.parent = nullptr;
    Check(f.GetPathEndTurnPlot() == map.GetPlot(end), "parentless endpoint ignores turn");
    f.ForceReset();
    f.SetAbort(true);
    f.Push(last);
    f.SetScratchPointer1(&init);
    f.UninitializeInstance();
    Check(!f.Pop() && !f.GetLastNode() && !f.GetBest(), "release normal storage and borrowed links");
    f.Initialize(init);
    auto& partial = f.GetPartialMoveNode(end);
    Check(!f.force_reset && !f.path.abort && f.GetScratchPointer1() == &init &&
          !f.GetInfo() && partial.location() == end && &partial != &f.normal(end) &&
          !partial.turn && !f.IsPathDest(end), "two-layer fresh grids retain external scratch");
    f.Uninitialize();
    bool released = false;
    try { (void)f.GetPartialMoveNode(end); }
    catch (const std::out_of_range&) { released = true; }
    Check(released, "release partial layer");
    GameCore::Formation::MovementPathFinder movement;
    Check(!movement.formation && !movement.move_flags && !movement.max_turns && !movement.minimum_moves,
          "movement finder has no bounded request");
    movement.Initialize(init);
    Check(movement.GetPartialMoveNode(end).location() == end, "formation initializes both layers");
    movement.Uninitialize();
    released = false;
    try { (void)movement.normal(end); }
    catch (const std::out_of_range&) { released = true; }
    Check(released, "formation teardown reaches normal layer");
}

void CheckDelegateSlots() {
    using Simulation::PlotCoord;
    const PlotCoord from{0, 0}, to{1, 0};
    GameCore::Pathfinder::TwoLayer f;
    InitializationParameters parameters;
    parameters.grid = {2, 1, false, false};
    f.InitializeInstance(parameters);
    auto& a = f.normal(from);
    auto& b = f.normal(to);
    Check(f.udFunc({}, &a, b, 4) == 256 && f.udFunc({}, a, b, 5) == 256,
          "missing integer and fixed delegates each default to one point");
    f.SetData(&parameters);
    PathDelegates::Node integer = [&](GameCore::Pathfinder::WorkingNode* p, GameCore::Pathfinder::WorkingNode& n, int e, const void* d, GameCore::Pathfinder::TwoLayer& finder) {
        Check(p == &a && &n == &b && e == -6 && d == &parameters && &finder == &f,
              "integer delegate gets original arguments");
        return -2;
    };
    PathDelegates::Cost fixed = [&](GameCore::Pathfinder::WorkingNode& p, GameCore::Pathfinder::WorkingNode& n, int e, const void* d, GameCore::Pathfinder::TwoLayer& finder) {
        Check(&p == &a && &n == &b && e == 99 && d == &parameters && &finder == &f,
              "cost delegate gets original arguments");
        return -2;
    };
    Check(f.udFunc(integer, &a, b, -6) == -512 && f.udFunc(fixed, a, b, 99) == -2,
          "integer callback converted to Q8, fixed cost already in Q8");
    std::string log;
    Check(!f.SetInitializeDelegate([&](const void* d, const PathFormation* input, GameCore::Pathfinder::TwoLayer& current) {
        Check(d == &parameters && !input && &current == &f, "initializer payload");
        log += 'i';
    }), "no initializer to replace");
    auto copy = f.GetInitializeDelegate();
    auto saved = f.SetInitializeDelegate({});
    Check(!f.GetInitializeDelegate() && copy && saved, "initializer copy survives clearing");
    copy(&parameters, nullptr, f);
    f.SetInitializeDelegate(saved);
    Check(!f.SetIsPathDestDelegate([&](PlotCoord p, const void* d, GameCore::Pathfinder::TwoLayer& current) {
        Check(d == &parameters && &current == &f, "path predicate data");
        log += 'p';
        return p == to ? -3 : 0;
    }) && f.IsPathDest(to) && !f.IsPathDest(from) && log == "ipp", "nonzero destination result");
    auto predicate = f.SetIsPathDestDelegate({});
    Check(!f.IsPathDest(to) && predicate, "missing destination never matches");
    f.SetIsPathDestDelegate(predicate);
    f.SetDestValidDelegate([&](PlotCoord p, const void*, GameCore::Pathfinder::TwoLayer&) {
        log += 'd';
        return p == to;
    });
    auto validator = f.SetDestValidDelegate({});
    Check(validator && !f.SetDestValidDelegate(validator), "destination validator replacement");
    auto heuristic = f.SetHeuristicDelegate([](const auto&, auto, auto, int) { return 7; });
    Check(!heuristic && f.SetHeuristicDelegate({})(f.path, from, to, 0) == 7,
          "previous heuristic returned");
    f.SetNotifyListDelegate([&](GameCore::Pathfinder::WorkingNode* parent, GameCore::Pathfinder::WorkingNode&, int e, const void*, GameCore::Pathfinder::TwoLayer&) {
        Check(!parent, "list notifications always have null parent");
        log += char('0' + e);
        return 0;
    });
    f.SetNotifyChildDelegate([&](GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode&, int e, const void*, GameCore::Pathfinder::TwoLayer&) {
        log += char('A' + e);
        return 0;
    });
    auto list = f.SetNotifyListDelegate({});
    auto child = f.SetNotifyChildDelegate({});
    Check(list && child && !f.SetNotifyListDelegate(list) && !f.SetNotifyChildDelegate(child),
          "child and list callbacks have independent storage");
    f.SetValidDelegate([&](GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode&, int, const void*, GameCore::Pathfinder::TwoLayer&) {
        log += 'v';
        return -1;
    });
    log.clear();
    Check(!f.GenerateInstancePath(nullptr, from, to, 3, false) && log == "i1vAd23vp" &&
          b.status == GameCore::Pathfinder::WorkingNode::Status::unseen, "negative node validity rejects only the edge");
    auto previous = f.SetValidDelegate({});
    Check(previous && previous(&a, b, 0, nullptr, f) == -1, "saved validity callback");
    log.clear();
    Check(f.GenerateInstancePath(nullptr, from, to, 3, false) && log == "i1Ad23FE1p23Fp" &&
          b.known_q8 == 256, "delegate removal restores default validation and cost");
    f.SetNotifyListDelegate([](GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode&, int e, const void*, GameCore::Pathfinder::TwoLayer& finder) {
        if (e == 3) finder.SetAbort(true);
        return 1;
    });
    Check(!f.GenerateInstancePath(nullptr, from, to, 3, false) && f.path.abort && !f.GetLastNode(),
          "callback abort clears the last node");
}

void CheckFinderOwnership() {
    Simulation::Map::LiveCityMap map(3, 2, false, false);
    GameCore::Formation::Movement pool{{false, false}};
    pool.SetMaxPathFinders(2);
    pool.Initialize(map);
    auto* a = pool.AcquirePathFinder();
    Check(a == pool.finders.front().get() && a->TryLock(), "first available and recursive try");
    a->ReleaseLock();
    a->GetLock();
    a->ReleaseLock();
    GameCore::Formation::MovementPathFinder* other = nullptr;
    std::thread worker([&] {
        other = pool.AcquirePathFinder();
        other->ReleaseLock();
    });
    worker.join();
    Check(other == pool.finders.back().get(), "other thread skips the still-owned first finder");
    a->ReleaseLock();
    std::thread next([&] {
        other = pool.AcquirePathFinder();
        other->ReleaseLock();
    });
    next.join();
    Check(other == a, "final release restores first choice");
    pool.Uninitialize();
    Check(pool.map == &map && pool.finders.empty() && pool.GetMaxPathFinders() == 2,
          "teardown preserves map and maximum");
}

void CheckBreadthFirstCallbacks() {
    using Simulation::PlotCoord;
    RouteSearch route;
    GameCore::Formation::MovementPathFinder f;
    f.formation = &route.formation;
    f.max_turns = 1;
    auto& s = f.path;
    s.grid = route.s.grid;
    s.queries = route.s.queries;
    s.origin = {0, 0};
    s.destination = PlotCoord::Default();
    s.flags = 0x800;
    route.formation.remaining_q8 = 1;
    f.CustomMovesRemainingPathInitialize(route.input);
    Check(s.GetStartingMovementRemaining() == 512 && s.GetMaxMoves() == 0 &&
          !f.BreadthFirstPathDest(s.destination) &&
          !f.BreadthFirstPathHeuristic(s.origin, s.destination, -256),
          "custom search starts at the formation maximum and has no destination");
    GameCore::Pathfinder::WorkingNode root{0, 0}, parent{1, 0, &root, 512, 1}, child{2, 0};
    Plot plot{};
    plot.owner = 6;
    plot.district_type = 7;
    Unit enemy{};
    enemy.ranged_combat = 4;
    Unit civilian{};
    std::vector<SearchOccupant> units{{6, nullptr}, {6, &civilian}, {6, &enemy}, {5, &enemy}};
    int zone = 0, scans = 0, wars = 0;
    bool controlled = true, occupied = true;
    s.layer = 8;
    s.queries.at_war = [&](int a, int b) { ++wars; return a == 5 && b == 6; };
    f.reach.plot = [&](PlotCoord) { return &plot; };
    f.reach.district_hit_points = [](int type) { return std::optional<int>{type == 7 ? 2 : 0}; };
    f.reach.is_unit = [&](PlotCoord) { ++scans; return occupied; };
    f.reach.units = [&](PlotCoord p, int layer) {
        Check(p == child.location() && layer == 8, "scan requested location and cached layer");
        return std::span<const SearchOccupant>(units);
    };
    f.reach.in_zoc = [&](PlotCoord p) {
        Check(p == parent.location(), "check the intermediate source for control");
        ++zone;
        return controlled;
    };
    parent.cache.enemy_obstructs = true;
    Check(!f.BreadthFirstPathValid(&parent, child) && child.cache.initialized && s.last.turn == 1 &&
          s.last.remaining_q8 == 256 && !wars, "obstructing parent rejects after preview");
    parent.cache.enemy_obstructs = false;
    s.last.exit_q8 = 88;
    f.minimum_moves = 1;
    Check(!f.BreadthFirstPathValid(&parent, child) &&
          s.last == PathPreview{&parent, &child, 512, 0, 0, 1} && !scans && zone == 1,
          "enemy district spends movement before the minimum check and skips unit scan");
    f.minimum_moves = 0;
    plot.district_type = 8;
    s.last = {};
    wars = 0;
    Check(f.BreadthFirstPathValid(&parent, child) && scans == 1 && wars == 5 && zone == 2 &&
          s.last.remaining_q8 == 0 && s.last.cost_q8 == 512,
          "combat unit forces stop, bypasses control and visits all occupants");
    units.erase(units.begin() + 2);
    s.last = {};
    Check(!f.BreadthFirstPathValid(&parent, child) && zone == 3 && s.last.remaining_q8 == 256,
          "civilian, missing and own units cannot bypass control");
    f.move_flags = 0x200;
    f.minimum_moves = 1;
    f.reach.units = {};
    Check(f.BreadthFirstPathValid(&parent, child) && zone == 3 && scans == 3,
          "flag skips unit list and ZOC but retains plot unit query and accepts equality");
    f.move_flags = 0;
    f.reach.plot = [](auto) -> const Plot* { return nullptr; };
    f.max_turns = 0;
    Check(!f.BreadthFirstPathValid(nullptr, root) && s.last.remaining_q8 == 512,
          "turn limit applies even to the root predicate");
    f.max_turns = 2;
    f.minimum_moves = 999;
    Check(f.BreadthFirstPathValid(nullptr, root), "minimum applies only on final turn");
    controlled = false;
    child.cache.feature_blocks = true;
    Check(!f.BreadthFirstPathValid(&parent, child), "ordinary path validity remains the last gate");

    GameCore::AI::Planning::PlotsOnly out;
    out.Initialize(route.units.at(7), true, 2);
    Check(!out.GetsCombatInfo() && out.m_mustHaveMovesRemaining && out.m_plots.capacity() >= 61,
          "plot-only radius reserve and filter");
    out.AddReachablePosition({3, 1}, {}, 2, GameCore::FixedPoint{0}, false);
    out.AddReachablePosition({3, 1}, {}, 1, GameCore::FixedPoint::FromRaw(1), true);
    out.AddReachablePosition({4, 1}, {}, 1, GameCore::FixedPoint::FromRaw(-1), false);
    out.AddReachablePosition({4, 1}, {3, 1}, 2, GameCore::FixedPoint::FromRaw(8), false);
    out.Initialize(route.units.at(7), false, 1);
    Check(std::vector<PlotCoord>(out.begin(), out.end()) == std::vector<PlotCoord>{{4, 1}}, "filter exact zero and deduplicate without clearing");
    f.SetScratchPointer1(&out);
    child.remaining_q8 = 111;
    Check(f.BreadthFirstPlanningChildNodeAdd(&parent, child, 5) && child.remaining_q8 == 111 &&
          f.BreadthFirstPlanningChildNodeAdd(&parent, child, 4) && child.remaining_q8 == 256 &&
          child.turn == 1, "plot child event five skips copying the movement preview");
    child.cache.SetNumFriendlyUnitsOfType(1);
    f.reach.units = [&](auto, int) { return std::span<const SearchOccupant>(units); };
    Check(f.BreadthFirstPlanningPathNodeAdd(nullptr, child, 3) && out.m_plots.size() == 1,
          "first other-owner occupant blocks visible stop");
    units.front().owner = 5;
    s.flags = 0x2014;
    s.queries.placement = [](auto, auto options) {
        Check(options == 0x89, "reachable placement receives converted flags");
        return 2;
    };
    Check(f.BreadthFirstPlanningPathNodeAdd(&parent, child, 3) && out.m_plots.size() == 1 &&
          f.BreadthFirstPlanningPathNodeAdd(&parent, child, 5) && out.m_plots.back() == child.location(),
          "event five accepts nonzero placement while close requires null parent");
    child.x = 3;
    child.cache.mountain = true;
    f.BreadthFirstPlanningPathNodeAdd(nullptr, child, 3);
    Check(out.m_plots.size() == 2, "visible mountain excluded");
    child.cache.visible = false;
    f.BreadthFirstPlanningPathNodeAdd(nullptr, child, 3);
    Check(out.m_plots.size() == 3, "hidden node still reaches placement");
}

void CheckReachablePlots() {
    using Simulation::PlotCoord;
    RouteSearch route;
    const PlotCoord start{0, 0};
    Simulation::Map::LiveCityMap map(6, 1, false, false);
    GameCore::Formation::Movement pool{{false, true}};
    GameCore::AI::Planning::PlotsOnly out;
    pool.BreadthFirstSearch(route.input, start, out, true, 0, 0);
    pool.BreadthFirstSearch(route.input, start, out, true, 3, 0);
    Check(out.begin() == out.end(), "unsupported turn limits return before acquisition");
    pool.Initialize(map);
    auto& finder = *pool.finders.front();
    finder.path.queries = route.s.queries;
    finder.path.queries.friendly_count = [&](auto p) { return unsigned(p == start); };
    finder.reach.plot = [](auto) -> const Plot* { return nullptr; };
    finder.reach.in_zoc = [](auto) { return false; };
    route.formation.remaining_q8 = 256;
    pool.BreadthFirstSearch(route.input, start, out, false, 1, 0);
    Check(std::vector<PlotCoord>(out.begin(), out.end()) == std::vector<PlotCoord>{{0, 0}, {1, 0}} &&
          finder.GetInfo() == 0x900 && !finder.GetLastNode() && !finder.GetScratchPointer1() &&
          finder.path.destination == PlotCoord::Default() && finder.max_turns == 1,
          "one turn includes zero balance and exhausts the frontier");
    route.formation.has_moved = true;
    out.m_plots.clear();
    out.m_mustHaveMovesRemaining = true;
    pool.BreadthFirstSearch(route.input, start, out, true, 2, 0x200);
    Check(std::vector<PlotCoord>(out.begin(), out.end()) == std::vector<PlotCoord>{{0, 0}, {1, 0}, {3, 0}} &&
          finder.GetInfo() == 0xa00 && finder.GetScratchBuffer().GetStartingMovementRemaining() == 512 &&
          !finder.heuristic && finder.normal({4, 0}).turn == 2,
          "two full turns with exact-zero balances filtered and prior movement flag");
    Check(finder.GeneratePath(route.input, start, {2, 0}, 0, false) &&
          finder.GetLastNode()->turn == 2 && finder.GetPathEndTurnPlot() == map.GetPlot(1, 0) &&
          finder.path.GetStartingMovementRemaining() == 256,
          "normal movement restored after bounded traversal");
    finder.SetHeuristicDelegate(&PathSearch::PathHeuristic);
    finder.reach.plot = {};
    bool failed = false;
    try { pool.BreadthFirstSearch(route.input, start, out, true, 1, 0); }
    catch (const std::bad_function_call&) { failed = true; }
    Check(failed && !finder.GetScratchPointer1() && !finder.heuristic &&
          finder.GeneratePath(route.input, start, {1, 0}, 0, false),
          "missing world query restores bindings and clears scratch and heuristic");
}

void CheckPathInitialize() {
    RouteSearch f;
    auto& s = f.s;
    auto& group = f.formation;
    auto& unit = f.units[7];
    unit.can_embark = true;
    unit.modifiers.embarked_base = 4;
    group.ignores_zoc = true;
    group.remaining_q8 = 135;
    unit.religion = 31;
    s.queries.location_layer = [](auto) { return 3; };
    s.last.turn = 5;
    s.PathInitialize(f.input);
    Check(s.GetOwner() == 5 && s.GetDomainType() == 2 && s.GetReligion() == 31 &&
          s.IgnoresZOC() && s.layer == 3, "path cache records control attributes");
    Check(s.domain == 2 && s.includes_land && !s.includes_naval && !s.embarked &&
          !s.automated && !s.can_attack && s.ignores_zoc && s.maximum == 0 &&
          s.base_moves[0] == 4 && s.base_moves[2] == 2 && s.starting_q8 == 135 &&
          s.last == PathPreview{} && s.owner == 5 && s.tribe == -1 && s.human && s.unit_limit == 1,
          "scratch starts with zero max, formation balance and reset memo");
    group.members = {7, 8, 7};
    auto& peer = f.units[8];
    peer.domain = 1;
    peer.embarked = peer.can_attack = true;
    peer.base_moves = 3;
    peer.modifiers.extra_moves = -7;
    std::vector<Id> ids;
    s.queries.is_automated = [&](auto id) { ids.push_back(id); return id == 8; };
    s.PathInitialize(f.input);
    Check(s.domain == 0 && s.automated && s.embarked && s.can_attack &&
          s.maximum == -4 && s.base_moves == std::array{3, 0, 2, 0, 0} &&
          ids == group.members, "member ORs, five minima and embarked precedence");
    peer.embarked = false;
    unit.domain = 4;
    s.PathInitialize(f.input);
    Check(s.domain == 1, "air before hover");
    group.members = {7};
    s.PathInitialize(f.input);
    Check(s.domain == 4, "hover fallback");
    group.members.clear();
    s.PathInitialize(f.input);
    Check(s.domain == 4 && s.base_moves[2] == Limits::max(), "empty formation retains domain");

    // All domain queries succeed before the missing final ID. The later
    // movement reduction performs its own lookup and skips that ID.
    group.members = {7, 8, 9, 10, 11};
    f.units[9].domain = 2;
    f.units[10].domain = 0;
    Simulation::Map::LiveCityMap map(5, 5, true, false);
    GameCore::Map::Player::Visibility::Instance sight;
    sight.Initialize(nullptr, 5, 5, 5, true, false);
    sight.SetGroupRevealed(Simulation::Visibility::combined, 7, true);
    s.map = &map;
    s.origin = {0, 0};
    s.destination = {7, 1};
    f.input.location = Simulation::PlotCoord{2, 1};
    s.flags = 0x4000;
    s.abort = true;
    std::string order;
    s.queries.player_visibility = [&](auto id) -> const GameCore::Map::Player::Visibility::Instance& {
        Check(id == 5 && !s.can_attack && !s.automated && !s.embarked && s.maximum == 0,
              "reset member flags before visibility");
        order += 'v';
        return sight;
    };
    s.queries.is_automated = [&](auto id) {
        Check(id != 11 && s.sight == &sight && s.final_destination == f.input.location,
              "only resolved units after visibility and destination lookup");
        order += 'u';
        return id == 10;
    };
    s.queries.location_layer = [&](auto p) {
        Check(s.domain == 0 && p == f.input.location && s.automated,
              "layer uses formation location after naval domain wins");
        order += 'l';
        return 7;
    };
    s.PathInitialize(f.input);
    Check(order == "vuuuul" && s.layer == 7 && s.includes_land && s.includes_naval &&
          s.includes_hover && s.includes_air && s.abort && s.group == &group,
          "formation initialization preserves all domain flags and leaves finder abort alone");
    s.queries.visible = s.queries.revealed = {};
    s.queries.friendly_count = [](auto) { return 2u; };
    s.queries.placement = [](auto, auto options) { return int(options == 1); };
    GameCore::Pathfinder::WorkingNode tile{2, 1};
    s.PathNodeInitializeCache(nullptr, tile);
    Check(!tile.cache.visible && tile.cache.revealed && tile.cache.friendly == 1 &&
          s.PathDestValid(tile.location(), true), "cached sight and true formation location");
    sight.SetGroupVisibilityCount(Simulation::Visibility::combined, 7, 1);
    Check(!s.PathDestValid(tile.location(), true), "cached sight tracks live changes");
    group.members.clear();
    s.queries.location_layer = {};
    s.queries.player_visibility = {};
    s.destination = {-9999, 1};
    s.PathInitialize(f.input);
    Check(!s.sight && !s.final_destination && !s.includes_air && !s.includes_hover &&
          !s.includes_land && !s.includes_naval && s.layer == -1 && s.domain == 0,
          "empty request clears stale bindings and predicates while preserving domain");
}

void CheckMovementPool() {
    using GameCore::Formation::Movement;
    auto& shared = Movement::GetInstance();
    shared.SetMaxPathFinders(3);
    Check(&shared == &Movement::GetInstance() && Movement::GetInstance().GetMaxPathFinders() == 3,
          "formation singleton preserves options");
    shared.SetMaxPathFinders(1);

    std::weak_ptr<int> delegate;
    for (bool derived : {false, true}) {
        std::unique_ptr<GameCore::Pathfinder::Instance> base;
        if (derived) base = std::make_unique<GameCore::Formation::MovementPathFinder>();
        else base = std::make_unique<GameCore::Pathfinder::TwoLayer>();
        auto& finder = static_cast<GameCore::Pathfinder::TwoLayer&>(*base);
        Simulation::Map::LiveCityMap grid(2, 2, false, false);
        finder.Initialize(InitializationParameters(grid));
        auto& parent = finder.normal({0, 0});
        auto& child = finder.GetPartialMoveNode({1, 1});
        for (int i = 0; i < 8; ++i) parent.children.emplace_back(1, 1);
        child.parent = &parent;
        auto token = std::make_shared<int>();
        delegate = token;
        finder.uninitialize = [token](auto&) {};
        token.reset();
        Check(!delegate.expired(), "finder owns delegates");
        base.reset();
        Check(delegate.expired(), "virtual deletion releases delegates with populated node layers");
    }
    GameCore::Formation::Movement pool{{false, true}};
    Check(!pool.map && pool.finders.empty() && pool.GetMaxPathFinders() == 1,
          "movement singleton starts with one unallocated finder");
    pool.Initialize([](auto section, auto key) {
        Check(section == 0xfbb4e6a9u && key == 0xc181eb6eu, "pathfinder local option hashes");
        return 2u;
    });
    pool.Initialize([](auto, auto) { return 0u; });
    Check(pool.GetMaxPathFinders() == 2 && pool.finders.empty(), "zero option retains existing maximum");
    Simulation::Map::LiveCityMap first(6, 4, false, false);
    pool.Initialize(first);
    Check(pool.map == &first && pool.finders.size() == 2, "allocate configured pool");
    auto* kept = pool.finders[0].get();
    auto& second = *pool.finders[1];
    Check(kept->GetWidth() == 6 && kept->GetHeight() == 4 &&
          !kept->heuristic && !second.heuristic && !kept->force_reset &&
          !kept->scratch1 && !kept->scratch2, "new finder has null heuristic and scratch pointers");
    second.SetWrap(false, true);
    second.ForceReset();
    Check(!second.path.grid.wrap_x && second.path.grid.wrap_y && second.force_reset,
          "wrap and reset setters");
    kept->SetScratchPointer1(&first);
    kept->SetScratchPointer2(&second);
    Check(kept->scratch1 == &first && kept->scratch2 == &second, "independent scratch pointers");
    kept->normal({2, 1}).turn = 7;
    pool.SetMaxPathFinders(3);
    Simulation::Map::LiveCityMap wrapped(6, 4, true, false);
    pool.Initialize(wrapped);
    Check(pool.finders.size() == 3 && pool.finders.front().get() == kept &&
          pool.finders[1].get() == &second && kept->normal({2, 1}).turn == 7 &&
          kept->force_reset && second.path.grid.wrap_x && !second.path.grid.wrap_y &&
          !kept->scratch1 && !kept->scratch2 && !pool.finders.back()->force_reset,
          "retain storage and force reset on same dimensions, then grow and clear scratch");
    pool.SetMaxPathFinders(0);
    Check(pool.GetMaxPathFinders() == 1 && pool.finders.size() == 3, "clamp now, trim on map change");
    Simulation::Map::LiveCityMap taller(6, 5, false, false);
    pool.Initialize(taller);
    Check(pool.finders.size() == 1 && pool.finders.front()->GetHeight() == 5 &&
          pool.finders.front()->normal({2, 1}).turn == 0 && !pool.finders.front()->force_reset,
          "replace height mismatch");
    Simulation::Map::LiveCityMap wider(7, 5, false, false);
    pool.Initialize(wider);
    auto& finder = *pool.finders.front();
    Check(finder.GetWidth() == 7 && !finder.force_reset, "replace width mismatch");
    RouteSearch f;
    finder.path.queries = f.s.queries;
    finder.path.queries.friendly_count = [](auto) { return 0u; };
    Check(finder.GeneratePath(f.input, {1, 1}, {3, 2}, 0, false) &&
          finder.normal({1, 1}).heuristic == 0 && finder.last_node->turn == 1,
          "initialized formation finder expands without heuristic");
    const auto saved = finder.path.last;
    finder.path.PathUninitialize();
    Check(finder.path.last == saved, "uninitialize leaves memo intact");
}

void CheckPathOrder() {
    GameCore::Pathfinder::TwoLayer f{{10, 8, true, false}, {false, false}};
    Check(f.isValid({9, 7}) && !f.isValid({10, 7}) && !f.isValid({-1, 3}) &&
          !f.isValid({0, 8}) && f.xRange(-1) == 9 && f.xRange(12) == 2 &&
          f.xRange(-10) == 10 && f.yRange(-1) == -1, "bounds and negative exact wrap");
    GameCore::Pathfinder::TwoLayer vertical{{6, 7, false, true}, {false, false}};
    Check(vertical.yRange(-1) == 6 && vertical.yRange(14) == 0 && vertical.xRange(6) == 6,
          "vertical range");
    const auto insert = [&](int x, int total, int known) {
        auto& node = f.normal({x, 0});
        node.total_q8 = total;
        node.known_q8 = known;
        f.AddToOpen(node);
        return &node;
    };
    auto* a = insert(0, 10, 5);
    auto* b = insert(1, 10, 5);
    auto* c = insert(2, 20, 8);
    auto* d = insert(3, 20, 8);
    auto* e = insert(4, 15, 1);
    auto* g = insert(5, 15, 1);
    auto* h = insert(6, 30, 0);
    h->total_q8 = 15;
    f.UpdateOpenNode(*h);
    for (auto* expected : {b, a, g, e, h, c, d}) {
        Check(f.GetBest() == expected && expected->status == GameCore::Pathfinder::WorkingNode::Status::closed,
              "head ties before, tail after, decrease keeps equal-total predecessors");
    }
    Check(!f.GetBest(), "empty frontier");
    a = insert(0, 0, 0);
    b = insert(1, 33554433, 0);
    c = insert(2, 16777217, 0);
    d = insert(3, 16777217, 0);
    Check(f.GetBest() == a && f.GetBest() == d && f.GetBest() == c && f.GetBest() == b,
          "binary32 gap rounding selects the head on a tie");
    f.Push(*a);
    f.Push(*b);
    f.Push(*a);
    Check(f.Pop() == b && f.Pop() == a && !f.Pop(), "unique pending LIFO");
    GameCore::Pathfinder::WorkingNode wide{258, 511};
    a->PushChild(wide);
    a->PushChild(wide);
    Check(a->children == std::vector<GameCore::Pathfinder::PackedCoord>{{2, 255}, {2, 255}}, "retained byte coordinates");
    a->cache.initialized = a->cache.revealed = true;
    a->parent = b;
    a->turn = 2;
    a->Clear();
    Check(a->status == GameCore::Pathfinder::WorkingNode::Status::unseen && a->children.empty() && !a->parent &&
          !a->turn && !a->cache.initialized && a->cache.revealed && a->x == 0,
          "node clear invalidates only the cache initialization bit");
}

void CheckPathPropagation() {
    RouteSearch route;
    auto& f = route.finder;
    auto& s = f.path;
    s.origin = {0, 0};
    s.destination = {4, 0};
    s.PathInitialize(route.input);
    auto& a = f.normal(s.origin);
    auto& b = f.normal({1, 0});
    auto& c = f.normal({2, 0});
    auto& d = f.normal({3, 0});
    a.remaining_q8 = 512;
    a.turn = 1;
    a.cache.revealed = b.cache.revealed = c.cache.revealed = d.cache.revealed = true;
    f.LinkChild(a, b);
    auto& partial = f.GetPartialMoveNode({1, 0});
    Check(b.status == GameCore::Pathfinder::WorkingNode::Status::open && b.known_q8 == 1002 * 256 &&
          b.heuristic == 3000 && b.parent == &a && b.remaining_q8 == 256 &&
          partial.parent == &a && partial.total_q8 == b.total_q8 && partial.known_q8 == 2002 * 256 &&
          !partial.remaining_q8 && partial.turn == 1 && partial.cache.revealed,
          "new child and parallel stop with copied total");
    f.LinkChild(a, b);
    Check(a.children.size() == 2 && f.GetBest() == &b, "equal path retains duplicate link");
    Check(f.GetBest() == &partial && !f.GetBest(), "no nested stops");
    b.PushChild(c);
    c.PushChild(d);
    c.status = GameCore::Pathfinder::WorkingNode::Status::closed;
    c.known_q8 = d.known_q8 = INT32_MAX;
    d.total_q8 = INT32_MAX;
    f.AddToOpen(d);
    f.UpdateParents(b);
    Check(c.parent == &b && c.turn == 1 && c.known_q8 == 2011 * 256 &&
          d.parent == &c && d.turn == 2 && d.known_q8 == 3013 * 256 && !f.Pop(),
          "propagate through closed and open descendants");
    b.known_q8 = c.known_q8 = INT32_MAX;
    f.LinkChild(a, b);
    Check(b.status == GameCore::Pathfinder::WorkingNode::Status::closed && c.known_q8 == 2011 * 256,
          "closed improvement propagates without reopening");
    d.known_q8 = INT32_MAX;
    f.LinkChild(a, d);
    Check(d.known_q8 == 1002 * 256 && d.parent == &a && d.turn == 1 && f.GetBest() == &d,
          "open improvement updates movement and parent");
    f.path.flags = 4;
    auto& node = f.normal({3, 1});
    node.known_q8 = Limits::max() - 1;
    node.remaining_q8 = 99;
    node.exit_q8 = 7;
    node.PushChild(d);
    Check(f.PathNodeAdd(node, 1) && !f.GetBest(), "unrestricted ordinary stop suppressed");
    f.path.queries.canyon = [](auto) { return true; };
    Check(f.PathNodeAdd(node, -1) && !f.GetBest() && f.PathNodeAdd(node, 0),
          "unsigned event guard and canyon exception");
    auto& stop = f.GetPartialMoveNode(node.location());
    Check(f.GetBest() == &stop && stop.known_q8 == Limits::max() && stop.exit_q8 == 7 &&
          stop.children.empty(), "partial stop saturates without copying child links");
}

void CheckPathExpansion() {
    RouteSearch route;
    auto& f = route.finder;
    auto& s = f.path;
    s.origin = {1, 1};
    s.destination = {4, 4};
    s.PathInitialize(route.input);
    auto& root = f.normal(s.origin);
    root.remaining_q8 = 512;
    root.turn = 1;
    root.cache.revealed = true;
    Simulation::Map::LiveCityMap map(5, 5, false, false);
    Simulation::Routes::Area area;
    area.mountains = true;
    Simulation::Routes::Layers layers{[&](const GameCore::Map::IInstance::Plot&) { return &area; }, {}, {}};
    GameCore::Map::Route::Manager portals(map, layers);
    portals.Initialize(map, [](std::string_view) {});
    portals.AddPortalAtPlot({1, 1}, {0, 0});
    portals.AddPortalAtPlot({3, 4}, {0, 0});
    portals.AddPortalAtPlot({4, 4}, {0, 0});
    portals.BindExits(s.queries);
    Simulation::PlotCoord out{};
    Check(s.PathNodeExtraChildrenCount(root) == 2 && s.PathNodeGetExtraChildren(root, 1, out) &&
          out == s.destination && !s.PathNodeGetExtraChildren(root, 2, out) && out == s.destination,
          "direct portal lookup preserves output on invalid index");
    s.includes_naval = true;
    Check(!s.PathNodeExtraChildrenCount(root), "naval portal exclusion");
    s.includes_naval = false;
    f.CreateChildren(root);
    Check(root.children == std::vector<GameCore::Pathfinder::PackedCoord>{{2, 2}, {2, 1}, {2, 0}, {1, 0}, {0, 1}, {1, 2},
                                                      {3, 4}, {4, 4}},
          "odd row directions then valid portal exits");
    Check(f.Step() == 1 && f.last_node == &f.normal(s.destination) &&
          !f.last_node->children.empty(), "expand even the destination before returning success");

    RouteSearch aborted;
    auto& g = aborted.finder;
    g.path.origin = {1, 1};
    g.path.destination = {2, 1};
    g.path.PathInitialize(aborted.input);
    g.path.queries.friendly_count = [](auto) { return 1u; };
    g.AddToOpen(g.normal(g.path.origin));
    Check(g.Step() == -1 && !g.last_node && g.path.abort &&
          !g.normal({2, 0}).cache.initialized && g.normal({2, 2}).cache.initialized,
          "full destination aborts before next direction and portal lookup");
}

void CheckInstanceDelegates() {
    using Simulation::PlotCoord;
    struct Delegates final : PathCallbacks {
        GameCore::Pathfinder::TwoLayer finder{{1, 1, false, false}, {}, this};
        mutable std::string events;
        bool allow = false, redirect = false;
        PlotCoord requested{};

        void PathInitialize() override {
            events += 'i';
            requested = finder.path.destination;
            if (redirect) finder.path.destination = finder.path.origin;
            Check(finder.path.flags == 9, "initializer sees new request");
        }
        void PathUninitialize() override { events += 'u'; }
        bool PathNodeAdd(GameCore::Pathfinder::WorkingNode& node, int event) override {
            events += char('0' + event);
            Check(node.total_q8 == 3 * 256 && node.heuristic == 3,
                  "root cost precedes node events");
            return false;
        }
        bool PathValid(GameCore::Pathfinder::WorkingNode* parent, GameCore::Pathfinder::WorkingNode& child) override {
            events += 'v';
            Check(!parent && child.status == GameCore::Pathfinder::WorkingNode::Status::unseen, "root seeded directly");
            return false;
        }
        bool PathAdd(GameCore::Pathfinder::WorkingNode* parent, GameCore::Pathfinder::WorkingNode&, int event) override {
            events += 'a';
            Check(!parent && event == 0, "null parent add follows root validation");
            return false;
        }
        bool PathDestValid(PlotCoord p) const override {
            events += 'd';
            Check(p == requested, "validator receives requested destination");
            return allow;
        }
        bool PathDest(PlotCoord) const override {
            events += 't';
            return true;
        }
    } delegate;
    auto& f = delegate.finder;
    const PlotCoord start{0, 0}, outside{-1, 0};
    f.heuristic = [&](const PathSearch& s, PlotCoord from, PlotCoord to, int edge) {
        delegate.events += 'h';
        Check(from == start && to == s.destination && edge == -256, "root heuristic inputs");
        return 3;
    };
    f.ForceReset();
    Check(!f.GenerateInstancePath(nullptr, outside, start, 9, true) &&
          delegate.events == "iu" && f.force_reset && f.path.origin == outside,
          "invalid start pairs callbacks without consuming pending reset");
    delegate.events.clear();
    Check(!f.GenerateInstancePath(nullptr, start, outside, 9, true) &&
          delegate.events == "ih1vadu" && !f.force_reset && !f.last_node,
          "root event results ignored before destination rejection");
    delegate.events.clear();
    delegate.allow = true;
    Check(f.GenerateInstancePath(nullptr, start, outside, 9, true) &&
          delegate.events == "id23tu" && f.last_node == &f.normal(start),
          "out-of-grid destination can match a custom predicate on the retained frontier");
    delegate.events.clear();
    Check(f.GenerateInstancePath(nullptr, start, start, 9, true) &&
          delegate.events == "idu" && f.last_node == &f.normal(start),
          "closed hit still pairs initialization, destination check and cleanup");
    delegate.events.clear();
    Check(!f.GenerateInstancePath(nullptr, start, outside, 9, true) &&
          delegate.events == "idu" && !f.last_node, "exhaustion also uninitializes");

    delegate.events.clear();
    delegate.redirect = true;
    Check(f.GenerateInstancePath(nullptr, start, outside, 9, true) &&
          delegate.events == "idu" && f.last_node == &f.normal(start),
          "closed probe reloads destination after callback changes");

    PathCallbacks empty;
    GameCore::Pathfinder::TwoLayer bare{{2, 1, false, false}, {}, &empty};
    const PlotCoord other{1, 0};
    Check(!bare.GenerateInstancePath(nullptr, start, other, 0, false) && !bare.last_node &&
          bare.normal(other).status == GameCore::Pathfinder::WorkingNode::Status::closed && bare.normal(other).known_q8 == 256,
          "absent destination predicate exhausts the grid with default unit edge cost");
    Check(bare.GenerateInstancePath(nullptr, start, other, 0, true) &&
          bare.last_node == &bare.normal(other), "closed hit requires no destination predicate");
}

void CheckGeneratedPaths() {
    RouteSearch route;
    auto& f = route.finder;
    const Simulation::PlotCoord from{1, 1}, to{3, 2};
    auto& q = f.path.queries;
    f.SetData(&route.formation);
    f.reset_on_data_change = true;
    f.SetData(&route.formation);
    Check(!f.force_reset, "same formation retains reuse");
    f.SetData(nullptr);
    f.SetData(&route.formation);
    Check(f.force_reset, "changed data forces a new frontier even after changing back");
    Check(f.GenerateInstancePath(route.input, from, to, 0, false) && !f.force_reset &&
          f.last_node->parent == &f.normal({2, 1}) && f.last_node->parent->parent == &f.normal(from) &&
          f.last_node->turn == 1, "equal routes use head-side tie ordering");
    const auto* last = f.last_node;
    f.execution = {true, true};
    Check(!f.GeneratePath(route.input, from, from, 0, false) && f.last_node == last,
          "host gate leaves prior result intact");
    f.execution.core_executing = false;
    auto missing = route.input;
    missing.formation = nullptr;
    Check(!f.GeneratePath(missing, from, to, 0, false) && f.last_node == last, "null formation");
    Check(f.GeneratePath(route.input, from, from, 0, true) && f.last_node == &f.normal(from) &&
          f.path.last == PathPreview{}, "reuse already closed origin after resetting scratch");
    q.placement = [](auto, auto options) { return int(options != 0); };
    Check(!f.GeneratePath(route.input, from, to, 0, true) && f.last_node == &f.normal(from),
          "reuse rejects destination before closed hit, leaves last node");
    Check(!f.GeneratePath(route.input, from, to, 0x100, true) && !f.last_node &&
          f.normal(from).remaining_q8 == 512 && !f.normal(to).cache.initialized,
          "changed flags force reset and seed origin before destination validation");
    q.placement = [](auto p, auto) { return int(p != Simulation::PlotCoord{2, 1}); };
    Check(f.GeneratePath(route.input, from, to, 0, false) && f.last_node->parent == &f.normal({2, 2}),
          "placement rejection chooses the alternate branch");
    Check(!f.GeneratePath(route.input, {-1, 1}, to, 0, false) && f.last_node == last,
          "invalid origin leaves prior path intact");

    RouteSearch narrow({3, 1, false, false});
    auto& g = narrow.finder;
    g.path.queries.edge = [](auto, auto to) {
        auto step = PlainStep();
        step.to.terrain_cost = to.x == 2 ? 4 : 1;
        return step;
    };
    Check(g.GeneratePath(narrow.input, {0, 0}, {2, 0}, 0, false) &&
          g.last_node->parent == &g.GetPartialMoveNode({1, 0}) && g.last_node->turn == 2 &&
          g.last_node->known_q8 == 4011 * 256 && !g.last_node->remaining_q8,
          "early stop followed by renewal improves expensive final step");
    g.heuristic = nullptr;
    Check(g.GeneratePath(narrow.input, {0, 0}, {2, 0}, 0, false) &&
          g.normal({0, 0}).total_q8 == 0 && g.normal({1, 0}).heuristic == 0 &&
          g.normal({1, 0}).total_q8 == 1002 * 256, "no heuristic uses known costs throughout");
    g.path.queries.placement = [](auto p, auto) { return int(p.x != 1); };
    Check(!g.GeneratePath(narrow.input, {0, 0}, {2, 0}, 0, false) && !g.last_node &&
          !g.path.abort && g.Step() == -1, "exhausted frontier without abort");
}

void CheckValues() {
    Values v;
    Check(!v.formation && !v.from && !v.to && v.base_q8 == 0 && v.maximum_q8 == 0 &&
          v.remaining_q8 == 0 && v.exit_moves_q8 == 0 && v.selector == ZoneOfControl::query,
          "default movement query");
    Check(v.hard_minimum_q8 == 0 && v.soft_maximum_q8 == 0x7fffff00 &&
          v.regular_q8 == 0 && v.to_plot_exit_q8 == 0, "initial cost");
    Check(v.GetFinalCost() == 256, "nonpositive fallback");
    v.ChangeRegularCost(1500);
    v.UpdateSoftMaximumCost(80);
    v.UpdateSoftMaximumCost(90);
    v.ChangeToPlotExitCost(700);
    Check(v.GetFinalCost() == 80 && v.GetToPlotExitCost() == 700, "independent exit addition");
    v.UpdateHardMinimumCost(1000);
    v.UpdateHardMinimumCost(500);
    Check(v.GetFinalCost() == 1000, "minimum after maximum");
    v.ChangeRegularCost(Limits::max() - 1499);
    v.ChangeToPlotExitCost(Limits::max() - 699);
    Check(v.regular_q8 == Limits::min() && v.GetToPlotExitCost() == Limits::min(), "Q8 wrap");
}

void CheckStepValues() {
    GameCore::Formation::Instance group;
    auto s = PlainStep();
    s.formation = &group;
    s.moves = {0x800001, -87, 97};
    auto v = s.CostValues(-61, ZoneOfControl::slowed);
    Check(v.formation == &group && v.from == &s.from && v.to == &s.to &&
          v.base_q8 == Limits::min() + 256 && v.maximum_q8 == -87 && v.remaining_q8 == 97 &&
          v.exit_moves_q8 == -61 && v.selector == ZoneOfControl::slowed,
          "parameter constructor borrows identities and shifts only base moves");
    Check(v.hard_minimum_q8 == 0 && v.soft_maximum_q8 == 0x7fffff00 &&
          v.regular_q8 == 0 && v.to_plot_exit_q8 == 0, "fresh cost fields despite nonzero inputs");
    Values query{nullptr, &s.from, &s.to, -1, 21, 673, 17, ZoneOfControl::query};
    s.moves = {};
    s.to.water = true;
    s.ignore.shores = true;
    Check(s.MovementCost(query, true) == 673 && query.to_plot_exit_q8 == 929 &&
          query.exit_moves_q8 == 17, "shore and ZOC use copied Q8 inputs");
}

void CheckPlotCosts() {
    GameCore::Rules::Movement::Instance s = PlainStep();
    Values v;
    s.to.terrain_cost = 2;
    s.to.feature_change = 1;
    s.to.improvement_change = -1;
    Check(s.to.GetMovementCost(9) == 2, "plot sums terrain and changes");
    s.ToPlotTerrain(v);
    Check(v.regular_q8 == 512, "hill cost from terrain");
    s.ToPlotFeature(v);
    Check(v.regular_q8 == 768, "feature stacks");
    s.ToPlotImprovement(v);
    Check(v.regular_q8 == 512, "negative improvement");
    s.to.city = true;
    s.ToPlotCity(v);
    Check(v.GetFinalCost() == 256 && s.to.GetMovementCost(9) == 9, "city cap vs plot cost");
    s.to.city = false;
    s.ignore.terrain = s.ignore.feature = true;
    v = {};
    s.ApplyMovementRules(v);
    Check(v.regular_q8 == 0 && v.GetFinalCost() == 256, "ignored terrain still costs one");
    s.to.terrain_cost.reset();
    v = {};
    s.ApplyMovementRules(v);
    Check(v.regular_q8 == -256 && s.to.GetMovementCost(1) == Limits::max(), "absent terrain");
    s.to.terrain_cost = Limits::max();
    s.to.improvement_change.reset();
    Check(s.to.GetMovementCost(1) == Limits::min(), "plot cost wraps");
}

void CheckRoutesAndRivers() {
    auto s = PlainStep();
    s.from.route = Route{false, true, 0.25f};
    s.to.route = Route{false, false, 0.7f};
    s.river_in_direction = true;
    Check(s.IsRiverCrossing() && !s.IsBridgeBetweenPlots(), "bridge needs both ends");
    Check(s.MovementCostNoZOC() == 768, "unbridged river breaks road");
    s.to.route->bridged = true;
    Values v;
    s.AlongRoute(v);
    s.CrossingRiver(v);
    Check(s.IsBridgeBetweenPlots() && v.regular_q8 == 512 && v.GetFinalCost() == 179,
          "bridge caps but retains river cost");
    s.from.route->pillaged = true;
    Check(!s.IsBridgeBetweenPlots() && s.MovementCostNoZOC() == 768, "pillaged bridge");
    s.ignore.rivers = true;
    Check(s.MovementCostNoZOC() == 256, "river ignore");
    s.from.city = true;
    Check(!s.IsRiverCrossing(), "city excludes crossing");
    s.from.city = false;
    s.to.water = true;
    Check(!s.IsRiverCrossing(), "water excludes crossing");
    s.to.water = false;
    s.river_in_direction = s.from.route->pillaged = false;
    s.to.route->cost.reset();
    Check(s.MovementCostNoZOC() == 256, "missing route definition");
    s.to.route->cost = std::numeric_limits<float>::quiet_NaN();
    Check(s.MovementCostNoZOC() == 64, "unordered comparison selects source");
    s.from.route->cost = s.to.route->cost;
    s.to.route->cost = 0.5f;
    v = {};
    s.AlongRoute(v);
    Check(v.soft_maximum_q8 == 0 && v.GetFinalCost() == 256, "NaN conversion");
    s.from.route->cost = -std::numeric_limits<float>::denorm_min();
    s.to.route->cost = -0.5f;
    v = {};
    s.AlongRoute(v);
    Check(v.soft_maximum_q8 == -256, "rounded fraction wraps to low byte");
}

void CheckPortalAndShore() {
    GameCore::Rules::Movement::Instance s = PlainStep();
    s.portal_has_exit = true;
    Values v;
    Check(s.grid.IsAdjacentPlotCoord(s.to.location, s.from.location), "cylinder seam");
    s.CrossingPortal(v);
    Check(v.regular_q8 == 0, "adjacent portal");
    s.grid.wrap_x = false;
    s.CrossingPortal(v);
    Check(v.regular_q8 == 512, "nonadjacent portal");
    s = PlainStep();
    s.moves.remaining_q8 = 599;
    s.to.water = true;
    s.to.city_domain_valid = true;
    s.from.district_free_embark = true;
    s.from.district_complete = true;
    s.to.district_free_embark = false;
    v = s.CostValues(0, ZoneOfControl::clear);
    s.Embarking(v);
    Check(v.regular_q8 == 512 && v.GetToPlotExitCost() == 87, "destination overrides source");
    s.to.district_free_embark = true;
    s.Embarking(v);
    Check(v.regular_q8 == 512 && v.GetToPlotExitCost() == 174, "free embark retains exit cost");
    s.to.district_complete = true;
    s.from.district_complete = false;
    s.Embarking(v);
    Check(v.regular_q8 == 1024, "both districts test source completion");
    s.to.has_city_attributes = true;
    v = s.CostValues(0, ZoneOfControl::clear);
    auto expected = v;
    s.Embarking(v);
    Check(v == expected, "valid domain on water");
    s.to.city_domain_valid = false;
    s.ignore.shores = true;
    s.Embarking(v);
    expected.to_plot_exit_q8 = 87;
    Check(v == expected, "ignoring shore retains exit cost");
    s.ignore.shores = false;
    s.from.water = true;
    s.to.water = false;
    s.moves.remaining_q8 = 512;
    v = s.CostValues(0, ZoneOfControl::clear);
    s.Disembarking(v);
    Check(v.regular_q8 == 512 && v.to_plot_exit_q8 == 0, "disembark at base");
    s.can_embark = false;
    s.Disembarking(v);
    Check(v.regular_q8 == 512, "both transitions require embark ability");
}

void CheckZoneOfControl() {
    auto s = PlainStep();
    Check(s.MovementCostNoZOC() == 256 && s.MovementCost(true) == 512, "query result");
    s.moves.remaining_q8 = -1;
    Check(s.MovementCost(true) == 768, "nonpositive remaining selects maximum");
    auto v = s.CostValues(400, ZoneOfControl::slowed);
    Check(s.MovementCost(v, false, 1u << 11) == 400, "ignore ZOC still applies exit minimum");
    v = s.CostValues(350, ZoneOfControl::clear);
    Check(s.MovementCost(v, true) == 350, "forced clear");
    v = s.CostValues(900, ZoneOfControl::slowed);
    Check(s.MovementCost(v, false) == 768, "forced slow");
    s.moves.remaining_q8 = 1;
    Check(s.MovementCost(true) == 256, "remaining is no upper bound");
}

struct Reports : Reporter {
    std::vector<Event> events;
    std::function<void(Event)> receiver;
    void Send(Event event) override {
        events.push_back(event);
        if (receiver) {
            receiver(event);
        }
    }
};

void CheckUnit() {
    Unit u;
    Check(u.GetDomain() == -1 && u.GetBaseMoves() == 0 && !u.CanMove(), "missing definition");
    u.base_moves = 3;
    u.domain = 2;
    u.can_embark = true;
    u.modifiers = {2, 2, 1, 1, 2, 3, -1, std::nullopt, Territory::friendly};
    Check(u.GetDomain() == 2 && u.GetBaseMoves(0) == 4 && u.GetBaseMoves(3) == 0 && u.GetMaxMoves() == 5,
          "domain and absent plot");
    u.modifiers.plot_cost = 1;
    Check(u.GetMaxMoves() == 10, "clear and friendly");
    u.embarked = true;
    Check(u.IsEmbarked(), "embarkation flag active");
    u.activity = 0x5ff1bbdf;
    Check(!u.IsEmbarked() && u.embarked && u.GetMaxMoves() == 10,
          "intercept masks embarkation for base and clear-terrain moves");
    u.activity = 0;
    u.modifiers.territory = Territory::enemy;
    Check(u.GetMaxMoves() == 5, "embarked uses bonus but skips clear");
    u.fight_while_embarked = true;
    Check(u.GetBaseMoves() == 3, "fights while embarked");
    u.fight_while_embarked = false;
    u.domain = 1;
    Check(u.GetBaseMoves() == 3 && u.GetBaseMoves(4) == 3, "domain one exception");
    u.remaining_q8 = 1024;
    Check(!u.HasMoved() && u.GetMovesRemaining() == 1024, "equal maximum");
    u.remaining_q8++;
    Check(!u.HasMoved(), "above maximum");
    u.remaining_q8 = 1;
    u.attacks_remaining = -2;
    Check(u.GetAttacksRemaining() == -2, "raw signed attack balance");
    u.base_attacks = 0;
    u.bonus_attacks = 1;
    Check(u.GetMaxNumAttacks() == 2, "zero base attacks replaced before bonus");
    u.bonus_attacks = 0;
    u.attacks_remaining = 0;
    Check(u.HasMoved() && u.CanMove() && u.HasAttacked() && u.MovementDisabledThisTurn()
          && u.GetMovementMovesRemaining() == 0, "raw and usable movement after attack");
    u.move_after_attacking = 1;
    Check(u.GetMovementMovesRemaining() == 1, "positive move-after-attack count");
    u.attacks_remaining = 1;
    Check(!u.HasAttacked(), "attack equality");
    u.modifiers = {};
    u.modifiers.extra_moves = Limits::max();
    Check(u.GetMaxMoves() == Limits::min() + 2, "whole movement wraps");
}

Player Group() {
    Player p;
    p.formations[7].members = {4, 3};
    p.formations[7].remaining_q8 = 256;
    for (auto id : {4, 3}) {
        auto& u = p.units[id];
        u.formation = 7;
        u.base_moves = id - 2;
        u.remaining_q8 = (id - 2) * 256;
        u.needs_attention = true;
    }
    return p;
}

void CheckFormation() {
    Player p = Group();
    auto& g = p.formations.at(7);
    auto& u = p.units.at(4);
    Check(g.GetBaseMoves(p.units) == 1 && p.GetFormationMaxMoves(4) == 1
          && p.GetFormationMovesRemaining(4) == 256 && g.CanMove(), "slowest member");
    u.ignore_terrain = {true, true};
    u.invalid_terrain = {false};
    u.ignore_feature = {false, true};
    u.ignore_rivers = true;
    Check(u.GetIgnoreTerrain(0) && !u.GetIgnoreTerrain(1) && !u.GetIgnoreTerrain(-1)
          && u.GetIgnoreFeature(1) && !u.GetIgnoreFeature(2), "definition bounds");
    Check(g.GetIgnores(p.units, 0, 1) == Ignores{}, "ordinary member cannot confer ignores");
    u.escort_mobility = true;
    u.modifiers.extra_moves = 1;
    Check(g.GetIgnores(p.units, 0, 1) == Ignores{true, true, true, false}
          && g.GetMaxMoves(p.units) == 3 && g.GetBaseMoves(p.units) == 2, "escort override");
    Reports r;
    u.can_capture = true;
    u.domain = 2;
    u.ranged_combat = 1;
    u.can_attack = true;
    u.ignores_zoc = true;
    u.can_embark = true;
    u.modifiers.embarked_base = 12;
    Check(g.GetFormationsMoves(p.units, &Unit::GetBaseMoves, 0) == 12 &&
          g.GetFormationsMoves(p.units, &Unit::GetBaseMoves, 3) == 0,
          "domain passed through to member query, including escort");
    Check(g.IncludesUnitOfDomain(p.units, 2) && !g.IncludesUnitOfDomain(p.units, 1)
          && g.GetBaseMoves(p.units, 0) == 2, "formation ignores the requested base domain");
    p.units[3].embarked = true;
    Check(!g.IsEmbarked(), "formation embark flag is cached until refresh");
    p.SyncMovesRemaining(7, r);
    Check(g.domain == 0 && g.IsEmbarked() && g.includes_ranged && !g.CanCapture() && g.HasMoved()
          && g.CanAttack() && g.ignores_zoc && g.can_embark,
          "attribute refresh and missing capture definition");
    Check(g.GetMovesRemaining() == 512 && r.events == std::vector<Event>{
        {EventType::unit_moves, 4, 512}, {EventType::unit_moves, 3, 512}},
        "escort availability reports group value in member order");
    u.can_attack = false;
    p.SyncMovesRemaining(7, r);
    Check(!g.CanAttack() && r.events.size() == 2, "unchanged balance still refreshes other flags");
    u.can_attack = true;
    p.UpdateAttributes(7, r);
    Check(g.CanAttack() && r.events.size() == 2, "direct refresh retains movement");
    u.formation.reset();
    Check(p.GetFormationMaxMoves(4) == -1 && p.GetFormationMovesRemaining(4) == -256,
          "absent formation sentinels");
    g.members = {88};
    Check(g.GetFormationsMoves(p.units, &Unit::GetBaseMoves, 0) == 9001, "missing member skipped");
    Check(g.GetBaseMoves(p.units) == 9001 && g.GetIgnores(p.units, 0, 1)
          == Ignores{true, true, true, true}, "unresolved membership");
    try {
        p.ChangeFormationMovesRemaining(7, -1, r);
        throw std::runtime_error("malformed membership accepted");
    } catch (const std::invalid_argument&) {
        Check(g.remaining_q8 == 512 && r.events.size() == 2, "reject before expenditure");
    }
}

void CheckAttributeReports() {
    Player p = Group();
    auto& g = p.formations.at(7);
    auto& unit = p.units.at(4);
    unit.activity = 0x5ff1bbdf;
    unit.embarked = true;
    unit.domain = 2;
    unit.bombard_combat = 2;
    unit.can_capture = std::nullopt;
    p.units.at(3).domain = 1;
    p.units.at(3).can_capture = true;
    g.members.reserve(3);
    g.remaining_q8 = -1;
    g.has_moved = true;
    Reports reports;
    reports.receiver = [&](Event) {
        if (reports.events.size() == 1) {
            g.members.push_back(4);
            g.remaining_q8 = 23;
        }
    };
    p.UpdateAttributes(7, reports);
    Check(g.HasMoved() && !g.IsEmbarked() && g.GetDomain() == 1 && g.CanCapture() && g.includes_ranged,
          "sticky moved, intercept, minimum domain, capture after missing definition and bombard");
    Check(reports.events == std::vector<Event>{{EventType::unit_moves, 4, 256},
          {EventType::unit_moves, 3, 23}, {EventType::unit_moves, 4, 23}},
          "synchronous reports reread balance and current member end");
    g.members.clear();
    reports.events.clear();
    p.UpdateAttributes(7, reports);
    Check(g.HasMoved() && !g.IsEmbarked() && g.GetDomain() == -1 && !g.CanCapture() &&
          !g.includes_ranged && g.GetMovesRemaining() == 9001 * 256 && reports.events.empty(),
          "empty formation resets attributes and retains movement history");
}

void CheckExpenditure() {
    Player p = Group();
    auto& g = p.formations.at(7);
    auto& u = p.units.at(4);
    Reports r;
    u.can_heal_after_action = true;
    p.units.at(3).eligible_to_heal = true;
    p.ChangeFormationMovesRemaining(7, -320, r);
    Check(u.remaining_q8 == 192 && u.eligible_to_heal && !p.units.at(3).eligible_to_heal
          && g.remaining_q8 == 0 && g.has_moved, "charge original delta and update healing");
    Check(r.events == std::vector<Event>{
        {EventType::unit_moves, 4, 192}, {EventType::unit_moves, 4, 192},
        {EventType::unit_moves, 3, 192}, {EventType::unit_moves, 3, 0},
        {EventType::unit_exhausted, 3, std::nullopt},
        {EventType::unit_moves, 4, 0}, {EventType::unit_moves, 3, 0}},
        "unit reports interleaved with synchronization");
    r.events.clear();
    Check(!p.ChangeUnitMovesRemaining(3, -1, r) && r.events.empty(), "unchanged after clamp");
    g.members = {4, 4, 3};
    g.remaining_q8 = 1;
    p.ChangeFormationMovesRemaining(7, -1, r);
    Check(u.remaining_q8 == 190 && r.events.back() == Event{EventType::formation_moves, 7, 0},
          "repeated ids and unchanged-member report");
    u.remaining_q8 = Limits::max();
    u.formation.reset();
    Check(p.ChangeUnitMovesRemaining(4, 1, r) && u.remaining_q8 == 0, "wrap before clamp");
    r.events.clear();
    r.receiver = [&](Event event) {
        if (event.type == EventType::unit_moves) {
            u.remaining_q8 = 0;
        }
    };
    Check(p.ChangeUnitMovesRemaining(4, 400, r) && r.events == std::vector<Event>{
        {EventType::unit_moves, 4, 400}, {EventType::unit_exhausted, 4, std::nullopt}},
        "reread after synchronous delivery");

    p.formations[9].members = {4};
    u.formation = 7;
    r.events.clear();
    r.receiver = [&](Event) { u.formation = 9; };
    Check(p.ChangeUnitMovesRemaining(4, 17, r) && p.formations.at(9).remaining_q8 == 17
          && g.remaining_q8 == 0, "synchronize the formation after callbacks");

    r.receiver = [](Event) { throw std::runtime_error("receiver failure"); };
    bool failed = false;
    try {
        p.ChangeUnitMovesRemaining(4, -17, r);
    } catch (const std::runtime_error&) {
        failed = true;
    }
    Check(failed && u.remaining_q8 == 0 && p.formations.at(9).remaining_q8 == 17,
          "failed receiver preserves the preceding write and interrupts synchronization");
}

void CheckFinishAndRestore() {
    auto p = Group();
    auto& g = p.formations.at(7);
    Reports r;
    auto& first = p.units.at(4);
    first.SetNeedsAttention(false);
    Check(!first.needs_attention, "attention off");
    first.SetNeedsAttention(true);
    Check(first.needs_attention && !g.HasMoved(), "attention on");
    g.SetHasMoved(p.units, true);
    Check(g.HasMoved() && !first.needs_attention, "movement clears attention");
    g.SetHasMoved(p.units, false);
    first.SetNeedsAttention(true);
    g.SetHasMoved(p.units, false);
    Check(!p.units.at(4).needs_attention && !g.has_moved, "equal flag clears attention");
    p.SetHasMovedIntoZOC(7, true, r);
    p.SetHasMovedIntoZOC(7, true, r);
    Check(g.HasMovedIntoZOC() && r.events.size() == 2, "equal ZOC still reported");
    g.remaining_q8 = 257;
    p.units.at(3).remaining_q8 = 257;
    r.events.clear();
    p.RestoreMovement(7, r);
    Check(!g.moved_into_zoc && g.remaining_q8 == 257 && r.events == std::vector<Event>{
        {EventType::formation_moves, 7, 257}, {EventType::formation_zoc, 7, 0}},
        "fraction retained when whole maximum matches");
    p.units.at(4).needs_attention = true;
    r.events.clear();
    p.FinishFormationMoves(7, r);
    Check(!g.CanMove() && g.has_moved && !p.units.at(4).needs_attention
          && !p.units.at(3).CanMove() && r.events.size() == 4, "finish all members");
    auto& u = p.units.at(4);
    u.remaining_q8 = 10;
    u.formation.reset();
    p.FinishUnitMoves(4, r);
    Check(u.remaining_q8 == 10 && r.events.size() == 4, "finish requires formation");
    u.formation = 7;
    r.events.clear();
    r.receiver = [&](Event event) {
        if (event.type == EventType::unit_moves) {
            u.remaining_q8 = 12;
        }
    };
    p.FinishUnitMoves(4, r);
    Check(u.remaining_q8 == 12 && r.events.back().type == EventType::unit_exhausted,
          "finish always sends second report");
}

void CheckManagerRestore() {
    Player p = Group();
    auto& u = p.units.at(4);
    Reports reports;
    u.remaining_q8 = 789;
    p.RestoreUnitMovement(4, reports);
    Check(u.IsEligibleToHeal() && u.remaining_q8 == 512 && reports.events == std::vector<Event>{
        {EventType::unit_moves, 4, 512}, {EventType::unit_restored, 4, 512}},
        "restore removes surplus before reporting maximum");
    u.activity = 0x5ff1bbdf;
    p.RestoreUnitMovement(4, reports);
    Check(!u.IsEligibleToHeal() && reports.events.size() == 2, "equal movement still sets healing");
    u.can_heal_after_action = true;
    p.RestoreUnitMovement(4, reports);
    Check(u.eligible_to_heal, "heal after action override");
    p.civilization_level = 0xd959ec24;
    p.FinishFormationMoves(7, reports);
    p.RestoreFormationMovement(7, reports);
    Check(!u.eligible_to_heal && !p.units.at(3).eligible_to_heal && u.remaining_q8 == 512
          && p.formations.at(7).remaining_q8 == 256 && !p.formations.at(7).has_moved,
          "restore members before group and suppress barbarian healing");
}

// Test-only stream used by movement.py. All expected outputs stay in the reader.
template <class T>
void ReadOptional(std::istream& in, std::optional<T>& field) {
    bool present;
    if (in >> present && present) {
        in >> field.emplace();
    }
}

void ReadPlot(std::istream& in, Plot& p) {
    in >> p.location.x >> p.location.y >> p.city >> p.water >> p.has_city_attributes
       >> p.city_domain_valid >> p.district_complete;
    ReadOptional(in, p.district_free_embark);
    ReadOptional(in, p.terrain_cost);
    ReadOptional(in, p.feature_change);
    ReadOptional(in, p.improvement_change);
    bool present;
    if (in >> present && present) {
        auto& route = p.route.emplace();
        std::uint32_t bits;
        in >> route.pillaged >> route.bridged >> bits;
        route.cost = std::bit_cast<float>(bits);
    }
}

void PrintValues(const Values& v) {
    std::cout << ' ' << v.hard_minimum_q8 << ' ' << v.soft_maximum_q8 << ' ' << v.regular_q8
              << ' ' << v.to_plot_exit_q8;
}

void ReplayRestore(std::istream& in) {
    in.exceptions(std::ios::failbit | std::ios::badbit);
    Player p;
    Id member, group;
    std::int32_t resolved_max;
    in >> member >> group >> p.civilization_level >> resolved_max;
    auto& unit = p.units[member];
    auto& formation = p.formations[group];
    unit.formation = group;
    formation.members = {member};
    // Preserve the observed GetMaxMoves answer for this one restoration.
    // The capture does not include the full definition or diplomatic modifiers.
    unit.base_moves = resolved_max;
    in >> unit.activity >> unit.remaining_q8 >> unit.eligible_to_heal >> unit.can_heal_after_action
       >> unit.attacks_remaining >> unit.bonus_attacks >> unit.move_after_attacking
       >> unit.needs_attention >> formation.remaining_q8 >> formation.has_moved
       >> formation.moved_into_zoc;
    Reports reports;
    p.RestoreUnitMovement(member, reports);
    std::cout << unit.remaining_q8 << ' ' << unit.eligible_to_heal << ' ' << unit.attacks_remaining
              << ' ' << unit.needs_attention << ' ' << formation.remaining_q8 << ' '
              << formation.has_moved << ' ' << formation.moved_into_zoc << '\n';
}

void Replay(std::istream& in) {
    in.exceptions(std::ios::failbit | std::ios::badbit);
    GameCore::Rules::Movement::Instance s{};
    auto& p = s.parameters;
    in >> p.city_cost >> p.river_cost >> p.portal_cost >> p.embark_cost
       >> s.grid.width >> s.grid.height >> s.grid.wrap_x >> s.grid.wrap_y;
    ReadPlot(in, s.from);
    ReadPlot(in, s.to);
    std::int32_t terrain, feature, count;
    in >> terrain >> feature >> count;
    GameCore::Formation::Instance group;
    Units units;
    for (int i = 0; i < count; ++i) {
        Id id;
        in >> id;
        group.members.push_back(id);
        auto& u = units[id];
        in >> u.escort_mobility >> u.ignore_rivers >> u.ignore_shores;
        for (auto* flags : {&u.invalid_terrain, &u.ignore_terrain, &u.ignore_feature}) {
            std::string bits;
            in >> bits;
            for (char bit : bits) {
                flags->push_back(bit == '1');
            }
        }
    }
    bool slowed;
    std::int32_t exit;
    in >> s.can_embark >> s.river_in_direction >> s.portal_has_exit >> s.moves.base
       >> s.moves.maximum_q8 >> s.moves.remaining_q8 >> exit >> slowed;
    const auto f = group.GetIgnores(units, terrain, feature);
    s.ignore = f;
    std::cout << f.terrain << ' ' << f.feature << ' ' << f.rivers << ' ' << f.shores
              << ' ' << s.grid.IsAdjacentPlotCoord(s.to.location, s.from.location)
              << ' ' << s.IsBridgeBetweenPlots();
    s.formation = &group;
    auto v = s.CostValues(exit, ZoneOfControl::query);
    PrintValues(v);
    for (const auto phase : {&GameCore::Rules::Movement::Instance::ToPlotCity, &GameCore::Rules::Movement::Instance::ToPlotTerrain, &GameCore::Rules::Movement::Instance::ToPlotFeature,
                             &GameCore::Rules::Movement::Instance::ToPlotImprovement, &GameCore::Rules::Movement::Instance::AlongRoute, &GameCore::Rules::Movement::Instance::CrossingRiver,
                             &GameCore::Rules::Movement::Instance::CrossingPortal, &GameCore::Rules::Movement::Instance::Embarking, &GameCore::Rules::Movement::Instance::Disembarking}) {
        (s.*phase)(v);
        PrintValues(v);
    }
    auto aware = s.CostValues(exit, ZoneOfControl::query);
    std::cout << ' ' << v.GetFinalCost() << ' ' << s.MovementCostNoZOC()
              << ' ' << s.MovementCost(slowed)
              << ' ' << s.MovementCost(aware, slowed);
    PrintValues(aware);
    std::cout << '\n';
}

}  // namespace

int main(int argc, char** argv) {
    try {
        if (argc == 2 && std::string_view(argv[1]) == "--restore") {
            ReplayRestore(std::cin);
            return 0;
        }
        if (argc == 2 && std::string_view(argv[1]) == "--capture") {
            for (std::string line; std::getline(std::cin, line);) {
                std::istringstream in(line);
                Replay(in);
            }
            return 0;
        }
        CheckIgnoreCost();
        CheckFormationControl();
        CheckImprovementControl();
        CheckUnitControl();
        CheckLayeredControl();
        CheckSlowingQueries();
        CheckPlacementRelations();
        CheckEmbarkGrants();
        CheckStacking();
        CheckVisibility();
        CheckDefenders();
        CheckUnitPlacement();
        CheckShorePlacement();
        CheckFormationPlacement();
        CheckPathDestination();
        CheckPathCache();
        CheckPathPreview();
        CheckPathValid();
        CheckPathTerritory();
        CheckPathCost();
        CheckScratchAccessors();
        CheckFinderLifecycle();
        CheckDelegateSlots();
        CheckFinderOwnership();
        CheckBreadthFirstCallbacks();
        CheckReachablePlots();
        CheckPathInitialize();
        CheckMovementPool();
        CheckPathOrder();
        CheckPathPropagation();
        CheckPathExpansion();
        CheckInstanceDelegates();
        CheckGeneratedPaths();
        CheckValues();
        CheckStepValues();
        CheckPlotCosts();
        CheckRoutesAndRivers();
        CheckPortalAndShore();
        CheckZoneOfControl();
        CheckUnit();
        CheckFormation();
        CheckAttributeReports();
        CheckExpenditure();
        CheckFinishAndRestore();
        CheckManagerRestore();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2c2cac0 MovementModifiers::toString
