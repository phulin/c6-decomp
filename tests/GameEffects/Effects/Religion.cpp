#include "GameCore/Player/Religion/ArchiveValues.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/Player/Religion.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "RegisteredEffectFixture.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameEffects/Effects/Religion.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "Simulation/Modifiers/AmountEffects.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameCore/Unit/Operations/ReligiousActions.hpp"
#include "UnitOwnerFixture.hpp"
#include "UnitAmountEffectFixture.hpp"

#include <iostream>
#include <limits>

namespace {
using namespace owner_tests;
using Simulation::Test::RegisteredEffect;

namespace def = GameCore::Definition;

template<class Row, class Collection>
void definition(const Collection& rows, void (Row::*set)(const char*), const char* name, unsigned index) {
    auto row = std::make_unique<Row>();
    row->SetCollectionIndex(index);
    (row.get()->*set)(name);
    const_cast<Collection&>(rows).push_back(std::move(row));
}

template<class Effect>
GameEffects::ModifierEffectReference create(auto& live, GameEffects::ArgumentList args) {
    live.definition->arguments = std::move(args);
    GameEffects::Factories::EffectFactory<Effect> factory;
    auto effect = factory.Create(live.params);
    check(effect && !effect->Apply(live.owner, 1) && !effect->Remove(live.owner, 1), "reject untyped subject");
    return effect;
}

struct ActiveReligion {
    Components::Context parent;
    Components::Game registry{parent, {}};
    GameCore::Game::Instance active;
    GameCore::Game::Instance* previous = GameCore::Context::Globals::ms_pkCurrentGame;

