#include "GameCore/Game/Religion.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "PlotRows.hpp"
#include "Simulation/Religion/City.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "BehaviorTreeGame.hpp"
#include "Simulation/TurnUnit.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/City/Founding.hpp"
#include "DefinitionContext.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Unit/Sight/Manager.hpp"
#include "GameCore/Player/Discovery.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/City/BuildQueue/Wonders.hpp"
#include "GameCore/Player/Espionage.hpp"

#include <algorithm>
#include "GameCore/AI/BehaviorTree/Factory.hpp"
#include "GameCore/Definition/BehaviorTree.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Player/EventManager.hpp"
#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::UnitSight;
namespace init = Simulation::Initialization;
using init::Hash;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

struct Fixture : init::Effects, Simulation::Religion::FaithEffects, Simulation::Religion::Effects, Simulation::Movement::Reporter {
    GameCore::Configuration::Game::Instance config;
    GameCore::Phase::Processor processor;
    GameCore::Random gameplay, map_random;
    Simulation::Map::LiveCityMap map{11, 11, true, false};
    init::Initializer game{config, processor, gameplay, map_random, *this, &map};
    GameCore::Game::Techs techs;
    GameCore::Game::Culture culture;
    Policies::Rules policies;
    World::Religion faith;
    init::StartingGrants units{game, techs, culture, policies, faith, *this, *this};
    GameCore::AI::ValueManager defs{};
    GameCore::Map::Improvement::Yields tiles{map, defs};
    GameCore::Game::Religion religion{map, *this};
    GameCore::City::Placement cities{units, religion};
    GameCore::Map::Improvement::Builder build{cities, tiles};
    Wonders::World land{build};
    GameCore::Map::Instance world{map, land};
    GameCore::Map::Player::Visibility::Manager& visibility = world.EditPlayerVisibility();
    Visibility::Discovery discovery{units, tiles, 2};
    GameCore::Unit::Sight::Manager sight{units, tiles, visibility};

    Fixture() {
        defs.terrains = PlotRows::terrains({{0}, {1, false, {}, 1, 1}, {2, true}, {3, false, {}, 3, 4}});
        defs.features = PlotRows::features({{0}, {1, true}});
        defs.features[0].sight_through_modifier = 2;
        units.types = {{.hash = 0x3000, .sight = 2}, {.hash = 0x4000, .domain = 0, .sight = 2}};
        game.visibility = &visibility;
        visibility.discovery = &discovery;
        game.local_observer = 0;
        game.allocation = game.lists.alive = game.lists.ever_alive = {0, 1};
        for (Id owner : {0, 1}) {
            processor.players[owner].valid = processor.players[owner].alive = true;
            game.players[owner].revealed_features.resize(defs.features.size());
            units.State(owner);
        }
        visibility.Initialize(11, 11, true, false);
    }

