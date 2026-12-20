#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "EffectDefinition.hpp"
#include "PlotRows.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameEffects/Effects/Movement.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "UnitAmountEffectFixture.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Database/Sqlite.hpp"
#include "GameEffects/Collections/Roster.hpp"

#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "UnitOwnerFixture.hpp"

#include <algorithm>
#include <iostream>

extern "C" {
int sqlite3_open_v2(const char*, sqlite3**, int, const char*);
int sqlite3_close(sqlite3*);
}

namespace {
using namespace Simulation;
using owner_tests::Fixture;
using owner_tests::warrior;
using owner_tests::check;
using owner_tests::center;
namespace mv = Simulation::Movement;
using Test::CreateAmount;
using Test::UnitAmountFixture;
using namespace GameEffects::Effects;

void mobility() {
    Fixture f;
    auto& player = f.grants.State(0);
    auto& unit = *f.grants.InitUnit(0, warrior, center);
    auto& move = f.moving(unit);
    auto& group = player.movement.formations.at(*move.formation);
    const auto initial = move.remaining_q8;
    move.embarked = move.can_embark = true;
    move.modifiers.embarked_base = 4;
    Simulation::Test::GrantAmountFixture live{f};
    auto embarked = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustEmbarkedUnitMovement>(live, "2.99609375");
    check(embarked->Apply(live.recipient, 0)
          && move.GetBaseMoves() == 6 && group.GetMaxMoves(player.movement.units) == 6,
          "roster unit reads live owner embark bonus");
    auto& next = f.moving(*f.grants.Create(0, 0x10002));
    next.can_embark = true;
    next.modifiers.embarked_base = 3;
    check(next.GetBaseMoves(0) == 5 && next.GetBaseMoves() == 2, "future units borrow the same bonus");
    move.fight_while_embarked = true;
    check(move.GetMaxMoves() == 2 && embarked->Remove(live.recipient, 0) && next.GetBaseMoves(0) == 3,
          "fighting while embarked keeps base moves");
    move.fight_while_embarked = false;
    UnitAmountFixture target{f.cities, unit};
    auto naval = CreateAmount<AdjustUnitSeaMovement>(target, "-0.00390625");
    check(naval->Apply(target.subject, 0) && move.GetMaxMoves() == 4,
          "embarkation does not change the domain test");
    move.embarked = false;
    move.domain = 0;
    check(naval->Apply(target.subject, 0) && move.GetMaxMoves() == 1, "sea movement rounds down");
    move.domain = 2;
    check(naval->Remove(target.subject, 0) && move.modifiers.extra_moves == -1, "removal checks current domain");
    move.domain = 0;
    check(naval->Remove(target.subject, 0) && move.GetMaxMoves() == 2 && move.remaining_q8 == initial,
          "sea removal leaves movement balance alone");

    GameCore::Rules::Players::Shared::Instance rules{f.map, group, player.movement.units, 0, 0};
    rules.zoc = [&](const auto&) { return unit.zoc; };
    auto exert = CreateAmount<AdjustUnitExertZoc>(target, "1", "Exert");
    check(exert->Apply(target.subject, 0) && rules.ExertsZOC(move), "start exerting control");
    move.embarked = true;
    check(!rules.ExertsZOC(move) && exert->Remove(target.subject, 0) && !unit.zoc, "exertion stored while embarked");
    move.embarked = false;
    exert = CreateAmount<AdjustUnitExertZoc>(target, nullptr, "Exert");
    check(exert->Apply(target.subject, 0) && !unit.zoc && exert->Remove(target.subject, 0) && unit.zoc,
          "exert removal inverts the argument");
    auto ignore = CreateAmount<AdjustUnitIgnoreZoc>(target, "1", "Ignore");
    check(ignore->Apply(target.subject, 0) && move.IgnoresZOC() && !group.IgnoresZOC(),
          "unit change precedes formation refresh");
    player.movement.UpdateAttributes(*move.formation, f);
    check(group.IgnoresZOC() && ignore->Remove(target.subject, 0) && !move.IgnoresZOC(), "formation reads immunity");
    ignore = CreateAmount<AdjustUnitIgnoreZoc>(target, nullptr, "Ignore");
    check(ignore->Apply(target.subject, 0) && ignore->Remove(target.subject, 0) && move.IgnoresZOC(),
          "false immunity removal enables");
    auto attack = CreateAmount<AdjustUnitMoveAndAttack>(target, nullptr, "CanAttack");
    auto after = CreateAmount<AdjustUnitAttackAndMove>(target, "true", "CanMove");
    check(attack->Apply(target.subject, 0) && !unit.attack_after_moving &&
          attack->Remove(target.subject, 0) && unit.attack_after_moving, "attack permission is a flag");
    check(after->Apply(target.subject, 0) && after->Apply(target.subject, 0) && after->Remove(target.subject, 0)
          && move.move_after_attacking == 1, "movement permission stacks");
    after = CreateAmount<AdjustUnitAttackAndMove>(target, nullptr, "CanMove");
    check(after->Apply(target.subject, 0) && after->Apply(target.subject, 0) && move.move_after_attacking == 0
          && after->Remove(target.subject, 0) && move.move_after_attacking == 1, "negative permission floors");
    f.unchanged_rng();
}

void immunity() {
    Fixture f;
    auto& unit = *f.grants.Create(0, 0x10002);
    UnitAmountFixture live{f.cities, unit};
    auto immunity = CreateAmount<AdjustUnitTradeRoutePlunderImmunity>(live, "DOMAIN_LAND", "DomainType");
    check(immunity->Apply(live.subject, 0) && immunity->Apply(live.subject, 0) && immunity->Remove(live.subject, 0) &&
          unit.GetTrade().IsImmuneToPlunder(2) && !unit.GetTrade().IsImmuneToPlunder(0), "plunder immunity by domain");
    check(immunity->Remove(live.subject, 0) && immunity->Remove(live.subject, 0) && !unit.GetTrade().IsImmuneToPlunder(2),
          "removing past zero");
    check(CreateAmount<AdjustUnitTradeRoutePlunderImmunity>(live, nullptr) != nullptr, "unknown domain still initializes");
}

void terrain_costs() {
    Fixture f;
    auto& actor = *f.grants.Create(0, 0x10002);
    auto& units = f.grants.State(0).movement.units;
    auto& unit = f.moving(actor);
    UnitAmountFixture live{f.cities, actor};
    auto* previous = GameCore::Context::Globals::ms_pkCurrentContext;
    auto catalog = std::make_unique<Test::DefinitionContext>(f.game);
    catalog->context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    namespace def = GameCore::Definition;
    auto& terrains = const_cast<def::TerrainCollection&>(GameCore::Definitions::GetTerrainDefinitions());
    auto& features = const_cast<def::FeatureCollection&>(GameCore::Definitions::GetFeatureDefinitions());
    for (const char* name : {"SHARED", "RIDGE", "SHARED"}) {
        auto row = std::make_unique<def::Terrain>();
        row->name = name;
        row->hash = GameCore::Utilities::MakeHash(name);
        row->collection_index = terrains.size();
        row->hills = row->name == "RIDGE";
        terrains.push_back(std::move(row));
    }
    for (const char* name : {"SHARED", "GROVE", "MARSH"}) {
        auto row = std::make_unique<def::Feature>();
        row->name = name;
        row->hash = GameCore::Utilities::MakeHash(name);
        row->collection_index = features.size();
        row->forest = row->name == "GROVE";
        features.push_back(std::move(row));
    }
    unit.ignore_feature.resize(3);
    unit.ignore_terrain.resize(3);
    unit.invalid_terrain.resize(3);
    const GameCore::Formation::Instance group{{actor.id}};
    const Simulation::Map::LiveCityMap map{3, 3, false, false};
    GameCore::Rules::Players::Shared::Instance rules{map, group, units, 0, 0};
    rules.players.try_emplace(actor.owner);
    mv::Plot dest{};
    dest.terrain = 1;
    dest.location = {1, 1};
    rules.plot = [&](PlotCoord) -> const auto& { return dest; };
    rules.occupants = [](PlotCoord, int) { return mv::Occupants{}; };
    GameEffects::Factories::EffectFactory<AdjustUnitValidTerrain> factory;
    live.definition->arguments = {{"TerrainType", "UNKNOWN"}, {"Valid", "1"}};
    check(!factory.Create(live.params), "invalid terrain rejects creation");
    auto valid = CreateAmount<AdjustUnitValidTerrain>(live, "RIDGE", "TerrainType");
    check(valid->Apply(live.subject, 0) && !rules.IsValidLocation(unit, dest.location, 1), "validity veto");
    check(valid->Remove(live.subject, 0) && rules.IsValidLocation(unit, dest.location, 1)
          && valid->Remove(live.subject, 0) && unit.GetInvalidTerrain(1), "remove toggles actual invalid bit");
    live.definition->arguments.emplace_back("Valid", "true");
    valid = factory.Create(live.params);
    check(valid && valid->Apply(live.subject, 0) && !unit.GetInvalidTerrain(1)
          && valid->Remove(live.subject, 0) && unit.GetInvalidTerrain(1), "valid grants clear invalid bits");

    GameEffects::Factories::EffectFactory<AdjustUnitIgnoreTerrainCost> costFactory;
    live.definition->arguments = {{"Ignore", "1"}, {"Type", "absent"}};
    auto cost = costFactory.Create(live.params);
    auto initialize = [&](bool ignore, const char* type) {
        live.definition->arguments = {{"Ignore", ignore ? "1" : "0"}, {"Type", type}};
        return cost->Initialize(live.params);
    };
    check(std::string_view(terrains.At(1)->GetTerrainType()) == "RIDGE"
          && std::string_view(features.At(1)->GetFeatureType()) == "GROVE"
          && features.At(1)->IsForest() && !features.At(2)->IsForest(), "loaded flags and names");
    check(AdjustUnitIgnoreTerrainCost::MatchesTerrain("RIDGE", *terrains.At(1))
          && !AdjustUnitIgnoreTerrainCost::MatchesTerrain("ridge", *terrains.At(1))
          && AdjustUnitIgnoreTerrainCost::MatchesFeature("GROVE", *features.At(1))
          && !AdjustUnitIgnoreTerrainCost::MatchesFeature("GRO", *features.At(1)),
          "exact case and length");
    check(cost && !cost->Apply(live.subject, 0) && !cost->Remove(live.subject, 0),
          "unknown name with ordinary index has no target");
    check(initialize(true, "SHARED") && cost->Apply(live.subject, 0) && unit.GetIgnoreTerrain(0)
          && !unit.GetIgnoreTerrain(2) && !unit.GetIgnoreFeature(0) && cost->Remove(live.subject, 0)
          && !unit.GetIgnoreTerrain(0), "first terrain wins over features");
    check(initialize(false, "MARSH") && cost->Apply(live.subject, 0) && !unit.GetIgnoreFeature(2)
          && cost->Remove(live.subject, 0) && unit.GetIgnoreFeature(2), "false feature removal sets bit");
    check(initialize(true, "HILLS") && cost->Apply(live.subject, 0) && unit.GetIgnoreTerrain(1)
          && !unit.GetIgnoreTerrain(0) && cost->Remove(live.subject, 0) && !unit.GetIgnoreTerrain(1), "only hills");
    check(initialize(true, "FOREST") && cost->Apply(live.subject, 0) && !unit.GetIgnoreFeature(0)
          && unit.GetIgnoreFeature(1) && cost->Remove(live.subject, 0) && !unit.GetIgnoreFeature(1), "only forests");
    check(initialize(true, "ALL") && cost->Apply(live.subject, 0)
          && group.GetIgnores(units, 2, 0) == mv::Ignores{true, true, false, false}, "all costs");
    check(cost->Remove(live.subject, 0) && group.GetIgnores(units, 0, 0) == mv::Ignores{false, true, false, false}
          && unit.GetIgnoreFeature(1) && !unit.GetIgnoreTerrainCost(), "ALL removal keeps features");
    check(initialize(false, "missing") && cost->Apply(live.subject, 0)
          && !unit.GetIgnoreFeature(1), "unmatched reinitialization retains special index");
    GameCore::Context::Globals::ms_pkCurrentContext = previous;
    f.unchanged_rng();
}

struct Sight : Fixture {
    GameCore::AI::ValueManager defs{};
    GameCore::Map::Improvement::Yields tiles{map, defs};
    GameCore::Map::Player::Visibility::Manager vis{game};
    GameCore::Unit::Sight::Manager sight{grants, tiles, vis};

