#include "Simulation/FoundCity/Parameters.hpp"
#include "Simulation/FoundCity/PlotYieldEffect.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/Player/Religion.hpp"
#include "Simulation/Stats/Units.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "Simulation/Modifiers/AmountEffects.hpp"
#include "CombatParticipants.hpp"
#include "HealingFixture.hpp"
#include "GameCore/Game/RandomEvents/Damage.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameEffects/Instance.hpp"
#include "Simulation/Components/Context.hpp"
#include "GameEffects/Effects/AdjustUnitEnableWallAttackWholeGame.hpp"
#include "Simulation/Modifiers/EffectFactory.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameEffects/Objects/TradeRoute.hpp"
#include "GameEffects/Effects/TradeRouteCancel.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GreatPeople/Grants.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameEffects/Effects/AddBelief.hpp"
#include "UnitOwnerFixture.hpp"
#include "GameEffects/Effects/AdjustUnitCombatStrengthForEra.hpp"
#include "GameEffects/Effects/AdjustUnitProperty.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameEffects/Effects/PlayerGrants.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/Effects/ActivateVolcanoes.hpp"
#include "GameEffects/Effects/AdjustGameRealismSetting.hpp"
#include "GameCore/Definition/RealismSetting.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameEffects/Collections/AllPlotYields.hpp"
#include "GameEffects/Effects/AddUpgradeMilitaryFormationOnCityConquest.hpp"
#include "GameEffects/Effects/AdjustCityIgnoreStrategicResourceRequirements.hpp"
#include "GameEffects/Effects/AdjustPlayerEraScore.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameEffects/Effects/CityFounding.hpp"
#include "GameCore/Combat/Melee.hpp"
#include "GameEffects/Effects/AdjustPlayerImprovedRouteLevel.hpp"
#include "GameEffects/Effects/AdjustCultureBombConvertsCity.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Promotions.hpp"
#include "TerrainFixture.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameEffects/ExternalTypes.hpp"
#include "GameCore/Unit/Commands/Production.hpp"
#include "GameEffects/Effects/World.hpp"

namespace {
using namespace Simulation::Modifiers;
namespace ev = Simulation::Modifiers::Events;
namespace comp = Simulation::Components;

Definition definition(ModifierArguments arguments = {}) {
    auto d = std::make_shared<GameEffects::SimpleModifierDefinition>();
    d->arguments = std::move(arguments);
    return d;
}

struct WorldFixture : Fixture {
    ResourceClimate fuel;
    GameCore::Game::Climate::Manager climate{fuel, &yields};
    Relics::Rules rules;
    Relics::Culture culture_state{gameplay, rules};
    GameCore::Unit::Manager lifetime{cities};
    healing_tests::Log health;
    Test::DistrictEffects defenses;
    ev::Objects objects{cities, yields};
    comp::Context component_context;
    comp::Game component_registry{component_context, {}};
    GameCore::Game::Archaeology& sites = InstallSites();

    GameCore::Game::Archaeology& InstallSites() {
        component_registry.archaeology_index = 0;
        component_registry.AddComponent(GameCore::Game::Archaeology::CreateComponent(harvest, culture_state, 1),
                                        "GameArchaeology");
        return *GameCore::Game::Archaeology::Edit(component_registry);
    }
    Object invalid = std::make_shared<GameEffects::Objects::ModifierObject>(4);
    Object world = ev::MakeGameObject(objects, 0, 0);
    Object player;
    Object origin;
    WorldBindings bindings{b, climate};