    void Run(init::Step, Id, Id) override {}
    bool AIActive() const override { return false; }
    Hash ComponentCount() const override { return 0; }
    Id EngineLocalPlayer() const override { return 0; }
    Id HistoricalAgenda(Id) const override { return -1; }
    void SelectRandomAgendas(const init::RandomAgenda&, Id) override {}
    init::Script ResolveScriptPath() override { return init::Script::lua; }
    bool GenerateRandomMap() override { return true; }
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

void modifiers() {
    Fixture f;
    auto& m = f.sight;
    auto& tile = f.tiles.plots[60];
    check(GameCore::Unit::Sight::Manager::GetSightPlotBufferSize(0) == 1 && GameCore::Unit::Sight::Manager::GetSightPlotBufferSize(1) == 7 &&
          GameCore::Unit::Sight::Manager::GetSightPlotBufferSize(4) == 61, "hex disk capacity");
    bool rejected = false;
    try {
        GameCore::Unit::Sight::Manager::GetSightPlotBufferSize(-1);
    } catch (const std::invalid_argument&) {
        rejected = true;
    }
    check(rejected, "guard invalid buffer range");
    check(m.GetSightDistanceModifier(0, 5, 5) == 0 && m.GetSightDistanceModifier(1, 0, -1) == 0 &&
          m.GetSightThroughDistanceModifer(0, -1, true, true) == 0 &&
          m.GetSightThroughDistanceModifer(5, 5, true, true) == 0, "absent tile or definitions");
    tile.terrain = 3;
    tile.feature = 0;
    check(f.defs.terrains[3].GetSightModifier() == 3 &&
          f.defs.terrains[3].GetSightThroughModifier() == 4 &&
          f.defs.features[0].GetSightThroughModifier() == 2, "signed definition values");
    check(m.GetSightDistanceModifier(0, 5, 5) == 3 &&
          m.GetSightThroughDistanceModifer(5, 5, true, true) == 6 &&
          m.GetSightThroughDistanceModifer(5, 5, true, false) == 2 &&
          m.GetSightThroughDistanceModifer(5, 5, false, true) == 4 &&
          m.GetSightThroughDistanceModifer(5, 5, false, false) == 0, "independent contributions");
    PlotYield::DistrictState district{0};
    tile.district = &district;
    check(m.GetSightDistanceModifier(0, 5, 5) == 3, "ordinary district");
    district.defensible = true;
    check(m.GetSightDistanceModifier(0, 5, 5) == 1, "defensible district replaces origin height");

    Unit u{0, 1, 2};
    GameCore::Unit::SightModifiers::SetSightRange(u, 3);
    GameCore::Unit::SightModifiers::SetSeeHiddenType(u, 0);
    u.vision.through_terrain = true;
    u.vision.plots.emplace_back(0x80000001, 3);
    check(GameCore::Unit::SightModifiers::GetSightRange(u) == 3 && GameCore::Unit::SightModifiers::GetSeeHiddenType(u) == 0 &&
          u.GetSightRange() == 3 && !u.CanSeeThroughFeatures() && u.CanSeeThroughTerrain(),
          "range, hidden type and independent flags");
    GameCore::Unit::SightModifiers::Reset(u);
    const GameCore::Unit::Sight::PlotEntry p{0x80000001, 3};
    check(u.sight == 0 && u.vision.see_hidden == -1 && u.CanSeeThroughTerrain() &&
          p.plot == 0x80000001 && p.distance == 3 && u.GetSightPlots().at(0) == p,
          "reset leaves cache and flags intact");
}

void displaced_arithmetic() {
    using Fixed = FixedPointT<8>;
    constexpr auto minimum = Fixed::FromRaw(INT32_MIN);
    constexpr auto maximum = Fixed::FromRaw(INT32_MAX);
    constexpr auto epsilon = Fixed::FromRaw(1);
    check(maximum + epsilon == minimum && minimum - epsilon == maximum &&
          -minimum == minimum && minimum.Abs() == minimum, "Q8 wrapping and signed minimum");
    check((Fixed(-1) / Fixed(3)).GetRaw() == -85 && (Fixed(1) / Fixed(-3)).AsInt() == -1 &&
          (maximum / epsilon).GetRaw() == -256, "signed wide quotient and low word");
    check(Fixed(-2).Abs() == Fixed(2) && Fixed(0).Abs() == Fixed(0) &&
          epsilon > minimum && !(epsilon > epsilon), "signed Q8 magnitude and strict comparison");
}

void displaced() {
    using Manager = GameCore::Unit::Sight::Manager;
    using Player = GameCore::PlayerTypes;
    Fixture f;
    auto& map = f.world;
    f.game.map_instance = &map;
    auto* previous = GameCore::Context::Globals::ms_pkCurrentContext;
    auto context = std::make_unique<Test::DefinitionContext>(f.game);
    context->context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    auto& rows = const_cast<GameCore::Definition::TerrainCollection&>(GameCore::Definitions::GetTerrainDefinitions());
    for (int height : {0, 1, -1}) {
        auto row = std::make_unique<GameCore::Definition::Terrain>();
        row->hash = rows.size();
        row->sight_modifier = height;
        row->sight_through_modifier = 9;
        rows.push_back(std::move(row));
    }
    for (auto& tile : f.tiles.plots) tile.terrain = 0;
    const auto center = map.View(60);
    const auto delta = [&](int x, int y) {
        return f.map.GetPlotFromDelta(center.plot.GetLocation(), x, y)->index;
    };
    const auto see = [&](int x, int y) {
        const auto target = map.View(delta(x, y));
        return Manager::CanSeeDisplacedPlot(Player(0), &center, &target, x, y, false, false);
    };
    check(Manager::CanSeeDisplacedPlot(Player(-1), nullptr, nullptr, 0, 0, true, true) &&
          see(0, 0) && see(1, 0), "null destination, self and neighbor succeed");

    auto& eye = f.tiles.plots[60];
    auto& east = f.tiles.plots[delta(1, 0)];
    east.feature = 0;
    f.tiles.plots[delta(3, 0)].terrain = 1;
    check(see(3, 0), "ignore feature, sight-through and destination height");
    east.terrain = 1;
    PlotYield::DistrictState fort{0};
    fort.defensible = true;
    eye.district = &fort;
    const auto target = map.View(delta(3, 0));
    check(!see(3, 0) && !Manager::CanSeeDisplacedPlot(Player(1), &center, &target, 3, 0, true, true),
          "a taller intermediate blocks across players and flags, including defensible origins");
    eye.terrain = 1;
    check(see(3, 0), "equal height is passable");
    eye.terrain = 2;
    east.terrain = 0;
    check(!see(3, 0), "signed negative origin");
    eye.terrain = 0;
    east.terrain = 2;
    check(see(3, 0), "signed negative intermediate");
    east.terrain = 0;
    f.tiles.plots[delta(2, 0)].terrain = 1;
    check(!see(3, 0), "last intermediate is still tested");
    f.tiles.plots[delta(2, 0)].terrain = 0;

    auto& north = f.tiles.plots[delta(0, 1)];
    east.terrain = 1;
    check(see(1, 1), "both half steps can pass on the Y side");
    north.terrain = 1;
    check(!see(1, 1), "both diagonal candidates blocked");
    east.terrain = 0;
    check(see(1, 1), "clear X candidate is sufficient");
    north.terrain = 0;
    f.tiles.plots[delta(1, 1)].terrain = 1;
    check(!see(2, 2), "even half-step sample has no alternative");
    f.tiles.plots[delta(1, 1)].terrain = 0;

    auto& south = f.tiles.plots[delta(0, -1)];
    auto& southeast = f.tiles.plots[delta(1, -1)];
    auto& west = f.tiles.plots[delta(-1, 0)];
    auto& northwest = f.tiles.plots[delta(-1, 1)];
    south.terrain = west.terrain = 1;
    check(see(1, -2) && see(-2, 1), "advance only the half-step axis on a blocked odd plot");
    southeast.terrain = northwest.terrain = 1;
    check(!see(1, -2) && !see(-2, 1), "both single-axis retries blocked");
    south.terrain = west.terrain = southeast.terrain = 0;
    check(!see(-1, 3), "negative third floors to minus one at the first step");
    northwest.terrain = 0;
    check(see(-1, 3), "negative third clears after terrain change");

    const auto seam = map.View(f.map.GetPlot(10, 5)->index);
    const auto across = map.View(f.map.GetPlot(1, 5)->index);
    const auto wrapped = [&] {
        return Manager::CanSeeDisplacedPlot(Player(0), &seam, &across, 2, 0, false, true);
    };
    check(wrapped(), "wrapped distance crosses the seam");
    f.tiles.plots[f.map.GetPlot(0, 5)->index].terrain = 1;
    check(!wrapped(), "wrapped intermediate blocks");

    // A supplied displacement is independent of the endpoint used for distance.
    const auto edge = [&](int y, int dx, int dy) {
        const auto start = map.View(f.map.GetPlot(5, y)->index);
        const auto end = map.View(f.map.GetPlot(7, y)->index);
        return Manager::CanSeeDisplacedPlot(Player(0), &start, &end, dx, dy, false, false);
    };
    f.tiles.plots[f.map.GetPlot(6, 10)->index].terrain = 1;
    check(edge(10, 1, 1) && !edge(10, 2, 1), "missing Y candidate passes only in the two-axis case");
    check(!edge(0, 1, -1) && !edge(0, 0, -2), "missing first diagonal or ordinary sample blocks");
    GameCore::Context::Globals::ms_pkCurrentContext = previous;
}

void plots() {
    std::vector<GameCore::Unit::Sight::PlotEntry> entries;
    auto& slot = entries.emplace_back();
    slot.plot = 0xf1234567u;
    slot.distance = -3;
    check(entries.front() == GameCore::Unit::Sight::PlotEntry{0xf1234567u, -3},
          "default sight slot accepts full-width plot and signed distance");
    Fixture f;
    auto& m = f.sight;
    std::vector<GameCore::Unit::Sight::PlotEntry> out{{99, -1}};
    m.GetSightPlots(0, 2, 5, 5, false, false, out);
    const std::vector<GameCore::Unit::Sight::PlotEntry> disk{
        {60, 0}, {72, 1}, {61, 1}, {50, 1}, {49, 1}, {59, 1}, {71, 1},
        {82, 2}, {83, 2}, {73, 2}, {62, 2}, {51, 2}, {39, 2},
        {38, 2}, {37, 2}, {48, 2}, {58, 2}, {70, 2}, {81, 2}};
    check(out == disk, "ordered spiral, odd origin");
    m.GetSightPlots(0, 1, 0, 0, false, false, out);
    check(out == std::vector<GameCore::Unit::Sight::PlotEntry>{{0, 0}, {11, 1}, {1, 1}, {10, 1}, {21, 1}},
          "clip south edge, wrap west");
    m.GetSightPlots(0, -1, 5, 5, false, false, out);
    check(out == std::vector<GameCore::Unit::Sight::PlotEntry>{{60, 0}}, "minus one visits just the center");
    m.GetSightPlots(0, -2, 5, 5, false, false, out);
    check(out.empty(), "clear before early return");

    auto has = [&](Index i) { return std::ranges::find(out, i, &GameCore::Unit::Sight::PlotEntry::plot) != out.end(); };
    f.tiles.plots[73].terrain = 1;
    m.GetSightPlots(0, 3, 5, 5, false, false, out);
    check(!has(74) && !has(84), "nearer inward tile blocks two off-axis rays");
    f.tiles.plots[73].terrain = 0;
    f.tiles.plots[83].terrain = f.tiles.plots[62].terrain = 1;
    m.GetSightPlots(0, 3, 5, 5, false, false, out);
    check(has(74) && has(84), "farther inward tile cannot block off-axis rays");
    f.tiles.plots[83].terrain = f.tiles.plots[62].terrain = 0;
    f.tiles.plots[61].terrain = 1;
    m.GetSightPlots(0, 3, 5, 5, false, false, out);
    check(!has(62) && !has(63) && has(73) && has(51), "straight obstruction and split ray");
    check(!has(74) && has(84), "undivided inward neighbor wins over lower split path");
    f.tiles.plots[60].terrain = 1;
    m.GetSightPlots(0, 3, 5, 5, false, false, out);
    check(has(62) && has(63), "origin sees over equal height");
    f.tiles.plots[61].feature = 0;
    m.GetSightPlots(0, 3, 5, 5, false, true, out);
    check(!has(62), "terrain bypass still checks features");
    m.GetSightPlots(0, 3, 5, 5, true, false, out);
    check(has(62), "feature bypass");
    f.tiles.plots[60].terrain = 0;
    f.tiles.plots[62].terrain = 3;
    m.GetSightPlots(0, 2, 5, 5, false, false, out);
    check(has(62), "higher target visible behind lower obstruction");
    m.GetSightPlots(0, 1, 5, 5, false, false, out);
    check(!has(62), "no height contributions on the extra ring in a full walk");
}

void queries() {
    Fixture f;
    auto& m = f.sight;
    Unit u{0, 0, 5};
    constexpr PlotCoord origin{5, 5}, east{7, 5};
    u.operations.location = origin;
    m.PolulateSight(u, origin);
    check(u.GetSightPlots().empty(), "zero range leaves missing cache");
    u.sight = 2;
    check(!m.CanSeePlot(&u, 1, 2, origin, origin), "empty matching cache has no fallback");
    m.PolulateSight(u, origin);
    const auto initial = u.GetSightPlots();
    m.PolulateSight(u, {0, 0});
    check(initial.size() == 19 && initial == u.GetSightPlots() && !f.visibility.GetVisibility(0).IsRevealed(60),
          "restore cache once without changing visibility");
    check(GameCore::Unit::Sight::Manager::MatchesPlot(60, initial[0]) && !GameCore::Unit::Sight::Manager::MatchesPlot(60, initial[1]) &&
          m.CanSeePlot(&u, 1, 1, origin, east), "cached match ignores entry distance");
    f.tiles.plots[61].feature = 0;
    check(!m.IsInSightPlots(0, 2, 5, 5, false, 62) && m.IsInSightPlots(0, 2, 5, 5, true, 62) &&
          m.IsInSightPlots(0, 0, 5, 5, false, 60) && !m.IsInSightPlots(0, -2, 5, 5, true, 60),
          "point walk origin, limits and feature obstruction");
    check(!m.CanSeePlot(nullptr, 1, 2, origin, east) && !m.CanSeePlot(&u, 1, 3, origin, east) &&
          !m.CanSeePlot(&u, 1, 2, origin, {0, -1}), "no unit, longer range and invalid target");
    u.vision.through_features = true;
    u.operations.location = {1, 0};
    check(m.CanSeePlot(&u, 1, 2, origin, east), "hypothetical origin uses unit feature flag");
    f.tiles.plots[61].terrain = 1;
    u.vision.through_terrain = true;
    check(!m.CanSeePlot(&u, 1, 2, origin, east), "point walk retains terrain");
    f.tiles.plots[62].terrain = 3;
    check(m.IsInSightPlots(0, 1, 5, 5, false, 62), "taller terrain on extra ring in point walk");
}

void apply() {
    Fixture f;
    auto& m = f.sight;
    auto& unit = *f.units.Create(0, 0x3000);
    auto& ship = *f.units.Create(0, 0x4000);
    f.tiles.plots[61].terrain = f.tiles.plots[62].terrain = 2;
    const auto& view = f.visibility.GetVisibility(0);
    const auto hidden = f.visibility.GetHiddenVisibilityLayerID(0);
    const std::vector<GameCore::Unit::Sight::PlotEntry> entries{{60, 0}, {61, 1}, {62, 2}, {58, 2}};
    constexpr PlotCoord origin{5, 5};
    unit.vision.see_hidden = ship.vision.see_hidden = 0;
    f.visibility.AddOutgoingVisibility(0, 1);
    std::vector<Index> seen;
    auto reveal = f.game.GetSignals().plot_revealed.SubscribeHandle([&](const Unit* observer, const auto* plot) {
        check(observer == (seen.size() < 4 ? &unit : &ship) && view.IsVisible(plot->index) &&
              f.visibility.GetVisibility(1).IsVisible(plot->index), "shared views updated before one observer dispatch");
        seen.push_back(plot->index);
    });
    m.DoUpdateMap(unit, origin, entries, true);
    const auto& shared = f.visibility.GetVisibility(1);
    check(view.IsLayerVisible(60, hidden) && view.IsLayerVisible(61, hidden) &&
          !view.IsLayerVisible(62, hidden) && view.IsLayerVisible(58, hidden) &&
          shared.IsLayerVisible(58, hidden) && !shared.IsGroupLayerVisible(Visibility::own, 58, hidden),
          "land detection, universal adjacent detection and sight sharing");
    m.DoUpdateMap(ship, origin, entries, true);
    check(view.GetVisibilityCount(62) == 2 && view.IsLayerVisible(62, hidden), "sea detection");
    m.DoUpdateMap(unit, origin, entries, false);
    check(!view.IsLayerVisible(58, hidden) && view.IsLayerVisible(62, hidden) &&
          view.IsLayerVisible(60, hidden), "removal respects the same domain and distance");
    m.DoUpdateMap(ship, origin, entries, false);
    check(!view.IsVisible(62) && !shared.IsLayerVisible(62, hidden) && shared.IsRevealed(58),
          "withdrawal retains exploration");
    check(seen == std::vector<Index>{60, 61, 62, 58}, "overlap and removal produce no extra plot signals");
    f.units.State(0).movement.units.at(ship.id).domain = 1;
    m.DoUpdateMap(ship, origin, entries, true);
    check(seen == std::vector<Index>{60, 61, 62, 58, 60, 61, 62, 58}, "return from fog dispatches again");
    check(!view.IsLayerVisible(58, hidden) && !view.IsLayerVisible(62, hidden) &&
          view.IsLayerVisible(61, hidden), "non-land and non-sea domain");
}

void discovery() {
    Fixture f;
    auto& m = f.sight;
    auto& unit = *f.units.Create(0, 0x3000);
    f.units.types[0].promotion_class = "PROMOTION_CLASS_RECON";
    f.tiles.plots[61].feature = f.tiles.plots[62].feature = 1;
    const PromotionUnitType types[]{{4, 0}};
    PlayerPromotions promotions{f.gameplay, 10, types, {}};
    bool promote = false, notify = false;
    GameCore::Unit::Experience xp{unit, unit.health, promotions, promote, notify};
    std::string trace;
    xp.report = [&](Index, Id) { trace += 'X'; };
    m.reveal_wonder_xp = 5;
    m.experience_modifier_q8 = [](const Unit&) { return 384; };
    m.experience = [&](Unit& source) -> GameCore::Unit::Experience& {
        check(&unit == &source, "experience recipient");
        return xp;
    };
    f.discovery.unit_wonder = [&](const TurnUnit& source, Id feature, PlotCoord location) {
        check(source.health.id == unit.id && feature == 1 && location == PlotCoord{6, 5},
              "wonder discovered by the unit");
        trace += 'W';
    };
    bool expected_first = true;
    m.visibility_changed = [&](const GameCore::Map::IInstance::Plot& p, Id player, GameCore::Player::ComponentID source, Id other, bool first) {
        check(player == 0 && other == -1 && source == GameCore::Player::ComponentID{GameCore::PlayerTypes(0), unit.id, GameCore::Player::ComponentID::UNIT} &&
              first == expected_first && f.visibility.GetVisibility(0).IsVisible(p.index),
              "source and first reveal reported after discovery");
        trace += 'V';
    };
    auto reveal = f.game.GetSignals().plot_revealed.SubscribeHandle([&](const Unit* u, const auto* p) {
        check(u == &unit && (p->index == 61 || p->index == 62), "unit and plot signal");
        trace += 'S';
    });
    const std::vector<GameCore::Unit::Sight::PlotEntry> entries{{61, 1}, {62, 2}};
    m.DoUpdateMap(unit, {5, 5}, entries, true);
    m.DoUpdateMap(unit, {5, 5}, entries, true);
    m.DoUpdateMap(unit, {5, 5}, entries, false);
    m.DoUpdateMap(unit, {5, 5}, entries, false);
    check(trace == "WXVSVS" && xp.points == 7, "one recon award with Q8 truncation before callbacks");
    expected_first = false;
    m.DoUpdateMap(unit, {5, 5}, entries, true);
    check(trace == "WXVSVSVSVS" && xp.points == 7 && f.gameplay.GetCallCount() == 0,
          "return to known plots without a second award");
}

void scout_discovery() {
    Fixture f;
    auto& unit = *f.units.Create(0, 0x3000);
    NpcUnit scout{.ai_type=2, .record=&unit};
    scout.SetBarbarianTribeIndex(0);
    std::vector<NpcUnitDefinition> definitions;
    NpcPlayer npc{0, f.tiles, definitions, {&scout}};
    GameCore::Barbarian::Manager m;
    m.player = &npc;
    m.names = {{0}};
    m.types.resize(1);
    auto& tribe = m.tribes.emplace_back();
    tribe.index = tribe.name = 0;
    tribe.camp = {4,4};
    m.allowed_raid_turn.resize(64);
    m.max_throttle_per_raid = 6;
    m.lower_throttle_per_difficulty = 1;
    m.current_turn = 10;
    m.handicap = [](Id) { return 2; };
    auto& state = f.units.State(1);
    m.alive_majors.push_back({1, state.techs, state.culture, true, 2});
    auto& tile = f.tiles.plots[61];
    tile.owner = 1;
    tile.city_id = 21;
    tile.improvement = 0;
    f.defs.improvements = {{9}};
    f.tiles.cities.push_back({{1,21},62});
    std::string trace;
    f.sight.visibility_changed = [&](const auto&, auto...) { trace += 'V'; };
    auto reveal = f.game.GetSignals().plot_revealed.SubscribeHandle(
        [&](const Unit* u, const auto* p) { m.UnitSawPlot(*u, *p); });
    auto& target = f.cities.players[1].cities.try_emplace(21, WorkerCityID{1, 21}, state.religion).first->second;
    auto& build = f.build;
    auto& terrain = f.world.GetTerrainBuilder();
    const GameCore::Map::Plot::Instance camp{terrain, *f.map.GetPlot(tribe.camp)};
    m.build = &build;
    m.campPlots = {&camp, 1};
    GameCore::Definition::BehaviorTreeCollection rows;
    auto row = std::make_unique<GameCore::Definition::BehaviorTree>();
    row->SetTreeName("scout");
    row->SetCollectionIndex(0);
    rows.push_back(std::move(row));
    Simulation::Test::BehaviorTreeGame treeGame;
    auto& factory = GameCore::AI::BehaviorTree::Factory::Edit();
    auto& prototype = factory.configure(rows)[0];
    prototype.Initialize(1, factory.prototypeManager(), true);
    using namespace GameCore::AI::BehaviorTree;
    prototype.editDefinitions()[0] = {NODE_SHAPE::NS_LEAF, NODE_TYPE::NT_NOTIFY_OWNER, {NotifyOwnerData{}}};
    prototype.editDecisions()[0].Jump = 1;
    GameCore::AI::Control::Manager control;
    control.initialized = true;
    m.control = &control;
    GameCore::AI::BehaviorTree::Manager trees;
    auto& player = f.game.players[0];
    f.config.slots[0].level = init::barbarian;
    player.game = &f.game;
    player.id = 0;
    player.player_signals = std::make_unique<GameCore::Player::Signals>();
    player.ai_control = &control;
    player.behavior_trees = &trees;
    trees.Initialize(&player);
    m.types[0].scouting_request = "missing";
    m.names[0].scouting_request = "scout";
    m.spotted_signal = [&](Id, const auto&) {
        auto* tree = trees.FindById(tribe.scouting_tree);
        check(tree && tree->temporary() && tree->ownerName() == "Barbarian Behavior" &&
              tree->GetRequestPriority() == GameCore::AI::Control::ControlPriority{3} &&
              control.Find(tree->GetControlId()) && unit.barbarian_target == 1,
              "registered name override before signal");
        const auto& trigger = tree->GetTrigger();
        check(trigger.Count == 0 && trigger.Unit == &unit && trigger.City == &target &&
              trigger.Plot == &camp && trigger.Handicap == GameCore::HandicapTypes{2} &&
              trigger.UnitList == std::vector<unsigned>{unit.id}, "scouting trigger identity");
        trace += 'S';
    };
    const std::vector<GameCore::Unit::Sight::PlotEntry> entries{{61,1}};
    f.sight.DoUpdateMap(unit, {5,5}, entries, true);
    f.sight.DoUpdateMap(unit, {5,5}, entries, false);
    f.sight.DoUpdateMap(unit, {5,5}, entries, true);
    check(trace == "VSV" && tribe.scouting_tree == 65536 && unit.barbarian_target == 1 &&
          m.allowed_raid_turn[1] == 14 && !f.gameplay.calls, "visibility before notice and repeat cooldown");
    tribe.bribes = {0, 1};
    auto disconnect = player.GetSignals().behavior_tree_notification.Subscribe(
        [&](unsigned id, int index) { m.OnBehaviorTreeNotice(id, index); });
    const GameCore::AI::Control::ControlPriority priority{3};
    trees.DoTurnActivate(priority, true);
    check(trees.DoTurn(priority) && !trees.FindById(tribe.scouting_tree) && control.controllers.empty() &&
          tribe.scouted.size() == 1 && tribe.scouted[0].owner == 1 && tribe.scouted[0].id == 21 &&
          !f.gameplay.calls, "live notice queues the bribed city before the one-use sweep");
    disconnect();
}

void movement_updates() {
    Fixture f;
    auto& m = f.sight;
    auto& unit = *f.units.Create(0, 0x3000);
    auto& view = f.visibility.GetVisibility(0);
    const auto hidden = f.visibility.GetHiddenVisibilityLayerID(0);
    m.UpdateMap(unit, {5, 5}, true);
    check(unit.GetSightPlots().size() == 19 && view.IsVisible(58) && !view.IsVisible(63) &&
          view.IsLayerVisible(59, hidden) && !view.IsLayerVisible(62, hidden), "initial sight");
    std::vector<Id> changes;
    f.visibility.effects.propagate = [&](Id, Id p, Visibility::State state, Index mask, bool,
                                          Id origin, Id range, GameCore::Player::ComponentID source) {
        check(range == 2 && source == GameCore::Player::ComponentID{GameCore::PlayerTypes(0), unit.id, GameCore::Player::ComponentID::UNIT}, "movement source and range");
        if (mask != 0xff) return;
        if (state == Visibility::State::visible) {
            check(origin == 61 && view.IsVisible(58), "new sight granted before old sight withdrawn");
            changes.push_back(p);
        } else {
            check(origin == 60 && view.IsVisible(63), "withdrawal origin from first cached plot");
            changes.push_back(-p);
        }
        check(unit.GetSightPlots().front().plot == 60, "old cache preserved across both passes");
    };
    m.UpdateMap(unit, {6, 5}, true);
    check(changes == std::vector<Id>{84, 74, 63, 52, 40, -37, -48, -58, -70, -81},
          "leading and trailing edges in spiral order");
    check(unit.GetSightPlots().front().plot == 61 && view.GetVisibilityCount(60) == 1 &&
          !view.IsVisible(58) && view.IsRevealed(58) && view.IsLayerVisible(62, hidden) &&
          !view.IsLayerVisible(59, hidden), "overlap and hidden layers");
    f.visibility.effects.propagate = {};
    m.UpdateMap(unit, init::invalid, false);
    m.UpdateMap(unit, init::invalid, false);
    check(unit.GetSightPlots().empty() && !view.IsVisible(61) && view.IsRevealed(61) &&
          f.gameplay.GetCallCount() == 0 && f.map_random.GetCallCount() == 0, "remove once without RNG");
}

void changes() {
    Fixture f;
    auto& m = f.sight;
    auto& unit = *f.units.Create(0, 0x3000);
    auto& view = f.visibility.GetVisibility(0);
    m.ChangeSightRange(unit, 1);
    m.SetSeeHiddenType(unit, 0);
    m.SetCanSeeThroughFeatures(unit, true);
    m.SetCanSeeThroughTerrain(unit, true);
    check(unit.sight == 3 && unit.vision.see_hidden == 0 && unit.CanSeeThroughFeatures() &&
          unit.CanSeeThroughTerrain() && unit.GetSightPlots().empty(), "unplaced edits");
    unit.operations.location = {5, 5};
    m.ChangeSightRange(unit, -4);
    m.ChangeSightRange(unit, 0);
    m.SetSeeHiddenType(unit, 0);
    m.SetCanSeeThroughFeatures(unit, true);
    m.SetCanSeeThroughTerrain(unit, true);
    check(unit.sight == 3 && unit.GetSightPlots().empty(), "negative result and unchanged settings skip update");
    f.tiles.plots[61].feature = 0;
    f.tiles.plots[59].terrain = 1;
    m.ChangeSightRange(unit, -1);
    check(view.IsVisible(58) && view.IsVisible(62) && !view.IsVisible(63), "range reduction on map");
    m.SetCanSeeThroughTerrain(unit, false);
    check(!view.IsVisible(58) && view.IsVisible(62), "changed terrain flag updates cached sight");
    m.SetCanSeeThroughFeatures(unit, false);
    check(!view.IsVisible(62), "changed feature flag updates cached sight");
    f.tiles.plots[61].feature = -1;
    m.SetSeeHiddenType(unit, -1);
    check(view.IsVisible(62) && !view.IsLayerVisible(62, f.visibility.GetHiddenVisibilityLayerID(0)),
          "changed hidden type also recomputes plots");
    const auto hidden = f.visibility.GetHiddenVisibilityLayerID(0);
    check(view.IsLayerVisible(37, hidden), "old hidden contribution survives current-type removal");
    m.ChangeSightRange(unit, -2);
    check(unit.sight == 0 && !view.IsVisible(60) && unit.GetSightPlots().empty(), "range zero withdraws sight");
}

} // namespace

int main() {
    try {
        ::modifiers();
        displaced_arithmetic();
        displaced();
        plots();
        queries();
        apply();
        discovery();
        scout_discovery();
        movement_updates();
        changes();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2c45990 PlotEntry::toString

// XP2 test 0x2c2cb60 SightModifiers::toString
