#include "GameCore/City/BuildingProduction.hpp"
#include "GameEffects/Effects/Religion.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "Simulation/Modifiers/AmountEffects.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameEffects/Requirements/Emergency.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameCore/Unit/Operations/ReligiousActions.hpp"
#include "UnitOwnerFixture.hpp"
#include "UnitAmountEffectFixture.hpp"

#include <iostream>
#include <limits>

namespace {
using namespace owner_tests;
using namespace Simulation::ReligionEffects;

void unit_modifiers() {
    GameCore::Unit::Religion unit;
    unit.SetEvictPercent(22);
    auto token = std::make_shared<int>(1);
    std::weak_ptr<int> retained = token;
    {
        GameEffects::ModifierObjectReference owner(token, nullptr);
        auto effect = std::make_unique<GameEffects::Effects::AdjustUnitEvictPercent>(GameEffects::Effects::AdjustUnitEvictPercent{.owner = owner});
        token.reset();
        owner.reset();
        check(effect->Initialize() && retained.use_count() == 1, "effect retains the owner");
    }
    check(retained.expired(), "deleting the effect releases the owner");

    GameEffects::Effects::AdjustUnitEvictPercent evict;
    check(evict.Initialize(-257) && evict.Apply(unit) && unit.GetEvictPercent() == 20 &&
          evict.Remove(unit) && unit.GetEvictPercent() == 22, "eviction signed Q8");
    GameEffects::Effects::AdjustUnitForeignSpread foreign;
    check(foreign.Initialize(33 * 256 + 1) && foreign.Apply(unit) &&
          unit.GetForeignSpreadModifier() == 33 && foreign.Remove(unit) &&
          unit.GetForeignSpreadModifier() == 0, "foreign pressure");
    GameEffects::Effects::AdjustUnitNoForeignSpread domestic;
    check(domestic.Initialize() && domestic.Apply(unit) && !unit.IsNoForeignSpread() &&
          domestic.Remove(unit) && unit.IsNoForeignSpread(), "inverse of configured flag on removal");
    GameEffects::Effects::AdjustUnitLandVictorySpread victory;
    check(victory.Initialize(false) && !victory.enable && victory.Apply(unit) &&
          victory.Apply(unit) && victory.Remove(unit) && unit.IsLandVictorySpread() &&
          victory.Remove(unit) && !unit.IsLandVictorySpread(), "counter independent of argument");

    GameEffects::Effects::AdjustUnitInitiationYield flat;
    unit.SetInitiationAmount(3);
    check(flat.Initialize(-257, 5) && flat.Apply(unit) && unit.GetInitiationYield() == 5 &&
          unit.GetInitiationAmount() == -2 && flat.Remove(unit) && unit.GetInitiationYield() == -1 &&
          unit.GetInitiationAmount() == 0, "flat removal clears both fields");
    GameEffects::Effects::AdjustUnitInitiationYieldPopulation scaled;
    check(scaled.Initialize(513, 2) && scaled.Apply(unit) && scaled.Apply(unit) &&
          unit.GetInitiationYieldPopulation(2) == 4 && scaled.Remove(unit) &&
          unit.GetInitiationYieldPopulation(2) == 0, "population removal erases every match");
    check(scaled.Initialize() && scaled.yield == -1 && scaled.amount == 0 &&
          flat.Initialize() && flat.yield == -1 && flat.amount == 0, "missing yield and amount");
}

void charges() {
    Fixture f;
    auto& actor = *f.grants.InitUnit(0, apostle, center);
    auto& unit = actor.religion;
    PlayerUnits units;
    units.ChangeExtraSpreadCharges(-1);
    GameEffects::Effects::AdjustUnitSpreadCharges spread;
    const auto owner = std::make_shared<Requirements::ModifierObject>(8);
    const auto resolve = [&](const auto& object) { return object == owner ? &units : nullptr; };
    check(spread.Initialize(owner, 3 * 256 + 17) && spread.amount == 3, "retain owner, shift amount");
    spread.AttachModifier(1, resolve);
    check(units.extra_spread_charges == 2, "attached to player units");
    spread.DetachModifier(9, resolve);
    check(units.extra_spread_charges == -1, "detached without checking modifier id");
    check(spread.Initialize({}, 3 * 256), "absent player interface");
    spread.AttachModifier(1, resolve);
    spread.DetachModifier(1, resolve);
    check(units.extra_spread_charges == -1, "no player change");
    check(spread.Apply(unit, f) && unit.GetSpreadCharges() == 6 &&
          spread.Remove(actor, f, f.lifetime) && unit.GetSpreadCharges() == 3 &&
          !actor.health.delayed_death, "unit effect while charges positive");
    f.trace.clear();
    check(spread.Remove(actor, f, f.lifetime) && actor.health.delayed_death &&
          unit.GetSpreadCharges() == 0 && f.trace == "event death sight ", "zero after removal kills");
    f.trace.clear();
    check(spread.Apply(unit, f) && spread.Remove(actor, f, f.lifetime) && f.trace.empty(),
          "zero charges skip both updates");
    auto& second = *f.grants.InitUnit(0, warrior, center);
    Test::UnitAmountFixture live{f.cities, second};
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
    check(building->Apply(live.subject, 1) && spread.Remove(second, f, f.lifetime) &&
          second.religion.GetSpreadCharges() == -2 && !second.health.delayed_death,
          "negative result bypasses exact zero kill");
    f.unchanged_rng();
}

void beliefs() {
    Fixture f;
    auto& p = f.grants.State(0).religion;
    auto& game = f.religions;
    game.religions.Edit() = {{1, 0, center}, {2, 1, {0, 2}}};
    Simulation::Test::GrantAmountFixture live{f};
    auto income = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustFaithPeacefulReligionFounders>(live, "2.99609375");
    const rel::MajorDiplomacy majors[]{{0, false, false}, {1, true, false}};
    check(income->Apply(live.recipient, 0) &&
          p.GetFaithFromPeacefulReligionFounders(game, majors) == 4 &&
          income->Remove(live.recipient, 0) && p.faith_per_peaceful_founder == 0, "faith per peaceful founder");
    GameEffects::Effects::AdjustGainsAllFollowerBeliefs all;
    p.SetGainsAllFollowerBeliefs(false);
    check(all.Initialize(true) && all.Apply(p) && p.GainsAllFollowerBeliefs() &&
          all.Remove(p) && !p.GainsAllFollowerBeliefs(), "all follower beliefs");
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

    GameEffects::Effects::AdjustReligionAwardsEnvoy envoy;
    GameEffects::Effects::AdjustReligionEnableAutoSpread automatic;
    auto* row = game.EditReligion(2);
    row->SetAwardsEnvoy(false);
    row->SetAutoSpreadsToNewCities(false);
    check(envoy.Initialize(true) && !envoy.Apply(game, -1) && envoy.Apply(game, 2) &&
          !envoy.Remove(game, 2) && row->IsAwardsEnvoy(), "envoy survives failed remove");
    check(automatic.Initialize(true) && !automatic.Apply(game, 8) && automatic.Apply(game, 2) &&
          !automatic.Remove(game, 2) && row->IsAutoSpreadsToNewCities(), "auto spread survives remove");
    check(!game.GetReligion(1)->IsAwardsEnvoy() && !game.GetReligion(1)->IsAutoSpreadsToNewCities(),
          "other religion unchanged");
    f.unchanged_rng();
}

void pressure() {
    Fixture f;
    auto& game = f.religions;
    game.religions.Edit() = {{1, 0, {2, 1}}, {2, 1, {0, 2}}};
    GameCore::Player::Religion player{0}, rival{1};
    Simulation::Test::CityProductionFixture live;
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
    GameEffects::Effects::AdjustReligiousSpreadDistance distance;
    check(distance.Initialize(511) && !distance.SupportsRemove() && distance.Apply(player) &&
          player.GetSpreadDistance() == 2 && pressure() == 256, "inclusive distance");
    GameEffects::Effects::AdjustReligiousSpreadStrength strength;
    player.SetSpreadModifier(7, 8, 9);
    check(strength.Initialize(25 * 256, 3, 25 * 256 + 1) && strength.Apply(player) &&
          player.spread_tech == 3 && pressure() == 320, "replace prior spread strength");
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
    check(strength.Remove(player) && player.spread_tech == -1 && player.tech_modifier == 0 &&
          pressure() == 256 && distance.Remove(player) && pressure() == 0,
          "reset strength and directly reverse distance");
    player.spread_distance = std::numeric_limits<Id>::max();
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
    GameCore::Emergency::Manager manager{session, diplomacy};
    Emergency::Events events;
    using Key = Congress::EmergencyStore::Key;
    Requirements::EmergencyQueries queries{manager, events,
        [](const Requirements::Object& o) -> std::optional<Key> {
            if (!o) return {};
            return Key{0, 7, o->GetInstanceId()};
        }, {}};
    auto& game = f.religions;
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
    GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers burst;
    check(burst.Initialize({}) && !burst.amount && !burst.range && burst.Apply(subject, game, queries),
          "missing emergency interface is a successful no-op");
    auto context = std::make_shared<Requirements::ModifierObject>(17);
    check(burst.Initialize(context, 40 * 256 + 1, 511) && burst.owner == context &&
          burst.amount == 40 && burst.range == 1 && burst.Apply(subject, game, queries),
          "retain context and ignore missing instance");
    auto& e = session.emergencies.entries.emplace_back();
    e.target = 0;
    e.type = 7;
    e.start = 17;
    e.members = {1, 3, 1, 2};
    f.current = &e;
    game.religions.Edit() = {{2, 1, center}, {0, 2, {11, 4}}};
    check(!burst.Apply(subject, game, queries) && f.changes.empty() && subject.entries.size() == 1,
          "missing target religion rejects the entire burst");
    game.religions.Edit().push_back({1, 0, {4, 4}});
    manager.definitions[7].rewards.push_back({false, "BURST"});
    manager.effects.attach = [&](const auto& event, const auto& name, bool active) {
        check(&event == &e && name == "BURST" && active && burst.Apply(subject, game, queries),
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
    check(!burst.SupportsRemove() && !burst.Remove(subject) && burst.Initialize(context, 256, -1) &&
          burst.Apply(subject, game, queries) && subject.entries[0].m_xPressure.raw == 40 * 256,
          "no removal and negative range excludes the subject itself");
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
    RangedOperations::PlayerWalls walls;
    p.strength_by_religion = {8};
    p.Initialize(owner, rules, first, walls, 3);
    check(&p.GetPlayer() == &owner && &p.EditPlayer() == &owner && p.id == 1 &&
          p.archive_id == 0x1f0001 && !first.Empty() && !balance.HasCreatedPantheon() &&
          !balance.GetFaithBalance() && f.faith.players[0].GetFaithBalance() == 99 &&
          p.strength_by_religion == std::vector<Id>(3) && p.GetSpreadDistance() == 7 &&
          walls.same_religion_by_class == std::vector<Id>(3), "initialize live player religion");
    const bool can_found[]{true, false};
    check(!p.HasReligiousFoundingUnit(can_found), "empty roster");
    f.grants.InitUnit(1, warrior, {2, 4});
    check(!p.HasReligiousFoundingUnit(can_found), "ordinary units do not qualify");
    auto* founder = f.grants.InitUnit(1, apostle, {3, 4});
    check(founder && p.HasReligiousFoundingUnit(can_found) && !p.HasReligiousFoundingUnit({}),
          "founding capability and live type count");
    p.SetGreatPersonFounder(9);
    check(p.GetGreatPersonFounder() == 9, "stored founder individual");
    p.beliefs_earned = p.faith_rate_change = p.faith_per_peaceful_founder = 5;
    p.holy_city = center;
    p.AddBeliefYield(rel::BeliefYieldType::cities, 5, 2, 1);
    p.AddReligiousBuildingModifier(1, 2, true);
    p.building_discount = p.combat_loss = p.faith_harvest = p.faith_chop = p.faith_barbarian_plunder = 6;
    p.all_follower_beliefs = p.majority_founder_belief = true;
    p.adopts_ally_religions = 1;
    p.ally_capital_as_holy_city = p.holy_sites_as_holy_cities = p.launched_inquisition = 1;
    p.SetSpreadModifier(10, 20, 30);
    p.natural_wonder_relic = p.dispersal_faith = p.great_person_pressure = 5;
    p.start_inquisition_charges = p.trade_destination = p.trade_origin = 4;
    p.strength_by_religion[1] = 7;
    walls.attack_by_class = {8};
    walls.same_religion = walls.same_religion_by_class[2] = 9;
    f.religions.rules.adjacent_distance = 13;
    balance = {5, 512};
    p.Reset(walls, 2);
    check(!balance.GetFaithBalance() && !balance.HasCreatedPantheon() && p.faith_rate_change == 0 &&
          p.beliefs_earned == 0 && p.GetGreatPersonFounder() == -1 && !p.holy_city.IsValid() &&
          p.belief_yields.empty() && p.worship_modifiers.empty() && !p.building_discount &&
          p.GetSpreadDistance() == 13 && !p.combat_loss && !p.faith_harvest && !p.faith_chop &&
          !p.faith_barbarian_plunder && !p.faith_per_peaceful_founder, "reset collections and faith");
    check(!p.adopts_ally_religions && !p.ally_capital_as_holy_city && !p.holy_sites_as_holy_cities &&
          !p.launched_inquisition && !p.all_follower_beliefs && !p.majority_founder_belief &&
          !p.spread_modifier && p.spread_tech == -1 && !p.tech_modifier && !p.natural_wonder_relic &&
          !p.dispersal_faith && !p.great_person_pressure && p.start_inquisition_charges == -1 &&
          !p.trade_destination && !p.trade_origin && p.strength_by_religion[1] == 7 &&
          !walls.same_religion && walls.same_religion_by_class == std::vector<Id>(2) &&
          walls.attack_by_class == std::vector<Id>{8}, "only initialize clears religion strength");
    p.Initialize(owner, rules, second, walls, 0);
    check(first.Empty() && !second.Empty() && !p.strength_by_religion[1] &&
          walls.same_religion_by_class.empty(), "replace subscription and resize");
    p.dispersal_faith = 7;
    p.Uninitialize();
    check(p.archive_id == UINT32_MAX && !p.parent && !p.actions && second.Empty() &&
          p.dispersal_faith == 7, "disconnect without resetting counters");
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
    RangedOperations::PlayerWalls walls;
    rel::GreatPersonActivated activated;
    p.Initialize(owner, rules, activated, walls, 0);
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
    GameEffects::Effects::AdjustPlayerFaithFromDispersal camp;
    check(camp.Initialize(50 * 256 + 255) && !camp.Apply(p) && p.GetFaithFromDispersal() == 52 &&
          camp.Remove(p) && p.GetFaithFromDispersal() == 2, "dispersal applies despite false result");
    GameEffects::Effects::GrantPlayerFaithFromHarvest harvest;
    p.ChangeFaithHarvestModifier(-1);
    check(harvest.Initialize(33 * 256) && !harvest.Apply(p) && !harvest.SupportsRemove() &&
          !harvest.Remove(p) && p.GetFaithHarvestModifier() == 32, "harvest change persists");
    GameEffects::Effects::GrantPlayerFaithFromRemoveFeature chop;
    p.ChangeFaithChopModifier(8);
    check(chop.Initialize(-257) && !chop.Apply(p) && !chop.SupportsRemove() && !chop.Remove(p) &&
          p.faith_chop == 6 && p.GetFaithHarvestModifier() == 32, "independent chop modifier");
    GameEffects::Effects::NaturalWonderRelic relic;
    p.SetNaturalWonderRelic(std::numeric_limits<Id>::max());
    check(relic.Initialize(257) && !relic.Apply(p) &&
          p.GetNaturalWonderRelic() == std::numeric_limits<Id>::min() && !relic.SupportsRemove() &&
          !relic.Remove(p) && p.GetNaturalWonderRelic() == std::numeric_limits<Id>::max(),
          "relic setter adds and direct removal reverses despite false results");
    Simulation::Test::GrantAmountFixture live{f};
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
    PlayerWalls walls;
    walls.same_religion_by_class.resize(2);
    RangedOperations::PromotionClasses classes{{10001, 10002}};
    GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion all;
    ChangeEnableWallAttackWholeGameSameReligion(walls, -1);
    check(all.Initialize() && all.Apply(walls) && !walls.GetEnableWallAttackWholeGameSameReligion() &&
          all.Apply(walls) && walls.GetEnableWallAttackWholeGameSameReligion() && all.Remove(walls) &&
          !walls.same_religion, "same religion wall attack stacks");
    GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass selected;
    ChangeEnableWallAttackWholeGameSameReligionPromotionClass(walls, 2, 0);
    check(selected.Initialize() && selected.index == -1 && selected.Initialize(1) && selected.Apply(walls) &&
          walls.GetEnableWallAttackWholeGameSameReligionPromotionClass(10002, classes) &&
          selected.Remove(walls) && !walls.GetEnableWallAttackWholeGameSameReligionPromotionClass(1, classes) &&
          walls.same_religion_by_class == std::vector<Id>{2, 0}, "class changes use resolved index");
}

void worship() {
    Fixture f;
    auto& p = f.grants.State(0).religion;
    auto& game = f.religions;
    check(p.GetWorshipBuilding(game) == -1, "no founded religion");
    game.religions.Edit() = {{2, 1, center}, {1, 0, {1, 4}}};
    game.AddBuilding(9, 5);
    game.AddUnit(9, 5);
    game.AddBuilding(2, 4);
    check(p.GetWorshipBuilding(game) == -1 && !game.IsUnitEnabledByThisReligion(9, 5),
          "missing religion skipped and empty list unresolved");
    GameEffects::Effects::AddReligiousBuilding building;
    check(building.Initialize(7) && !building.Apply(game, 9) && building.Apply(game, 1) &&
          !building.SupportsRemove() && !building.Remove(game, 1), "building requires religion");
    game.AddBuilding(1, 2);
    game.AddBuilding(1, 7);
    check(game.GetReligion(1)->enabled_buildings == std::vector<Id>{7, 2, 7} &&
          p.GetWorshipBuilding(game) == 7 && game.IsEnabledByThisReligion(1, 2),
          "first enabled building is worship and duplicate rows survive");
    GameEffects::Effects::AddReligiousUnit unit;
    check(unit.Initialize(5) && !unit.Apply(game, 9) && unit.Apply(game, 1) &&
          !unit.SupportsRemove() && !unit.Remove(game, 1), "unit requires religion");
    game.AddUnit(1, 5);
    check(game.GetReligion(1)->enabled_units == std::vector<Id>{5, 5} &&
          game.IsUnitEnabledByThisReligion(1, 5) && !game.IsUnitEnabledByThisReligion(2, 5) &&
          !game.IsUnitEnabledByThisReligion(1, 7), "unit and building lists are independent");
    GameEffects::Effects::AddReligiousBuildingMultiplier multiplier;
    p.AddReligiousBuildingModifier(5, 4, false);
    check(multiplier.Initialize(-257, 5, true) && multiplier.Apply(p) && multiplier.Apply(p) &&
          !multiplier.SupportsRemove() && !multiplier.Remove(p), "repeated founder modifier");
    WorshipYields yields{p.id, p.GetWorshipBuilding(game), p.worship_modifiers};
    check(yields.GetReligiousBuildingYieldMultiplier(5, true) == 0 &&
          yields.GetReligiousBuildingYieldMultiplier(5, false) == 4 && p.worship_modifiers.size() == 3,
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
        return WorshipYields{p.id, p.GetWorshipBuilding(game), p.worship_modifiers};
    };
    check(multiplier.Initialize(10 * 256, 5) && multiplier.Apply(p) &&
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
    Simulation::Test::GrantAmountFixture live{f};
    auto discount = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustReligionBuildingDiscount>(live, "25", "Discount");
    check(discount->Apply(live.recipient, 0) &&
          purchase.GetBuildingPurchaseCost(PurchaseYield::faith, 7) == 150 && discount->Remove(live.recipient, 0) &&
          purchase.GetBuildingPurchaseCost(PurchaseYield::faith, 7) == 200,
          "building price rereads founder discount");
    f.unchanged_rng();
}

void belief_income() {
    Fixture f;
    using Kind = rel::BeliefYieldType;
    check(NameToBeliefYieldType(0x2e0206b3) == Kind::cities &&
          NameToBeliefYieldType(0x2bf0aa17) == Kind::followers &&
          NameToBeliefYieldType(0x3d8939ca) == Kind::foreign_cities &&
          NameToBeliefYieldType(0x4e39e7f2) == Kind::foreign_followers &&
          NameToBeliefYieldType(0xa3e7f7d6) == Kind::districts &&
          NameToBeliefYieldType(0x1786cfca) == Kind::cities_with_wonders &&
          NameToBeliefYieldType(0) == Kind(-1), "six belief yield type hashes and unknown");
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
    GameEffects::Effects::AddPlayerBeliefYield personal;
    GameEffects::Effects::AddReligiousBeliefYield communal;
    check(personal.Initialize() && personal.row.kind == Kind(-1) && personal.row.district == -1 &&
          personal.row.yield == -1 && !personal.row.divisor && !personal.row.amount &&
          personal.Initialize(513, "BELIEF_YIELD_PER_DISTRICT", 1, 257, 5) && personal.Apply(p) &&
          !personal.SupportsRemove() && !personal.Remove(p), "personal district yield");
    check(communal.Initialize(-1, "BELIEF_YIELD_PER_FOLLOWER", -1, 513, 5) && communal.Apply(p) &&
          !communal.SupportsRemove() && !communal.Remove(p), "negative half per follower");
    const rel::FaithInputs faith{f.faith};
    check(p.belief_yields.size() == 2 && p.GetFaithYield(game, faith) == 640,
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

// XP2 test 0x246a000 AddPlayerBeliefYield::AddPlayerBeliefYield

// XP2 test 0x246aab0 AddReligiousBeliefYield::AddReligiousBeliefYield

// XP2 test 0x246b010 AddReligiousBuilding::AddReligiousBuilding

// XP2 test 0x246b590 AddReligiousBuildingMultiplier::AddReligiousBuildingMultiplier

// XP2 test 0x246baf0 AddReligiousUnit::AddReligiousUnit


// XP2 test 0x248c540 AdjustGainsAllFollowerBeliefs::AdjustGainsAllFollowerBeliefs

// XP2 test 0x2494c40 AdjustPlayerFaithFromDispersal::AdjustPlayerFaithFromDispersal


// XP2 test 0x24a8980 AdjustReligionAwardsEnvoy::AdjustReligionAwardsEnvoy

// XP2 test 0x2591cb0 AdjustReligionAwardsEnvoyReligiousPressure::AdjustReligionAwardsEnvoyReligiousPressure

// XP2 test 0x24a9440 AdjustReligionEnableAutoSpread::AdjustReligionEnableAutoSpread

// XP2 test 0x24a9f00 AdjustReligiousSpreadDistance::AdjustReligiousSpreadDistance

// XP2 test 0x24aa460 AdjustReligiousSpreadStrength::AdjustReligiousSpreadStrength

// XP2 test 0x24b5cb0 AdjustUnitEnableWallAttackWholeGameSameReligion::AdjustUnitEnableWallAttackWholeGameSameReligion

// XP2 test 0x24b6210 AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass

// XP2 test 0x24b7790 AdjustUnitEvictPercent::AdjustUnitEvictPercent

// XP2 test 0x24b9d30 AdjustUnitForeignSpread::AdjustUnitForeignSpread

// XP2 test 0x24bfe00 AdjustUnitInitiationYield::AdjustUnitInitiationYield

// XP2 test 0x2613e00 AdjustUnitInitiationYieldPopulation::AdjustUnitInitiationYieldPopulation

// XP2 test 0x24c0360 AdjustUnitLandVictorySpread::AdjustUnitLandVictorySpread

// XP2 test 0x24c33c0 AdjustUnitNoForeignSpread::AdjustUnitNoForeignSpread

// XP2 test 0x24c95b0 AdjustUnitSpreadCharges::AdjustUnitSpreadCharges

// XP2 test 0x24e9710 GrantPlayerFaithFromHarvest::GrantPlayerFaithFromHarvest

// XP2 test 0x24e9c70 GrantPlayerFaithFromRemoveFeature::GrantPlayerFaithFromRemoveFeature

// XP2 test 0x25a1a10 GrantReligiousPressureVersusEmergencyMembers::GrantReligiousPressureVersusEmergencyMembers

// XP2 test 0x24f5110 NaturalWonderRelic::NaturalWonderRelic