    Sight() {
        game.visibility = &vis;
        grants.unit_sight = &sight;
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
    UnitAmountFixture live{f.cities, unit};
    auto hide = CreateAmount<AdjustUnitHiddenVisibility>(live, "true", "Hidden");
    mv::SetHiddenVisibility(f.game, nullptr, true);
    check(hide->Apply(live.subject, 0) && unit.hidden_before_forfeit && turn.movement.hidden_visibility &&
          hide->Remove(live.subject, 0) && !turn.movement.hidden_visibility, "concealment before activation");
    CityTransfer::World world{f.cities};
    CityTransfer::Player player{world, 1};
    CityTransfer::Roster roster{player};
    ResourceClimate climate;
    UnitActivation activation{1, climate};
    auto& record = activation.units.try_emplace(unit.id, turn).first->second;
    GameCore::Player::Influence influence;
    GameCore::Player::Resources stock{Economic{100}, {}};
    auto& state = roster.grants;
    PlayerUpkeep upkeep{f.techs, state.techs, state.treasury, f.culture, state.culture, influence, stock};
    upkeep.unit_activation = &activation;
    roster.manager.upkeep = &upkeep;
    mv::SetHiddenVisibility(f.game, &record, true);
    check(record.HasHiddenVisibility() && hide->Remove(live.subject, 0)
          && !turn.movement.hidden_visibility, "unplaced unit changes immediately");
    turn.location = center;
    const auto index = f.map.GetPlotIndex(center);
    f.vis.ChangeVisibilityCount(0, index, 1);
    std::vector<Visibility::State> states;
    f.vis.effects.report = [&](const Visibility::Report& event) {
        check(event.event == 0xc1300ee7 && event.target == GameCore::Player::ComponentID{GameCore::PlayerTypes(1), unit.id, GameCore::Player::ComponentID::UNIT}
              && event.location == center, "unit sight report identity");
        states.push_back(event.state);
    };
    check(hide->Apply(live.subject, 0) && hide->Apply(live.subject, 0)
          && !f.vis.GetVisibility(0).IsVisible(&turn)
          && states == std::vector{Visibility::State::unknown}, "only report visibility loss once");
    check(hide->Remove(live.subject, 0) && states.size() == 2 && states.back() == Visibility::State::visible,
          "visibility restored");
    f.game.visibility_disabled = true;
    mv::SetHiddenVisibility(f.game, &record, true);
    check(record.HasHiddenVisibility() && states.size() == 2, "mute reports only");
    f.game.visibility_disabled = false;
    f.vis.EditVisibility(1).AddOutgoingVisibility(0);
    mv::SetHiddenVisibility(f.game, &record, true);
    check(states.size() == 3 && states.back() == Visibility::State::visible,
          "owner shares visibility with local player");
    record.SetForfeitHiddenVisibility();
    hide = CreateAmount<AdjustUnitHiddenVisibility>(live, nullptr);
    check(hide->Apply(live.subject, 0) && hide->Remove(live.subject, 0)
          && record.hidden_visibility && !turn.movement.hidden_visibility, "forfeit persists");
    f.unchanged_rng();
}

void sight() {
    Sight f;
    auto& unit = *f.grants.Create(0, 0x10002);
    unit.operations.location = {5, 4};
    f.defs.terrains = PlotRows::terrains({{.hash = 1, .sight_through_modifier = 2}});
    f.defs.features = PlotRows::features({{.hash = 2, .sight_through_modifier = 2}});
    f.tiles.plots.at(f.map.GetPlotIndex(4, 4)).terrain = 0;
    f.tiles.plots.at(f.map.GetPlotIndex(6, 4)).feature = 0;
    const auto& view = f.vis.GetVisibility(0);
    UnitAmountFixture live{f.cities, unit};
    auto hidden = CreateAmount<AdjustUnitSeeHidden>(live, "0", "SeeHidden");
    check(hidden->Apply(live.subject, 0)
          && unit.vision.see_hidden == 0, "false argument still grants detection");
    auto range = CreateAmount<AdjustUnitSight>(live, "2.99609375");
    check(range->Apply(live.subject, 0) && unit.sight == 2
          && !view.IsVisible(3, 4) && !view.IsVisible(7, 4)
          && view.IsLayerVisible({5, 6}, f.vis.GetHiddenVisibilityLayerID(0)), "blocked range and detection");
    auto features = CreateAmount<AdjustUnitSeeThroughFeatures>(live, "1", "CanSee");
    auto terrain = CreateAmount<AdjustUnitSeeThroughTerrain>(live, "1", "CanSee");
    check(features->Apply(live.subject, 0) && view.IsVisible(7, 4)
          && !view.IsVisible(3, 4), "see through feature");
    check(terrain->Apply(live.subject, 0) && view.IsVisible(3, 4),
          "see through terrain");
    check(terrain->Remove(live.subject, 0) && !view.IsVisible(3, 4) && features->Remove(live.subject, 0)
          && !view.IsVisible(7, 4), "remove both sight overrides");
    check(hidden->Remove(live.subject, 0) && unit.vision.see_hidden == -1 && range->Remove(live.subject, 0)
          && unit.GetSightPlots().empty() && !view.IsVisible(5, 4), "withdraw sight");
    range = CreateAmount<AdjustUnitSight>(live, "-0.00390625");
    check(range->Apply(live.subject, 0) && !unit.GetSightRange(),
          "negative result rejected by sight manager");
    f.grants.unit_sight = nullptr;
    check(!range->Apply(live.subject, 0) && !hidden->Remove(live.subject, 0), "detached sight manager");
    f.unchanged_rng();
}

void stock(const char* path) {
    namespace collections = Modifiers::Collections;
    sqlite3* raw = nullptr;
    const auto rc = sqlite3_open_v2(path, &raw, 1, nullptr);
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
    check(rc == 0, "open gameplay rules read-only");

    Sight f;
    auto* previous = GameCore::Context::Globals::ms_pkCurrentContext;
    auto catalog = std::make_unique<Test::DefinitionContext>(f.game);
    auto& context = catalog->context;
    context.Initialize(nullptr, std::make_unique<Database::SQLiteConnection>(raw));
    context.LoadCatalogs();
    {
        f.grants.terrain_count = GameCore::Definitions::GetTerrainDefinitions().size();
        f.grants.feature_count = GameCore::Definitions::GetFeatureDefinitions().size();
        auto& unit = *f.grants.Create(0, 0x10002);
        auto& move = f.moving(unit);
        move.domain = 0;
        f.game.player_to_index[0] = f.game.player_to_id[0] = f.game.players[0].id = 0;
        Modifiers::Events::Objects objects{f.cities, f.tiles, {}};
        collections::Roster roster;
        const auto type = GameCore::Utilities::MakeHash("COLLECTION_PLAYER_UNITS");
        auto factory = roster.Factory(type, "COLLECTION_PLAYER_UNITS");
        check(factory.has_value(), "player unit collection");
        Modifiers::EffectBindings bindings;
        bindings.unit_grants = &f.grants;
        bindings.modifiers.collections.push_back(std::make_shared<Modifiers::CollectionFactory>(*factory));
        GameEffects::Instance effects{objects.pool, std::move(bindings)};
        auto& system = effects.GetModifierSystem();
        collections::Unit subject{objects.MakeObject(&unit), 0};
        collections::Player player{objects.MakeObject(&f.game.players[0]), 0};
        player.units = {&subject};
        roster.player = [&](int id) { return id == 0 ? &player : nullptr; };

        // The stock rows include conditional and permanent modifiers. Check their
        // bound product on a chosen subject independently of requirement evaluation.
        auto rows = effects.GetDatabaseUtility().GetModifierDefinitions(R"(
            SELECT ModifierId FROM Modifiers JOIN DynamicModifiers USING (ModifierType)
            WHERE EffectType IN (
                'EFFECT_ADJUST_UNIT_ATTACK_AND_MOVE', 'EFFECT_ADJUST_UNIT_ENTER_FOREIGN_LANDS',
                'EFFECT_ADJUST_UNIT_ESCORT_MOBILITY', 'EFFECT_ADJUST_UNIT_EXERT_ZOC',
                'EFFECT_ADJUST_UNIT_HIDDEN_VISIBILITY', 'EFFECT_ADJUST_UNIT_IGNORE_CLIFF_WALLS',
                'EFFECT_ADJUST_UNIT_IGNORE_RIVERS', 'EFFECT_ADJUST_UNIT_IGNORE_SHORES',
                'EFFECT_ADJUST_UNIT_IGNORE_TERRAIN_COST', 'EFFECT_ADJUST_UNIT_IGNORE_ZOC',
                'EFFECT_ADJUST_UNIT_MOVE_AND_ATTACK', 'EFFECT_ADJUST_UNIT_SEA_MOVEMENT',
                'EFFECT_ADJUST_UNIT_SEE_HIDDEN', 'EFFECT_ADJUST_UNIT_SEE_THROUGH_FEATURES',
                'EFFECT_ADJUST_UNIT_SEE_THROUGH_TERRAIN', 'EFFECT_ADJUST_UNIT_SIGHT',
                'EFFECT_ADJUST_UNIT_TRADE_ROUTE_PLUNDER_IMMUNITY', 'EFFECT_ADJUST_UNIT_VALID_TERRAIN')
            ORDER BY Modifiers.rowid)");
        check(rows.size() == 51, "stock movement modifier count");
        for (const auto& row : rows) {
            auto dynamic = system.GetLibrary().GetModifierFactoryByType(row->GetTypeId());
            check(dynamic && dynamic->effect, row->GetId().c_str());
            auto product = dynamic->effect->create(row, dynamic->collection ? player.object : subject.object);
            check(product && product->apply(subject.object, 0) && product->remove(subject.object, 0),
                  row->GetId().c_str());
        }
        auto round_trip = [&](const auto& owner, const char* id, auto active) {
            check(!active(), id);
            auto result = system.AttachModifier(owner, id, true);
            check(!result.code && result.modifier && result.modifier->GetSubjects() == Modifiers::Objects{subject.object}
                  && active(), id);
            system.ClearModifier(result.modifier);
            check(active(), "retained modifier keeps the effect");
            result.modifier.reset();
            check(!active() && owner->GetOwnedModifiers().empty(), id);
        };
        round_trip(player.object, "MATHEMATICS_ADJUST_SEA_MOVEMENT", [&] { return move.modifiers.extra_moves == 1; });
        round_trip(subject.object, "SPYGLASS_BONUS_SIGHT", [&] { return unit.GetSightRange() == 1; });
        round_trip(subject.object, "COSSACK_MOVE_AND_ATTACK", [&] { return move.move_after_attacking == 1; });
        round_trip(subject.object, "AMPHIBIOUS_BONUS_IGNORE_RIVERS", [&] { return move.CanIgnoreRivers(); });
        round_trip(subject.object, "CAMOUFLAGE_STEALTH", [&] { return move.hidden_visibility; });
        f.unchanged_rng();
    }
    context.ShutdownGame();
    context.Uninitialize();
    GameCore::Context::Globals::ms_pkCurrentContext = previous;
}

void portals() {
    Test::CityProductionFixture f;
    GameCore::Map::Instance map{f.map, f.world};
    f.game.map_instance = &map;
    Components::Context context;
    Components::Game game(context, {});
    f.game.components = &game;
    game.map = game.CreateMap();
    using RoutesManager = GameCore::Map::Route::Manager;
    Routes::Area area;
    area.mountains = true;
    RoutesManager::RegisterComponent(*game.map, "Route", [&](auto*) {
        return std::make_unique<RoutesManager>(f.map, Routes::Layers{[&](const auto&) { return &area; }});
    });
    game.map->CreateComponents();
    auto& routes = *RoutesManager::Edit(f.game);
    routes.Initialize(f.map, [](auto) {});
    auto& tiles = f.yields;
    const auto center = f.city.GetLocation();
    f.game.players[0].id = 0;
    const auto* mountain = f.map.GetPlot(center);
    tiles.plots.at(mountain->index).terrain = 2;
    const auto* coast = f.map.GetAdjacentPlot(center, 0);
    const auto* peak = f.map.GetAdjacentPlot(center, 1);
    const auto* land = f.map.GetAdjacentPlot(center, 2);
    const auto* opposite = f.map.GetAdjacentPlot(center, 5);
    tiles.plots.at(coast->index).terrain = 15;
    tiles.plots.at(peak->index).terrain = 8;
    auto portal = CreateAmount<AddMountainPortal>(f, nullptr);
    check(!portal->Apply({}, 1) && !portal->Remove({}, 1) && !routes.GetIndexedPortal(0), "missing portal subject");
    check(!portal->Apply(f.subject, 1) && routes.GetIndexedPortal(3) && !routes.GetIndexedPortal(4)
          && !routes.GetPortalAtPlot(coast) && !routes.GetPortalAtPlot(peak), "four eligible entrances");
    check(routes.GetPortalAtPlot(land)->HasSourceAt(center) &&
          routes.GetPortalAtPlot(land)->HasExitAt(opposite->location), "new link available to pathfinder");
    tiles.plots.at(land->index).terrain = 2;
    check(!portal->Remove(f.subject, 1) && routes.GetPortalAtPlot(land), "removal skips current mountain");
    tiles.plots.at(land->index).terrain = 15;
    check(!portal->Remove(f.subject, 1) && !routes.GetPortalAtPlot(land) && !routes.GetIndexedPortal(0),
          "removal includes water");
    check(!f.gameplay.GetCallCount() && !f.map_rng.GetCallCount(), "portal consumes no RNG");
    f.game.components = nullptr;
}

void yields() {
    Fixture f;
    auto& unit = *f.grants.InitUnit(0, warrior, center);
    UnitAmountFixture live{f.cities, unit};
    live.effects.units()->objects = &live.objects;
    Test::EffectCatalog catalog{f.game};
    namespace def = GameCore::Definition;
    using namespace GameCore::Definitions;
    Test::AddEffectDefinition(GetYieldDefinitions(), &def::Yield::SetYieldType, "GOLD", 2);
    Test::AddEffectDefinition(GetFeatureDefinitions(), &def::Feature::SetFeatureType, "GROVE", 1);
    Test::AddEffectDefinition(GetTerrainDefinitions(), &def::Terrain::SetTerrainType, "RIDGE", 3);
    live.values.features = PlotRows::features({{.hash = 1}, {.hash = 2, .natural_wonder = true}});
    auto& tiles = live.plots;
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
    live.definition->arguments = {{"FeatureType", "GROVE"}, {"YieldType", "GOLD"}, {"Amount", "1.99609375"}};
    auto feature = GameEffects::Factories::EffectFactory<GrantUnitFeatureYield>().Create(live.params);
    check(feature && !feature->Apply(live.subject, 1) && !feature->Remove(live.subject, 1) &&
          signals == std::vector{1, 2} && treasury.GetGoldBalance() == 512,
          "grant center first then read adjacent features in direction order");
    origin.terrain = adjacent(5).terrain = 3;
    adjacent(4).terrain = 3;
    live.definition->arguments = {{"TerrainType", "RIDGE"}, {"YieldType", "GOLD"}, {"Amount", "2"}};
    auto terrain = GameEffects::Factories::EffectFactory<GrantUnitTerrainYield>().Create(live.params);
    check(terrain && !terrain->Apply(live.subject, 2) && !terrain->Remove(live.subject, 2) &&
          signals == std::vector{1, 2, 4, 6, 8}, "one grant per matching terrain");
    adjacent(2).feature = 1;
    live.definition->arguments = {{"YieldType", "GOLD"}, {"Amount", "-0.00390625"}};
    auto wonder = GameEffects::Factories::EffectFactory<GrantUnitNaturalWonderYield>().Create(live.params);
    check(wonder && !wonder->SupportsRemove() && !wonder->Apply(live.subject, 3) &&
          !wonder->Remove(live.subject, 3) && treasury.GetGoldBalance() == 5 * 256 &&
          signals == std::vector{1, 2, 4, 6, 8, 7, 6, 5}, "each natural wonder tile counts");
    check(!feature->Apply(live.owner, 0) && !terrain->Apply(live.owner, 0) &&
          !wonder->Apply(live.owner, 0) && signals.size() == 8, "reject missing unit before plot lookup");
    unit.operations.location = {1, 0};
    for (auto& tile : tiles.plots) tile.terrain = 3;
    check(!terrain->Apply(live.subject, 4) && signals.size() == 13, "skip missing neighbors at map edge");
    live.definition->arguments.clear();
    check(feature->Initialize(live.params) && terrain->Initialize(live.params) && wonder->Initialize(live.params),
          "default inputs still initialize");
    f.unchanged_rng();
}

} // namespace

int main(int argc, char** argv) {
    try {
        mobility();
        immunity();
        terrain_costs();
        concealment();
        sight();
        portals();
        yields();
        if (argc == 2) stock(argv[1]);
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
