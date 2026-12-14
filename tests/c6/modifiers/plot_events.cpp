#include "GameCore/Definition/collections.hpp"
#include "GameCore/Definition/unit.hpp"
#include "c6/modifiers/instance.hpp"
#include "combat_event_fixture.hpp"
#include "c6/eras/eras.hpp"
#include "c6/initialization/make_hash.hpp"
#include "c6/initialization/player_events.hpp"
#include "c6/modifiers/events/objects/artifact_extraction.hpp"
#include "c6/modifiers/events/objects/combat_results.hpp"
#include "c6/modifiers/events/objects/unit_death.hpp"
#include "c6/modifiers/events/plot_events.hpp"
#include "c6/modifiers/world_effects.hpp"
#include "c6/religion/combat_strength.hpp"
#include "c6/requirements/requirement_system.hpp"
#include "c6/stats/game_stats.hpp"

namespace {
using namespace c6::modifiers;
namespace req = c6::requirements;

struct Rules : OwnerFixture {
    unit_lifetime::Manager units{cities};
    TagRepository tags;
    stats::GameStats records;
    combat::CombatProposals proposals;
    ev::PlotEvents events{objects, units, tags, &records, &proposals};
    RequirementSystem requirements;
    Object player;
    eras::Speed speed{100, {{init::MakeHash("SCALING_HALF"), 50}}};
    ModifierArguments spawn{{"UnitType", "UNIT_MODE_ZOMBIE"}, {"AllowUniqueOverride", "false"},
                            {"AllowAlternativeLocation", "true"}, {"Amount", "1"}};

