#include "Simulation/Modifiers/EffectFactory.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "PlotRows.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/ProductionItem.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameEffects/Collections/PlayerImprovements.hpp"
#include "GovernorEffectFixture.hpp"
#include "GameEffects/Effects/AdjustNeutralizeIndefinitely.hpp"
#include "GameEffects/Effects/AttachModifierPlotUnitsEffect.hpp"
#include "GameEffects/Effects/AttachModifierToAdjacentPlotUnits.hpp"
#include "GameEffects/Effects/GrantYieldPerResourceTypeInCity.hpp"
#include "GameEffects/Requirements/PlayerIsMajor.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ExternalTypes.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/CityHasCounterspy.hpp"
#include "GameEffects/Requirements/CityIsProducingProject.hpp"
#include "TerrainFixture.hpp"

namespace {
using namespace Simulation::Modifiers;
namespace ev = Simulation::Modifiers::Events;

struct Society : Fixture {
    ev::Objects objects{cities, yields};
    ev::SocietyBindings data{objects, build};
    ResourceClimate fuel;
    GameCore::Game::Climate::Manager climate{fuel, &yields};
    WorldBindings world{b, climate};
    init::GrantPlayer& roster = grants.State(0);
    WorkerCityID key{0, 42};
    GameCore::City::Instance& city = cities.players[0].cities.try_emplace(key.id, key, roster.religion).first->second;
    Object player, subject;
    GameCore::Game::Signals& signals = game.GetSignals();
    GameEffects::RequirementSystem requirements;
    Society() {
        game.players[0].id = 0;
        game.players[0].game = &game;
        game.grants = &grants;
        processor.players[0].valid = true;
        game.player_to_id[0] = game.player_to_index[0] = 0;
        player = objects.MakeObject(&game.players[0]);
        city.identity.location = p.location;
        subject = objects.MakeObject(&city);
        grants.types.resize(2);
        grants.types[1].spy = true;
    }
    Simulation::Requirements::Leaf Leaf(unsigned type, std::string_view name, const Object& target) {
        auto definition = std::make_shared<GameEffects::SimpleRequirementDefinition>();
        definition->type = type;
        definition->id = name;
        check(data.Register(requirements, type, name), "register native leaf");
        requirements.AddRequirementDefinition(definition);
        auto leaf = requirements.GetRequirement(player, target, definition->id);
        check(bool(leaf), "create leaf on live subject");
        return leaf;
    }
};

void conditions() {
    Society f;
    using namespace Simulation::Requirements;
    auto project = f.Leaf(1, "REQUIREMENT_CITY_IS_PRODUCING_PROJECT", f.subject);
    check(!project->IsMet(), "empty queue");
    f.city.queue.entries = {{{ProductionKind::building, 0}}, {{ProductionKind::project, 0}}};
    check(static_cast<GameEffects::Requirements::CityIsProducingProject&>(*project).Test() == GameEffects::RequirementState::NotMet, "only front order counts");
    f.city.queue.entries.erase(f.city.queue.entries.begin());
    f.signals.player_turn_start.Emit(1);
    check(!project->IsMet(), "other player turn");
    f.signals.player_turn_start.Emit(0);
    check(project->IsMet(), "front project at subject turn");

    auto major = f.Leaf(2, "REQUIREMENT_PLAYER_IS_MAJOR", f.subject);
    check(major->GetState() == GameEffects::RequirementState::AlwaysMet, "city exposes major player");
    auto plain = f.objects.pool.Share(std::make_shared<GameEffects::Objects::ModifierObject>(0));
    auto fallback = f.Leaf(3, "REQUIREMENT_PLAYER_IS_MAJOR", plain);
    check(fallback->GetState() == GameEffects::RequirementState::AlwaysMet, "context fallback");
    f.config.slots[0].level = init::barbarian;
    auto minor = f.Leaf(4, "REQUIREMENT_PLAYER_IS_MAJOR", f.player);
    check(minor->GetState() == GameEffects::RequirementState::NeverMet && major->GetState() == GameEffects::RequirementState::AlwaysMet, "constant requirement");

    auto& spy = *f.roster.CreateAt(2);
    spy.type = 1;
    auto counter = f.Leaf(5, "REQUIREMENT_CITY_HAS_COUNTERSPY", f.subject);
    check(!counter->IsMet(), "no spy in city");
    f.cities.plots[f.p.index].purchased = f.key;
    f.grants.plot = [](const auto&, const auto&) { return init::PlacementPlot{}; };
    check(f.grants.Set(spy, f.p.location, 0, 0) && counter->IsMet(), "live placement enters city");
    const auto* other = f.map.GetAdjacentPlot(f.p.location, 0);
    f.cities.plots[other->index].purchased = WorkerCityID{1, f.key.id};
    check(f.grants.Set(spy, other->location, 0, 0) && !counter->IsMet(), "full city key on exit");
    spy.operations.SetLocation(f.p.location);
    GameCore::Unit::Instance foreign{1, 1, 2}, ordinary{0, 0, 3};
    f.signals.unit_destroyed.Emit(&foreign);
    f.signals.unit_destroyed.Emit(&ordinary);
    f.signals.unit_moved.Emit(&spy, f.p.location, f.p.location);
    check(!counter->IsMet() && static_cast<GameEffects::Requirements::CityHasCounterspy&>(*counter).Test() == GameEffects::RequirementState::Met, "owner, spy and boundary filters");
    f.signals.unit_moved.Emit(&spy, init::invalid, f.p.location);
    check(counter->IsMet(), "missing endpoint refreshes");
    spy.operations.delayed_death = true;
    f.signals.unit_destroyed.Emit(&spy);
    check(!counter->IsMet(), "delayed death excluded");
    project.reset();
    counter.reset();
    check(f.signals.player_turn_start.Empty() && f.signals.unit_destroyed.Empty() &&
          f.signals.unit_moved.Empty(), "leaf listeners disconnected");
}

void improvements() {
    Society f;
    auto factory = f.data.Collection(1, "COLLECTION_PLAYER_IMPROVEMENTS");
    check(factory && !factory->create({}), "reject non-player");
    auto collection = factory->create(f.player);
    auto& list = f.build.players[0];
    auto& tile = f.cities.plots.at(f.p.index);
    tile.improvement_owner = 0;
    f.tile.improvement = 3;
    list.AddImprovement(f.p.index);
    auto* other = f.map.GetAdjacentPlot(f.p.location, 0);
    list.AddImprovement(other->index);
    f.yields.plots.at(other->index).improvement = 2;
    f.yields.plots.at(other->index).pillaged = true;
    Objects items;
    check(collection->GetItems(items) && items.size() == 1 && items[0] ==
          ev::MakeObject(f.objects, GameEffects::ImprovementReference(f.cities, &f.p, 3)), "builder order and pillage");
    std::vector<bool> changes;
    collection->GetOnItemsAddedOrRemoved().Subscribe([&](const Object& item, bool add) {
        const auto reference = GameEffects::ImprovementReference(f.cities, &f.p, 3);
        check(item == ev::MakeObject(f.objects, reference), "canonical improvement owner");
        changes.push_back(add);
    });
    f.signals.improvement_constructed.Emit(&f.p, GameCore::ImprovementInitializationParameters(3, 1, -1, false));
    f.signals.improvement_constructed.Emit(&f.p, GameCore::ImprovementInitializationParameters(3, 0, -1, false));
    f.signals.improvement_pillaged.Emit(&f.p, 3);
    f.signals.improvement_repaired.Emit(&f.p, 3);
    f.signals.improvement_destroyed.Emit(&f.p, 0, 3, true);
    f.signals.improvement_destroyed.Emit(&f.p, 0, 3, false);
    f.signals.plot_annexed.Emit(1, nullptr, &f.p, {});
    f.tile.pillaged = true;
    f.signals.plot_annexed.Emit(0, nullptr, &f.p, {});
    check(changes == std::vector<bool>{true, false, true, false, true}, "five independent owner filters");
    f.tile.pillaged = false;
    tile.improvement = f.tile.improvement;
    f.cities.workers = [](auto&) { return WorkerInputs{.food_surplus_q8=[] { return 0; }}; };
    f.cities.AnnexPlot(f.city, f.p.location);
    check(changes.size() == 6 && changes.back(), "annexation emits after ownership changes");
    collection.reset();
    check(f.signals.improvement_constructed.Empty() && f.signals.plot_annexed.Empty() &&
          f.signals.improvement_pillaged.Empty() && f.signals.improvement_repaired.Empty() &&
          f.signals.improvement_destroyed.Empty(), "collection disconnect");
}

void plot_units() {
    Society f;
    GameEffects::ModifierSystem system;
    init::MinorCivBonuses bonuses;
    AttachmentBindings bindings{&system, f.grants, bonuses, {},
        [&](const GameCore::Unit::Instance& unit) { return f.objects.MakeObject(&unit); }};
    auto child = std::make_shared<GameEffects::SimpleModifierDefinition>();
    child->type = 1;
    child->id = "child";
    child->arguments = {{"Amount", "1"}};
    GameEffects::Instance effects{f.objects.pool};
    auto noop = std::make_shared<GameEffects::Factories::EffectFactory<GameEffects::Effects::DoNothing>>();
    system.GetLibrary().factories[1] = std::make_shared<GameEffects::Factories::DynamicModifierFactory>(
        Resolve{}, nullptr, std::make_shared<EffectFactory>(BindEffectFactory(effects, noop)));
    system.AddModifierDefinition(child);
    auto parent = std::make_shared<GameEffects::SimpleModifierDefinition>();
    const auto plot = ev::MakeObject(f.objects, GameEffects::ImprovementReference(f.cities, &f.p, 3));
    const auto same = bindings.Factory(2, "EFFECT_ATTACH_PERMANENT_MODIFIER_TO_PLOT_UNITS");
    const auto adjacent = bindings.Factory(3, "EFFECT_ATTACH_PERMANENT_MODIFIER_TO_ADJACENT_PLOT_UNITS");
    check(same && adjacent && !same->create(parent, plot) && !adjacent->create(parent, plot), "missing child ID");
    parent->arguments = {{"ModifierId", "child"}, {"Amount", "7"}, {"ModifierId", "ignored"}};
    auto here = same->create(parent, plot);
    auto near = adjacent->create(parent, plot);
    check(here && near && !here->apply(f.player, 0) && !near->apply(plot, 0), "wrong interface and empty map");
    Objects owners;
    auto add = [&](PlotCoord at, int layer, unsigned id) {
        auto& unit = *f.roster.CreateAt(id);
        unit.type = 0;
        owners.push_back(f.objects.MakeObject(&unit));
        f.grants.occupants.AddUnit({GameCore::PlayerTypes(0), id, GameCore::Player::ComponentID::UNIT}, at, layer, f.map);
    };
    add(f.p.location, 0, 2);
    f.grants.occupants.AddUnit({GameCore::PlayerTypes(0), 99, GameCore::Player::ComponentID::UNIT}, f.p.location, 0, f.map);
    add(f.p.location, 1, 3);
    add(f.map.GetAdjacentPlot(f.p.location, 0)->location, 0, 4);
    add(f.map.GetAdjacentPlot(f.p.location, 5)->location, 0, 5);
    check(here->apply(plot, 1) && system.GetAllModifiers().size() == 2 && near->apply(plot, 2),
          "both layers then adjacent wrapped plots");
    const auto all = system.GetAllModifiers();
    check(all.size() == owners.size() && !here->remove(plot, 1) && !near->remove(plot, 2),
          "permanent attachments");
    for (std::size_t i = 0; i < owners.size(); ++i)
        check(all[i]->GetOwner() == owners[i] && all[i]->IsActivated() &&
              all[i]->GetDefinition()->GetArguments() == ModifierArguments{{"Amount", "7"}},
              "direction and layer order with filtered child overrides");
}

void city_and_governors() {
    Society f;
    auto definition = std::make_shared<GameEffects::SimpleModifierDefinition>();
    const std::string yields[]{"YIELD_FOOD", "YIELD_PRODUCTION", "YIELD_GOLD"};
    f.world.yield_types = yields;
    f.defs.resources = PlotRows::resources({{.name="RESOURCE_LEY_LINE"}});
    py::Player view;
    view.unlocked = {true};
    f.yields.players.slots[0] = {0, &view};
    f.yields.cities.push_back({f.key});
    for (auto* plot : {&f.p, f.map.GetAdjacentPlot(f.p.location, 0)}) {
        f.cities.plots[plot->index].owner = 0;
        f.cities.plots[plot->index].working = f.key;
        f.yields.plots[plot->index].resource = 0;
    }
    f.tile.improvement = 3;
    auto grant = f.world.Factory(4, "EFFECT_GRANT_YIELD_PER_RESOURCE_IN_CITY");
    definition->arguments = {{"ResourceType","RESOURCE_LEY_LINE"}, {"YieldType","YIELD_GOLD"}, {"Amount","2.75"}};
    auto reward = grant->create(definition, f.player);
    check(reward && reward->apply(f.subject, 1) && f.roster.treasury.GetGoldBalance() == 4 * 256 &&
          !reward->remove(f.subject, 1), "truncate before resource multiplication");
    definition->arguments.push_back({"Improved", "true"});
    reward = grant->create(definition, f.player);
    check(reward && reward->apply(f.subject, 1) && f.roster.treasury.GetGoldBalance() == 6 * 256,
          "only unpillaged improvements");
    f.tile.pillaged = true;
    check(reward->apply(f.subject, 1) && f.roster.treasury.GetGoldBalance() == 6 * 256, "live pillage state");

    GameCore::Player::CulturalIdentity owner{0};
    Identity::Context context{.map=&f.map};
    Governors::Rules rules;
    GameCore::Player::Governors governors{owner, context, rules};
    auto fixture = std::make_unique<Test::PlayerGovernorEffectFixture>(governors);
    auto& live = *fixture;
    using Neutralize = GameEffects::Effects::AdjustNeutralizeIndefinitely;
    auto off = Test::CreateAmount<Neutralize>(live, nullptr);
    check(off->Apply(live.recipient, 1) && off->Remove(live.recipient, 1) && !governors.indefinite, "default false");
    auto& governor = governors.instances[0];
    governor.established = true;
    std::vector<int> reports;
    governors.events.report = [&](auto event, auto, auto, auto, auto) {
        if (event == 0xcb6c9e05u) {
            check(!governor.established, "neutralize before reporting the counter");
            reports.push_back(governors.indefinite);
        }
    };
    auto on = Test::CreateAmount<Neutralize>(live, "true", "Neutralize");
    check(on->Apply(live.recipient, 1) && on->Apply(live.recipient, 2) && governors.indefinite == 2 &&
          on->Remove(live.recipient, 2) && governors.indefinite == 1 && on->Remove(live.recipient, 1) &&
          !governors.indefinite && reports == std::vector<int>{0, 1, 1, 2, 1, 0} && !live.gameplay.calls,
          "stacked neutralization and removal");
}
}

int main() {
    conditions();
    improvements();
    plot_units();
    city_and_governors();
}
