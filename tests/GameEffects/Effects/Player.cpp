#include "Simulation/CityTransfer/Roster.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/District.hpp"
#include "Simulation/Components/Game.hpp"
#include "Simulation/Components/Context.hpp"
#include "GameCore/Player/CultureRows.hpp"
#include "Simulation/TurnUnit.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "DistrictAmountEffectFixture.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "Simulation/Modifiers/AmountEffects.hpp"
#include "GameEffects/Effects/Player.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Unit/Rebase.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Player/Trade.hpp"

#include <iostream>
#include <ranges>
#include <stdexcept>

namespace {
using Simulation::Test::CultureRows::Unlock;
using namespace Simulation::PlayerEffects;

void check(bool condition, const char* why) {
    if (!condition) throw std::runtime_error(why);
}

using namespace GameEffects::Effects;
using Live = Simulation::Test::PlayerAmountFixture;

template<class T>
GameEffects::ModifierEffectReference product(Live& live, Simulation::Modifiers::ModifierArguments args) {
    live.definition->arguments = std::move(args);
    auto effect = GameEffects::Factories::EffectFactory<T>{}.Create(live.params);
    check(effect && !effect->Apply(live.owner, 1) && !effect->Remove(live.owner, 1), "invalid subject");
    live.definition->arguments.clear();
    return effect;
}

void district_traits() {
    Live live;
    const auto& player = live.recipient;
    auto& culture = live.upkeep.culture;
    const char* features[]{"FEATURE_MARSH", "FEATURE_FOREST", "FEATURE_JUNGLE"};
    for (int i = 0; i < 3; ++i) {
        auto row = std::make_unique<GameCore::Definition::Feature>();
        row->SetFeatureType(features[i]);
        row->SetCollectionIndex(i);
        const_cast<GameCore::Definition::FeatureCollection&>(GameCore::Definitions::GetFeatureDefinitions()).push_back(std::move(row));
    }
    auto civic = std::make_unique<GameCore::Definition::Civic>();
    civic->SetCivicType("CIVIC_MEDIEVAL_FAIRES");
    civic->SetCollectionIndex(0);
    const_cast<GameCore::Definition::CivicCollection&>(GameCore::Definitions::GetCivicDefinitions()).push_back(std::move(civic));
    auto unlock = product<AdjustFeaturePrereq>(live, {{"FeatureType", features[1]}});
    check(unlock->Apply(player, 1) && culture.feature_unlocks.empty(), "missing civic does nothing");
    unlock = product<AdjustFeaturePrereq>(live, {{"FeatureType", features[1]}, {"CivicType", "CIVIC_MEDIEVAL_FAIRES"}});
    check(unlock->Apply(player, 1) && !unlock->SupportsRemove() && !unlock->Remove(player, 1) &&
          culture.feature_unlocks == decltype(culture.feature_unlocks){Unlock(1, 0)}, "permanent woods unlock");
    unlock = product<AdjustFeaturePrereq>(live, {{"FeatureType", "UNKNOWN"}, {"CivicType", "CIVIC_MEDIEVAL_FAIRES"}});
    check(unlock->Apply(player, 1) &&
          culture.feature_unlocks == decltype(culture.feature_unlocks){Unlock(1, 0), Unlock(-1, 0)},
          "only the civic sentinel suppresses the append");

    GameCore::Player::Districts districts{};
    live.game.players[0].districts = &districts;
    Simulation::ZoningDefinition definitions[4]{};
    for (Id id : {0, 2, 3}) definitions[id].requires_population = true;
    definitions[2].present = false;
    districts.definitions = definitions;
    districts.required_features.resize(3);
    GameEffects::ModifierEffectReference restriction;
    for (const auto* feature : features) {
        restriction = product<PlayerAdjustFeatureRequiredForSpecialtyDistricts>(live, {{"FeatureType", feature}});
        check(restriction->Apply(player, 1), "Vietnam feature allowance");
    }
    check(std::ranges::equal(districts.required_features, std::vector<Id>{1, 1, 1}) && restriction->Apply(player, 1) &&
          restriction->Remove(player, 1) && districts.HasThisRequiredFeatureForSpecialtyDistrict(2, 0) &&
          !districts.HasThisRequiredFeatureForSpecialtyDistrict(2, 1) && restriction->Remove(player, 1) &&
          std::ranges::equal(districts.required_features, std::vector<Id>{1, 1, 0}), "feature counts and specialty gate");

    auto& rows = const_cast<GameCore::Definition::DistrictCollection&>(GameCore::Definitions::GetDistrictDefinitions());
    for (int i : {3, 1, 2, 0}) {
        auto row = std::make_unique<GameCore::Definition::District>();
        row->SetCollectionIndex(i);
        rows.push_back(std::move(row));
    }
    auto gaul = product<PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity>(live, {});
    districts.no_adjacent_city.resize(4);
    check(gaul->Apply(player, 1) && gaul->Apply(player, 1) &&
          std::ranges::equal(districts.no_adjacent_city, std::vector<Id>{2, 0, 0, 2}), "Gaul skips absent and ordinary districts");
    definitions[2].present = true;
    check(gaul->Remove(player, 1) && std::ranges::equal(districts.no_adjacent_city, std::vector<Id>{1, 0, -1, 1}),
          "removal visits the live definitions again");
    rows.clear();
    check(gaul->Apply(player, 1) && gaul->Remove(player, 1) &&
          std::ranges::equal(districts.no_adjacent_city, std::vector<Id>{1, 0, -1, 1}) && !live.gameplay.calls, "empty definitions");
    live.game.players[0].districts = nullptr;
}

void embark_pass() {
    Live live;
    auto& owner = live.roster.grants.movement;
    Simulation::Movement::Player other;
    GameCore::Rules::Players::Shared::Instance rules{live.map, owner.formations[1], owner.units, 0, 3};
    rules.definitions[32] = {"UNIT_TRADER"};
    rules.players[0].player = &owner;
    rules.players[1].player = &other;
    GameCore::Trade::Manager game{live.map};
    game.trader_type = 32;
    game.players[0].embark_rules = &rules;
    game.players[1].embark_rules = &rules;
    auto row = std::make_unique<GameCore::Definition::Unit>();
    row->SetUnitType("UNIT_TRADER");
    row->SetCollectionIndex(32);
    const_cast<GameCore::Definition::UnitCollection&>(GameCore::Definitions::GetUnitDefinitions()).push_back(std::move(row));
    auto effect = product<AdjustPlayerEmbarkUnitPass>(live, {{"UnitType", "UNKNOWN"}});
    check(effect->Apply(live.recipient, 1) && effect->Remove(live.recipient, 1) && owner.embark_passes.empty() &&
          !game.IsWaterRouteAllowed(0), "unknown unit is a successful no-op");
    effect = product<AdjustPlayerEmbarkUnitPass>(live, {{"UnitType", "UNIT_TRADER"}});
    check(effect->Apply(live.recipient, 1) && effect->Apply(live.recipient, 2) &&
          game.IsWaterRouteAllowed(0) && !game.IsWaterRouteAllowed(1), "trader pass is owner-specific");
    owner.civilization_level = 0xd959ec24;
    check(!game.IsWaterRouteAllowed(0), "live embarkation veto precedes the trader pass");
    owner.civilization_level = 0;
    check(effect->Remove(live.recipient, 1) && game.IsWaterRouteAllowed(0) && effect->Remove(live.recipient, 2) &&
          !game.IsWaterRouteAllowed(0), "water route loses eligibility after the last pass");
    check(effect->Initialize(live.params) && effect->Apply(live.recipient, 1) && !game.IsWaterRouteAllowed(0),
          "absent UnitType resets previous index");
}

void validity() {
    GameCore::Configuration::Game::Instance config;
    GameCore::Player::Instance p;
    p.id = 5;
    config.slots[5].civilization = 0x81234567;
    check(!p.IsValid(config) && static_cast<Hash>(p.GetCivilizationType(config)) == 0x81234567,
          "uninitialized player");
    p.initialized = true;
    check(p.IsValid(config) && !p.IsParticipant(), "civilization independent of alive state");
    config.slots[5].civilization = Simulation::Initialization::none;
    check(!p.IsValid(config), "live configuration change");
    p.id = 64;
    config.fallback.civilization = 0;
    check(p.IsValid(config) && p.GetCivilizationType(config) == 0, "fallback configuration");
}

void district_registry() {
    using namespace Simulation::Modifiers;
    Simulation::Test::ConstructionFixture f;
    Simulation::Test::DistrictAmountFixture live(f);
    auto& district = live.site.instance;
    constexpr std::array names{
        "EFFECT_ADJUST_PLAYER_DISTRICT_AIR_SLOTS", "EFFECT_ADJUST_DISTRICT_EXTRA_ENTERTAINMENT",
        "EFFECT_ADJUST_DISTRICT_EXTRA_REGIONAL_ENTERTAINMENT", "EFFECT_ADJUST_DISTRICT_EXTRA_REGIONAL_RANGE",
        "EFFECT_ADJUST_DISTRICT_PROPERTY", "EFFECT_ADJUST_DISTRICT_TOURISM_CHANGE",
        "EFFECT_ADJUST_DISTRICT_WITHIN_ONE_HEX_ESPIONAGE_DEFENSE_BONUS", "EFFECT_ASSIGN_DISTRICT_PROPERTY"
    };
    ModifierRegistry registry;
    for (auto name : names | std::views::reverse)
        registry.rows.push_back({0, GameCore::Utilities::MakeHash(name), 1});
    RegisterEffects(registry, live.effects);
    RegisterEffects(registry, live.effects);
    check(registry.effects.size() == names.size(), "one factory for each district effect");
    std::vector<Effect> active;
    for (unsigned i = 0; i < names.size(); ++i) {
        const auto& factory = registry.effects[i];
        check(factory->type == GameCore::Utilities::MakeHash(names[i]), "XP2 startup order");
        live.definition->arguments = {{"Amount", std::to_string(i + 1)}, {"Amount", "99"},
                                      {"Key", i == 4 ? "counter" : "label"}, {"Value", "district"}};
        auto effect = factory->create(live.definition, live.owner);
        check(effect && !effect->apply(live.objects.MakeObject(&f.city), i) &&
              effect->apply(live.subject, i), "registered district subject dispatch");
        active.push_back(std::move(*effect));
    }
    const auto counter = GameCore::Utilities::MakeHash("counter");
    const auto label = GameCore::Utilities::MakeHash("label");
    const auto& properties = district.GetDynamicProperties();
    check(district.GetAirSlotsModifier() == 1 && district.GetExtraEntertainment() == 2 &&
          district.GetExtraRegionalEntertainment() == 3 && district.GetExtraRegionalRange() == 4 &&
          properties.at(counter).AsInt() == 5 && district.GetTourismChange() == 6 &&
          district.GetWithinOneHexEspionageDefenseBonus() == 7 &&
          std::string_view(properties.at(label).AsString()) == "district", "independent live district state");
    for (unsigned i = 0; i < active.size(); ++i)
        check(active[i].remove(live.subject, i), "registered district removal");
    check(!district.GetAirSlotsModifier() && !district.GetExtraEntertainment() &&
          !district.GetExtraRegionalEntertainment() && !district.GetExtraRegionalRange() &&
          !properties.at(counter).AsInt() && !district.GetTourismChange() &&
          !district.GetWithinOneHexEspionageDefenseBonus() && !properties.contains(label), "undo district state");
}

void air_slots() {
    Simulation::Test::ConstructionFixture f;
    Simulation::Test::DistrictAmountFixture live(f);
    auto& district = live.site.work;
    Simulation::CaptureDistrict view{district.GetComponentID(f.yields), district.plot, 5};
    view.district = &district;
    auto adjust = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustDistrictAirSlots>(live, "-1.00390625");
    auto& dirty = live.Dirty("m_iAirSlotsModifier");
    dirty = false;
    check(adjust->Apply(live.subject, 1) && dirty && adjust->Apply(live.subject, 2) && view.GetAirSlots() == 1 &&
          adjust->Remove(live.subject, 1) && view.GetAirSlots() == 3, "district modifiers accumulate on the placement");
    dirty = false;
    ++district.id;
    check(!adjust->Apply(live.subject, 1) && !adjust->Remove(live.subject, 1) && !dirty && view.GetAirSlots() == 3,
          "stale component rejects both edits");
    --district.id;
    check(adjust->Remove(live.subject, 2) && view.GetAirSlots() == 5, "remaining modifier unwinds");
    dirty = false;
    live.definition->arguments.clear();
    check(adjust->Initialize(live.params) && adjust->Remove(live.subject, 3) && dirty && view.GetAirSlots() == 5,
          "missing Amount resets to zero but still assigns the archived field");

    auto& carrier = f.grants.State(0).units.try_emplace(42, 0, 3, 42).first->second;
    auto subject = live.objects.MakeObject(&carrier);
    Simulation::Movement::Unit movement;
    Simulation::TurnUnit unit{movement, carrier.health, carrier.operations};
    Simulation::RebaseMember member{unit, nullptr, 2, &carrier};
    auto grant = Simulation::Test::CreateAmount<GrantAirSlots>(live, "2.99609375");
    check(grant->Apply(subject, 1) && member.GetAirSlots() == 4 && carrier.air_slot_modifier == 2 &&
          grant->Remove(subject, 1) && member.GetAirSlots() == 2, "rebasing reads the serialized unit adjustment");
    live.definition->arguments = {{"Amount", "-0.00390625"}};
    check(grant->Initialize(live.params) && grant->Apply(subject, 1) && carrier.air_slot_modifier == -1,
          "negative unit amounts round down");
    live.definition->arguments.clear();
    check(grant->Initialize(live.params) && grant->Remove(subject, 1) && carrier.air_slot_modifier == -1,
          "default clears the previous amount");
}

void recommission() {
    Live live;
    auto& city = live.city;
    Simulation::Components::Context context;
    Simulation::Components::Game registry(context, {});
    registry.fallout_index = 0;
    registry.AddComponent(GameCore::Game::Fallout::Manager::CreateComponent(live.map, live.game), "Fallout");
    auto& manager = *GameCore::Game::Fallout::Manager::GetInstance(registry);
    auto* previous = GameCore::Context::Globals::ms_pkCurrentGame;
    GameCore::Context::Globals::ms_pkCurrentGame = &registry;
    for (int i = 0; i < 5; ++i) {
        const auto name = "BUILDING_" + std::to_string(i);
        auto xp = std::make_unique<GameCore::Definition::Building_XP2>();
        xp->SetBuildingType(name.c_str());
        xp->SetIsNuclearReactor(i != 0);
        const_cast<GameCore::Definition::Building_XP2Collection&>(
            GameCore::Definitions::GetBuilding_XP2Definitions()).push_back(std::move(xp));
        if (i == 1) continue;
        auto row = std::make_unique<GameCore::Definition::Building>();
        row->SetBuildingType(name.c_str());
        row->SetCollectionIndex(i == 0 ? 0 : i - 1);
        const_cast<GameCore::Definition::BuildingCollection&>(GameCore::Definitions::GetBuildingDefinitions()).push_back(std::move(row));
    }
    city.buildings.entries = {{0}, {}, {3, -1, true}, {4}};
    manager.AddNuclearReactor(3, 0);
    manager.AddNuclearReactor(4, 0);
    manager.UpdateNuclearReactorStatus();
    std::vector<Id> reports;
    manager.report_reset = [&](Id plot) { reports.push_back(plot); };
    using GameCore::Utilities::MakeHash;
    Simulation::Modifiers::ModifierRegistry factories;
    const auto reactor = MakeHash("EFFECT_CITY_RECOMMISSION_REACTOR");
    factories.rows.push_back({0, reactor, 1});
    factories.rows.push_back({0, MakeHash("EFFECT_DIPLOMACY_NEW_WARMONGER"), 2});
    Simulation::Modifiers::RegisterEffects(factories, live.effects);
    check(!live.effects.diplomacy() && factories.effects.size() == 1 && factories.effects.front()->type == reactor,
          "recommissioning remains available without a diplomacy context");
    auto effect = factories.effects.front()->create(live.definition, live.owner);
    const auto subject = live.objects.MakeObject(&city);
    check(effect && !effect->apply(live.owner, 1), "recommissioning needs a city");
    city.identity.location = Simulation::PlotCoord::Default();
    check(!effect->apply(subject, 1) && manager.GetReactorAge(3) == 1,
          "invalid city location bypasses building lookup");
    city.identity.location = {1, 1};
    check(effect->apply(subject, 1) && !manager.GetReactorAge(3) && manager.GetReactorAge(4) == 1 &&
          reports == std::vector<Id>{3}, "first located reactor only, including a pillaged one");
    check(!effect->remove(subject, 1) && !manager.GetReactorAge(3), "removal cannot undo age reset");
    manager.RemoveNuclearReactor(3);
    check(effect->apply(subject, 1) && reports.size() == 1 && manager.GetReactorAge(4) == 1,
          "success depends on the building location even if the age record is absent");
    city.buildings.entries.resize(2);
    check(!effect->apply(subject, 1), "no located reactor");
    GameCore::Context::Globals::ms_pkCurrentGame = previous;
}

void avoidance() {
    GameCore::Player::Instance p;
    using GameCore::RandomEventTypes;
    p.SetAvoidedRandomEvents(RandomEventTypes(-1));
    check(p.avoided_events.empty(), "sentinel rejected");
    p.SetAvoidedRandomEvents(RandomEventTypes(32));
    p.SetAvoidedRandomEvents(RandomEventTypes(32));
    p.SetAvoidedRandomEvents(RandomEventTypes(-7));
    p.RemoveAvoidedRandomEvents(RandomEventTypes(9));
    check(p.GetAvoidedRandomEvents(RandomEventTypes(-7)) && p.avoided_events.size() == 3, "non-sentinel negative");
    p.RemoveAvoidedRandomEvents(RandomEventTypes(32));
    check(p.avoided_events == std::vector<Id>{32,32}, "pop tail on non-tail match");
    p.RemoveAvoidedRandomEvents(RandomEventTypes(32));
    check(p.GetAvoidedRandomEvents(RandomEventTypes(32)), "one entry remains");
    p.RemoveAvoidedRandomEvents(RandomEventTypes(32));
    check(!p.GetAvoidedRandomEvents(RandomEventTypes(32)), "each removal pops one entry");
}

void terrain() {
    Live live;
    auto& p = live.game.players[0];
    p.terrain_work_impassable.resize(2);
    Simulation::PlotYield::Player view;
    view.terrain_work_source = &p.terrain_work_impassable;
    auto row = std::make_unique<GameCore::Definition::Terrain>();
    row->SetTerrainType("TERRAIN_MOUNTAIN");
    row->SetCollectionIndex(1);
    const_cast<GameCore::Definition::TerrainCollection&>(GameCore::Definitions::GetTerrainDefinitions()).push_back(std::move(row));
    auto plus = product<AdjustPlayerTerrainWorkImpassableModifier>(live, {{"TerrainType", "TERRAIN_MOUNTAIN"}, {"Ignore", "true"}});
    auto minus = product<AdjustPlayerTerrainWorkImpassableModifier>(live, {{"TerrainType", "TERRAIN_MOUNTAIN"}});
    check(minus->Apply(live.recipient, 1) && p.terrain_work_impassable[1] == -1, "false reduces work permission");
    check(plus->Apply(live.recipient, 2) && !view.GetTerrainWorkImpassable(1) &&
          minus->Remove(live.recipient, 1) && view.GetTerrainWorkImpassable(1) &&
          plus->Remove(live.recipient, 2) && !view.GetTerrainWorkImpassable(1), "live terrain counter");
    p.ChangeTerrainWorkImpassable(INT32_MAX, 0);
    p.ChangeTerrainWorkImpassable(1, 0);
    check(p.terrain_work_impassable[0] == INT32_MIN, "signed counter wraps");
}

void hazards() {
    Live live;
    auto& p = live.game.players[0];
    p.random_event_no_unit_damage.resize(3);
    p.opposing_damage.resize(3);
    Id calls = 0;
    auto lookup = [&](Id key) {
        ++calls;
        return key == -42 ? 1 : key == 123 ? -2 : key;
    };
    p.ChangeRandomEventNoUnitDamage(1, -1, lookup);
    p.ChangeRandomEventModifiedDamageOpposingPlayer(10, -1, lookup);
    check(!p.GetRandomEventNoUnitDamage(-1, lookup) &&
          !p.GetRandomEventModifiedDamageOpposingPlayer(-1, lookup) && calls == 0, "skip sentinel");
    for (Id key : {3, 123}) {
        p.ChangeRandomEventNoUnitDamage(5, key, lookup);
        p.ChangeRandomEventModifiedDamageOpposingPlayer(7, key, lookup);
        check(!p.GetRandomEventNoUnitDamage(key, lookup) &&
              !p.GetRandomEventModifiedDamageOpposingPlayer(key, lookup), "index out of bounds");
    }
    auto row = std::make_unique<GameCore::Definition::RandomEvent>();
    row->SetRandomEventType("FLOOD");
    row->SetCollectionIndex(1);
    const_cast<GameCore::Definition::RandomEventCollection&>(GameCore::Definitions::GetRandomEventDefinitions()).push_back(std::move(row));
    auto protect = product<AdjustRandomEventNoUnitDamage>(live, {{"RandomEventType", "FLOOD"}, {"NoDamage", "true"}});
    auto expose = product<AdjustRandomEventNoUnitDamage>(live, {{"RandomEventType", "FLOOD"}});
    check(expose->Apply(live.recipient, 1) && protect->Apply(live.recipient, 2) && !p.GetRandomEventNoUnitDamage(1) &&
          expose->Remove(live.recipient, 1) && p.GetRandomEventNoUnitDamage(-42, lookup) &&
          protect->Remove(live.recipient, 2) && !p.GetRandomEventNoUnitDamage(1), "signed immunity count");
    auto change = product<AdjustRandomEventModifiedDamageOpposingPlayer>(
        live, {{"RandomEventType", "FLOOD"}, {"Amount", "-1.00390625"}});
    check(AsInt(-1) == -1 && AsInt(511) == 1 && change->Apply(live.recipient, 1) &&
          p.GetRandomEventModifiedDamageOpposingPlayer(1) == -2 && change->Remove(live.recipient, 1) &&
          p.GetRandomEventModifiedDamageOpposingPlayer(-42, lookup) == 0, "signed Q8 opposing bonus");
    auto missing = product<AdjustRandomEventModifiedDamageOpposingPlayer>(
        live, {{"RandomEventType", "MISSING"}, {"Amount", "80"}});
    check(missing->Apply(live.recipient, 1) && !p.GetRandomEventModifiedDamageOpposingPlayer(1), "unknown event ignored");
    p.ChangeRandomEventModifiedDamageOpposingPlayer(INT32_MIN, 2);
    p.ChangeRandomEventModifiedDamageOpposingPlayer(-1, 2);
    check(p.GetRandomEventModifiedDamageOpposingPlayer(2) == INT32_MAX, "opposing counter wrap");
}

void carbon() {
    Live live;
    auto& p = live.game.players[0];
    Id type = 0;
    for (const char* name : {"RESOURCE_USAGE_BUILDING", "RESOURCE_USAGE_PROJECT",
                             "RESOURCE_USAGE_ROUTE", "RESOURCE_USAGE_UNIT"}) {
        auto effect = product<AdjustCO2GenerationReduction>(live, {{"Amount", "3.03515625"}, {"ResourceUsageType", name}});
        check(NameToResourceUsageType(GameCore::Utilities::MakeHash(name)) == type &&
              effect->Apply(live.recipient, 1) && p.co2_reductions[type] == 3 &&
              effect->Remove(live.recipient, 1) && !p.co2_reductions[type], "usage lookup and round trip");
        ++type;
    }
    p.ChangeCO2GenerationReduction(4, 10);
    auto missing = product<AdjustCO2GenerationReduction>(live, {{"Amount", "2"}});
    check(NameToResourceUsageType(0) == -1 && missing->Apply(live.recipient, 1) &&
          p.co2_reductions == std::array<Id,4>{}, "invalid resource usage");
}
} // namespace

int main() try {
    district_traits();
    embark_pass();
    validity();
    district_registry();
    air_slots();
    recommission();
    avoidance();
    terrain();
    hazards();
    carbon();
    return 0;
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}