    Rules() {
        config.slots[0].level = init::barbarian;
        config.slots[1] = init::Slot{3, 2, 4, init::major};
        for (int i : {0, 1}) {
            game.players[i].id = game.player_to_index[i] = game.player_to_id[i] = i;
            game.players[i].initialized = processor.players[i].valid = true;
        }
        proposals.objects = &objects;
        player = objects.MakeObject(&game.players[0]);
        tile.city_id = key.id;
        grants.types.resize(4);
        for (int i = 0; i < 3; ++i) grants.types[i].hash = 100 + i;
        grants.types[3] = {init::MakeHash("UNIT_MODE_ZOMBIE"), 123};
        grants.State(0).build_units = {0, 1, 2, 3};
        grants.duration_speed = &speed;
        grants.plot = [this](const auto&, const Map::Plot& plot) {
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
        auto def = std::make_shared<req::Definition>();
        def->id = id;
        def->type = init::MakeHash(kind);
        def->arguments.assign(args.begin(), args.end());
        check(events.Register(requirements, def->type, kind), "registered requirement");
        requirements.AddRequirementDefinition(def);
    }

    req::Leaf leaf(const Object& object, const char* id) {
        return requirements.GetRequirement(player, object, id);
    }

    std::shared_ptr<SimpleModifierDefinition> definition(ModifierArguments args) {
        auto def = std::make_shared<SimpleModifierDefinition>();
        def->arguments = std::move(args);
        return def;
    }
};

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
    check(match && match->GetState() == req::AlwaysMet &&
          f.leaf(subject, "case")->GetState() == req::NeverMet &&
          f.leaf(f.player, "match")->GetState() == req::NeverMet, "exact formation text on unit only");
    f.unit.type = 1;
    f.add("empty", name);
    check(f.leaf(subject, "empty")->GetState() == req::NeverMet && match->IsMet(),
          "null row rejects and initialized requirement stays constant");
}

void attach_unit() {
    Rules f;
    init::MinorCivBonuses bonuses;
    ModifierSystem system;
    AttachmentBindings bindings{&system, f.grants, bonuses, {},
        [&](const init::StartingUnit& unit) { return f.objects.MakeObject(&unit); }};
    auto child = f.definition({{"Amount", "5"}});
    child->type = 1;
    child->id = "CHILD";
    system.GetLibrary().factories[1] = std::make_shared<DynamicModifierFactory>(
        Resolve{}, nullptr, std::make_shared<EffectFactory>(bindings.Factory(1, "EFFECT_DO_NOTHING").value()));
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
    ranged_operations::Results result(&away.actor, &home.actor, nullptr, f.p.location);
    const auto event = ev::MakeObject(f.objects, &result);
    check(effect->apply(event, 2) && system.GetModifiersOwnedBy(unit).size() == 2 &&
          effect->remove(event, 3) && !system.GetModifier(first->GetInstanceId()) &&
          system.GetModifiersOwnedBy(unit).size() == 1, "owner defender and first matching removal");
    result.SetUnit(ranged_operations::Slot::defender, nullptr);
    check(!effect->apply(event, 4) && !effect->remove(event, 4), "no matching combat member");
    result.SetUnit(ranged_operations::Slot::attacker, &home.actor);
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
    auto unknown = std::make_shared<ModifierObject>(77);
    auto collection = factory.create(unknown);
    Objects items{one};
    check(factory.type == 14 && collection && collection->IsStreamingCollection() &&
          !collection->GetItems(items) && items == Objects{one}, "combat stream has no snapshot");
    init::StartingUnit other{1, 1, 9};
    Participant home(f, f.unit), away(f, other);
    ranged_operations::Results result;
    using ranged_operations::Slot;
    Random expected{true};
    expected.Reset(456);
    int count = 0;
    std::weak_ptr<ModifierObject> temporary;
    collection->GetOnItemsAddedOrRemoved().Subscribe([&](const Object& object, bool added) {
        auto* event = dynamic_cast<ev::CombatResultsObject*>(object.get());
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
    init::StartingUnit other{1, 1, 9};
    Participant attacker(f, f.unit), defender(f, other);
    ranged_operations::Results result(&attacker.actor, &defender.actor, nullptr, f.p.location);
    auto combat = [&] {
        f.records.OnCombatOccuredBeforeSignal(result);
        signals.combat_occurred.Emit(result);
    };
    combat();
    check(!event && !f.gameplay.calls, "survivors skip the death rolls");
    other.operations.delayed_death = true;
    combat();
    Random expected{true};
    expected.Reset(456);
    auto* death = dynamic_cast<ev::UnitDeathObject*>(event.get());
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
    check(delay && delay->GetState() == req::NotMet, "waiting");
    signals.turn_started.Emit(f.processor.turn = 37);
    check(delay->GetState() == req::Met, "scaled turn equality");
    signals.turn_started.Emit(f.processor.turn = 38);
    check(delay->GetState() == req::NeverMet, "expired");
    delay.reset();
    check(signals.turn_started.Empty(), "turn subscription retired");
    f.add("chance", "REQUIREMENT_RANDOM_VALUE_LESS_THAN_OR_EQUAL_TO",
          {{"Chance", "20"}, {"Index", "1"}, {"Scaling", "SCALING_HALF"}});
    check(f.leaf(event, "chance")->IsMet() == (death->GetRandomValue(1) <= 40), "saved scaled roll");

    ResourceClimate fuel;
    climate::Manager climate{fuel, &f.yields};
    WorldBindings world{f.b, climate};
    auto def = f.definition({{"Amount", "1"}, {"Key", "GAME_NUMBER_OF_ZOMBIE_DEATHS"}});
    auto effect = world.Factory(1, "EFFECT_ADJUST_GAME_PROPERTY")->create(def, f.player);
    auto& properties = f.game.EditDynamicProperties();
    auto key = init::MakeHash("GAME_NUMBER_OF_ZOMBIE_DEATHS");
    check(effect && effect->apply(event, 1) && properties.GetVariant(key).AsInt() == 1, "game property");
    properties.SetVariant(key, INT32_MAX);
    check(effect->apply(event, 1) && properties.GetVariant(key).AsInt() == INT32_MIN &&
          effect->remove(event, 1) && properties.GetVariant(key).AsInt() == INT32_MAX, "wrapping change");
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
    DynamicModifierFactory spawn(f.requirements.Resolver(), std::make_shared<CollectionFactory>(*collection),
                                 std::make_shared<EffectFactory>(*factory));
    def->id = "TOWERDEFENSE_SPAWN_ZOMBIE_ON_EACH_ARTIFACT_EXTRACTION";
    auto modifier = spawn.Create(f.player, def, {});
    modifier->Activate();
    signals.artifact_extracted.Emit(&f.unit, nullptr, 7);
    check(!f.gameplay.calls && modifier->GetSubjects().empty(), "null plot");
    f.grants.plot = [&f](const auto&, const Map::Plot& plot) {
        return init::PlacementPlot{.terrain = 0, .impassable = plot.index == f.p.index, .revealed = true};
    };
    signals.artifact_extracted.Emit(&f.unit, &f.p, 7);
    auto objects = modifier->GetSubjects();
    check(objects.size() == 1 && f.grants.State(0).units.size() == 2, "artifact unit created through modifier");
    for (const auto& [id, unit] : f.grants.State(0).units)
        if (id != f.unit.id)
            check(unit.GetType() == 3 && unit.GetLocation().IsValid() && unit.GetLocation() != f.p.location,
                  "invalid original plot redirects the unit");
    auto* event = dynamic_cast<ev::ArtifactExtractionObject*>(objects[0].get());
    check(event && event->GetPlot() == &f.p, "artifact location");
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
    ranged_operations::Site site{0};
    ranged_operations::District district{site, damage, effects};
    Participant attacker(f, f.unit);
    ranged_operations::Results result(&attacker.actor, nullptr, nullptr, f.p.location);
    result.SetDistrict(ranged_operations::Slot::defender, &district);
    std::weak_ptr<ModifierObject> temporary;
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
    combat::MeleeUnit defender{.owner = 1};
    combat::StrengthProposal proposal{0, defender, &f.p, combat::CombatType::ranged};
    auto id = f.proposals.ProposeCombat(proposal);
    auto leaf = std::static_pointer_cast<req::SimpleRequirement>(f.leaf(f.proposals.GetCollection().front(), "human"));
    check(leaf && leaf->IsMet(), "opposing human");
    f.config.slots[1].status = 1;
    check(leaf->Test() == req::NotMet, "opposing AI");
    f.proposals.ForgetCombat(id);
    check(leaf->Test() == req::NotMet, "forgotten proposal");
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
}
