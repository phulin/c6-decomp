#include "Simulation/FoundCity/PlotYieldEffect.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameEffects/Effects/AdjustGameProperty.hpp"
#include "Simulation/Movement/Plot.hpp"
#include "GameCore/Game/Instance.hpp"
#include "Simulation/Modifiers/EffectFactory.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameEffects/Effects/CityFounding.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/GameEventHandler.hpp"
#include "GameEffects/Requirements/Plot.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "DefinitionContext.hpp"
#include "CombatEventFixture.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/Objects/ArtifactExtraction.hpp"
#include "GameEffects/Objects/CombatResults.hpp"
#include "GameEffects/Objects/UnitDeath.hpp"
#include "GameEffects/Objects/PlotEvents.hpp"
#include "GameEffects/Effects/World.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameCore/Game/Stats.hpp"

namespace {
using namespace Simulation::Modifiers;
namespace req = Simulation::Requirements;

struct Rules : OwnerFixture {
    GameCore::Unit::Manager units{cities};
    GameCore::Tag::Repository tags;
    GameCore::Game::Stats records;
    GameEffects::CombatProposals proposals;
    ev::PlotEvents events{objects, units, tags, &records, &proposals};
    GameEffects::RequirementSystem requirements;
    Object player;
    Eras::Speed speed{100, {{GameCore::Utilities::MakeHash("SCALING_HALF"), 50}}};
    ModifierArguments spawn{{"UnitType", "UNIT_MODE_ZOMBIE"}, {"AllowUniqueOverride", "false"},
                            {"AllowAlternativeLocation", "true"}, {"Amount", "1"}};

    Rules() {
        config.slots[0].level = init::barbarian;
        config.slots[1] = GameCore::Configuration::Player::Instance{3, 2, 4, init::major};
        for (int i : {0, 1}) {
            game.players[i].id = game.player_to_index[i] = game.player_to_id[i] = i;
            game.players[i].initialized = processor.players[i].valid = true;
        }
        proposals.objects = &objects;
        player = objects.MakeObject(&game.players[0]);
        tile.city_id = key.id;
        grants.types.resize(4);
        for (int i = 0; i < 3; ++i) grants.types[i].hash = 100 + i;
        grants.types[3] = {GameCore::Utilities::MakeHash("UNIT_MODE_ZOMBIE"), 123};
        grants.State(0).build_units = {0, 1, 2, 3};
        grants.duration_speed = &speed;
        grants.plot = [this](const auto&, const GameCore::Map::IInstance::Plot& plot) {
            return init::PlacementPlot{.terrain = yields.plots.at(plot.index).terrain, .revealed = true};
        };
        tags.tag_names = {"CLASS_ZOMBIE"};
        tags.hash_types = {{grants.types[3].hash, 0}};
        tags.type_tags = {{0, 0}};
        gameplay.Reset(456);
        processor.turn = 12;
        records.Initialize(game.GetSignals(), 4, 0);
    }

    void add(std::string id, const char* kind, ModifierArguments args = {}) {
        auto def = std::make_shared<GameEffects::SimpleRequirementDefinition>();
        def->id = id;
        def->type = GameCore::Utilities::MakeHash(kind);
        def->arguments.assign(args.begin(), args.end());
        check(events.Register(requirements, def->type, kind), "registered requirement");
        requirements.AddRequirementDefinition(def);
    }

    req::Leaf leaf(const Object& object, const char* id) {
        return requirements.GetRequirement(player, object, id);
    }