    explicit ActiveReligion(Fixture& f) {
        registry.religion_index = registry.GetComponentCount();
        registry.AddComponent(GameCore::Game::Religion::CreateComponent(f.map, f, f.faith), "GameReligion");
        active.components = &registry;
        GameCore::Context::Globals::ms_pkCurrentGame = &active;
    }
    ~ActiveReligion() { GameCore::Context::Globals::ms_pkCurrentGame = previous; }
};

void unit_modifiers() {
    Fixture f;
    auto& actor = *f.grants.InitUnit(0, apostle, center);
    auto& unit = actor.religion;
    Test::UnitAmountFixture live{f.cities, actor};
    Test::DefinitionContext context{f.game};
    context.context.m_pkDefinitions = std::make_unique<def::Repository>();
    definition(GameCore::Definitions::GetYieldDefinitions(), &def::Yield::SetYieldType, "YIELD_GOLD", 2);
    unit.SetEvictPercent(22);
    using namespace GameEffects::Effects;
    static_assert(sizeof(AdjustUnitEvictPercent) == 32 && sizeof(AdjustUnitForeignSpread) == 32 &&
                  sizeof(AdjustUnitNoForeignSpread) == 32 && sizeof(AdjustUnitInitiationYield) == 32);
    const auto references = live.owner.use_count();
    auto evict = RegisteredEffect<AdjustUnitEvictPercent>(live, live.owner, {{"Amount", "-1.00390625"}});
    check(evict.apply(live.subject, 0) && unit.GetEvictPercent() == 20 &&
          evict.remove(live.subject, 0) && unit.GetEvictPercent() == 22, "eviction signed Q8");
    auto foreign = RegisteredEffect<AdjustUnitForeignSpread>(live, live.owner, {{"Amount", "33.00390625"}});
    check(foreign.apply(live.subject, 0) && unit.GetForeignSpreadModifier() == 33 &&
          foreign.remove(live.subject, 0) && !unit.GetForeignSpreadModifier(), "foreign pressure");
    auto domestic = RegisteredEffect<AdjustUnitNoForeignSpread>(live, live.owner, {});
    check(domestic.apply(live.subject, 0) && !unit.IsNoForeignSpread() &&
          domestic.remove(live.subject, 0) && unit.IsNoForeignSpread(), "inverse of configured flag on removal");
    Test::CheckBoolean<AdjustUnitNoForeignSpread>(live, live.subject, "NoSpread", false, [&] { return unit.IsNoForeignSpread(); });
    auto victory = Test::CreateAmount<GameEffects::Effects::AdjustUnitLandVictorySpread>(
        live, "false", "LandVictorySpread");
    check(victory->Apply(live.subject, 1) && victory->Apply(live.subject, 1) &&
          victory->Remove(live.subject, 1) && unit.IsLandVictorySpread() &&
          victory->Remove(live.subject, 1) && !unit.IsLandVictorySpread(), "counter independent of argument");

    auto flat = RegisteredEffect<AdjustUnitInitiationYield>(
        live, live.owner, {{"Amount", "-1.00390625"}, {"YieldType", "YIELD_GOLD"}});
    unit.SetInitiationAmount(3);
    check(flat.apply(live.subject, 0) && unit.GetInitiationYield() == 2 &&
          unit.GetInitiationAmount() == -2 && flat.remove(live.subject, 0) && unit.GetInitiationYield() == -1 &&
          unit.GetInitiationAmount() == 0, "flat removal clears both fields");
    check(live.owner.use_count() == references, "const owner fields stay empty");
    auto empty = RegisteredEffect<AdjustUnitInitiationYield>(live, live.owner, {});
    using Scaled = GameEffects::Effects::AdjustUnitInitiationYieldPopulation;
    auto scaled = create<Scaled>(live, {{"Amount", "2.00390625"}, {"YieldType", "YIELD_GOLD"}});
    check(scaled->Apply(live.subject, 1) && scaled->Apply(live.subject, 1) &&
          unit.GetInitiationYieldPopulation(2) == 4 && scaled->Remove(live.subject, 1) &&
          unit.GetInitiationYieldPopulation(2) == 0, "population removal erases every match");
    auto missing = create<Scaled>(live, {{"Amount", "1"}, {"YieldType", "UNKNOWN"}});
    check(missing->Apply(live.subject, 1) && unit.GetInitiationYieldPopulation(-1) == 1 &&
          missing->Remove(live.subject, 1) && !unit.GetInitiationYieldPopulation(-1) &&
          empty.apply(live.subject, 0) && unit.GetInitiationYield() == -1 && !unit.GetInitiationAmount(), "missing yield and amount");
    f.unchanged_rng();
}

void charges() {
    Fixture f;
    auto& actor = *f.grants.InitUnit(0, apostle, center);
    auto& unit = actor.religion;
    Test::GrantAmountFixture owner{f};
    Test::UnitAmountFixture live{f.cities, actor};
    using Spread = GameEffects::Effects::AdjustUnitSpreadCharges;
    static_assert(sizeof(Spread) == 32);
    auto& units = f.grants.State(0).units.Native();
    units.ChangeExtraSpreadCharges(-1);
    const auto recipient = owner.objects.MakeObject(f.game.GetPlayer(0));
    const auto owners = recipient.use_count();
    auto spread = RegisteredEffect<Spread>(live, recipient, {{"Amount", "3.06640625"}});
    check(recipient.use_count() == owners + 1, "spread retains the modifier owner");
    spread.activate(1);
    check(units.GetExtraSpreadCharges() == 2, "attached to player units");
    spread.deactivate(9);
    check(units.GetExtraSpreadCharges() == -1, "detached without checking modifier id");
    auto absent = RegisteredEffect<Spread>(live, live.owner, {{"Amount", "3"}});
    absent.activate(1);
    absent.deactivate(1);
    check(units.GetExtraSpreadCharges() == -1 && !spread.apply(live.subject, 1), "missing owner or reports");
    live.effects.units()->unit_reports = &f;
    check(spread.apply(live.subject, 1) && unit.GetSpreadCharges() == 6 &&
          !spread.remove(live.subject, 1) && unit.GetSpreadCharges() == 6, "missing lifetime leaves charges intact");
    live.effects.units()->lifetime = &f.lifetime;
    check(spread.remove(live.subject, 1) && unit.GetSpreadCharges() == 3 &&
          !actor.health.delayed_death, "unit effect while charges positive");
    f.trace.clear();
    check(spread.remove(live.subject, 1) && actor.health.delayed_death &&
          unit.GetSpreadCharges() == 0 && f.trace == "event death sight ", "zero after removal kills");
    f.trace.clear();
    check(absent.apply(live.subject, 1) && absent.remove(live.subject, 1) && f.trace.empty(),
          "zero charges skip both updates");
    spread = {};
    check(recipient.use_count() == owners, "final product release frees owner");
    auto& second = *f.grants.InitUnit(0, warrior, center);
    live.subject = live.objects.MakeObject(&second, 0, 0);
    live.effects.units()->unit_reports = nullptr;
    auto building = Test::CreateAmount<GameEffects::Effects::AdjustBuildingSpreadCharges>(live, "1.00390625");
    check(!building->Apply(live.subject, 1) && !second.GetReligion().GetSpreadCharges(), "missing report service");
    live.effects.units()->unit_reports = &f;
    f.events.clear();
    auto zero = Test::CreateAmount<GameEffects::Effects::AdjustBuildingSpreadCharges>(live, nullptr);
    check(zero->Apply(live.subject, 2) && f.events.empty() && building->Apply(live.subject, 1) &&
          second.religion.GetSpreadCharges() == 1 && building->Remove(live.subject, 1) &&
          second.religion.GetSpreadCharges() == 0 && !second.health.delayed_death,
          "building changes uncharged unit and leaves it alive");
    check(f.events == std::vector<ops::Event>{{ops::EventType(0xb2176dc4), 0, 1, 0},
                                              {ops::EventType(0xb2176dc4), 0, 0, 1}}, "spread reports new and old charges");
    check(building->Apply(live.subject, 1) && absent.remove(live.subject, 1) &&
          second.religion.GetSpreadCharges() == -2 && !second.health.delayed_death,
          "negative result bypasses exact zero kill");
    f.unchanged_rng();
}

void beliefs() {
    Fixture f;
    auto& p = f.grants.State(0).religion;
    ActiveReligion active{f};
    auto& game = *GameCore::Game::Religion::Edit(active.registry);
    game.religions.Edit() = {{1, 0, center}, {2, 1, {0, 2}}};
    Simulation::Test::GrantAmountFixture live{f};
    auto income = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustFaithPeacefulReligionFounders>(live, "2.99609375");
    const rel::MajorDiplomacy majors[]{{0, false, false}, {1, true, false}};
    check(income->Apply(live.recipient, 0) &&
          p.GetFaithFromPeacefulReligionFounders(game, majors) == 4 &&
          income->Remove(live.recipient, 0) &&
          p.Values().faith_per_peaceful_founder == 0, "faith per peaceful founder");
    Test::CheckBoolean<GameEffects::Effects::AdjustGainsAllFollowerBeliefs>(
        live, live.recipient, "Enable", false, [&] { return p.GainsAllFollowerBeliefs(); });
    Simulation::Test::CheckBoolean<GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion>(
        live, live.recipient, "Enable", false, [&] { return p.GainsFounderBeliefOfMajorityReligion(); });
    Simulation::Test::CheckBoolean<GameEffects::Effects::AdoptAllyFoundedReligions>(
        live, live.recipient, "Adopt", false, [&] { return p.AdoptsAllyFoundedReligions(); });
    auto adopt = Simulation::Test::CreateAmount<GameEffects::Effects::AdoptAllyFoundedReligions>(live, "true", "Adopt");
    p.SetAdoptsAllyFoundedReligions(false);
    p.suzerain = 1;
    City city{1, 0};
    rel::CityView view{city, p, center};
    GameCore::City::Religion local{&view};
    check(adopt->Apply(live.recipient, 0) && p.AdoptsAllyFoundedReligions() &&
          local.ComputeReligiousMajority(game) == 2 && adopt->Remove(live.recipient, 0) &&
          !p.AdoptsAllyFoundedReligions() && local.ComputeReligiousMajority(game) == -1,
          "suzerain adoption and removal");

    auto envoy = Test::CreateAmount<GameEffects::Effects::AdjustReligionAwardsEnvoy>(live, "true", "Enable");
    auto automatic = Test::CreateAmount<GameEffects::Effects::AdjustReligionEnableAutoSpread>(live, "true", "Enable");
    const auto subject = live.objects.MakeObject(6, 1, 2);
    auto* row = game.EditReligion(2);
    row->SetAwardsEnvoy(false);
    row->SetAutoSpreadsToNewCities(false);
    check(!envoy->Apply(live.objects.MakeObject(6, 1, -1), 1) && envoy->Apply(subject, 1) &&
          !envoy->Remove(subject, 1) && row->IsAwardsEnvoy(), "envoy survives failed remove");
    check(!automatic->Apply(live.objects.MakeObject(6, 1, 8), 1) && automatic->Apply(subject, 1) &&
          !automatic->Remove(subject, 1) && row->IsAutoSpreadsToNewCities(), "auto spread survives remove");
    check(!game.GetReligion(1)->IsAwardsEnvoy() && !game.GetReligion(1)->IsAutoSpreadsToNewCities(),
          "other religion unchanged");
    f.unchanged_rng();
}

void pressure() {
    Fixture f;
    auto& game = f.religions;
    game.religions.Edit() = {{1, 0, {2, 1}}, {2, 1, {0, 2}}};
    GameCore::Player::Religion rival{1};
    Simulation::Test::CityProductionFixture live;
    auto& player = live.grants.State(0).religion;
    live.game.players[0].id = 0;
    const auto subject = live.objects.MakeObject(8, 0, 1);
    auto& city = live.city.city;
    city.population = 2;
    rel::CityView first{city, player, center}, second{city, rival, {2, 4}};
    auto& source = live.city.faith;
    source.parent = &first;
    auto destination = std::make_unique<Simulation::Test::CityProductionFixture>();
    auto& target = destination->city.faith;
    target.parent = &second;
    source.majority = 1;
    target.majority = 2;
    const auto pressure = [&] { return player.GetAdjacentCityReligiousPressure(1, source, target, game); };
    player.ChangeSpreadDistance(-9);
    check(player.GetSpreadDistance() == 1 && pressure() == 0, "out of range");
    // The destination fixture has its own context. Dispatch against the source's roster.
    GameCore::Context::Globals::ms_pkCurrentContext = &live.catalog.context;
    definition(GameCore::Definitions::GetTechnologyDefinitions(), &def::Technology::SetTechnologyType, "TECH_PRINTING", 3);
    auto distance = Test::CreateAmount<GameEffects::Effects::AdjustReligiousSpreadDistance>(
        live, "1.99609375", "DistanceChange");
    check(!distance->SupportsRemove() && distance->Apply(subject, 1) &&
          player.GetSpreadDistance() == 2 && pressure() == 256, "inclusive distance");
    auto strength = create<GameEffects::Effects::AdjustReligiousSpreadStrength>(
        live, {{"SpreadMultiplier", "25"}, {"EnhancingTechType", "TECH_PRINTING"},
               {"TechEnabledSpreadMultiplier", "25.00390625"}});
    player.SetSpreadModifier(7, 8, 9);
    check(strength->Apply(subject, 1) && player.Values().spread_tech == 3 && pressure() == 320,
          "replace prior spread strength");
    player.has_spread_tech = true;
    check(pressure() == 384, "enhancing technology");
    auto city_bonus = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustCityReligionPressure>(live, "-0.00390625");
    check(ApplyAmount(live, city_bonus, "m_kReligion") && pressure() == 381 &&
          RemoveAmount(live, city_bonus, "m_kReligion") && pressure() == 384, "city pressure stacks before division");
    auto& other = *destination;
    Simulation::Test::CheckBoolean<GameEffects::Effects::AdjustCityReligionIgnorePressure>(
        other, other.subject, "Enable", false, [&] { return target.IsReligionIgnorePressure(); }, &Simulation::Test::ComponentDirty(other, "m_kReligion"));
    auto ignore = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustCityReligionIgnorePressure>(other, "true", "Enable");
    check(ignore->Apply(other.subject, 0) && pressure() == 0 &&
          ignore->Remove(other.subject, 0) && pressure() == 384, "foreign pressure blocked");
    check(strength->Remove(subject, 1) &&
          player.Values().spread_tech == -1 &&
          player.Values().tech_modifier == 0 &&
          pressure() == 256 && distance->Remove(subject, 1) && pressure() == 0,
          "reset strength and directly reverse distance");
    player.Values().spread_distance = std::numeric_limits<Id>::max();
    player.ChangeSpreadDistance(1);
    check(player.GetSpreadDistance() == std::numeric_limits<Id>::min(), "signed distance wraps");
    f.unchanged_rng();
}

void game_component() {
    Fixture f;
    Components::Context context;
    Components::Game host{context, {}};
    auto instance = GameCore::Game::Religion::CreateComponent(f.map, f, f.faith);
    auto& religions = *instance;
    host.AddComponent(std::move(instance), "GameReligion");
    f.game.components = &host;
    f.faith.pantheon_player = 1;
    religions.rules.speed_percent = 50;
    f.game.InitializeBaseComponents();
    check(f.faith.pantheon_player == -1 && religions.GetMinimumFaithNextPantheon() == 12,
          "game component initializes shared pantheon state");
    f.faith.players[1].faith_q8 = 12 * 256;
    const Id players[]{0, 1};
    f.faith.DoTurn(players);
    check(f.grants.State(1).religion.CanCreatePantheon(true, religions, f.faith),
          "selected player meets the adjusted threshold");
    host.UninitializeComponents();
    check(f.faith.pantheon_player == -1 && religions.GetMinimumFaithNextPantheon() == INT32_MAX,
          "game shutdown propagates to the same selector");
    f.unchanged_rng();
}

void emergency_pressure() {
    struct Observer : Fixture {
        std::vector<std::tuple<Id, Id, Id>> changes;
        GameCore::Emergency::Instance* current = nullptr;
        void PlayerSignal(Id actor, Id owner, Id religion) override {
            changes.emplace_back(actor, owner, religion);
            current->members.clear();
        }
    } f;
    GameCore::Congress::Manager session;
    GameCore::Diplomacy::Manager diplomacy;
    Test::CityProductionFixture live;
    GameCore::Map::Instance map{live.map, live.world};
    ActiveReligion active{f};
    auto& game = *GameCore::Game::Religion::Edit(active.registry);
    active.registry.emergency_index = active.registry.GetComponentCount();
    active.registry.AddComponent(std::make_unique<GameCore::Emergency::Manager>(session, diplomacy), "Emergencies");
    auto& manager = *GameCore::Emergency::Manager::Edit(active.registry);
    live.city.identity.location = center;
    auto city_object = live.objects.MakeObject(&live.city);
    auto& owner = f.grants.State(1).religion;
    GameCore::Player::Religion other{2};
    City city{3, 0}, near{3, 0}, far{1, 0};
    rel::CityView first{city, owner, center}, second{near, other, {11, 4}}, third{far, owner, {2, 4}};
    GameCore::City::Religion subject{&first, 2, {{GameCore::ReligionTypes(2), 3, 80, false}}};
    GameCore::City::Religion neighbor{&second, 0, {{GameCore::ReligionTypes(0), 3, 40, false}, {GameCore::ReligionTypes(-1), 0, 10, false}}};
    GameCore::City::Religion distant{&third};
    GameCore::City::Religion* cities[]{&subject, &distant, &neighbor};
    game.ever_alive_cities = cities;
    game.alive_cities = {cities, 2};
    using Burst = GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers;
    static_assert(sizeof(Burst) == 32);
    auto missing = Test::CreateAmount<Burst>(live, nullptr);
    check(missing->Apply(live.subject, 0) && !missing->SupportsRemove(), "missing emergency interface is a successful no-op");
    auto context = std::make_shared<GameEffects::Objects::Emergency>(
        live.objects, session.emergencies, GameCore::City::CManager{map}, Congress::EmergencyStore::Key{0, 7, 17});
    auto burst = RegisteredEffect<Burst>(live, context, {{"Amount", "40.00390625"}, {"Range", "1.99609375"}});
    check(context.use_count() == 2 && burst.apply(city_object, 1), "retain context and ignore missing instance");
    auto& e = session.emergencies.entries.emplace_back();
    e.target = 0;
    e.type = 7;
    e.start = 17;
    e.members = {1, 3, 1, 2};
    f.current = &e;
    game.religions.Edit() = {{2, 1, center}, {0, 2, {11, 4}}};
    check(!burst.apply(city_object, 1) && f.changes.empty() && subject.entries.size() == 1,
          "missing target religion rejects the entire burst");
    game.religions.Edit().push_back({1, 0, {4, 4}});
    manager.definitions[7].rewards.push_back({false, "BURST"});
    manager.effects.attach = [&](const auto& event, const auto& name, bool active) {
        check(&event == &e && name == "BURST" && active && burst.apply(city_object, 1),
              "apply attached emergency reward");
    };
    manager.ApplyRewards(&e, false);
    check(e.members.empty() && subject.entries.size() == 1 && subject.majority == 1 &&
          subject.entries.front().m_xPressure.raw == 40 * 256 && subject.GetNumFollowers(1) == 3,
          "member snapshot includes duplicates despite callback clearing the live roster");
    check(f.changes.size() >= 3 && f.changes[0] == std::tuple{-1, 1, 2} &&
          f.changes[1] == std::tuple{0, 1, 1} && f.changes[2] == std::tuple{0, 1, 1},
          "add with no responsible player, then subtract per member on behalf of the target");
    check(neighbor.entries.size() == 2 && neighbor.entries[0].m_eReligion == GameCore::ReligionTypes(-1) &&
          neighbor.entries[0].m_xPressure.raw == 10 * 256 && neighbor.entries[1].m_eReligion == GameCore::ReligionTypes(1) &&
          neighbor.entries[1].m_xPressure.raw == 40 * 256 && distant.entries.empty(),
          "wrapped range includes ever-alive cities, removes type zero and skips unfounded members");
    check(!burst.remove(city_object, 1), "pressure burst cannot be removed");
    burst = RegisteredEffect<Burst>(live, context, {{"Amount", "1"}, {"Range", "-0.00390625"}});
    std::weak_ptr<GameEffects::IModifierObject> retained = context;
    context.reset();
    check(!retained.expired() && burst.apply(city_object, 1) && subject.entries[0].m_xPressure.raw == 40 * 256,
          "negative range excludes the subject itself");
    burst = {};
    check(retained.expired(), "release emergency owner");
    f.unchanged_rng();
}

void lifecycle() {
    Fixture f;
    CityTransfer::World transfers{f.cities};
    CityTransfer::Player cities{transfers, 1};
    CityTransfer::Roster roster{cities};
    auto& owner = f.game.players[1];
    owner.id = 1;
    auto& p = *owner.EditReligion();
    const Hash types[]{11, 22, 33};
    f.religions.religion_hashes = types;
    f.religions.rules.adjacent_distance = 7;
    f.faith.players[0].faith_q8 = 99;
    auto& balance = f.faith.players[1];
    balance = {4, 321};
    GameCore::XP2::Unit::Commands::Manager commands;
    ReligiousActions::Rules rules{f.lifetime, f, commands};
    rel::GreatPersonActivated first, second;
    p.Values().strength_by_religion.assign(1, 8);
    p.Initialize(owner, rules, first, 3);
    check(&p.GetPlayer() == &owner && &p.EditPlayer() == &owner && p.id == 1 &&
          p.archive_id == 0x1f0001 && !first.Empty() && !balance.HasCreatedPantheon() &&
          !balance.GetFaithBalance() && f.faith.players[0].GetFaithBalance() == 99 &&
          std::ranges::equal(p.Values().strength_by_religion, std::vector<Id>(3)) &&
          p.GetSpreadDistance() == 7 &&
          std::ranges::equal(p.WallAttackCountsByClass(), std::vector<Id>(3)), "initialize live player religion");
    const bool can_found[]{true, false};
    check(!p.HasReligiousFoundingUnit(can_found), "empty roster");
    f.grants.InitUnit(1, warrior, {2, 4});
    check(!p.HasReligiousFoundingUnit(can_found), "ordinary units do not qualify");
    auto* founder = f.grants.InitUnit(1, apostle, {3, 4});
    check(founder && p.HasReligiousFoundingUnit(can_found) && !p.HasReligiousFoundingUnit({}),
          "founding capability and live type count");
    p.SetGreatPersonFounder(9);
    check(p.GetGreatPersonFounder() == 9, "stored founder individual");
    p.Values().beliefs_earned = p.Values().faith_rate_change = p.Values().faith_per_peaceful_founder = 5;
    p.Values().holy_city = center;
    p.AddBeliefYield(rel::BeliefYieldType::cities, 5, 2, 1);
    p.AddReligiousBuildingModifier(1, 2, true);
    p.Values().faith_barbarian_plunder = 6;
    p.Values().faith_chop = 6;
    p.Values().faith_harvest = 6;
    p.Values().combat_loss = 6;
    p.Values().building_discount = 6;
    p.Values().all_follower_beliefs = p.Values().majority_founder_belief = true;
    p.Values().adopts_ally_religions = 1;
    p.Values().ally_capital_as_holy_city = p.Values().holy_sites_as_holy_cities = p.Values().launched_inquisition = 1;
    p.SetSpreadModifier(10, 20, 30);
    p.Values().great_person_pressure = 5;
    p.Values().dispersal_faith = 5;
    p.Values().natural_wonder_relic = 5;
    p.Values().trade_origin = 4;
    p.Values().trade_destination = 4;
    p.Values().start_inquisition_charges = 4;
    p.Values().strength_by_religion[1] = 7;
    f.grants.State(1).wall_attack_by_class = {8};
    p.WallAttackCount() = p.WallAttackCountsByClass()[2] = 9;
    f.religions.rules.adjacent_distance = 13;
    balance = {5, 512};
    p.Reset(2);
    check(!balance.GetFaithBalance() && !balance.HasCreatedPantheon() && p.Values().faith_rate_change == 0 &&
          p.Values().beliefs_earned == 0 &&
          p.GetGreatPersonFounder() == -1 &&
          !p.Values().holy_city.IsValid() &&
          p.Values().belief_yields.empty() &&
          p.Values().worship_modifiers.empty() &&
          !p.Values().building_discount &&
          p.GetSpreadDistance() == 13 &&
          !p.Values().combat_loss &&
          !p.Values().faith_harvest &&
          !p.Values().faith_chop &&
          !p.Values().faith_barbarian_plunder &&
          !p.Values().faith_per_peaceful_founder, "reset collections and faith");
    check(!p.Values().adopts_ally_religions &&
          !p.Values().ally_capital_as_holy_city &&
          !p.Values().holy_sites_as_holy_cities &&
          !p.Values().launched_inquisition &&
          !p.Values().all_follower_beliefs &&
          !p.Values().majority_founder_belief &&
          !p.Values().spread_modifier &&
          p.Values().spread_tech == -1 &&
          !p.Values().tech_modifier &&
          !p.Values().natural_wonder_relic &&
          !p.Values().dispersal_faith &&
          !p.Values().great_person_pressure &&
          p.Values().start_inquisition_charges == -1 &&
          !p.Values().trade_destination &&
          !p.Values().trade_origin &&
          p.Values().strength_by_religion[1] == 7 &&
          !p.WallAttackCount() && std::ranges::equal(p.WallAttackCountsByClass(), std::vector<Id>(2)) &&
          f.grants.State(1).wall_attack_by_class == std::vector<Id>{8}, "only initialize clears religion strength");
    p.Initialize(owner, rules, second, 0);
    check(first.Empty() && !second.Empty() && !p.Values().strength_by_religion[1] &&
          p.WallAttackCountsByClass().empty(), "replace subscription and resize");
    p.Values().dispersal_faith = 7;
    p.Uninitialize();
    check(p.archive_id == UINT32_MAX && p.parent.IsNULL() && !p.actions && second.Empty() &&
          p.Values().dispersal_faith == 7, "disconnect without resetting counters");
    {
        GameCore::Player::Religion temporary{1};
        temporary.Initialize(owner, rules, first, 1);
        check(!first.Empty(), "temporary activation listener");
    }
    check(first.Empty(), "destruction releases the activation listener");
    f.unchanged_rng();
}

void great_person_pressure() {
    Fixture f;
    auto& p = f.grants.State(0).religion;
    auto& owner = f.game.players[0];
    owner.id = 0;
    auto* unit = f.grants.InitUnit(0, apostle, center);
    GameCore::XP2::Unit::Commands::Manager commands;
    ReligiousActions::Rules rules{f.lifetime, f, commands};
    rules.victory_range = 1;
    rel::GreatPersonActivated activated;
    p.Initialize(owner, rules, activated, 0);
    City population{2, 0};
    GameCore::Player::Religion rival{1};
    rel::CityView a{population, p, {11, 4}}, b{population, rival, {2, 4}};
    GameCore::City::Religion local{&a}, distant{&b};
    GameCore::City::Religion* cities[]{&local, &distant};
    f.religions.ever_alive_cities = cities;
    p.ChangeReligiousPressurePerGreatPersonActivated(-1);
    Simulation::Test::GrantAmountFixture live{f};
    auto effect = Simulation::Test::CreateAmount<GameEffects::Effects::GrantPlayerReligiousPressureGreatPersonActivated>(
        live, "11.99609375");
    check(effect->Apply(live.recipient, 0) &&
          p.GetReligiousPressurePerGreatPersonActivated() == 10, "whole pressure per activation");
    p.OnGreatPersonActivated(unit, 5);
    check(local.entries.empty(), "no founded or majority religion");
    local.majority = 2;
    local.entries = {{GameCore::ReligionTypes(2), 2, 90, false}};
    p.OnGreatPersonActivated(nullptr, 5);
    p.OnGreatPersonActivated(unit, -1);
    unit->owner = 1;
    p.OnGreatPersonActivated(unit, 5);
    unit->owner = 0;
    unit->operations.location = init::invalid;
    p.OnGreatPersonActivated(unit, 5);
    check(local.entries[0].m_xPressure.raw == 90 * 256, "missing, foreign or unplaced unit");
    unit->operations.location = center;
    p.OnGreatPersonActivated(unit, 5);
    check(local.entries[0].m_xPressure.raw == 100 * 256 && distant.entries.empty(),
          "majority fallback applies at inclusive wrapped victory radius");
    f.religions.religions.Edit() = {{1, 0, center}, {2, 1, {4, 4}}};
    activated.Emit(unit, 8);
    check(local.entries.size() == 2 && local.entries[1].m_eReligion == GameCore::ReligionTypes(1) &&
          local.entries[1].m_xPressure.raw == 10 * 256 && local.entries[0].m_xPressure.raw == 100 * 256,
          "founder takes priority and applies no pressure loss");
    check(effect->Remove(live.recipient, 0) && p.GetReligiousPressurePerGreatPersonActivated() == -1,
          "reverse great person bonus");
    activated.Emit(unit, 8);
    p.ChangeReligiousPressurePerGreatPersonActivated(1);
    p.OnGreatPersonActivated(unit, 8);
    check(local.entries[1].m_xPressure.raw == 10 * 256, "nonpositive modifier skipped");
    p.Uninitialize();
    activated.Emit(unit, 8);
    f.unchanged_rng();
}

void faith_modifiers() {
    Fixture f;
    auto& p = f.grants.State(0).religion;
    p.ChangeFaithFromDispersal(2);
    Test::GrantAmountFixture live{f};
    auto camp = Test::CreateAmount<GameEffects::Effects::AdjustPlayerFaithFromDispersal>(live, "50.99609375");
    check(!camp->Apply(live.recipient, 1) && p.GetFaithFromDispersal() == 52 &&
          camp->Remove(live.recipient, 1) && p.GetFaithFromDispersal() == 2, "dispersal applies despite false result");
    auto harvest = Test::CreateAmount<GameEffects::Effects::GrantPlayerFaithFromHarvest>(live, "33");
    p.ChangeFaithHarvestModifier(-1);
    check(!harvest->Apply(live.recipient, 1) && !harvest->SupportsRemove() &&
          !harvest->Remove(live.recipient, 1) && p.GetFaithHarvestModifier() == 32, "harvest change persists");
    auto chop = Test::CreateAmount<GameEffects::Effects::GrantPlayerFaithFromRemoveFeature>(live, "-1.00390625");
    p.ChangeFaithChopModifier(8);
    check(!chop->Apply(live.recipient, 1) && !chop->SupportsRemove() && !chop->Remove(live.recipient, 1) &&
          p.Values().faith_chop == 6 && p.GetFaithHarvestModifier() == 32, "independent chop modifier");
    auto relic = Test::CreateAmount<GameEffects::Effects::NaturalWonderRelic>(live, "1.00390625");
    p.SetNaturalWonderRelic(std::numeric_limits<Id>::max());
    check(!relic->Apply(live.recipient, 1) &&
          p.GetNaturalWonderRelic() == std::numeric_limits<Id>::min() && !relic->SupportsRemove() &&
          !relic->Remove(live.recipient, 1) && p.GetNaturalWonderRelic() == std::numeric_limits<Id>::max(),
          "relic setter adds and direct removal reverses despite false results");
    auto discount = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustReligionBuildingDiscount>(live, "15.00390625", "Discount");
    p.ChangeReligionBuildingDiscount(4);
    check(discount->Apply(live.recipient, 0) && p.GetReligionBuildingDiscount() == 19 &&
          discount->Remove(live.recipient, 0) && p.GetReligionBuildingDiscount() == 4, "religious building discount");
    f.unchanged_rng();
}

void trade_and_sites() {
    Fixture f;
    auto& p = f.grants.State(0).religion;
    p.ChangeSpreadTradeRoutePressureOriginModifier(3);
    p.ChangeSpreadTradeRoutePressureDestinationModifier(-2);
    Simulation::Test::GrantAmountFixture live{f};
    Simulation::Modifiers::ModifierRegistry registry;
    const auto type = GameCore::Utilities::MakeHash("EFFECT_ADJUST_PLAYER_TRADE_ROUTE_RELIGIOUS_PRESSURE");
    registry.rows.push_back({0, type, 1});
    Simulation::Modifiers::RegisterEffects(registry, live.effects);
    check(registry.effects.size() == 1 && registry.effects.front()->type == type, "registered trade pressure");
    const auto owner = std::make_shared<GameEffects::Objects::ModifierObject>(81);
    const auto recipient = std::make_shared<GameEffects::Objects::Player>(live.objects, f.game.GetPlayer(0), 0, 0);
    const auto create = [&] { return registry.effects.front()->create(live.definition, owner); };
    const auto pair = [&](Id origin, Id destination) {
        return p.GetSpreadTradeRoutePressureOriginModifier() == origin &&
               p.GetSpreadTradeRoutePressureDestinationModifier() == destination;
    };
    auto routes = create();
    check(routes && !routes->apply(owner, 0) && !routes->remove(owner, 0) &&
          routes->apply(recipient, 0) && pair(3, -2), "invalid subject and absent arguments");
    live.definition->arguments = {{"Amount", "-1.00390625"}, {"Origin", "1"}};
    routes = create();
    check(routes && routes->apply(recipient, 0) && pair(1, -2) &&
          routes->remove(recipient, 0) && pair(3, -2), "negative fractional origin pressure");
    live.definition->arguments = {{"Amount", "1.99609375"}, {"Destination", "1"}};
    routes = create();
    check(routes && routes->apply(recipient, 0) && pair(3, -1), "destination only");
    // TRAIT_ORIGIN_DESTINATION_RELIGIOUS_PRESSURE in the pinned gameplay catalog.
    live.definition->arguments = {{"Origin", "1"}, {"Destination", "1"}, {"Amount", "100"}};
    routes = create();
    GameCore::Trade::Manager trade(f.map);
    trade.Bind(f.cities);
    const Simulation::Trade::CityID from{0, 1}, to{1, 2};
    const auto add_city = [&](Simulation::Trade::CityID key, int majority) {
        auto& city = f.cities.players[key.owner].cities.try_emplace(
            key.id, key, f.grants.State(key.owner).religion).first->second;
        city.EditTrade().Initialize(&city, 6);
        city.faith.SetMajorityReligion(majority);
    };
    add_city(from, 1);
    add_city(to, 2);
    trade.pressure_origin = 0.5f;
    trade.pressure_destination = 1.0f;
    const auto pressures = [&] {
        return std::pair{trade.CalculateOriginReligiousPressureFromPotentialRoute(from, to, 2),
                         trade.CalculateDestinationReligiousPressureFromPotentialRoute(from, to, 1)};
    };
    check(pressures() == std::pair{131, 254} && routes && routes->apply(recipient, 0) &&
          pair(103, 99) && pressures() == std::pair{259, 509} &&
          routes->remove(recipient, 0) && pair(3, -1) && pressures() == std::pair{131, 254},
          "trade uses the route owner's live religion for both endpoints");
    f.religions.religions.Edit() = {{1, 1, {1, 2}}};
    City population{2, 0};
    rel::Site site{true, true};
    rel::CityView view{population, p, center, {&site, 1}};
    GameCore::City::Religion local{&view};
    local.majority = 1;
    const auto pressure = [&] { return local.GetPressureFromCity(f.religions); };
    p.SetTreatHolySitesAsHolyCities(false);
    Simulation::Test::CheckBoolean<GameEffects::Effects::TreatHolySiteAsHolyCity>(
        live, live.recipient, "Value", false, [&] { return p.TreatHolySitesAsHolyCities(); });
    auto holy = Simulation::Test::CreateAmount<GameEffects::Effects::TreatHolySiteAsHolyCity>(live, "true", "Value");
    check(!p.TreatHolySitesAsHolyCities() && pressure() == 512 &&
          holy->Apply(live.recipient, 0) && p.TreatHolySitesAsHolyCities() && pressure() == 1024 &&
          holy->Remove(live.recipient, 0) && pressure() == 512, "holy site uses holy city multiplier");
    site.present = false;
    Simulation::Test::CheckBoolean<GameEffects::Effects::TreatCapitalAsHolyCity>(
        live, live.recipient, "Value", false, [&] { return p.TreatAllyCapitalAsHolyCity(); });
    auto capital = Simulation::Test::CreateAmount<GameEffects::Effects::TreatCapitalAsHolyCity>(live, "false", "Value");
    p.SetTreatAllyCapitalAsHolyCity(true);
    check(capital->Apply(live.recipient, 0) && !p.TreatAllyCapitalAsHolyCity() &&
          capital->Remove(live.recipient, 0) && p.TreatAllyCapitalAsHolyCity() && pressure() == 256,
          "inverse removal with no suzerain");
    p.suzerain = 1;
    check(pressure() == 1024, "suzerain founded the city's majority");
    f.unchanged_rng();
}

void wall_counts() {
    Fixture f;
    Test::GrantAmountFixture live{f};
    Test::DefinitionContext context{f.game};
    context.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    definition(GameCore::Definitions::GetUnitPromotionClassDefinitions(),
               &def::UnitPromotionClass::SetPromotionClassType, "PROMOTION_CLASS_MELEE", 1);
    auto& p = f.grants.State(0).religion;
    p.WallAttackCountsByClass().assign(2, 0);
    RangedOperations::PromotionClasses classes{{10001, 10002}};
    auto all = Test::CreateAmount<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion>(live, nullptr);
    p.ChangeEnableWallAttackWholeGameSameReligion(-1);
    check(all->Apply(live.recipient, 0) && !p.GetEnableWallAttackWholeGameSameReligion() &&
          all->Apply(live.recipient, 0) && p.GetEnableWallAttackWholeGameSameReligion() &&
          all->Remove(live.recipient, 0) && !p.WallAttackCount(), "same religion wall attack stacks");
    auto selected = Test::CreateAmount<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass>(
        live, "PROMOTION_CLASS_MELEE", "PromotionClass");
    p.ChangeEnableWallAttackWholeGameSameReligionPromotionClass(2, GameCore::UnitPromotionClassTypes(0));
    check(selected->Apply(live.recipient, 0) &&
          p.GetEnableWallAttackWholeGameSameReligionPromotionClass(GameCore::UnitPromotionClassTypes(10002), classes) &&
          selected->Remove(live.recipient, 0) &&
          !p.GetEnableWallAttackWholeGameSameReligionPromotionClass(GameCore::UnitPromotionClassTypes(1), classes) &&
          std::ranges::equal(p.WallAttackCountsByClass(), std::vector<Id>{2, 0}), "class changes use resolved index");
    f.unchanged_rng();
}

void worship() {
    Fixture f;
    auto& p = f.grants.State(0).religion;
    ActiveReligion active{f};
    auto& game = *GameCore::Game::Religion::Edit(active.registry);
    check(p.GetWorshipBuilding(game) == -1, "no founded religion");
    game.religions.Edit() = {{2, 1, center}, {1, 0, {1, 4}}};
    game.AddBuilding(9, 5);
    game.AddUnit(9, 5);
    game.AddBuilding(2, 4);
    check(p.GetWorshipBuilding(game) == -1 && !game.IsUnitEnabledByThisReligion(9, 5),
          "missing religion skipped and empty list unresolved");
    Test::GrantAmountFixture live{f};
    Test::DefinitionContext context{f.game};
    context.context.m_pkDefinitions = std::make_unique<def::Repository>();
    definition(GameCore::Definitions::GetBuildingDefinitions(), &def::Building::SetBuildingType, "BUILDING_WAT", 7);
    definition(GameCore::Definitions::GetUnitDefinitions(), &def::Unit::SetUnitType, "UNIT_WARRIOR_MONK", 5);
    definition(GameCore::Definitions::GetYieldDefinitions(), &def::Yield::SetYieldType, "YIELD_FAITH", 5);
    const auto missing = live.objects.MakeObject(4, 0, 9);
    const auto belief = live.objects.MakeObject(4, 0, 1);
    auto building = Test::CreateAmount<GameEffects::Effects::AddReligiousBuilding>(live, "BUILDING_WAT", "BuildingType");
    check(!building->Apply(missing, 1) && building->Apply(belief, 1) &&
          !building->SupportsRemove() && !building->Remove(belief, 1), "building requires religion");
    game.AddBuilding(1, 2);
    game.AddBuilding(1, 7);
    check(game.GetReligion(1)->enabled_buildings == GameCore::Game::ReligiousBuildingList{GameCore::BuildingTypes{7}, GameCore::BuildingTypes{2}, GameCore::BuildingTypes{7}} &&
          p.GetWorshipBuilding(game) == 7 && game.IsEnabledByThisReligion(1, 2),
          "first enabled building is worship and duplicate rows survive");
    auto unit = Test::CreateAmount<GameEffects::Effects::AddReligiousUnit>(live, "UNIT_WARRIOR_MONK", "UnitType");
    check(!unit->Apply(missing, 1) && unit->Apply(belief, 1) &&
          !unit->SupportsRemove() && !unit->Remove(belief, 1), "unit requires religion");
    game.AddUnit(1, 5);
    check(game.GetReligion(1)->enabled_units == GameCore::Game::ReligiousUnitList{GameCore::UnitTypes{5}, GameCore::UnitTypes{5}} &&
          game.IsUnitEnabledByThisReligion(1, 5) && !game.IsUnitEnabledByThisReligion(2, 5) &&
          !game.IsUnitEnabledByThisReligion(1, 7), "unit and building lists are independent");
    using Multiplier = GameEffects::Effects::AddReligiousBuildingMultiplier;
    auto multiplier = create<Multiplier>(live, {{"Multiplier", "-1.00390625"}, {"YieldType", "YIELD_FAITH"},
                                                {"Founder", "true"}});
    p.AddReligiousBuildingModifier(5, 4, false);
    check(multiplier->Apply(live.recipient, 1) && multiplier->Apply(live.recipient, 1) &&
          !multiplier->SupportsRemove() && !multiplier->Remove(live.recipient, 1), "repeated founder modifier");
    WorshipYields yields{p.id, p.GetWorshipBuilding(game), p.Values().worship_modifiers};
    check(yields.GetReligiousBuildingYieldMultiplier(5, true) == 0 &&
          yields.GetReligiousBuildingYieldMultiplier(5, false) == 4 && p.Values().worship_modifiers.size() == 3,
          "worship bonus reads player rows");

    City city{2, 0};
    GameCore::City::Citizens people;
    GameCore::City::BuildQueue queue;
    GameCore::City::Buildings owned;
    owned.entries.resize(8);
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    GameCore::Map::Improvement::Yields rules{f.map, defs};
    PlotYield::CityState state{{0, 9}, f.map.GetPlotIndex(center), &owned};
    CityYields rates{city, people, queue, rules, state};
    GameCore::City::Religion local;
    local.majority = 1;
    rates.religion = &local;
    rates.worship = [&](Id type) -> std::optional<WorshipYields> {
        const auto* record = game.GetReligion(type);
        if (!record || record->founder != p.id) return {};
        return WorshipYields{p.id, p.GetWorshipBuilding(game), p.Values().worship_modifiers};
    };
    multiplier = create<Multiplier>(live, {{"Multiplier", "10"}, {"YieldType", "YIELD_FAITH"}});
    check(multiplier->Apply(live.recipient, 1) &&
          rates.CalculateYield(5).modifier.Value() == 0, "modifier requires the first building");
    owned.entries[7] = {static_cast<std::int16_t>(state.center), 0, false};
    check(rates.CalculateYield(5).modifier.Value() == 10 * 256, "live founder worship rows");

    BuildingCompletion completion{owned, 3, nullptr, 100};
    BuildingDefinition buildings[8]{};
    buildings[7].completion = &completion;
    BuildingProduction production{buildings};
    queue.effects.buildings = &production;
    rel::FaithInputs faith{f.faith};
    CityPurchase purchase{queue, 9, f.grants.State(0).treasury, p, faith, f};
    purchase.majority_religion = local.GetMajorityReligion();
    purchase.enabled_by_religion = [&](Id type, Id index) {
        return game.IsEnabledByThisReligion(type, index);
    };
    purchase.founder_discount = [&](Id type) {
        return game.GetReligion(type)->founder == p.id ? p.GetReligionBuildingDiscount() : 0;
    };
    auto discount = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustReligionBuildingDiscount>(live, "25", "Discount");
    check(discount->Apply(live.recipient, 0) &&
          purchase.GetBuildingPurchaseCost(PurchaseYield::faith, 7) == 150 && discount->Remove(live.recipient, 0) &&
          purchase.GetBuildingPurchaseCost(PurchaseYield::faith, 7) == 200,
          "building price rereads founder discount");
    f.unchanged_rng();
}

void belief_income() {
    Fixture f;
    using Kind = GameCore::BeliefYieldTypes;
    const auto kind = def::Utility::NameToBeliefYieldType;
    check(kind(0x2e0206b3) == Kind(0) && kind(0x2bf0aa17) == Kind(1) &&
          kind(0x3d8939ca) == Kind(2) && kind(0x4e39e7f2) == Kind(3) &&
          kind(static_cast<int>(0xa3e7f7d6)) == Kind(4) && kind(0x1786cfca) == Kind(5) &&
          kind(0) == Kind(-1), "six belief yield type hashes and unknown");
    auto& p = f.grants.State(0).religion;
    auto& game = f.religions;
    game.religions.Edit() = {{1, 0, center}};
    City population{5, 0};
    rel::CityView view{population, p, center};
    const Id districts[]{0, 2};
    view.district_counts = districts;
    GameCore::City::Religion local{&view};
    local.majority = 1;
    local.entries = {{GameCore::ReligionTypes(1), 3, {}, false}};
    GameCore::City::Religion* cities[]{&local};
    game.ever_alive_cities = cities;
    Test::GrantAmountFixture live{f};
    Test::DefinitionContext context{f.game};
    context.context.m_pkDefinitions = std::make_unique<def::Repository>();
    definition(GameCore::Definitions::GetDistrictDefinitions(), &def::District::SetDistrictType, "DISTRICT_HOLY_SITE", 1);
    definition(GameCore::Definitions::GetYieldDefinitions(), &def::Yield::SetYieldType, "YIELD_FAITH", 5);
    using Personal = GameEffects::Effects::AddPlayerBeliefYield;
    auto empty = create<Personal>(live, {});
    check(empty->Apply(live.recipient, 1) && p.Values().belief_yields.size() == 1, "default belief yield");
    const auto& defaults = p.Values().belief_yields.front();
    check(defaults.kind == rel::BeliefYieldType(-1) && defaults.district == -1 && defaults.yield == -1 &&
          !defaults.divisor && !defaults.amount, "missing belief arguments");
    p.Values().belief_yields.clear();

    Modifiers::ModifierRegistry registry;
    const auto type = GameCore::Utilities::MakeHash("EFFECT_ADD_PLAYER_BELIEF_YIELD");
    registry.rows.push_back({0, type, 1});
    Modifiers::RegisterEffects(registry, live.effects);
    check(registry.effects.size() == 1 && registry.effects.front()->type == type, "belief yield registered");
    live.definition->arguments = {{"Amount", "2.00390625"}, {"BeliefYieldType", "BELIEF_YIELD_PER_DISTRICT"},
                                  {"DistrictType", "DISTRICT_HOLY_SITE"}, {"PerXItems", "1.00390625"},
                                  {"YieldType", "YIELD_FAITH"}};
    auto owner = std::make_shared<GameEffects::Objects::ModifierObject>(81);
    std::weak_ptr<GameEffects::IModifierObject> weak_owner = owner;
    const auto recipient = std::make_shared<GameEffects::Objects::Player>(live.objects, f.game.GetPlayer(0), 0, 0);
    auto personal = registry.effects.front()->create(live.definition, owner);
    check(personal && !personal->apply(owner, 1), "invalid belief yield subject");
    owner.reset();
    live.definition->arguments.clear();
    check(weak_owner.expired() && personal->apply(recipient, 1) && !personal->remove(recipient, 1),
          "personal district yield retains initialized values and releases its owner");
    auto communal = create<GameEffects::Effects::AddReligiousBeliefYield>(
        live, {{"Amount", "-0.00390625"}, {"BeliefYieldType", "BELIEF_YIELD_PER_FOLLOWER"},
               {"PerXItems", "2.00390625"}, {"YieldType", "YIELD_FAITH"}});
    check(communal->Apply(live.recipient, 1) && !communal->SupportsRemove() &&
          !communal->Remove(live.recipient, 1), "negative half per follower");
    const rel::FaithInputs faith{f.faith};
    check(p.Values().belief_yields.size() == 2 && p.GetFaithYield(game, faith) == 640,
          "four faith from districts less one and a half from followers");
    p.DoReligion(game, faith, f);
    check(f.faith.players[0].GetFaithBalance() == 640, "ordered belief grants feed live faith");
    f.unchanged_rng();
}

} // namespace

int main() {
    try {
        unit_modifiers();
        charges();
        beliefs();
        pressure();
        game_component();
        emergency_pressure();
        lifecycle();
        great_person_pressure();
        faith_modifiers();
        trade_and_sites();
        wall_counts();
        worship();
        belief_income();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