    WorldFixture() {
        game.players[0].id = 0;
        processor.players[0].valid = true;
        game.player_to_index[0] = game.player_to_id[0] = 0;
        game.components = &component_registry;
        player = objects.MakeObject(&game.players[0]);
        GameEffects::ImprovementReference reference;
        reference.plot = p.index;
        reference.owner = 0;
        origin = ev::MakeObject(objects, reference);
    }
};

void scenario_belief() {
    WorldFixture f;
    CityTransfer::World world{f.cities};
    CityTransfer::Player player{world, 0};
    CityTransfer::Roster roster{player};
    owner_tests::Fixture reports;
    f.bindings.founding_effects = &reports;
    f.religions.rules.found_religions = true;
    auto& religion = roster.grants.religion;
    auto factory = f.bindings.Factory(47, "EFFECT_ADD_BELIEF");
    check(factory.has_value(), "Nubia belief factory");
    auto award = factory->create(definition({{"Amount", "1"}}), f.player);
    check(award && !award->apply(f.invalid, 0) && award->apply(f.player, 0) &&
          !award->remove(f.player, 0) && religion.GetNumBeliefsEarned() == 1 &&
          reports.trace == "earned count choose ", "award before reporting and notification, no reversal");
    GameEffects::Effects::AddBelief effect(f.bindings);
    check(!effect.SupportsRemove() && effect.Initialize(definition()) && effect.Apply(f.game.players[0]) &&
          religion.GetNumBeliefsEarned() == 2, "default one belief");
    reports.trace.clear();
    check(effect.Initialize(definition({{"Amount", "2.75"}})) && effect.Apply(f.game.players[0]) &&
          religion.GetNumBeliefsEarned() == 4 && reports.trace == "earned earned count choose ",
          "Q8 whole beliefs report individually before total");
}

void hero_effects() {
    WorldFixture f;
    CityTransfer::World transfer{f.cities};
    Simulation::Components::Context hero_context;
    Simulation::Components::Game parent{hero_context, {}};
    GameCore::Game::HeroesManager manager{transfer.pressure};
    manager.enabled = true;
    manager.classes[0] = {.unit=0, .project=0};
    manager.classes[1] = {.unit=1, .project=1};
    auto& owner = f.game.players[0];
    owner.allowed_projects.resize(2);
    PlayerEffects::Grants projects{owner};
    GameCore::Player::Congress congress{};
    std::array<Stats::UnitDefinition, 2> definitions{};
    auto& roster = f.grants.State(0);
    GameCore::Player::Stats stats{roster.treasury, congress, {}, {}, definitions};
    auto& heroes = manager.players.try_emplace(0, manager, 0, projects, stats).first->second;
    f.game.grants = &f.grants;
    f.grants.types.resize(2);
    f.grants.types[0].base_lifespan = 10;
    manager.world = &transfer;
    manager.Initialize(&parent);
    heroes.Initialize(owner);
    heroes.order = {{1, 50}, {0, 40}};
    GameCore::Definition::HeroClass anansi;
    anansi.SetHeroClassType("HEROCLASS_ANANSI");
    anansi.SetCollectionIndex(0);
    const GameCore::Definition::HeroClass* classes[]{&anansi};
    f.bindings.hero_classes = classes;
    GameCore::Definition::Building_XP2 monument;
    monument.SetBuildingType("BUILDING_MONUMENT");
    monument.SetCollectionIndex(1);
    f.bindings.buildings = {&monument, 1};
    auto discover = f.bindings.Factory(100, "EFFECT_PLAYER_DISCOVER_HERO");
    check(discover.has_value(), "hero discovery factory");
    auto tales = discover->create(definition({{"HeroClassType", "HEROCLASS_ANANSI"}}), f.world);
    auto exact = discover->create(definition({{"HeroClassType", "HEROCLASS_ANANSI"}, {"RandomHero", "false"}}), f.world);
    std::vector<int> learned;
    manager.discovered_report = [&](int, int hero, auto source) {
        check(int(source.eSource) == 1, "project discovery source");
        learned.push_back(hero);
    };
    check(tales && exact && tales->apply(f.player, 1) && heroes.IsHeroDiscovered(1) &&
          !heroes.IsHeroDiscovered(0) && exact->apply(f.player, 1) && heroes.IsHeroDiscovered(0) &&
          tales->apply(f.player, 1) && !tales->remove(f.player, 1) &&
          learned == std::vector<int>{1, 0} && !f.gameplay.calls, "project consumes existing order without RNG");

    const WorkerCityID key{0, 42};
    auto& city = f.cities.players[0].cities.try_emplace(key.id, key, roster.religion).first->second;
    city.identity.location = f.p.location;
    f.cities.plots[f.p.index].purchased = key;
    auto subject = f.objects.MakeObject(&city);
    auto grant = f.bindings.Factory(101, "EFFECT_CITY_GRANT_HERO");
    check(grant.has_value(), "hero grant factory");
    auto create = grant->create(definition({{"HeroClassType", "HEROCLASS_ANANSI"},
                                            {"LocationBuildingType", "BUILDING_MONUMENT"}}), f.world);
    check(create && !create->apply(subject, 1) && !create->remove(subject, 1) &&
          manager.GetHeroClaimPlayer(0) == 0 && manager.GetHeroOriginCityID(0) == city.GetComponentID(),
          "failed training leaves a claim despite false modifier return");

    auto& unit = *roster.CreateAt(2);
    unit.type = unit.hero_class = 0;
    unit.properties[0xb16c65f9].Set(10);
    auto shrine = f.bindings.Factory(102, "EFFECT_ADJUST_CITY_PROPERTY");
    auto gardens = f.bindings.Factory(103, "EFFECT_ADJUST_PLAYER_PROPERTY");
    check(shrine && gardens, "property factories");
    auto local = shrine->create(definition({{"Key", "CityHeroExtraLifespan"}, {"Amount", "10"}}), f.world);
    auto all = gardens->create(definition({{"Key", "PlayerHeroesExtraLifespan"}, {"Amount", "10.75"}}), f.world);
    int signals = 0;
    f.game.GetSignals().unit_property_changed.Subscribe([&](auto* changed, auto hash) {
        check(changed == &unit && hash == 0xb16c65f9, "lifespan signal");
        ++signals;
    });
    check(local && all && local->apply(subject, 1) && unit.lifespan == 11 && all->apply(f.player, 2) &&
          unit.lifespan == 12 && heroes.GetHeroTotalLifespanMod(0) == 20 &&
          local->remove(subject, 1) && unit.lifespan == 11 && all->remove(f.player, 2) &&
          unit.lifespan == 10 && heroes.GetHeroTotalLifespanMod(0) == 0 && signals == 4,
          "city and player deltas reach the live hero and unwind");

    GameEffects::Instance effects{f.objects.pool, {.unit_grants = &f.grants}};
    auto params = [&](const Definition& def) {
        return GameEffects::EffectParameters(effects, std::make_shared<DefinitionRef>(def), f.world);
    };
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProperty> property;
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrengthForEra> strength;
    auto ability = property.Create(params(definition({{"Key", "HeroResurrectKill"}, {"Amount", "1"}})));
    auto target = f.objects.MakeObject(&unit);
    check(ability && ability->Apply(target, 1) && unit.properties.at(0xf989c41b).AsInt() == 1 &&
          ability->Remove(target, 1) && unit.properties.at(0xf989c41b).AsInt() == 0 && signals == 4,
          "unit adjustment skips the player and city dispatch");

    GameCore::Game::GreatPeople people;
    Score::Eras scores;
    people.eras = {{1, 0}, {0, 0}, {2, 0}};
    people.current_era = 0;
    f.config.eras = {{0, 1}, {GameCore::Utilities::MakeHash("ERA_CLASSICAL"), 0}, {GameCore::Utilities::MakeHash("ERA_MEDIEVAL"), 2}};
    f.component_registry.AddComponent(std::make_unique<GameCore::Game::Eras>(f.game, people, f.techs, f.culture, scores), "GameEras");
    f.component_registry.eras_index = 1;

    auto knight = strength.Create(params(definition({{"ClassicalEraAmount", "12"}, {"MedievalEraAmount", "24"}})));
    check(knight && knight->Apply(target, 1) && unit.health.combat_modifier == 12, "zero era uses first");
    people.current_era = 2;
    check(knight->Remove(target, 1) && unit.health.combat_modifier == -12, "remove recomputes era");
    GameEffects::Effects::AdjustUnitCombatStrengthForEra typed;
    check(typed.Initialize(params(definition({{"MedievalEraAmount", "-1.25"}, {"Type", "RANGED"}}))) &&
          typed.GetEraAmount(&unit) == -2 && typed.Apply(&unit) && unit.health.ranged_modifier == -2 &&
          typed.Remove(&unit) && !unit.health.ranged_modifier, "signed ranged amount");
    check(typed.Initialize(params(definition({{"MedievalEraAmount", "9"}, {"Type", "BOMBARD"}}))) &&
          typed.Apply(&unit) && unit.health.bombard_modifier == 9 &&
          typed.Remove(&unit) && !unit.health.bombard_modifier, "bombard amount");
    people.current_era = 3;
    check(!typed.GetEraAmount(&unit) && typed.Apply(&unit), "missing era contributes nothing");
}

struct ActiveWorld : WorldFixture {
    GameCore::Context::Instance* previous_context = GameCore::Context::Globals::ms_pkCurrentContext;
    GameCore::Game::Instance* previous_game = GameCore::Context::Globals::ms_pkCurrentGame;
    Test::DefinitionContext context{game};
    GameEffects::Instance effects{objects.pool};

    ActiveWorld() {
        context.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
        GameCore::Context::Globals::ms_pkCurrentGame = &component_registry;
        game.map_instance = &mapInstance;
    }

    ~ActiveWorld() {
        GameCore::Context::Globals::ms_pkCurrentGame = previous_game;
        GameCore::Context::Globals::ms_pkCurrentContext = previous_context;
    }

    GameEffects::EffectParameters params(const Definition& def) {
        return {effects, std::make_shared<DefinitionRef>(def), world};
    }