    std::shared_ptr<GameEffects::SimpleModifierDefinition> definition(ModifierArguments args) {
        auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
        def->arguments = std::move(args);
        return def;
    }
};

void plot_yield_events() {
    using GameCore::Utilities::MakeHash;
    Rules f;
    Test::DefinitionContext catalog(f.game);
    catalog.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    auto& yields = const_cast<GameCore::Definition::YieldCollection&>(GameCore::Definitions::GetYieldDefinitions());
    auto food = std::make_unique<GameCore::Definition::Yield>();
    food->SetYieldType("YIELD_FOOD");
    food->SetCollectionIndex(0);
    yields.push_back(std::move(food));
    auto& resources = const_cast<GameCore::Definition::ResourceCollection&>(GameCore::Definitions::GetResourceDefinitions());
    auto rice = std::make_unique<GameCore::Definition::Resource>();
    rice->name = "RESOURCE_RICE";
    rice->collection_index = 0;
    resources.push_back(std::move(rice));
    auto& improvements = const_cast<GameCore::Definition::ImprovementCollection&>(GameCore::Definitions::GetImprovementDefinitions());
    auto farm = std::make_unique<GameCore::Definition::Improvement>();
    farm->SetImprovementType("IMPROVEMENT_FARM");
    farm->SetCollectionIndex(1);
    improvements.push_back(std::move(farm));

    GameCore::Player::Districts districts{{}, {}};
    GameCore::City::Districts production{districts, f.yields, {&f.district}};
    f.city.queue.effects.districts = &production;
    f.city.buildings.entries = {{static_cast<std::int16_t>(f.p.index)}};
    f.objects.rules[{ev::Source::building, 0}] = {MakeHash("BUILDING_WATER_MILL"), {"WATERMILL_ADDRICEFOOD"}};
    f.objects.rules[{ev::Source::improvement, 0}] = {MakeHash("IMPROVEMENT_STEPWELL"), {"STEPWELL_FARMADJACENCY_FOOD"}};
    f.cities.BindPlotYields(f.yields);
    f.cities.plots[f.p.index].improvement_owner = 0;
    f.cities.SetPurchasedByCity(f.p.location, 0, f.key.id);
    const auto& adjacent = *f.map.GetPlot(f.neighbor(0));
    auto& neighbor = f.yields.plots.at(adjacent.index);
    neighbor.resource = 0;
    f.tile.resource = -1;
    auto bonus = [&](const auto& tile) { return tile.effects->GetPlotYield(GameCore::YieldTypes(0)); };
    auto& registry = f.cities.PlotModifiers();
    auto& signals = f.game.GetSignals();
    req::PlotConditions conditions{f.b, {}};
    const auto stepwell = registry.GetCollection().front().object;
    int destroyed = 0;
    {
        EffectBindings bindings;
        bindings.plot_conditions = &conditions;
        const auto city = MakeHash("MODIFIER_CITY_PLOT_YIELDS_ADJUST_PLOT_YIELD");
        const auto single = MakeHash("MODIFIER_SINGLE_PLOT_ADJUST_PLOT_YIELDS");
        const auto owner = MakeHash("OWNER_PLOT_BONUS");
        const auto effect = MakeHash("EFFECT_ADJUST_PLOT_YIELD");
        bindings.modifiers.rows = {{MakeHash("COLLECTION_CITY_PLOT_YIELDS"), effect, city},
                                   {MakeHash("COLLECTION_SINGLE_PLOT_YIELDS"), effect, single},
                                   {MakeHash("COLLECTION_OWNER"), effect, owner}};
        GameEffects::Instance game(f.objects.pool, std::move(bindings));
        auto& system = game.GetModifierSystem();
        auto& requirements = game.GetRequirementSystem();
        ev::GameplayEvents events(f.objects, system);
        check(&game.GetPlotYields() == &registry && registry.system == &system && registry.GetCollection().size() == 1,
              "placement and instance share existing entries");
        const auto configure = [&](const char* name, unsigned type, const char* set, const char* id,
                                   const char* test, const char* key, const char* value) {
            auto leaf = std::make_shared<GameEffects::SimpleRequirementDefinition>(id, MakeHash(test));
            leaf->arguments.emplace_back(key, value);
            requirements.AddRequirementDefinition(leaf);
            requirements.AddRequirementSetDefinition(std::make_shared<GameEffects::SimpleRequirementSetDefinition>(
                std::vector<std::string>{id}, set, MakeHash("REQUIREMENTSET_TEST_ALL")));
            auto definition = f.definition({{"YieldType", "YIELD_FOOD"}, {"Amount", "1"}});
            definition->id = name;
            definition->type = type;
            definition->subject_set = set;
            system.AddModifierDefinition(definition);
        };
        configure("WATERMILL_ADDRICEFOOD", city, "RESOURCE_IS_RICE", "REQUIRES_RICE_IN_PLOT",
                  "REQUIREMENT_PLOT_RESOURCE_TYPE_MATCHES", "ResourceType", "RESOURCE_RICE");
        configure("STEPWELL_FARMADJACENCY_FOOD", single, "PLOT_ADJACENT_TO_FARM_REQUIREMENTS", "REQUIRES_PLOT_ADJACENT_FARM",
                  "REQUIREMENT_PLOT_ADJACENT_IMPROVEMENT_TYPE_MATCHES", "ImprovementType", "IMPROVEMENT_FARM");
        events.OnBuildingConstructed_AttachGameEffects(&f.city, 0, 77, true);
        events.OnImprovementConstructed_AttachGameEffects(GameEffects::ImprovementReference(f.cities, &f.p, 0));
        check(system.GetAllModifiers().size() == 2 && !bonus(f.tile), "Water Mill and Stepwell start without matching plots");
        f.cities.SetPurchasedByCity(adjacent.location, 0, f.key.id);
        check(bonus(neighbor) == 1 && !bonus(f.tile), "Water Mill reaches newly purchased rice");
        neighbor.improvement = 1;
        signals.improvement_constructed.Emit(&adjacent, GameCore::ImprovementInitializationParameters(1));
        check(bonus(f.tile) == 1 && bonus(neighbor) == 1, "adjacent farm adds food only to the Stepwell");
        neighbor.pillaged = true;
        signals.improvement_pillaged.Emit(&adjacent, 1);
        check(!bonus(f.tile) && bonus(neighbor) == 1, "farm pillage preserves Water Mill food");
        neighbor.pillaged = false;
        signals.improvement_repaired.Emit(&adjacent, 1);
        check(bonus(f.tile) == 1, "farm repair restores Stepwell food");
        events.OnImprovementPillaged_DetatchGameEffects(&f.p, 0);
        check(!bonus(f.tile) && signals.improvement_repaired.Empty(), "Stepwell removal reverses yield and disconnects");
        events.OnImprovementRepaired_AttachGameEffects(&f.p, 0);
        const auto previous = f.cities.plots.at(adjacent.index).yield_effect;
        WorkerCityID other{0, f.key.id + 1};
        f.cities.players[0].cities.try_emplace(other.id, other, f.religion);
        f.cities.SetPurchasedByCity(adjacent.location, 0, other.id);
        check(!registry.GetPlotYields(previous) && !bonus(neighbor) && bonus(f.tile) == 1,
              "transfer drops the old Water Mill subject without moving the Stepwell");
        f.cities.SetPurchasedByCity(adjacent.location, 0, f.key.id);
        check(bonus(neighbor) == 1, "returning plot rejoins Water Mill");
        events.OnBuildingDestroyed_DetachGameEffects(&f.city, 0, 0, false);
        check(!bonus(neighbor) && signals.resource_harvested.Empty(), "building destruction removes the rice listener");
        events.OnBuildingConstructed_AttachGameEffects(&f.city, 0, 77, true);
        check(bonus(neighbor) == 1 && !signals.resource_harvested.Empty(), "reconstruction scans current plots");
        auto child = f.definition({{"YieldType", "YIELD_FOOD"}, {"Amount", "2"}});
        child->type = owner;
        child->id = "PLOT_CHILD";
        check(system.AttachModifier(stepwell, child, true).code == 0 &&
              stepwell->GetOwnedModifiers().size() == 1 && bonus(f.tile) == 3,
              "a plot subject can own a second live modifier");
        f.cities.yield_destroyed = [&](const auto& item) {
            check(item.object->GetOwnedModifiers().empty() && registry.GetCollection().empty() && !neighbor.effects && !f.tile.effects &&
                  system.GetModifierDefinition("WATERMILL_ADDRICEFOOD"), "plot teardown precedes definition release");
            ++destroyed;
        };
    }
    f.cities.yield_destroyed = {};
    check(stepwell->GetPlotYields().GetPlotYield(GameCore::YieldTypes(0)) == 3 && stepwell->GetOnDestroyed().Empty(),
          "disable precedes plot destruction and suppresses effect reversal");
    check(destroyed == 2 && !registry.system && registry.GetCollectionItemAddedEvent().Empty() &&
          signals.improvement_repaired.Empty() && signals.resource_harvested.Empty() &&
          f.objects.pool.GetObjects().empty() && !f.gameplay.calls, "instance releases plot data, subscriptions and owners");
}

void formation_class() {
    Rules f;
    GameCore::Definition::UnitCollection rows;
    auto row = std::make_unique<GameCore::Definition::Unit>();
    row->SetFormationClass("FORMATION_CLASS_LAND_COMBAT");
    rows.m_Definitions.resize(3);
    rows.push_back(std::move(row));
    f.events.unit_definitions = &rows;
    auto subject = f.objects.MakeObject(&f.unit);
    constexpr auto name = "REQUIREMENT_UNIT_FORMATION_CLASS_MATCHES";
    f.add("match", name, {{"UnitFormationClass", "FORMATION_CLASS_LAND_COMBAT"}});
    f.add("case", name, {{"UnitFormationClass", "formation_class_land_combat"}});
    auto match = f.leaf(subject, "match");
    check(match && match->GetState() == GameEffects::RequirementState::AlwaysMet &&
          f.leaf(subject, "case")->GetState() == GameEffects::RequirementState::NeverMet &&
          f.leaf(f.player, "match")->GetState() == GameEffects::RequirementState::NeverMet, "exact formation text on unit only");
    f.unit.type = 1;
    f.add("empty", name);
    check(f.leaf(subject, "empty")->GetState() == GameEffects::RequirementState::NeverMet && match->IsMet(),
          "null row rejects and initialized requirement stays constant");
}

void attach_unit() {
    Rules f;
    init::MinorCivBonuses bonuses;
    GameEffects::ModifierSystem system;
    AttachmentBindings bindings{&system, f.grants, bonuses, {},
        [&](const GameCore::Unit::Instance& unit) { return f.objects.MakeObject(&unit); }};
    auto child = f.definition({{"Amount", "5"}});
    child->type = 1;
    child->id = "CHILD";
    GameEffects::Instance effects{f.objects.pool};
    auto noop = std::make_shared<GameEffects::Factories::EffectFactory<GameEffects::Effects::DoNothing>>();
    system.GetLibrary().factories[1] = std::make_shared<GameEffects::Factories::DynamicModifierFactory>(
        Resolve{}, nullptr, std::make_shared<EffectFactory>(BindEffectFactory(effects, noop)));
    system.AddModifierDefinition(child);
    auto factory = bindings.Factory(2, "EFFECT_ATTACH_UNIT_MODIFIER").value();
    auto definition = f.definition({{"ModifierId", "CHILD"}, {"Amount", "9"}});
    auto effect = factory.create(definition, f.player);
    auto unit = f.objects.MakeObject(&f.unit);
    check(!effect->apply(f.player, 1) && effect->apply(unit, 1), "direct unit only");
    const auto first = system.GetModifiersOwnedBy(unit).at(0);
    check(first->GetDefinition() == child, "no forwarded overrides");
    auto& other = f.grants.State(1).units.try_emplace(8, 1, 1, 8).first->second;
    Participant home(f, f.unit), away(f, other);
    GameCore::Combat::Results result(&away.actor, &home.actor, nullptr, f.p.location);
    const auto event = ev::MakeObject(f.objects, &result);
    check(effect->apply(event, 2) && system.GetModifiersOwnedBy(unit).size() == 2 &&
          effect->remove(event, 3) && !system.GetModifier(first->GetInstanceId()) &&
          system.GetModifiersOwnedBy(unit).size() == 1, "owner defender and first matching removal");
    result.SetUnit(RangedOperations::Slot::defender, nullptr);
    check(!effect->apply(event, 4) && !effect->remove(event, 4), "no matching combat member");
    result.SetUnit(RangedOperations::Slot::attacker, &home.actor);
    check(effect->remove(event, 5) && !effect->remove(unit, 6), "attacker removal and no child");
    bindings.system = nullptr;
    auto missing = factory.create(definition, f.player);
    check(missing && !missing->apply(unit, 7) && !missing->remove(unit, 8), "missing system");
}

void player_combat() {
    Rules f;
    auto factory = f.events.Collection(14, "COLLECTION_PLAYER_COMBAT_RESULTS").value();
    auto& signal = f.game.GetSignals().combat_occurred;
    auto one = f.objects.MakeObject(&f.game.players[1]);
    auto unknown = std::make_shared<GameEffects::Objects::ModifierObject>(77);
    auto collection = factory.create(unknown);
    Objects items{one};
    check(factory.type == 14 && collection && collection->IsStreamingCollection() &&
          !collection->GetItems(items) && items == Objects{one}, "combat stream has no snapshot");
    GameCore::Unit::Instance other{1, 1, 9};
    Participant home(f, f.unit), away(f, other);
    GameCore::Combat::Results result;
    using RangedOperations::Slot;
    GameCore::Random expected{true};
    expected.Reset(456);
    int count = 0;
    std::weak_ptr<GameEffects::Objects::ModifierObject> temporary;
    collection->GetOnItemsAddedOrRemoved().Subscribe([&](const Object& object, bool added) {
        auto* event = dynamic_cast<GameEffects::Objects::CombatResults*>(object.get());
        check(added && event && event->GetCombatResults() == &result && temporary.expired(),
              "fresh combat event points to emitted result");
        temporary = object;
        for (int i = 0; i < 3; ++i) check(event->GetRandomValue(i) == expected.Get(100), "combat draw order");
        if (++count == 1) check(collection->Initialize(one), "rebind to defender during dispatch");
        if (count == 4) collection.reset();
    });
    auto emit = [&](int wanted) {
        signal.Emit(result);
        check(count == wanted && temporary.expired() && f.gameplay == expected,
              "one temporary and three draws per matching result");
    };
    result.SetUnit(Slot::interceptor, &home.actor);
    emit(0);
    result.SetUnit(Slot::attacker, &away.actor);
    emit(0);
    result.SetUnit(Slot::attacker, &home.actor);
    emit(1);
    emit(1);
    result.SetUnit(Slot::defender, &away.actor);
    emit(2);
    check(collection->Initialize(unknown), "absent player interface keeps previous ID");
    result.SetUnit(Slot::attacker, nullptr);
    emit(3);
    result.SetUnit(Slot::attacker, &away.actor);
    emit(4);
    emit(4);
    check(!collection && signal.Empty(), "self-release disconnects combat subscription");
}

void deaths() {
    Rules f;
    auto& signals = f.game.GetSignals();
    auto collection = f.events.Collection(1, "COLLECTION_ALL_UNIT_DEATHS")->create(f.player);
    Objects items;
    check(collection && collection->Items(items) && items.size() == 1 && !f.gameplay.calls, "ID zero");
    check(collection->Initialize(f.player), "reinitialize combat subscription");
    Object event;
    collection->GetOnItemsAddedOrRemoved().Subscribe([&](const Object& object, bool added) {
        check(added && !event, "single death dispatch");
        event = object;
    });
    GameCore::Unit::Instance other{1, 1, 9};
    Participant attacker(f, f.unit), defender(f, other);
    GameCore::Combat::Results result(&attacker.actor, &defender.actor, nullptr, f.p.location);
    auto combat = [&] {
        f.records.OnCombatOccuredBeforeSignal(result);
        signals.combat_occurred.Emit(result);
    };
    combat();
    check(!event && !f.gameplay.calls, "survivors skip the death rolls");
    other.operations.delayed_death = true;
    combat();
    GameCore::Random expected{true};
    expected.Reset(456);
    auto* death = dynamic_cast<GameEffects::Objects::UnitDeath*>(event.get());
    check(death && death->GetTurnOfDeath() == 12, "saved combat turn");
    for (int i = 0; i < 3; ++i) check(death->GetRandomValue(i) == expected.Get(100), "roll order");
    items.clear();
    check(collection->Items(items) && items.size() == 2 && items.back() == event, "inclusive kill count");
    const ModifierArguments zombie{{"UnitType", "UNIT_MODE_ZOMBIE"}};
    f.add("killer", "REQUIREMENT_UNITDEATH_KILLED_BY_SPECIFIC_UNIT_TYPE", zombie);
    f.add("victim", "REQUIREMENT_UNITDEATH_SPECIFIC_UNIT_TYPE", zombie);
    f.add("unit", "REQUIREMENT_UNITDEATH_KILLED_BY_UNIT");
    f.add("barbarian", "REQUIREMENT_PLAYER_IS_BARBARIAN");
    check(f.leaf(event, "killer")->IsMet() && !f.leaf(event, "victim")->IsMet() &&
          f.leaf(event, "unit")->IsMet() && f.leaf(event, "barbarian")->IsMet(), "typed snapshot and context");
    check(!f.leaf(f.player, "killer") && !f.leaf(f.player, "victim") && !f.leaf(f.player, "unit") &&
          !f.leaf(items.front(), "unit")->IsMet(), "death-only requirements reject unrelated subjects");
    f.add("delay", "REQUIREMENT_UNITDEATH_X_TURNS_AGO",
          {{"Turns", "50"}, {"Scaling", "True"}, {"ScalingType", "SCALING_HALF"}});
    auto delay = f.leaf(event, "delay");
    check(delay && delay->GetState() == GameEffects::RequirementState::NotMet, "waiting");
    signals.turn_started.Emit(f.processor.turn = 37);
    check(delay->GetState() == GameEffects::RequirementState::Met, "scaled turn equality");
    signals.turn_started.Emit(f.processor.turn = 38);
    check(delay->GetState() == GameEffects::RequirementState::NeverMet, "expired");
    delay.reset();
    check(signals.turn_started.Empty(), "turn subscription retired");
    f.add("chance", "REQUIREMENT_RANDOM_VALUE_LESS_THAN_OR_EQUAL_TO",
          {{"Chance", "20"}, {"Index", "1"}, {"Scaling", "SCALING_HALF"}});
    check(f.leaf(event, "chance")->IsMet() == (death->GetRandomValue(1) <= 40), "saved scaled roll");

    auto* context = GameCore::Context::Globals::ms_pkCurrentContext;
    Test::DefinitionContext live{f.game};
    GameCore::Game::Instance active;
    auto* previous = std::exchange(GameCore::Context::Globals::ms_pkCurrentGame, &active);
    GameEffects::Instance effects(f.objects.pool);
    auto def = f.definition({{"Amount", "1"}, {"Key", "GAME_NUMBER_OF_ZOMBIE_DEATHS"}});
    auto effect = GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameProperty>{}.Create(
        {effects, std::make_shared<DefinitionRef>(def), f.player});
    auto& properties = f.game.EditDynamicProperties();
    auto key = GameCore::Utilities::MakeHash("GAME_NUMBER_OF_ZOMBIE_DEATHS");
    check(effect && effect->Apply(event, 1) && properties.GetVariant(key).AsInt() == 1, "game property");
    properties.SetVariant(key, INT32_MAX);
    check(effect->Apply(event, 1) && properties.GetVariant(key).AsInt() == INT32_MIN &&
          effect->Remove(event, 1) && properties.GetVariant(key).AsInt() == INT32_MAX, "wrapping change");
    GameCore::Context::Globals::ms_pkCurrentGame = previous;
    GameCore::Context::Globals::ms_pkCurrentContext = context;
    collection.reset();
    combat();
    check(signals.combat_occurred.Empty() && f.gameplay == expected, "listener teardown and no rerolls");
}

void artifact() {
    Rules f;
    auto& signals = f.game.GetSignals();
    auto def = f.definition(f.spawn);
    auto factory = f.events.Effect(1, "EFFECT_GRANT_FREE_UNIT_ON_PLOT");
    auto collection = f.events.Collection(2, "COLLECTION_ALL_ARTIFACT_EXTRACTIONS");
    check(factory && collection && !f.events.Collection(3, "unknown"), "plot factories");
    GameEffects::Factories::DynamicModifierFactory spawn(f.requirements.Resolver(), std::make_shared<CollectionFactory>(*collection),
                                 std::make_shared<EffectFactory>(*factory));
    def->id = "TOWERDEFENSE_SPAWN_ZOMBIE_ON_EACH_ARTIFACT_EXTRACTION";
    auto modifier = spawn.Create(f.player, def, {});
    modifier->Activate();
    signals.artifact_extracted.Emit(&f.unit, nullptr, 7);
    check(!f.gameplay.calls && modifier->GetSubjects().empty(), "null plot");
    f.grants.plot = [&f](const auto&, const GameCore::Map::IInstance::Plot& plot) {
        return init::PlacementPlot{.terrain = 0, .impassable = plot.index == f.p.index, .revealed = true};
    };
    signals.artifact_extracted.Emit(&f.unit, &f.p, 7);
    auto objects = modifier->GetSubjects();
    check(objects.size() == 1 && f.grants.State(0).units.size() == 2, "artifact unit created through modifier");
    for (const auto& [id, unit] : f.grants.State(0).units)
        if (id != f.unit.id)
            check(unit.GetType() == 3 && unit.GetLocation().IsValid() && unit.GetLocation() != f.p.location,
                  "invalid original plot redirects the unit");
    auto* event = dynamic_cast<GameEffects::Objects::ArtifactExtraction*>(objects[0].get());
    check(event && event->GeometryPlot() == &f.p, "artifact location");
    const auto roll = event->GetRandomValue(0);
    f.add("inclusive", "REQUIREMENT_RANDOM_VALUE_LESS_THAN_OR_EQUAL_TO", {{"Chance", std::to_string(roll)}});
    check(f.leaf(objects[0], "inclusive")->IsMet() && !f.leaf(f.player, "inclusive")->IsMet(), "inclusive comparison");
    auto invalid = factory->create(def, objects[0]);
    check(!invalid->apply(objects[0], 1), "missing player");
    auto missing = factory->create(f.definition({{"UnitType", "UNKNOWN"}}), f.player);
    check(missing->apply(objects[0], 1) && f.grants.State(0).units.size() == 2, "unknown type handled");
    modifier.reset();
    check(signals.artifact_extracted.Empty() && f.gameplay.calls == 1, "artifact teardown");
}

void district() {
    Rules f;
    f.add("attacker", "REQUIREMENT_COMBAT_RESULTS_ATTACKING_UNIT_HAS_TAG", {{"Tag", "CLASS_ZOMBIE"}});
    f.add("district", "REQUIREMENT_COMBAT_RESULTS_DEFENDER_IS_DISTRICT");
    f.add("population", "REQUIREMENT_RANDOM_VALUE_LESS_THAN_OR_EQUAL_TO",
          {{"Chance", "2"}, {"PopulationScaling", "true"}});
    auto collection = f.events.Collection(1, "COLLECTION_COMBAT_RESULTS")->create(f.player);
    auto effect = f.events.Effect(2, "EFFECT_STEAL_POP_ON_PLOT_TO_CREATE_UNIT")->create(f.definition(f.spawn), f.player);
    DistrictEffects effects;
    int hp = 0, wall = 0;
    TurnDistrict damage{f.district.id, hp, wall};
    RangedOperations::Site site{0};
    RangedOperations::District district{site, damage, effects};
    Participant attacker(f, f.unit);
    GameCore::Combat::Results result(&attacker.actor, nullptr, nullptr, f.p.location);
    result.SetDistrict(RangedOperations::Slot::defender, &district);
    std::weak_ptr<GameEffects::Objects::ModifierObject> temporary;
    collection->GetOnItemsAddedOrRemoved().Subscribe([&](const Object& object, bool added) {
        temporary = object;
        check(added && object->temporary && f.leaf(object, "attacker")->IsMet() &&
              f.leaf(object, "district")->IsMet(), "typed combat results");
        f.city.city.population = 50;
        check(f.leaf(object, "population")->IsMet(), "population scaling");
        f.city.city.population = 1;
        check(!effect->apply(object, 1) && f.city.city.population == 1, "last resident protected");
        f.city.city.population = 2;
        f.grants.State(0).build_units[3] = -1;
        auto failed = f.events.Effect(2, "EFFECT_STEAL_POP_ON_PLOT_TO_CREATE_UNIT")->create(
            f.definition({{"UnitType", "UNIT_MODE_ZOMBIE"}, {"Amount", "1"}}), f.player);
        check(failed->apply(object, 1) && f.city.city.population == 1 && f.grants.State(0).units.size() == 1,
              "failed replacement creation keeps the population deduction");
        f.city.city.population = 2;
        check(effect->apply(object, 1) && f.city.city.population == 1, "population deducted");
    });
    f.game.GetSignals().combat_occurred.Emit(result);
    check(temporary.expired() && f.gameplay.calls == 3 && f.grants.State(0).units.size() == 2,
          "district unit created and temporary released");
}

void opponent() {
    Rules f;
    f.add("human", "REQUIREMENT_COMBAT_OTHER_PLAYER_IS_HUMAN");
    Combat::MeleeUnit defender{.owner = 1};
    GameEffects::ProposedCombat proposal{0, defender, &f.p, Combat::CombatType::ranged};
    auto id = f.proposals.ProposeCombat(proposal);
    auto leaf = std::static_pointer_cast<GameEffects::Requirements::SimpleRequirement>(f.leaf(f.proposals.GetCollection().front(), "human"));
    check(leaf && leaf->IsMet(), "opposing human");
    f.config.slots[1].status = 1;
    check(leaf->Test() == GameEffects::RequirementState::NotMet, "opposing AI");
    f.proposals.ForgetCombat(id);
    check(leaf->Test() == GameEffects::RequirementState::NotMet, "forgotten proposal");
}
} // namespace

int main() {
    formation_class();
    attach_unit();
    player_combat();
    deaths();
    artifact();
    district();
    opponent();
    plot_yield_events();
}
