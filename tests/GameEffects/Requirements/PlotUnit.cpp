#include "Database/Sqlite.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "RequirementFixture.hpp"
#include "GameEffects/Requirements/PlotUnit.hpp"

#include "GameCore/City/Districts.hpp"
#include "GameEffects/Requirements/Relation.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "ConstructionFixture.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definitions/Functions.hpp"

#include <iostream>
#include <stdexcept>

extern "C" {
int sqlite3_open_v2(const char*, sqlite3**, int, const char*);
int sqlite3_close(sqlite3*);
}

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace {
using namespace Simulation::Requirements;
using Plot = GameCore::Map::IInstance::Plot;
using Simulation::PlotCoord;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

struct Fixture : Simulation::Test::ConstructionFixture {
    GameCore::Map::Player::Visibility::Manager sight{game};
    Simulation::Harvest::World harvest{builder, sight};
    GameCore::Map::Terrain::Builder terrain{harvest, world};
    PlotArguments args{};
    GameCore::Tag::Repository tags{{"UNIT_ONE"}, {"FIRST"}, {{101, 0}}, {{0, 0}}};
    std::shared_ptr<GameEffects::SimpleRequirementDefinition> definition = std::make_shared<GameEffects::SimpleRequirementDefinition>();
    Parameters params{definition, std::make_shared<ModifierObject>(0),
                      std::make_shared<ModifierObject>(1)};
    const Plot* context = neighbor(0);
    const Plot* subject = p;
    PlotUnit a{0,1,0x30004}, b{1,1,0x30004}, another{1,1,0x40004};
    Signal<> a_moves, b_moves;
    bool fixed = false;
    GameCore::Game::DiplomaticRelations diplomacy{3};
    GameCore::Player::Diplomacy players[3];
    int turn = 2;
    RelationQueries relations{diplomacy, turn, {}, [](int) { return true; }};
    PlotConditions data{terrain, {
        [&](const Object& obj) { return obj == params.context ? context : subject; },
        [&](const Object& obj) { return fixed ? nullptr : obj == params.context ? &a_moves : &b_moves; },
        [&](const Object& obj) {
            const auto* tile = obj == params.context ? context : subject;
            return tile ? tile->index : -1;
        }}};

    Fixture() {
        for (auto& tile : yields.plots) tile.terrain = 0;
        data.arguments = [&](const Parameters&) { return args; };
        data.unit = [&](const Object& obj) { return obj == params.context ? &a : &b; };
        data.player = [](const Object& obj) { return obj ? obj->GetInstanceId() : -1; };
        data.relations = &relations;
        definition->arguments = {{"DistrictType", "DISTRICT_HARBOR"}};
        args.tag = "FIRST";
        args.unit_type = 1;
        data.tags = &tags;
        grants.types.resize(3);
        grants.types[1].hash = 101;
        grants.types[2].hash = 102;
        a.operations.location = context->location;
        b.operations.location = subject->location;
        for (int i = 0; i != 3; ++i) {
            game.players[i].id = players[i].player = i;
            diplomacy.players[i] = &players[i];
            grants.State(i).build_units = {0, 1, 2};
        }
    }
    template<class T> void factory(GameEffects::RequirementSystem& system, std::string_view name) {
        check(T::GetTypeName() == name && data.Register(system, 33, name), "registered name");
        auto leaf = system.leaf_types.at(33).create();
        check(std::dynamic_pointer_cast<T>(leaf) && leaf->Initialize(params), "typed leaf");
    }
    PlotUnit& place(int owner, unsigned id, int type, const Plot* at, int layer = 0) {
        auto& state = grants.State(owner);
        auto& result = state.units.try_emplace(id, PlotUnit{owner, type, id}).first->second;
        result.operations.location = at->location;
        grants.occupants.AddUnit({PlayerTypes(owner), id, ComponentID::UNIT}, at->location, layer, map);
        state.movement.units[id].combat = 1;
        return result;
    }
    void moved(const PlotUnit& unit) {
        data.unit_moved.Emit(unit, {2, 4}, {3, 4});
    }
};

void registration() {
    Fixture f;
    GameEffects::RequirementSystem s;
    f.factory<GameEffects::Requirements::PlotAdjacentToOwner>(s, "REQUIREMENT_PLOT_ADJACENT_TO_OWNER");
    f.factory<GameEffects::Requirements::PlotAdjacentToOwnerAtWar>(s, "REQUIREMENT_PLOT_ADJACENT_TO_OWNER_AT_WAR");
    f.factory<GameEffects::Requirements::PlotAdjacentFriendlyTerritory>(s, "REQUIREMENT_PLOT_ADJACENT_FRIENDLY_TERRITORY");
    f.factory<GameEffects::Requirements::PlotUnitCityHasAnyDistrict>(s, "REQUIREMENT_PLOT_UNIT_CITY_HAS_ANY_DISTRICT");
    f.factory<GameEffects::Requirements::PlotUnitCityHasDistrictSameOwner>(s, "REQUIREMENT_PLOT_UNIT_CITY_HAS_DISTRICT_SAME_OWNER");
    f.factory<GameEffects::Requirements::PlotUnitEmbarked>(s, "REQUIREMENT_PLOT_UNIT_EMBARKED");
    f.factory<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches>(s, "REQUIREMENT_PLOT_ADJACENT_FRIENDLY_UNIT_TAG_MATCHES");
    f.factory<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches>(s, "REQUIREMENT_PLOT_ADJACENT_FRIENDLY_UNIT_TYPE_MATCHES");
    f.factory<GameEffects::Requirements::PlotAdjacentUnitTypeMatches>(s, "REQUIREMENT_PLOT_ADJACENT_UNIT_TYPE_MATCHES");
    f.factory<GameEffects::Requirements::PlotUnitTypeMatches>(s, "REQUIREMENT_PLOT_UNIT_TYPE_MATCHES");
    f.factory<GameEffects::Requirements::PlotNearbyFriendlyUnitTagMatches>(s, "REQUIREMENT_PLOT_NEARBY_UNIT_TAG_MATCHES");
    f.factory<GameEffects::Requirements::PlotUnitFlanked>(s, "REQUIREMENT_PLOT_UNIT_FLANKED");
    check(f.data.unit_moved.Empty() && f.a_moves.Empty() && f.b_moves.Empty() &&
          f.relations.war.Empty() && f.relations.peace.Empty(), "released handlers");
}

void native_adjacency(Simulation::Test::DefinitionContext& catalog) {
    Fixture f;
    GameCore::Map::Instance live{f.map, f.world};
    catalog.game.map_instance = &live;
    f.game.map_instance = &live;
    f.processor.players[0].valid = true;
    f.game.player_to_index[0] = f.game.player_to_id[0] = f.game.players[0].id = 0;
    auto& units = f.grants.State(0);
    auto& a = *units.AddUnitSlot();
    auto& b = *units.AddUnitSlot();
    a.operations.location = b.operations.location = {0, 6};
    Simulation::Modifiers::Events::Objects objects{f.cities, f.yields, {}};
    Simulation::Modifiers::EffectBindings bindings;
    bindings.objects = &objects;
    GameEffects::Instance effects{objects.pool, std::move(bindings)};
    auto& system = effects.GetRequirementSystem();
    const auto context = objects.MakeObject(&a), subject = objects.MakeObject(&b);
    using Adjacent = GameEffects::Requirements::PlotAdjacentToOwner;
    const auto type = GameCore::Utilities::MakeHash(Adjacent::GetTypeName());
    check(system.library.GetRequirementFactoryByType(type) && !system.GetRequirementFactoryByType(type),
          "default native adjacency factory without plot services");
    auto make = [&](const char* id, bool extended) {
        auto def = std::make_shared<GameEffects::SimpleRequirementDefinition>(id, type);
        def->arguments.emplace_back("MinDistance", "0");
        if (extended) def->arguments.emplace_back("MaxDistance", "2");
        system.AddRequirementDefinition(def);
        return std::dynamic_pointer_cast<Adjacent>(system.GetRequirement(context, subject, id));
    };
    auto adjacent = make("ADJACENT_UNIT_REQUIREMENT", false);
    auto aura = make("AOE_REQUIRES_OWNER_ADJACENCY", true);
    check(adjacent && aura && adjacent != aura && adjacent->IsMet() && aura->IsMet() &&
          system.GetRequirement(context, subject, "ADJACENT_UNIT_REQUIREMENT") == adjacent,
          "distinct stock definitions and shared same-tile requirement");
    auto move = [&](PlotUnit& unit, PlotCoord to) {
        const auto from = std::exchange(unit.operations.location, to);
        f.game.GetSignals().unit_moved.Emit(&unit, from, to);
    };
    move(b, {15, 6});
    check(adjacent->IsMet() && aura->IsMet(), "wrapped map distance one");
    move(a, {1, 6});
    check(!adjacent->IsMet() && aura->IsMet(), "context moves to distance two");
    move(b, {14, 6});
    check(!adjacent->IsMet() && !aura->IsMet(), "subject moves beyond both limits");
    move(a, {15, 6});
    check(adjacent->IsMet() && aura->IsMet(), "both limits restored");
    auto invalid = system.GetRequirement(context, objects.MakeObject(&f.game.players[0]), "ADJACENT_UNIT_REQUIREMENT");
    check(invalid && invalid->GetState() == GameEffects::NeverMet, "missing plot interface");
    invalid.reset();
    adjacent.reset();
    aura.reset();
    move(b, {8, 6});
    check(system.GetAllRequirements().empty(), "movement listeners release both units");
    catalog.game.map_instance = nullptr;
}

// tests/plot_adjacency.py supplies unit components, positions and references.
// The expected states stay with the caller.
void captured_adjacency(const char* database) {
    sqlite3* raw = nullptr;
    const auto status = sqlite3_open_v2(database, &raw, 1, nullptr);
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
    check(!status, "open XP2 gameplay database");
    Simulation::Test::ConstructionFixture f;
    Simulation::Map::LiveCityMap grid{106, 66, true, false};
    f.game.map = &grid;
    GameCore::Map::Improvement::Yields plots{grid, f.defs};
    GameCore::Map::Improvement::Builder builder{f.cities, plots};
    Simulation::Wonders::World land{builder};
    GameCore::Map::Instance map{grid, land};
    f.game.map_instance = &map;
    auto catalog = std::make_unique<Simulation::Test::DefinitionContext>(f.game);
    catalog->context.m_pGameplayDatabase = std::make_unique<Database::SQLiteConnection>(raw);
    Simulation::Modifiers::Events::Objects objects{f.cities, plots, {}};
    Simulation::Modifiers::EffectBindings bindings;
    bindings.objects = &objects;
    GameEffects::Instance effects{objects.pool, std::move(bindings)};
    auto& system = effects.GetRequirementSystem();
    Simulation::Modifiers::Objects held;
    for (int i = 0; i < 1199; ++i) {
        int key, owner, subtype, x, y;
        unsigned id, value;
        check(bool(std::cin >> key >> owner >> id >> subtype >> value >> x >> y), "unit manifest");
        f.processor.players[owner].valid = true;
        f.game.player_to_index[owner] = f.game.player_to_id[owner] = f.game.players[owner].id = owner;
        auto& unit = f.grants.State(owner).units.try_emplace(id, owner, 0, id).first->second;
        unit.operations.location = {x, y};
        objects.pool.SetNextInstanceId(key);
        auto object = objects.MakeObject(&unit, subtype, value);
        check(object->GetInstanceId() == key && objects.pool.FindObject(key) == object, "archive object identity");
        held.push_back(object);
    }
    std::vector<Leaf> leaves;
    for (int i = 0; i < 4806; ++i) {
        std::string name;
        int context, subject;
        check(bool(std::cin >> name >> context >> subject), "requirement manifest");
        auto leaf = system.GetRequirement(objects.pool.FindObject(context), objects.pool.FindObject(subject), name);
        check(dynamic_cast<GameEffects::Requirements::PlotAdjacentToOwner*>(leaf.get()), "stock adjacency factory");
        std::cout.put(char(leaf->GetState()));
        leaves.push_back(leaf);
    }
    check(system.GetAllRequirements().size() == leaves.size(), "distinct archived requirements");
}

void distance() {
    Fixture f;
    GameEffects::Requirements::PlotAdjacentToOwner adjacent(f.data);
    check(adjacent.Initialize(f.params) && adjacent.Test() == GameEffects::RequirementState::Met, "adjacent mobile actors");
    f.context = f.p;
    f.a_moves.Emit();
    check(!adjacent.IsMet(), "zero distance below default minimum");
    f.subject = f.neighbor(0);
    f.b_moves.Emit();
    check(adjacent.IsMet(), "subject move");
    f.context = nullptr;
    check(adjacent.Test() == GameEffects::RequirementState::NotMet, "unplaced mobile actor");
    f.fixed = true;
    check(adjacent.Test() == GameEffects::RequirementState::NeverMet, "unplaced fixed actor");
    f.context = f.p;
    check(adjacent.Test() == GameEffects::RequirementState::AlwaysMet, "fixed success");
    f.definition->arguments = {{"MinDistance", "258.75"}, {"MaxDistance", "260"}};
    check(adjacent.OnInitialize(f.params) && adjacent.Test() == GameEffects::RequirementState::NeverMet && f.a_moves.Empty(),
          "full signed range and detachment");
    f.data.has_plot = [&](const Object& obj) { return obj == f.params.context; };
    check(adjacent.Initialize(f.params) && adjacent.Test() == GameEffects::RequirementState::NeverMet, "missing plot interface");
}

void war_distance() {
    Fixture f;
    GameEffects::Requirements::PlotAdjacentToOwnerAtWar leaf(f.data);
    PlayerView a{f.game.players[0]}, b{f.game.players[1]}, c{f.game.players[2]};
    auto& war = f.diplomacy.war_types[f.diplomacy.index(0,1)];
    check(leaf.Initialize(f.params) && leaf.Test() == GameEffects::RequirementState::NotMet, "adjacent and peaceful");
    war = 1;
    f.relations.war.Emit(b, c, 1, false);
    check(!leaf.IsMet(), "war signal ignores subject alone");
    f.relations.war.Emit(b, a, 1, false);
    check(leaf.IsMet(), "context on second side");
    f.context = f.p;
    f.moved(f.another);
    check(leaf.IsMet(), "unit generation matters");
    f.moved(f.a);
    check(!leaf.IsMet(), "context movement invalidates");
    f.fixed = true;
    check(leaf.Test() == GameEffects::RequirementState::NeverMet, "fixed pair outside range");
    f.subject = f.neighbor(0);
    f.moved(f.b);
    check(leaf.GetState() == GameEffects::RequirementState::Met, "in-range war remains mutable");
    war = -1;
    f.relations.peace.Emit(a, b);
    check(!leaf.IsMet(), "peace signal");
    war = 1;
    leaf.OnWarDeclared(0,2);
    check(leaf.IsMet(), "any context war rechecks the pair");
    war = -1;
    leaf.OnPeaceDeclared(2,0);
    leaf.OnUnitMoved(f.a);
    check(!leaf.IsMet(), "direct peace and movement");
    f.data.player = [](const Object&) { return 0; };
    check(leaf.Test() == GameEffects::RequirementState::NeverMet, "same player");
    f.data.player = {};
    check(!leaf.OnInitialize(f.params) && leaf.Test() == GameEffects::RequirementState::NeverMet, "no player interface");
}

void territory() {
    Fixture f;
    GameEffects::Requirements::PlotAdjacentFriendlyTerritory leaf(f.data);
    Simulation::UnitUpgrade::Territory territory;
    f.data.territory = &territory;
    check(leaf.Initialize(f.params) && !leaf.IsMet(), "unowned neighborhood");
    f.cities.plots.at(f.neighbor(0)->index).owner = 2;
    territory.suzerain = [](int) { return 0; };
    leaf.OnPlotAnnexed(nullptr);
    check(!leaf.IsMet() && leaf.TestAdjacentPlot(f.p, f.neighbor(0)) == GameEffects::RequirementState::Met, "suzerain and null event");
    f.data.annexed.Emit(f.p);
    check(leaf.IsMet(), "any annexation refreshes neighbors");
    f.data.unit = {};
    leaf.OnPlotAnnexed(f.p);
    check(!leaf.IsMet(), "missing context unit");
}

void unit_districts() {
    Fixture f;
    auto& tile = f.other(0);
    tile.owner = 0;
    tile.city_id = 42;
    Simulation::DistrictConstruction::Placed placed(f.yields, *f.context, 0);
    auto& d = placed.work;
    d.SetType(2);
    d.SetLocation(f.map, f.context->location.x, f.context->location.y);
    d.SetCity(f.city);
    tile.district = &placed.state;
    f.yields.cities[0].districts.push_back(&placed.state);
    f.defs.districts[1].replaced_by = {2};
    GameEffects::Requirements::PlotUnitCityHasAnyDistrict any(f.data);
    GameEffects::Requirements::PlotUnitCityHasDistrictSameOwner same(f.data);
    check(any.Initialize(f.params) && same.Initialize(f.params) && !any.IsMet() &&
          !same.IsMet(), "incomplete and foreign");
    placed.state.complete = true;
    f.data.district_constructed.Emit(d);
    check(!any.IsMet() && any.Test() == GameEffects::RequirementState::Met && !same.IsMet(),
          "context tested, subject location used for district changes");
    f.moved(f.a);
    check(!any.IsMet(), "wrong unit owner");
    f.moved(f.b);
    check(any.IsMet(), "subject unit movement refreshes context");
    f.b.owner = 0;
    same.OnDistrictUpdated(&d);
    check(same.IsMet(), "subject stands elsewhere in same city with replacement");
    f.definition->arguments.emplace_back("ExactMatch", "true");
    check(same.Initialize(f.params) && same.TestPlot(f.p) == GameEffects::RequirementState::NotMet, "exact match");
    f.definition->arguments.pop_back();
    f.subject = f.context;
    check(same.Initialize(f.params) && same.IsMet(), "matching owner and city");
    placed.state.pillaged = true;
    f.data.district_pillaged.Emit(d);
    check(!any.IsMet() && same.IsMet(), "city HasDistrict uses completion while any-district checks functioning");
    placed.state.pillaged = false;
    f.data.district_repaired.Emit(d);
    check(any.IsMet(), "repair");
    f.defs.districts[2].internal_only = true;
    any.OnDistrictUpdated(&d);
    check(!any.IsMet(), "internal-only district");
    f.defs.districts[2].internal_only = false;
    placed.state.complete = false;
    f.data.district_destroyed.Emit(d);
    check(!same.IsMet(), "city change");
    f.definition->arguments.emplace_back("MustBeFunctioning", "false");
    check(same.Initialize(f.params) && same.IsMet(), "allow incomplete city entry");
    f.definition->arguments = {{"DistrictType", "UNKNOWN"}};
    check(!same.PlotRequirement_OnInitialize(f.params), "unresolved district");
    f.data.unit = {};
    any.OnDistrictUpdated(nullptr);
    same.OnDistrictUpdated(nullptr);
    any.OnUnitMoved(f.b);
    check(any.Initialize(f.params) && same.TestPlot(f.p) == GameEffects::RequirementState::NeverMet, "nonunit subject");
    f.data.has_plot = [](const Object&) { return false; };
    check(!any.OnInitialize(f.params) && any.Test() == GameEffects::RequirementState::NotMet, "no plot interfaces");
}

void embarked() {
    Fixture f;
    GameEffects::Requirements::PlotUnitEmbarked leaf(f.data);
    f.fixed = true;
    check(leaf.Initialize(f.params) && leaf.TestPlot(nullptr) == GameEffects::RequirementState::NeverMet &&
          leaf.GetState() == GameEffects::RequirementState::NeverMet, "no unit count");
    f.grants.layer_zero_counts[f.p->index] = 1;
    f.grants.occupants.AddUnit({PlayerTypes(0), 9, ComponentID::UNIT}, f.p->location, 0, f.map);
    f.grants.State(0).movement.units[9].embarked = true;
    f.moved(f.a);
    check(leaf.GetState() == GameEffects::RequirementState::NeverMet && leaf.TestPlot(f.p) == GameEffects::RequirementState::NotMet,
          "land movement ignored and sentinel-layer lookup differs from layer zero");
    f.plot.terrain = 1;
    f.moved(f.another);
    check(leaf.GetState() == GameEffects::RequirementState::NotMet, "occupied water refresh even on unrelated movement");
    f.grants.layer_zero_counts[f.p->index] = 255;
    leaf.OnUnitMoved();
    check(leaf.GetState() == GameEffects::RequirementState::NotMet && leaf.TestPlot(f.p) == GameEffects::RequirementState::NeverMet,
          "signed count gates both update and test");
}

void friendly_tag() {
    Fixture f;
    GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches leaf(f.data);
    f.args.tag = "UNKNOWN";
    check(!leaf.Initialize(f.params), "unknown unit tag");
    f.args.tag = "FIRST";
    f.place(0, 8, 2, f.context, 0);
    f.place(0, 9, 1, f.context, 41);
    check(leaf.Initialize(f.params) && leaf.IsMet(), "tag includes context center and higher layers by default");
    f.args.include_center = false;
    check(leaf.Initialize(f.params) && leaf.Test() == GameEffects::RequirementState::NotMet, "exclude center");
    auto& candidate = f.place(2, 7, 1, f.p, 41);
    Simulation::UnitUpgrade::Territory territory;
    f.data.territory = &territory;
    check(!leaf.IsFriendlyUnit(0, 2) && leaf.Test() == GameEffects::RequirementState::NotMet, "foreign unit");
    territory.suzerain = [](int owner) { return owner == 2 ? 0 : -1; };
    f.tags.type_tags.clear();
    check(leaf.IsFriendlyUnit(0, 2) && leaf.Test() == GameEffects::RequirementState::Met, "cached definition mask and suzerain");
    f.moved(f.b);
    check(leaf.IsMet(), "bound subject invalidates to rescan context");
    territory.suzerain = {};
    f.moved(f.b);
    check(!leaf.IsMet(), "lost friendship");
    candidate.type = 2;
    territory.allied = [](int owner, int observer) { return owner == 2 && observer == 1; };
    const PlotCoord far{1, 1};
    leaf.OnUnitMoved(candidate, far, f.neighbor(2)->location);
    check(!leaf.IsMet(), "untagged arrival");
    candidate.type = 1;
    f.data.unit_moved.Emit(candidate, far, f.neighbor(2)->location);
    check(leaf.IsMet() && leaf.Test() == GameEffects::RequirementState::NotMet, "arrival uses subject alliance and subject neighborhood");
    leaf.OnUnitMoved(candidate, f.neighbor(2)->location, f.subject->location);
    check(!leaf.IsMet(), "excluded center triggers rescan");
    leaf.OnUnitMoved(candidate, far, f.neighbor(1)->location);
    leaf.OnUnitMoved(candidate, f.neighbor(1)->location, PlotCoord::Default());
    check(leaf.IsMet(), "invalid destination ignored");
    leaf.OnUnitMoved(candidate, f.neighbor(1)->location, far);
    check(!leaf.IsMet(), "leaving adjacency");
    f.fixed = true;
    check(leaf.Initialize(f.params) && f.data.unit_moved.Empty(), "fixed plot skips movement");
}

void friendly_type() {
    Fixture f;
    struct Binding : PlotPairRequirement {
        using PlotPairRequirement::PlotPairRequirement;
        using PlotPairRequirement::CascadePlayer;
        using PlotPairRequirement::CascadeUnit;
        GameEffects::RequirementState Test() override { return GameEffects::RequirementState::NotMet; }
    } binding(f.data);
    check(binding.Initialize(f.params) && binding.CascadeUnit() == &f.b && binding.CascadePlayer() == 1,
          "interfaces prefer subject");
    GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches leaf(f.data);
    f.args.unit_type = -1;
    check(!leaf.Initialize(f.params), "unknown unit type");
    f.args.unit_type = 1;
    auto& candidate = f.place(1, 5, 2, f.p, 7);
    f.grants.State(1).build_units[1] = 2;
    check(leaf.Initialize(f.params) && leaf.Test() == GameEffects::RequirementState::NotMet && leaf.TestUnit(1, candidate),
          "default excludes center even with replacement");
    const PlotCoord far{1, 1};
    f.data.unit_moved.Emit(candidate, far, f.p->location);
    check(leaf.IsMet() && leaf.Test() == GameEffects::RequirementState::NotMet, "type callback accepts arrival at excluded center");
    leaf.OnUnitMoved(candidate, f.p->location, far);
    check(!leaf.IsMet(), "leaving center");
    f.args.include_center = true;
    check(leaf.Initialize(f.params) && leaf.IsMet(), "include center");
    f.args.include_center = false;
    f.place(1, 6, 1, f.neighbor(4), 7);
    check(leaf.Initialize(f.params) && leaf.IsMet(), "exact type accepted despite replacement");
    f.data.unit = [&](const Object& o) -> const PlotUnit* { return o == f.params.context ? &f.a : nullptr; };
    f.data.player = [&](const Object& o) { return o == f.params.context ? 0 : -1; };
    check(binding.CascadeUnit() == &f.a && binding.CascadePlayer() == 0, "context fallback");
    f.moved(f.a);
    check(!leaf.IsMet() && !leaf.IsFriendlyUnit(0, 1), "fallback movement rescan");
    Simulation::UnitUpgrade::Territory territory;
    f.data.territory = &territory;
    territory.allied = [](int owner, int observer) { return owner == 1 && observer == 0; };
    check(leaf.IsFriendlyUnit(0, 1) && leaf.Test() == GameEffects::RequirementState::Met, "candidate owner's alliance");
    f.fixed = true;
    check(leaf.Initialize(f.params) && f.data.unit_moved.Empty(), "fixed subject");
}

void unit_types() {
    Fixture f;
    GameEffects::Requirements::PlotAdjacentUnitTypeMatches adj(f.data);
    GameEffects::Requirements::PlotUnitTypeMatches same(f.data);
    f.a.operations.location = f.p->location;
    f.args.layer_q8 = 7 * 256 + 1;
    f.grants.State(2).build_units[1] = 2;
    f.grants.occupants.AddUnit({PlayerTypes(2), 77, ComponentID::UNIT}, f.p->location, 7, f.map);
    auto& center = f.place(2, 5, 1, f.p, 7);
    f.place(2, 6, 2, f.neighbor(1), 7);
    check(adj.Initialize(f.params) && same.Initialize(f.params) && !adj.IsMet() && !same.IsMet(),
          "adjacent default layer, stale id and replaced base type");
    center.type = 2;
    f.place(2, 7, 2, f.neighbor(3));
    f.moved(f.b);
    check(!adj.IsMet() && !same.IsMet() && adj.Test() == GameEffects::RequirementState::Met && same.Test() == GameEffects::RequirementState::Met,
          "subject movement ignored, context unit location and explicit layer id used");
    f.moved(f.a);
    check(adj.IsMet() && same.IsMet(), "context movement");
    f.a.operations.location = PlotCoord::Default();
    same.OnUnitMoved(f.a);
    adj.OnUnitMoved(f.a);
    check(!same.IsMet() && !adj.IsMet(), "no center plot");
    f.data.unit = {};
    check(same.Initialize(f.params) && adj.Initialize(f.params) && f.data.unit_moved.Empty(),
          "nonunit subject does not subscribe");
}

void nearby() {
    Fixture f;
    GameEffects::Requirements::PlotNearbyFriendlyUnitTagMatches leaf(f.data);
    check(leaf.Initialize(f.params) && leaf.IsMet(), "foreign subject with tag at range one");
    f.b.type = 2;
    check(leaf.Test() == GameEffects::RequirementState::Met, "successful tag cached");
    f.subject = f.context;
    f.moved(f.another);
    check(leaf.IsMet(), "different generation");
    f.moved(f.b);
    check(leaf.GetState() == GameEffects::RequirementState::NotMet, "zero range");
    f.context = f.p;
    f.moved(f.a);
    check(leaf.IsMet(), "context motion");
    check(leaf.Initialize(f.params) && leaf.Test() == GameEffects::RequirementState::NeverMet, "new initialization resets tag cache");
    f.b.type = -1;
    leaf.OnUnitMoved(f.b);
    check(leaf.IsMet(), "missing definition still allows distance");
    f.b.type = 1;
    f.args.max_range_q8 = 0;
    check(leaf.Initialize(f.params) && leaf.Test() == GameEffects::RequirementState::NotMet, "inverted bounds");
    f.data.unit = {};
    check(leaf.Initialize(f.params) && leaf.Test() == GameEffects::RequirementState::NeverMet && f.data.unit_moved.Empty(), "missing subject unit");
}

void flanked() {
    Fixture f;
    f.fixed = true;
    GameEffects::Requirements::PlotUnitFlanked leaf(f.data);
    f.place(0, 2, 1, f.context);
    f.place(1, 3, 1, f.p);
    f.place(0, 4, 1, f.p);
    f.place(2, 5, 1, f.p, 7);
    auto& second = f.place(2, 6, 1, f.p);
    second.operations.delayed_death = true;
    check(leaf.Initialize(f.params) && leaf.GetState() == GameEffects::RequirementState::NeverMet, "friendly, upper layer and dying units excluded");
    second.operations.delayed_death = false;
    f.grants.State(2).movement.units[6].combat = 0;
    check(leaf.TestPlot(f.p) == GameEffects::RequirementState::NeverMet, "noncombat neighbor");
    f.grants.State(2).movement.units[6].ranged_combat = 1;
    check(leaf.TestPlot(nullptr) == GameEffects::RequirementState::Met, "two different foreign owners on one neighbor of context");
    f.grants.layer_zero_counts[f.p->index] = 3;
    f.moved(f.a);
    check(!leaf.IsMet(), "land subject does not refresh");
    f.plot.terrain = 1;
    f.moved(f.another);
    check(leaf.IsMet(), "occupied water subject refreshes on any movement");
    f.data.player = {};
    leaf.OnUnitMoved();
    check(leaf.GetState() == GameEffects::RequirementState::NeverMet, "missing context player");
}

void test_constructors() {
    Fixture f;
    using Simulation::Test::CheckFreshRequirement;
    CheckFreshRequirement(GameEffects::Requirements::PlotNearbyFriendlyUnitTagMatches(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotAdjacentToOwner(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotAdjacentUnitTypeMatches(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotUnitFlanked(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotUnitTypeMatches(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotAdjacentFriendlyTerritory(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotAdjacentToOwnerAtWar(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotUnitCityHasAnyDistrict(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotUnitCityHasDistrictSameOwner(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotUnitEmbarked(f.data));
}

} // namespace

int main(int argc, char** argv) try {
    if (argc == 2) {
        captured_adjacency(argv[1]);
        return 0;
    }
    auto catalog = std::make_unique<Simulation::Test::DefinitionContext>();
    catalog->context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    auto district = std::make_unique<GameCore::Definition::District>();
    district->SetDistrictType("DISTRICT_HARBOR");
    district->SetCollectionIndex(1);
    const_cast<GameCore::Definition::DistrictCollection&>(GameCore::Definitions::GetDistrictDefinitions())
        .push_back(std::move(district));
    test_constructors();
    registration();
    native_adjacency(*catalog);
    distance();
    war_distance();
    territory();
    unit_districts();
    embarked();
    friendly_tag();
    friendly_type();
    unit_types();
    nearby();
    flanked();
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}