    template<class T>
    GameEffects::ModifierEffectReference create(ModifierArguments args = {}) {
        return GameEffects::Factories::EffectFactory<T>{}.Create(params(definition(std::move(args))));
    }
};

void apocalypse_settings() {
    ActiveWorld f;
    auto row = std::make_unique<GameCore::Definition::RealismSetting>();
    row->SetRealismSettingType("REALISM_SETTING_APOCALYPSE");
    row->SetCollectionIndex(5);
    const_cast<GameCore::Definition::RealismSettingCollection&>(GameCore::Definitions::GetRealismSettingDefinitions()).push_back(std::move(row));
    auto realism = f.create<GameEffects::Effects::AdjustGameRealismSetting>();
    auto activate = f.create<GameEffects::Effects::ActivateVolcanoes>();
    check(realism && activate && !realism->Apply(f.world, 1), "missing event component");
    f.component_registry.events_index = 1;
    f.component_registry.AddComponent(GameCore::Game::RandomEvents::CreateComponent(
        f.climate, f.build, f.lifetime, f.health, f.defenses), "RandomEvents");
    auto& component = *GameCore::Game::RandomEvents::Edit(f.component_registry);
    auto& world = component.world;
    auto& events = component.events;
    events.triggerable.push_back({99});
    check(realism->Apply(f.world, 1) && events.triggerable.size() == 1, "unknown setting keeps candidates");
    check(realism->Initialize(f.params(definition({{"RealismSettingType", "REALISM_SETTING_APOCALYPSE"}}))) &&
          realism->Apply(f.world, 1) && world.GetRealism() == 5 && events.triggerable.empty() &&
          !realism->Remove(f.world, 1), "resolved realism recompiles the live event list");
    f.processor.turn = 15;
    auto& sites = world.volcanoes;
    sites.normal = {{3, 5, 1}, {-1, 6}, {4, 7}};
    sites.wonders = {{2, {9}}};
    const auto before = f.gameplay.GetCallCount();
    check(activate->Initialize(f.params(definition())) && activate->Apply(f.world, 1) &&
          sites.GetNumActiveVolcanoes() == 3 && sites.normal[1].active_since == 15 &&
          f.gameplay.GetCallCount() == before + 2 && !activate->Remove(f.world, 1), "activate unnamed sites too");
    check(activate->Apply(f.world, 1) && f.gameplay.GetCallCount() == before + 2 &&
          activate->Initialize(f.params(definition({{"PercentageActive", "66"}}))) && activate->Apply(f.world, 1) &&
          sites.GetNumActiveVolcanoes() == 1 && f.gameplay.GetCallCount() == before + 4,
          "equal target takes no draws, integer percentage rounds down before deactivation");
}

void mechanics() {
    ActiveWorld f;
    using Product = GameEffects::Effects::TriggerGameMechanic;
    static_assert(sizeof(GameEffects::Effects::GameEffect) == sizeof(void*));
    auto effect = f.create<Product>();
    check(std::string_view(Product::GetTypeName()) == "EFFECT_TRIGGER_GAME_MECHANIC" &&
          effect && !effect->SupportsRemove(), "mechanic type");
    check(!effect->Apply(f.invalid, 1) && !effect->Remove(f.invalid, 1), "missing game interface");
    effect = f.create<Product>({{"MechanicName", "generatelandantiquities"}});
    check(!effect->Apply(f.world, 1) && !f.sites.land_generated, "case sensitive");
    effect = f.create<Product>({{"MechanicName", "GenerateLandAntiquities"}});
    GameCore::Context::Globals::ms_pkCurrentGame = nullptr;
    check(!effect->Apply(f.world, 1) && !effect->Remove(f.world, 1) && !f.sites.land_generated, "missing game");
    GameCore::Context::Globals::ms_pkCurrentGame = &f.component_registry;
    check(effect->Apply(f.world, 1) && f.sites.land_generated && !f.sites.sea_generated, "land only");
    check(!effect->Remove(f.player, 1) && !effect->Remove(f.world, 1) &&
          !static_cast<Product&>(*effect).GameEffect::Remove(&f.component_registry) && f.sites.land_generated, "one way");
    auto def = definition({{"MechanicName", "GenerateSeaAntiquities"}});
    ModifierRegistry registry;
    registry.rows.push_back({0, GameCore::Utilities::MakeHash(Product::GetTypeName()), 1});
    RegisterEffects(registry, f.effects);
    check(registry.effects.size() == 1 && registry.effects.front()->validate(def) == 0, "registered mechanic");
    auto bound = registry.effects.front()->create(def, f.player);
    check(bound && bound->apply(f.world, 9) && f.sites.sea_generated && !bound->remove(f.world, 9) &&
          !f.gameplay.calls, "sea generation through factory without site resources");
    check(!f.bindings.Factory(13, "UNKNOWN"), "unregistered");
}

void players() {
    ActiveWorld f;
    using Base = GameEffects::Effects::PlayerEffect;
    static_assert(sizeof(Base) == sizeof(void*) && std::is_abstract_v<Base> &&
                  std::is_base_of_v<GameEffects::Effects::BaseEffect, Base>);
    auto product = f.create<GameEffects::Effects::ExploreEntireMap>();
    auto& explore = static_cast<GameEffects::Effects::ExploreEntireMap&>(*product);
    GameEffects::IModifierEffect& dispatch = explore;
    f.game.player_to_index[0] = -1;
    check(!dispatch.Apply(f.player, 91) && !dispatch.Remove(f.player, 91) &&
          !f.sight.EditVisibility(0).GetNumRevealedHexes(), "unresolved player interface skips typed dispatch");
    f.game.player_to_index[0] = 0;
    auto& v = f.sight.EditVisibility(0);
    check(std::string_view(explore.GetTypeName()) == "EFFECT_EXPLORE_ENTIRE_MAP" && !explore.SupportsRemove() &&
          !explore.Apply(f.invalid, 1) && !v.GetNumRevealedHexes(), "no player");
    check(!explore.Apply(f.player, 1) && v.GetNumRevealedHexes() == f.map.GetPlotCount() &&
          !v.IsVisible(0u), "exploration returns false despite revealing every plot");
    check(!explore.Remove(f.world, 1) && !explore.Remove(f.player, 1) &&
          !explore.PlayerEffect::Remove(&f.game.players[0]) && v.GetNumRevealedHexes() == f.map.GetPlotCount(),
          "revelation persists");
    f.component_registry.climate_index = f.component_registry.GetComponentCount();
    f.component_registry.AddComponent(GameCore::Game::Climate::Manager::CreateComponent(f.fuel), "Climate");
    auto& climate = *GameCore::Game::Climate::Manager::Edit(f.component_registry);
    auto carbon = f.create<GameEffects::Effects::AddSequesteredCarbon>();
    check(std::string_view(GameEffects::Effects::AddSequesteredCarbon::GetTypeName()) == "EFFECT_ADD_PLAYER_SEQUESTERED_CARBON" &&
          carbon->Initialize(f.params(definition({{"Amount", "-1.25"}}))) && !carbon->Apply(f.invalid, 1) &&
          climate.EditValues().sequestered.empty(), "no carbon without player");
    check(carbon->Apply(f.player, 1) && !carbon->Remove(f.player, 1) && climate.GetValues().GetPlayerCarbonSequestered(0) == -2,
          "signed arithmetic shift and permanent change");
    f.game.players[0].id = 2;
    check(carbon->Apply(f.player, 1) && climate.EditValues().sequestered.size() == 1, "ignored by climate for non-major");
    f.game.players[0].id = 0;
    check(carbon->Initialize(f.params(definition())) && carbon->Apply(f.player, 1) &&
          climate.GetValues().GetPlayerCarbonSequestered(0) == -2, "missing amount zero");
}

void unit_production() {
    WorldFixture f;
    CityTransfer::World world{f.cities};
    CityTransfer::Player player{world, 0};
    CityTransfer::Roster roster{player};
    f.grants.types.resize(2);
    f.grants.types[0].formation_class = GameCore::Utilities::MakeHash("FORMATION_CLASS_LAND_COMBAT");
    f.grants.types[1].formation_class = GameCore::Utilities::MakeHash("FORMATION_CLASS_CIVILIAN");
    PlayerUnitProduction production;
    UnitTraining training{{}, production, nullptr};
    PlayerPromotions promotions{f.gameplay, 5, {}, {}};
    init::UnitManager manager{roster.grants, training, promotions};
    manager.parent = &f.game.players[0];
    GameEffects::Instance effects{f.objects.pool};
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame> walls;
    auto enable = walls.Create({effects, std::make_shared<DefinitionRef>(definition({{"Enable", "true"}})), f.world});
    auto disable = walls.Create({effects, std::make_shared<DefinitionRef>(definition()), f.world});
    check(enable && disable && !enable->Apply(f.invalid, 0) && !disable->Remove(f.invalid, 0) &&
          disable->Apply(f.player, 0) && manager.wall_attack == -1 &&
          enable->Apply(f.player, 0) && manager.wall_attack == 0 && enable->Apply(f.player, 1) &&
          manager.wall_attack == 1 && roster.grants.wall_attack == 1 &&
          enable->Remove(f.player, 1) && enable->Remove(f.player, 0) &&
          manager.wall_attack == -1 && disable->Remove(f.player, 0) && !manager.wall_attack,
          "signed whole-game enable count before unit manager installation");
    roster.grants.unit_manager = &manager;

    std::string yields[]{"YIELD_FOOD", "YIELD_PRODUCTION", "YIELD_GOLD"};
    f.bindings.yield_types = yields;
    auto factory = f.bindings.Factory(17, "EFFECT_ADJUST_PLAYER_BAN_UNIT_PRODUCTION_YIELD").value();
    auto ban = factory.create(definition({{"YieldType", "YIELD_PRODUCTION"}}), f.world);
    auto gold = factory.create(definition({{"YieldType", "YIELD_GOLD"}}), f.world);
    std::vector<int> order;
    auto queue = [&](unsigned id, int unit) -> GameCore::City::BuildQueue& {
        auto& list = manager.parent->EditCities()->cities;
        auto& q = list.try_emplace(id, WorkerCityID{0, id}, roster.grants.religion).first->second.queue;
        q.units_q8.resize(2);
        q.entries = {{{ProductionKind::unit, unit}}, {{ProductionKind::building, 0}}};
        q.effects.new_front[1] = [&, id] {
            check(production.GetBannedProductionYield() == PurchaseYield::production,
                  "production ban visible before new front");
            order.push_back(id);
            return true;
        };
        return q;
    };
    auto& last = queue(3, 0);
    auto& civilian = queue(2, 1);
    auto& first = queue(1, 0);
    auto& building = queue(4, 0);
    building.entries.front().item.kind = ProductionKind::building;
    check(gold->apply(f.player, 0) && production.banned == PurchaseYield::gold && order.empty(),
          "gold ban leaves production alone");
    check(ban->apply(f.player, 0) && order == std::vector<int>{1, 3} &&
          first.GetSize() == 1 && last.GetSize() == 1 && civilian.GetSize() == 2 && building.GetSize() == 2,
          "pop noncivilian units only in city order");
    check(ban->remove(f.player, 0) && production.banned == PurchaseYield::none && first.GetSize() == 1,
          "removal clears without restoring previous ban or orders");
    manager.SetBannedProductionYield(PurchaseYield::faith);
    check(factory.create(definition(), f.world)->apply(f.player, 0) &&
          production.banned == PurchaseYield::none && !f.gameplay.calls, "missing yield uses sentinel");
}

void free_passes() {
    WorldFixture f;
    f.grants.types.resize(2);
    f.grants.types[1].hash = GameCore::Utilities::MakeHash("UNIT_LAHORE_NIHANG");
    auto& player = f.grants.State(0);
    std::array<TrainingDefinition, 2> rows{};
    rows[1].can_train = false;
    rows[1].strategic_resource = 0;
    PlayerUnitProduction production;
    production.entries.resize(2);
    production.entries[1].resource_cost = 3;
    City city{3, 17};
    GameCore::Player::Resources stock{Economic{100}, {GameCore::Definition::Resource_Consumption{true, 0, 0, 50}}};
    UnitTraining training{rows, production, &city};
    training.resources = &stock;
    GameCore::City::BuildQueue queue;
    queue.units_q8.resize(2);
    queue.unit_modifiers.resize(2);
    queue.effects.units = &training;
    PlayerPromotions promotions{f.gameplay, 5, {}, {}};
    init::UnitManager manager{player, training, promotions};
    init::UnitManagerRules rules{{init::major}, {f.config, {}}, 1, 0};
    manager.rules = &rules;
    player.unit_manager = &manager;
    manager.ChangeFreePass(0);
    check(!training.CanEverTrain(1) && player.GetBuildUnit(1) == -1, "initial training gate");
    auto factory = f.bindings.Factory(15, "EFFECT_ADJUST_PLAYER_VALID_UNIT_BUILD");
    check(factory.has_value(), "Lahore effect registered");
    auto pass = factory->create(definition({{"UnitType", "UNIT_LAHORE_NIHANG"}}), f.world);
    check(pass && !pass->apply(f.invalid, 0) && pass->apply(f.player, 0) &&
          pass->apply(f.player, 1) && training.CanEverTrain(1) && player.GetBuildUnit(1) == 1 &&
          production.free_passes == std::vector<int>{0, 1, 1}, "passes stack and refresh both build views");
    check(!queue.CanTrain(1, 0, false), "pass preserves strategic cost gate");
    stock.Stock()[0].amounts = {3, 0, 0};
    check(queue.CanTrain(1, 0, false), "sufficient stock permits production");
    production.build_disabled.resize(2);
    production.SetBuildDisabled(1, true);
    check(!queue.CanTrain(1, 0, false), "pass preserves disabled flag");
    production.SetBuildDisabled(1, false);
    check(pass->remove(f.player, 0) && production.free_passes == std::vector<int>{0} &&
          !training.CanEverTrain(1) && player.GetBuildUnit(1) == -1 && !queue.CanTrain(1, 0, false),
          "single removal drops all matching passes");
    rows[1].can_train = true;
    check(pass->remove(f.player, 0) && training.CanEverTrain(1), "absent removal rebuilds eligibility");
    auto unknown = factory->create(definition(), f.world);
    check(unknown && unknown->apply(f.player, 1) && production.FindFreePass(-1) &&
          unknown->remove(f.player, 1) && !production.FindFreePass(-1) && !f.gameplay.calls,
          "unresolved type uses sentinel without RNG");
}

void district_charges() {
    WorldFixture f;
    auto& player = f.game.players[0];
    player.modifiers.district_percent = 5;
    GameEffects::Instance effects{f.objects.pool};
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitDistrictPercent> factory;
    const auto create = [&](const Definition& def) {
        return factory.Create({effects, std::make_shared<DefinitionRef>(def), f.world});
    };
    auto effect = create(definition({{"Amount", "-1.25"}}));
    check(std::string_view(factory.GetTypeName()) == "EFFECT_ADJUST_PLAYER_UNIT_DISTRICT_PERCENT" &&
          effect && effect->Apply(f.player, 1) && player.GetUnitModifiedDistrictPercent() == 3 &&
          effect->Remove(f.player, 1) && player.GetUnitModifiedDistrictPercent() == 5, "signed district rate");
    effect = create(definition());
    check(effect && effect->Apply(f.player, 1) && effect->Remove(f.player, 1) &&
          player.GetUnitModifiedDistrictPercent() == 5, "missing amount resets to zero");
    auto bonus = create(definition({{"Amount", "20"}}));
    check(bonus && !bonus->Apply(f.invalid, 1) && bonus->Apply(f.player, 1) &&
          bonus->Apply(f.player, 2) && player.GetUnitModifiedDistrictPercent() == 45 &&
          bonus->Remove(f.player, 1) && player.GetUnitModifiedDistrictPercent() == 25 &&
          !player.GetUnitModifiedProjectPercent() && !player.GetUnitModifiedWonderPercent() &&
          !f.gameplay.calls, "stacked build charges");
}

Effect create_effect(WorldFixture& f, std::string_view name, ModifierArguments args = {}) {
    auto factory = f.bindings.Factory(77, name);
    check(factory.has_value(), "governance factory");
    auto effect = factory->create(definition(std::move(args)), f.world);
    check(effect && !effect->apply(f.invalid, 3) && !effect->remove(f.invalid, 3), "require typed subject");
    return *effect;
}

void governance_effects() {
    WorldFixture f;
    f.policies.policies.resize(2);
    CityTransfer::World world{f.cities};
    CityTransfer::Player player{world, 0};
    CityTransfer::Roster roster{player};
    auto& owner = roster.grants;
    GameCore::Player::Influence influence;
    GameCore::Player::Resources resources{Economic{100}, {}};
    PlayerUpkeep upkeep{f.techs, owner.techs, owner.treasury, f.culture, owner.culture, influence, resources};
    roster.manager.upkeep = &upkeep;

    auto occupation = create_effect(f, "EFFECT_ADJUST_PLAYER_NO_OCCUPATION_PENALTIES");
    auto inverse = create_effect(f, "EFFECT_ADJUST_PLAYER_NO_OCCUPATION_PENALTIES", {{"NoPenalties", "false"}});
    const auto& diplomacy = world.diplomacy[0];
    check(occupation.apply(f.player, 1) && diplomacy.IsNoOccupationPenalties() &&
          inverse.apply(f.player, 2) && !diplomacy.IsNoOccupationPenalties() &&
          inverse.remove(f.player, 2) && diplomacy.IsNoOccupationPenalties() &&
          occupation.remove(f.player, 1) && !diplomacy.IsNoOccupationPenalties(),
          "occupation removal writes inverse to transfer diplomacy");

    GameCore::Definition::Policy card;
    card.SetPolicyType("POLICY_DISCIPLINE");
    card.SetCollectionIndex(1);
    const GameCore::Definition::Policy* cards[]{&card};
    f.bindings.policies = cards;
    auto ban = create_effect(f, "EFFECT_ADJUST_PLAYER_BAN_POLICY", {{"PolicyType", "POLICY_DISCIPLINE"}});
    auto unknown = create_effect(f, "EFFECT_ADJUST_PLAYER_BAN_POLICY");
    Policies::PlayerPolicies current(f.policies);
    upkeep.culture_turn.policies = &current;
    current.slots = {{0, 1}};
    current.SetPolicyActive(1, true);
    current.SetPolicyChangeMade(true, 25);
    int removals = 0;
    upkeep.culture_turn.policy_signal = [&](const auto& state, auto signal, int id) {
        check(signal == Policies::Signal::PolicyRemoved && id == 1 && state.IsPolicyBanned(1) &&
              state.GetSlotPolicy(0) == -1, "signal after active policy cleared");
        ++removals;
    };
    check(unknown.apply(f.player, 1) && current.IsPolicyActive(1) && ban.apply(f.player, 1) &&
          !current.IsPolicyActive(1) && !current.PolicyChangeMade(25) && current.IsPolicyBanned(1) &&
          !owner.policies.IsPolicyBanned(1) && ban.remove(f.player, 1) && !current.IsPolicyBanned(1) &&
          current.GetSlotPolicy(0) == -1 && removals == 1, "unban leaves slot empty");
    upkeep.culture_turn.policies = nullptr;
    check(ban.apply(f.player, 1) && owner.policies.IsPolicyBanned(1) && ban.remove(f.player, 1),
          "fallback to current roster culture");

    GameCore::Game::GreatPeople people;
    Score::Eras scores;
    GameCore::Game::Eras eras{f.game, people, f.techs, f.culture, scores};
    GreatPeople::GreatGrants grants{f.grants, eras, f.defs};
    people.grants = &grants;
    GameCore::Player::GreatPeoplePoints points{people, nullptr};
    upkeep.great_people.emplace(points, f.defs.types);
    const std::string yields[]{"", "", "YIELD_GOLD", "", "", "YIELD_FAITH"};
    f.bindings.yield_types = yields;
    auto gold = create_effect(f, "EFFECT_ADJUST_DISABLE_PATRONAGE", {{"YieldType", "YIELD_GOLD"}, {"Disable", "true"}});
    auto faith = create_effect(f, "EFFECT_ADJUST_DISABLE_PATRONAGE", {{"YieldType", "YIELD_FAITH"}});
    check(gold.apply(f.player, 1) && faith.apply(f.player, 2) && points.IsNoPatronageWith(2) &&
          !points.IsNoPatronageWith(5) && gold.remove(f.player, 1) && faith.remove(f.player, 2) &&
          !points.IsNoPatronageWith(2) && points.IsNoPatronageWith(5), "independent inverse patronage flags");

    GameCore::Player::Congress congress{};
    congress.id = 0;
    GameCore::Player::Stats stats{owner.treasury, congress, {}, {}, {}};
    auto science = create_effect(f, "EFFECT_ADJUST_PLAYER_SCIENCE_VICTORY_POINTS", {{"Amount", "1.75"}});
    check(!science.apply(f.player, 1), "unbound statistics");
    upkeep.stats = &stats;
    std::vector<int> totals;
    stats.science_changed = [&](int id) {
        check(id == 0, "science event owner");
        totals.push_back(stats.GetScienceVictoryPoints());
    };
    auto zero = create_effect(f, "EFFECT_ADJUST_PLAYER_SCIENCE_VICTORY_POINTS");
    check(zero.apply(f.player, 1) && science.apply(f.player, 1) && science.remove(f.player, 1) &&
          totals == std::vector<int>{448, 0}, "immediate fractional points and reports after each change");

    Governors::Rules rules;
    rules.governors.resize(2);
    auto& row = rules.governors[1];
    row.SetGovernorType("GOVERNOR_THE_BUILDER");
    row.SetCollectionIndex(1);
    const GameCore::Definition::Governor* rows[]{&row};
    f.bindings.governors = rows;
    GameCore::Player::CulturalIdentity view;
    view.id = 0;
    GameCore::Player::Governors governors{view, world.pressure, rules};
    upkeep.governors = &governors;
    SpyOperations::CityMissionRules spy_rules{.base_turns = 6};
    f.bindings.spy_rules = &spy_rules;
    std::vector<int> reports;
    governors.events.report = [&](unsigned hash, int id, int value, int reason, auto) {
        if (hash != 0x68e7d3da) return;
        check(id == 0 && reason == 4, "favor reason");
        reports.push_back(value);
    };
    auto favor = create_effect(f, "EFFECT_ADJUST_PLAYER_GOVERNOR_FAVOR",
                               {{"GovernorType", "GOVERNOR_THE_BUILDER"}, {"FavorAmount", "3.75"}});
    auto missing = create_effect(f, "EFFECT_ADJUST_PLAYER_GOVERNOR_FAVOR");
    check(favor.apply(f.player, 1) && missing.apply(f.player, 2) && missing.remove(f.player, 2) &&
          governors.GetTargetGovernor() == 1 && governors.GetDiplomaticFavor() == 3 &&
          favor.remove(f.player, 1) && governors.GetTargetGovernor() == -1 && !governors.GetDiplomaticFavor(),
          "target and promotion reward without appointment");
    auto disable = create_effect(f, "EFFECT_ADJUST_PLAYER_GOVERNOR_FAVOR",
                                 {{"GovernorType", "GOVERNOR_THE_BUILDER"}, {"Neutralize", "true"}, {"FavorAmount", "2"}});
    check(disable.apply(f.player, 2) && governors.instances.empty() && governors.GetTargetGovernor() == 1,
          "no governor created for neutralization");
    auto& instance = governors.instances[0];
    instance.type = 1;
    check(disable.apply(f.player, 2) && instance.neutralized == 6 && !governors.GetDiplomaticFavor() &&
          disable.remove(f.player, 2) && instance.neutralized == 6 && governors.GetTargetGovernor() == -1 &&
          governors.GetDiplomaticFavor() == -2 && reports == std::vector<int>{3, -3, -2} && !f.gameplay.calls,
          "neutralization persists but removal still subtracts favor");
}

void trade_traits() {
    WorldFixture f;
    auto& owner = f.grants.State(0);
    GameCore::Player::Influence influence;
    GameCore::Player::Resources resources{Economic{100}, {}};
    PlayerUpkeep upkeep{f.techs, owner.techs, owner.treasury, f.culture, owner.culture, influence, resources};
    f.component_registry.trade_index = f.component_registry.GetComponentCount();
    f.component_registry.AddComponent(GameCore::Trade::Manager::CreateComponent(f.map), "Trade");
    auto& manager = *GameCore::Trade::Manager::Edit(f.component_registry);
    f.game.players[0].upkeep = &upkeep;
    upkeep.trade.emplace(manager, 0);
    auto route = f.bindings.Factory(41, "EFFECT_ADJUST_PLAYER_IMPROVED_ROUTE_LEVEL");
    auto tiles = f.bindings.Factory(42, "EFFECT_ADJUST_PLAYER_TRADE_GAIN_TILES_EN_ROUTE");
    auto post = f.bindings.Factory(43, "EFFECT_ADJUST_PLAYER_IMMEDIATE_TRADING_POST");
    check(route && tiles && post, "player trade factories");
    auto satrapies = route->create(definition({{"ImprovedRouteLevel", "1"}}), f.world);
    auto cree = tiles->create(definition({{"GainTileRadius", "3"}}), f.world);
    auto ortoo = post->create(definition({{"ImmediateTradingPost", "1"}}), f.world);
    check(satrapies && cree && ortoo && !satrapies->apply(f.player, 1) &&
          !cree->remove(f.player, 1) && manager.players.empty(), "missing trade state never inserted");
    auto plunder = create_effect(f, "EFFECT_ADJUST_PLAYER_ANYONE_PLUNDER_FAVOR");
    auto incoming = create_effect(f, "EFFECT_ADJUST_PLAYER_ANYONE_TRADE_TO_FAVOR", {{"Amount", "-1.25"}});
    check(!incoming.apply(f.player, 1) && manager.players.empty(), "unbound trade never inserted");
    auto& trade = manager.players[0];
    check(plunder.apply(f.player, 1) && plunder.apply(f.player, 2) && trade.GetAnyonePlunderFavor() == 2 &&
          incoming.apply(f.player, 1) && trade.GetAnyoneTradeToFavor() == -2 &&
          !plunder.remove(f.player, 1) && trade.GetAnyonePlunderFavor() == 1 &&
          !incoming.remove(f.player, 1) && !trade.GetAnyoneTradeToFavor(), "trade removals mutate and return false");

    static_assert(sizeof(GameEffects::Effects::TradeRouteCancel) == 24);
    GameEffects::Instance effects{f.objects.pool};
    GameEffects::Factories::EffectFactory<GameEffects::Effects::TradeRouteCancel> factory;
    auto cancel = factory.Create({effects, std::make_shared<DefinitionRef>(definition()), f.world});
    check(cancel && !cancel->Apply(f.invalid, 1) && !cancel->Remove(f.invalid, 1), "route interface required");
    GameCore::Game::Instance active;
    auto* previous = GameCore::Context::Globals::ms_pkCurrentGame;
    GameCore::Context::Globals::ms_pkCurrentGame = &active;
    const Trade::CityID from{0, 1}, to{1, 2};
    GameCore::Trade::Route entry;
    entry.Initialize(1, 1, {0, 1}, from, to, 1);
    manager.graph.AddPath(from, to, {0, 1});
    manager.graph.AddRoute(from, to, entry);
    auto link = std::make_shared<GameEffects::Objects::TradeRoute>(f.objects, manager, from, to);
    check(!cancel->Apply(link, 1) && manager.HasOutgoingRoute(from, to), "requires world manager");
    active.components = &f.component_registry;
    int ended = 0;
    manager.effects.ended = [&](const auto& removed, bool completed) {
        check(!completed && removed.GetOriginCity() == from && !manager.HasOutgoingRoute(from, to),
              "cancellation reports after graph removal");
        ++ended;
    };
    check(cancel->Remove(link, 1) && manager.HasOutgoingRoute(from, to) && cancel->Apply(link, 1) &&
          !cancel->Apply(link, 1) && !cancel->Remove(link, 1) && ended == 1, "removed route no longer resolves");
    GameCore::Context::Globals::ms_pkCurrentGame = previous;
    trade.ChangeImprovedRouteLevel(4);
    check(!satrapies->apply(f.world, 1) && satrapies->apply(f.player, 1) &&
          trade.GetImprovedRouteLevel() == 5 && satrapies->remove(f.player, 1) &&
          trade.GetImprovedRouteLevel() == 4, "Satrapies adjusts the live route level");
    trade.SetGainTilesEnRouteRadius(7);
    check(cree->apply(f.player, 2) && cree->apply(f.player, 3) && trade.GetGainTilesEnRouteRadius() == 3 &&
          trade.IsGainTilesEnRoute() && cree->remove(f.player, 2) && !trade.IsGainTilesEnRoute() &&
          trade.GetGainTilesEnRouteRadius() == -3, "Cree removal sets negative radius");
    check(ortoo->apply(f.player, 4) && ortoo->apply(f.player, 5) && ortoo->remove(f.player, 4) &&
          trade.IsImmediateTradingPost() && ortoo->remove(f.player, 5) && !trade.IsImmediateTradingPost(),
          "Ortoo stacks and unwinds");
    GameEffects::Effects::AdjustPlayerImprovedRouteLevel level(f.bindings);
    check(level.Initialize(definition({{"ImprovedRouteLevel", "-1.25"}})) && level.Apply(f.player) &&
          trade.GetImprovedRouteLevel() == 2 && level.Remove(f.player) && level.Initialize(definition()) &&
          level.Apply(f.player) && trade.GetImprovedRouteLevel() == 4 && !f.gameplay.calls,
          "signed Q8 and missing level resets to zero");
}

void conversion() {
    WorldFixture f;
    f.game.grants = &f.grants;
    f.game.players[0].game = &f.game;
    auto& culture = f.grants.State(0).culture;
    auto factory = f.bindings.Factory(44, "EFFECT_ADJUST_CULTURE_BOMB_CONVERTS_CITY");
    check(factory.has_value(), "Lithuanian Union factory");
    auto effect = factory->create(definition({{"ConvertsCity", "true"}}), f.world);
    check(effect && !effect->apply(f.invalid, 1) && effect->apply(f.player, 1) &&
          culture.DoesCultureBombConvertsCity() && effect->remove(f.player, 1) &&
          !culture.DoesCultureBombConvertsCity(), "conversion flag on grant player");
    GameEffects::Effects::AdjustCultureBombConvertsCity conversion(f.bindings);
    check(conversion.Initialize(definition()) && conversion.Apply(f.player) &&
          culture.DoesCultureBombConvertsCity() && conversion.Initialize(definition({{"ConvertsCity", "false"}})) &&
          conversion.Apply(f.player) && !culture.DoesCultureBombConvertsCity() &&
          conversion.Remove(f.player) && culture.DoesCultureBombConvertsCity() && !f.gameplay.calls,
          "default true and inverse on removal");
}

void wonder_envoys() {
    WorldFixture f;
    GameCore::Player::Religion religion{0};
    const WorkerCityID key{0, 0x10000};
    auto& city = f.cities.players[0].cities.try_emplace(key.id, key, religion).first->second;
    auto subject = f.objects.MakeObject(&city);
    auto factory = f.bindings.Factory(45, "EFFECT_GRANT_CITY_OWNER_INFLUENCE_TOKEN_WONDER");
    check(factory.has_value(), "Apadana factory");
    auto apadana = factory->create(definition({{"Amount", "2"}}), f.player);
    check(apadana && !apadana->apply(f.player, 1) && apadana->apply(subject, 1) &&
          city.wonder_envoys == 2, "Apadana modifies its city");
    Wonders::Construction construction{f.land, city};
    BuildingDefinition row;
    row.rules.wonder = true;
    BuildingProduction production{std::span{&row, 1}};
    city.queue.effects.buildings = &production;
    GameCore::Player::Influence influence;
    construction.influence = &influence;
    construction.PostWonderConstructionComplete(0, true);
    check(!influence.GetTokensToGive(), "transfer skips envoys");
    construction.PostWonderConstructionComplete(0, false);
    check(influence.GetTokensToGive() == 2 && apadana->remove(subject, 1) &&
          !city.GetWonderGrantEnvoys(), "wonder awards two envoys, then modifier removed");
    construction.PostWonderConstructionComplete(0, false);
    check(influence.GetTokensToGive() == 2 && !f.gameplay.calls, "earned envoys retained");
}

void pride_score() {
    WorldFixture f;
    GameCore::Game::GreatPeople people;
    Score::Eras scores;
    scores.extra_per_pride_moment = {4, 8};
    scores.minimum_for_extra = {9, 3};
    f.component_registry.AddComponent(std::make_unique<GameCore::Game::Eras>(f.game, people, f.techs, f.culture, scores), "GameEras");
    f.component_registry.eras_index = 1;

    auto factory = f.bindings.Factory(42, "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_PRIDE_MOMENT");
    check(factory.has_value(), "Taj Mahal factory");
    auto bonus = factory->create(definition({{"Amount", "1"}, {"MinScore", "2"}}), f.world);
    check(bonus && !bonus->apply(f.invalid, 0) && bonus->apply(f.player, 0) &&
          scores.GetExtraScorePerPrideMoment(0) == 5 && scores.GetMinScoreForExtraEraScore(0) == 2,
          "Taj Mahal adds to player score and replaces threshold");
    GameEffects::Effects::AdjustPlayerEraScore adjust(f.bindings);
    check(adjust.Initialize(definition({{"Amount", "-1.25"}, {"MinScore", "4.5"}})) &&
          adjust.Apply(f.game.players[0]) && scores.GetExtraScorePerPrideMoment(0) == 3 &&
          scores.GetMinScoreForExtraEraScore(0) == 4 && !bonus->remove(f.invalid, 0) &&
          bonus->remove(f.player, 0) && scores.GetExtraScorePerPrideMoment(0) == 2 &&
          scores.GetMinScoreForExtraEraScore(0) == 1, "Q8 conversion and removal resets minimum");
    check(adjust.Remove(f.game.players[0]) && adjust.Initialize(definition()) &&
          adjust.Apply(f.game.players[0]) && scores.GetExtraScorePerPrideMoment(0) == 4 &&
          scores.GetMinScoreForExtraEraScore(0) == 1 && scores.GetExtraScorePerPrideMoment(1) == 8 &&
          scores.GetMinScoreForExtraEraScore(1) == 3, "defaults and player isolation");
}

void conquest_formations() {
    WorldFixture f;
    CityTransfer::World transfers{f.cities};
    MeleeOperations::Conquest conquest{transfers};
    f.bindings.conquest = &conquest;
    auto factory = f.bindings.Factory(43, "EFFECT_ADD_PLAYER_UPGRADE_MILITARY_FORMATION_ON_CITY_CONQUEST");
    check(factory.has_value(), "Isibongo factory");
    auto effect = factory->create(definition({{"Amount", "12"}}), f.world);
    check(effect && !effect->apply(f.invalid, 0) && conquest.formations.empty() &&
          effect->apply(f.player, 0) && effect->apply(f.player, 1), "each application adds one");
    auto& formation = conquest.formations.at(0);
    check(formation.upgrades == 2 && effect->remove(f.player, 0) &&
          formation.IsUpgradeMilitaryFormationOnCityConquest() && effect->remove(f.player, 1) &&
          !formation.IsUpgradeMilitaryFormationOnCityConquest() && effect->remove(f.player, 1) &&
          formation.upgrades == -1 && conquest.formations.size() == 1, "signed conquest count without saturation");
    formation.upgrades = INT32_MAX;
    formation.ChangeUpgradeMilitaryFormationOnCityConquestCount(1);
    check(formation.upgrades == INT32_MIN && !formation.IsUpgradeMilitaryFormationOnCityConquest(),
          "conquest counter wraps at native width");
}

void strategic_requirements() {
    WorldFixture f;
    auto& city = *f.cities.Create(0, {});
    auto subject = f.objects.MakeObject(&city);
    init::MinorCivBonuses bonuses;
    AttachmentBindings bindings{nullptr, f.grants, bonuses, {}, {}};
    auto factory = bindings.Factory(44, "EFFECT_ADJUST_CITY_IGNORE_STRATEGIC_RESOURCE_REQUIREMENTS");
    check(factory.has_value(), "strategic requirement factory");
    auto ignore = factory->create(definition({{"Ignore", "true"}}), f.world);
    auto& queue = city.EditBuildQueue();
    check(ignore && !ignore->apply(f.player, 0) && ignore->apply(subject, 0) &&
          queue.CanIgnoreStrategicResourceRequirements() && ignore->remove(subject, 0) &&
          !queue.CanIgnoreStrategicResourceRequirements(), "city queue receives true and its inverse");
    GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements require;
    check(require.Initialize(definition()) && require.Apply(city) && !queue.CanIgnoreStrategicResourceRequirements() &&
          require.Remove(city) && queue.CanIgnoreStrategicResourceRequirements(),
          "missing Ignore defaults to false and removal sets true");
}

void all_plot_yields() {
    WorldFixture f;
    auto& world = f.cities;
    auto& signal = world.PlotModifiers().GetCollectionItemAddedEvent();
    Objects items{f.invalid};
    {
        GameEffects::Collections::AllPlotYields all(world);
        check(all.GetItems(items) && items == Objects{f.invalid} && all.Initialize(f.world) &&
              all.GetItems(items) && items.empty(), "unbound list unchanged, bound list replaced");
        Objects added;
        auto stop = all.GetOnItemsAddedOrRemoved().Subscribe([&](const Object& item, bool add) {
            check(add && item == world.PlotModifiers().GetCollection().back().object, "registry publishes before notification");
            added.push_back(item);
        });
        world.AddPlotYields(f.p, *world.Create(0, {}), 2);
        check(all.Initialize(f.world), "replace subscription");
        world.AddPlotYields(*f.map.GetPlot(1, 6), *world.Create(1, {}), 3);
        items.push_back(f.invalid);
        check(added.size() == 2 && all.GetItems(items) && items == added,
              "all owners in registry order with one event per addition");
        stop();
    }
    check(signal.Empty(), "plot yield subscription released");
}

void cliffs() {
    ActiveWorld f;
    check(GetAdjacentPlotAtDistance({0, 6}, 4, 2, 32, 16, true, false) == PlotCoord{30, 6}, "wrap west");
    for (Id d = 0; d < 6; ++d)
        check(GetAdjacentPlotAtDistance(f.p.location, d, 1, 32, 16, true, false) ==
              f.map.GetAdjacentPlotLocation(f.p.location, d), "axial offset");
    auto effect = f.create<GameEffects::Effects::MapRemoveCliffsInDirection>();
    check(std::string_view(GameEffects::Effects::MapRemoveCliffsInDirection::GetTypeName()) == "EFFECT_MAP_REMOVE_CLIFFS_IN_DIRECTION" &&
          effect->Initialize(f.params(definition())) && effect->Apply(f.world, 1), "missing interface still succeeds");
    f.terrain_at(f.p.index, 15);
    f.terrain_at(f.neighbor(4), 15);
    const auto* west = f.map.GetPlot(30, 6);
    const auto* east = f.map.GetPlot(2, 6);
    // Direction 4 writes the opposite neighbor of the first land plot.
    f.b.SetCliffOnEdge(east, 1, true);
    f.b.SetCliffOnEdge(west, 1, true);
    f.b.SetCliffOnEdge(&f.p, 1, true);
    const auto cliffs_present = [&] {
        return (f.b.edges.at(west->index).cliff_crossings & 2) && (f.b.edges.at(f.p.index).cliff_crossings & 2);
    };
    check(effect->Apply(f.origin, 1) && cliffs_present(), "zero radius");
    check(effect->Initialize(f.params(definition({{"Radius", "1.9"}}))) && effect->Apply(f.origin, 1) && cliffs_present(),
          "no second bank within truncated radius");
    std::vector<Id> changes;
    f.b.edge_report = [&](Hash, PlotCoord from, Id, PlotCoord) { changes.push_back(f.map.GetPlotIndex(from)); };
    check(effect->Initialize(f.params(definition({{"Radius", "2"}}))) && effect->Apply(f.origin, 1) &&
          changes == std::vector<Id>{east->index, west->index}, "opposite neighbor then local edge");
    check((f.b.edges.at(f.p.index).cliff_crossings & 2) && !f.b.edges.at(west->index).cliff_crossings &&
          !effect->Remove(f.origin, 1) && effect->Apply(f.origin, 1) && changes.size() == 2, "persistent and idempotent");
}
} // namespace

int main() {
    scenario_belief();
    hero_effects();
    apocalypse_settings();
    mechanics();
    players();
    unit_production();
    free_passes();
    district_charges();
    governance_effects();
    trade_traits();
    conversion();
    wonder_envoys();
    pride_score();
    conquest_formations();
    strategic_requirements();
    all_plot_yields();
    cliffs();
}
