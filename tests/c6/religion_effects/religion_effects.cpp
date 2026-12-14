#include "c6/religion_effects/religion_effects.hpp"
#include "c6/city_transfer/city_transfer.hpp"
#include "c6/requirements/emergency.hpp"
#include "c6/purchase.hpp"
#include "c6/ranged_operations/ranged_operations.hpp"
#include "c6/religious_actions/religious_actions.hpp"
#include "unit_owner_fixture.hpp"

#include <iostream>
#include <limits>

namespace {
using namespace owner_tests;
using namespace c6::religion_effects;

void unit_modifiers() {
    UnitReligion unit;
    unit.SetEvictPercent(22);
    AdjustUnitEvictPercent evict;
    check(evict.Initialize(-257) && evict.Apply(unit) && unit.GetEvictPercent() == 20 &&
          evict.Remove(unit) && unit.GetEvictPercent() == 22, "eviction signed Q8");
    AdjustUnitForeignSpread foreign;
    check(foreign.Initialize(33 * 256 + 1) && foreign.Apply(unit) &&
          unit.GetForeignSpreadModifier() == 33 && foreign.Remove(unit) &&
          unit.GetForeignSpreadModifier() == 0, "foreign pressure");
    AdjustUnitNoForeignSpread domestic;
    check(domestic.Initialize() && domestic.Apply(unit) && !unit.IsNoForeignSpread() &&
          domestic.Remove(unit) && unit.IsNoForeignSpread(), "inverse of configured flag on removal");
    AdjustUnitLandVictorySpread victory;
    check(victory.Initialize(false) && !victory.enable && victory.Apply(unit) &&
          victory.Apply(unit) && victory.Remove(unit) && unit.IsLandVictorySpread() &&
          victory.Remove(unit) && !unit.IsLandVictorySpread(), "counter independent of argument");

    AdjustUnitInitiationYield flat;
    unit.SetInitiationAmount(3);
    check(flat.Initialize(-257, 5) && flat.Apply(unit) && unit.GetInitiationYield() == 5 &&
          unit.GetInitiationAmount() == -2 && flat.Remove(unit) && unit.GetInitiationYield() == -1 &&
          unit.GetInitiationAmount() == 0, "flat removal clears both fields");
    AdjustUnitInitiationYieldPopulation scaled;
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
    AdjustUnitSpreadCharges spread;
    const auto owner = std::make_shared<requirements::ModifierObject>(8);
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
    AdjustBuildingSpreadCharges building;
    check(building.Initialize(257) && building.Apply(second.religion, f) &&
          second.religion.GetSpreadCharges() == 1 && building.Remove(second.religion, f) &&
          second.religion.GetSpreadCharges() == 0 && !second.health.delayed_death,
          "building changes uncharged unit and leaves it alive");
    check(building.Apply(second.religion, f) && spread.Remove(second, f, f.lifetime) &&
          second.religion.GetSpreadCharges() == -2 && !second.health.delayed_death,
          "negative result bypasses exact zero kill");
    f.unchanged_rng();
}

void beliefs() {
    Fixture f;
    auto& p = f.grants.State(0).religion;
    auto& game = f.religions;
    game.religions.Edit() = {{1, 0, center}, {2, 1, {0, 2}}};
    AdjustFaithPeacefulReligionFounders income;
    const rel::MajorDiplomacy majors[]{{0, false, false}, {1, true, false}};
    check(income.Initialize(767) && income.Apply(p) &&
          p.GetFaithFromPeacefulReligionFounders(game, majors) == 4 &&
          income.Remove(p) && p.faith_per_peaceful_founder == 0, "faith per peaceful founder");
    AdjustGainsAllFollowerBeliefs all;
    p.SetGainsAllFollowerBeliefs(false);
    check(all.Initialize(true) && all.Apply(p) && p.GainsAllFollowerBeliefs() &&
          all.Remove(p) && !p.GainsAllFollowerBeliefs(), "all follower beliefs");
    AdjustGainsFounderBeliefMajorityReligion majority;
    p.SetFounderBeliefOfMajorityReligion(false);
    check(majority.Initialize(true) && majority.Apply(p) && p.GainsFounderBeliefOfMajorityReligion() &&
          majority.Remove(p) && !p.GainsFounderBeliefOfMajorityReligion(), "majority founder benefit");
    AdoptAllyFoundedReligions adopt;
    p.SetAdoptsAllyFoundedReligions(false);
    p.suzerain = 1;
    City city{1, 0};
    rel::CityView view{city, p, center};
    CityReligion local{&view};
    check(adopt.Initialize(true) && adopt.Apply(p) && p.AdoptsAllyFoundedReligions() &&
          local.ComputeReligiousMajority(game) == 2 && adopt.Remove(p) &&
          !p.AdoptsAllyFoundedReligions() && local.ComputeReligiousMajority(game) == -1,
          "suzerain adoption and removal");

    AdjustReligionAwardsEnvoy envoy;
    AdjustReligionEnableAutoSpread automatic;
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
    PlayerReligion player{0}, rival{1};
    City city{2, 0};
    rel::CityView first{city, player, center}, second{city, rival, {2, 4}};
    CityReligion source{&first}, target{&second};
    source.majority = 1;
    target.majority = 2;
    const auto pressure = [&] { return player.GetAdjacentCityReligiousPressure(1, source, target, game); };
    player.ChangeSpreadDistance(-9);
    check(player.GetSpreadDistance() == 1 && pressure() == 0, "out of range");
    AdjustReligiousSpreadDistance distance;
    check(distance.Initialize(511) && !distance.SupportsRemove() && distance.Apply(player) &&
          player.GetSpreadDistance() == 2 && pressure() == 256, "inclusive distance");
    AdjustReligiousSpreadStrength strength;
    player.SetSpreadModifier(7, 8, 9);
    check(strength.Initialize(25 * 256, 3, 25 * 256 + 1) && strength.Apply(player) &&
          player.spread_tech == 3 && pressure() == 320, "replace prior spread strength");
    player.has_spread_tech = true;
    check(pressure() == 384, "enhancing technology");
    AdjustCityReligionPressure city_bonus;
    check(city_bonus.Initialize(-1) && city_bonus.Apply(source) && pressure() == 381 &&
          city_bonus.Remove(source) && pressure() == 384, "city pressure stacks before division");
    AdjustCityReligionIgnorePressure ignore;
    check(ignore.Initialize(true) && ignore.Apply(target) && pressure() == 0 &&
          ignore.Remove(target) && pressure() == 384, "foreign pressure blocked");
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
    components::Context context;
    components::Game host{context, {}};
    host.live.push_back({init::MakeHash("GameReligion"), "GameReligion", {},
                         std::make_unique<rel::GameReligionComponent>(f.religions, f.faith)});
    f.game.components = &host;
    f.faith.pantheon_player = 1;
    f.religions.rules.speed_percent = 50;
    f.game.InitializeBaseComponents();
    check(f.faith.pantheon_player == -1 && f.religions.GetMinimumFaithNextPantheon() == 12,
          "game component initializes shared pantheon state");
    f.faith.players[1].faith_q8 = 12 * 256;
    const Id players[]{0, 1};
    f.faith.DoTurn(players);
    check(f.grants.State(1).religion.CanCreatePantheon(true, f.religions, f.faith),
          "selected player meets the adjusted threshold");
    host.UninitializeComponents();
    check(f.faith.pantheon_player == -1 && f.religions.GetMinimumFaithNextPantheon() == INT32_MAX,
          "game shutdown propagates to the same selector");
    f.unchanged_rng();
}

void emergency_pressure() {
    struct Observer : Fixture {
        std::vector<std::tuple<Id, Id, Id>> changes;
        congress::Emergency* current = nullptr;
        void PlayerSignal(Id actor, Id owner, Id religion) override {
            changes.emplace_back(actor, owner, religion);
            current->members.clear();
        }
    } f;
    congress::Manager session;
    diplomacy::Manager diplomacy;
    emergency::Manager manager{session, diplomacy};
    emergency::Events events;
    using Key = congress::EmergencyStore::Key;
    requirements::EmergencyQueries queries{manager, events,
        [](const requirements::Object& o) -> std::optional<Key> {
            if (!o) return {};
            return Key{0, 7, o->instance_id};
        }, {}};
    auto& game = f.religions;
    auto& owner = f.grants.State(1).religion;
    PlayerReligion other{2};
    City city{3, 0}, near{3, 0}, far{1, 0};
    rel::CityView first{city, owner, center}, second{near, other, {11, 4}}, third{far, owner, {2, 4}};
    CityReligion subject{&first, {{2, 3, 80 * 256}}, 2};
    CityReligion neighbor{&second, {{0, 3, 40 * 256}, {-1, 0, 10 * 256}}, 0};
    CityReligion distant{&third};
    CityReligion* cities[]{&subject, &distant, &neighbor};
    game.ever_alive_cities = cities;
    game.alive_cities = {cities, 2};
    GrantReligiousPressureVersusEmergencyMembers burst;
    check(burst.Initialize({}) && !burst.amount && !burst.range && burst.Apply(subject, game, queries),
          "missing emergency interface is a successful no-op");
    auto context = std::make_shared<requirements::ModifierObject>(17);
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
          subject.entries.front().pressure == 40 * 256 && subject.GetNumFollowers(1) == 3,
          "member snapshot includes duplicates despite callback clearing the live roster");
    check(f.changes.size() >= 3 && f.changes[0] == std::tuple{-1, 1, 2} &&
          f.changes[1] == std::tuple{0, 1, 1} && f.changes[2] == std::tuple{0, 1, 1},
          "add with no responsible player, then subtract per member on behalf of the target");
    check(neighbor.entries.size() == 2 && neighbor.entries[0].type == -1 &&
          neighbor.entries[0].pressure == 10 * 256 && neighbor.entries[1].type == 1 &&
          neighbor.entries[1].pressure == 40 * 256 && distant.entries.empty(),
          "wrapped range includes ever-alive cities, removes type zero and skips unfounded members");
    check(!burst.SupportsRemove() && !burst.Remove(subject) && burst.Initialize(context, 256, -1) &&
          burst.Apply(subject, game, queries) && subject.entries[0].pressure == 40 * 256,
          "no removal and negative range excludes the subject itself");
    f.unchanged_rng();
}

void lifecycle() {
    Fixture f;
    city_transfer::World transfers{f.cities};
    city_transfer::Player cities{transfers, 1};
    city_transfer::Roster roster{cities};
    auto& owner = f.game.players[1];
    owner.id = 1;
    auto& p = *owner.EditReligion();
    const Hash types[]{11, 22, 33};
    f.religions.religion_hashes = types;
    f.religions.rules.adjacent_distance = 7;
    f.faith.players[0].faith_q8 = 99;
    auto& balance = f.faith.players[1];
    balance = {4, 321};
    unit_commands::Manager commands;
    religious_actions::Rules rules{f.lifetime, f, commands};
    rel::GreatPersonActivated first, second;
    ranged_operations::PlayerWalls walls;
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
    unit_commands::Manager commands;
    religious_actions::Rules rules{f.lifetime, f, commands};
    rules.victory_range = 1;
    ranged_operations::PlayerWalls walls;
    rel::GreatPersonActivated activated;
    p.Initialize(owner, rules, activated, walls, 0);
    City population{2, 0};
    PlayerReligion rival{1};
    rel::CityView a{population, p, {11, 4}}, b{population, rival, {2, 4}};
    CityReligion local{&a}, distant{&b};
    CityReligion* cities[]{&local, &distant};
    f.religions.ever_alive_cities = cities;
    p.ChangeReligiousPressurePerGreatPersonActivated(-1);
    GrantPlayerReligiousPressureGreatPersonActivated effect;
    check(effect.Initialize(11 * 256 + 255) && effect.Apply(p) &&
          p.GetReligiousPressurePerGreatPersonActivated() == 10, "whole pressure per activation");
    p.OnGreatPersonActivated(unit, 5);
    check(local.entries.empty(), "no founded or majority religion");
    local.majority = 2;
    local.entries = {{2, 2, 90 * 256}};
    p.OnGreatPersonActivated(nullptr, 5);
    p.OnGreatPersonActivated(unit, -1);
    unit->owner = 1;
    p.OnGreatPersonActivated(unit, 5);
    unit->owner = 0;
    unit->operations.location = init::invalid;
    p.OnGreatPersonActivated(unit, 5);
    check(local.entries[0].pressure == 90 * 256, "missing, foreign or unplaced unit");
    unit->operations.location = center;
    p.OnGreatPersonActivated(unit, 5);
    check(local.entries[0].pressure == 100 * 256 && distant.entries.empty(),
          "majority fallback applies at inclusive wrapped victory radius");
    f.religions.religions.Edit() = {{1, 0, center}, {2, 1, {4, 4}}};
    activated.Emit(unit, 8);
    check(local.entries.size() == 2 && local.entries[1].type == 1 &&
          local.entries[1].pressure == 10 * 256 && local.entries[0].pressure == 100 * 256,
          "founder takes priority and applies no pressure loss");
    check(effect.Remove(p) && p.GetReligiousPressurePerGreatPersonActivated() == -1,
          "reverse great person bonus");
    activated.Emit(unit, 8);
    p.ChangeReligiousPressurePerGreatPersonActivated(1);
    p.OnGreatPersonActivated(unit, 8);
    check(local.entries[1].pressure == 10 * 256, "nonpositive modifier skipped");
    p.Uninitialize();
    activated.Emit(unit, 8);
    f.unchanged_rng();
}

void faith_modifiers() {
    Fixture f;
    auto& p = f.grants.State(0).religion;
    p.ChangeFaithFromDispersal(2);
    AdjustPlayerFaithFromDispersal camp;
    check(camp.Initialize(50 * 256 + 255) && !camp.Apply(p) && p.GetFaithFromDispersal() == 52 &&
          camp.Remove(p) && p.GetFaithFromDispersal() == 2, "dispersal applies despite false result");
    GrantPlayerFaithFromHarvest harvest;
    p.ChangeFaithHarvestModifier(-1);
    check(harvest.Initialize(33 * 256) && !harvest.Apply(p) && !harvest.SupportsRemove() &&
          !harvest.Remove(p) && p.GetFaithHarvestModifier() == 32, "harvest change persists");
    GrantPlayerFaithFromRemoveFeature chop;
    p.ChangeFaithChopModifier(8);
    check(chop.Initialize(-257) && !chop.Apply(p) && !chop.SupportsRemove() && !chop.Remove(p) &&
          p.faith_chop == 6 && p.GetFaithHarvestModifier() == 32, "independent chop modifier");
    NaturalWonderRelic relic;
    p.SetNaturalWonderRelic(std::numeric_limits<Id>::max());
    check(relic.Initialize(257) && !relic.Apply(p) &&
          p.GetNaturalWonderRelic() == std::numeric_limits<Id>::min() && !relic.SupportsRemove() &&
          !relic.Remove(p) && p.GetNaturalWonderRelic() == std::numeric_limits<Id>::max(),
          "relic setter adds and direct removal reverses despite false results");
    AdjustReligionBuildingDiscount discount;
    p.ChangeReligionBuildingDiscount(4);
    check(discount.Initialize(15 * 256 + 1) && discount.Apply(p) && p.GetReligionBuildingDiscount() == 19 &&
          discount.Remove(p) && p.GetReligionBuildingDiscount() == 4, "religious building discount");
    f.unchanged_rng();
}

void trade_and_sites() {
    Fixture f;
    auto& p = f.grants.State(0).religion;
    p.ChangeSpreadTradeRoutePressureOriginModifier(3);
    p.ChangeSpreadTradeRoutePressureDestinationModifier(-2);
    AdjustPlayerTradeRouteReligiousPressure routes;
    const auto pair = [&](Id origin, Id destination) {
        return p.GetSpreadTradeRoutePressureOriginModifier() == origin &&
               p.GetSpreadTradeRoutePressureDestinationModifier() == destination;
    };
    check(routes.Initialize() && routes.Apply(p) && pair(3, -2) &&
          routes.Initialize(-257, true, false) && routes.Apply(p) && pair(1, -2) &&
          routes.Remove(p) && pair(3, -2) && routes.Initialize(511, false, true) &&
          routes.Apply(p) && pair(3, -1) && routes.Initialize(256, true, true) &&
          routes.Apply(p) && pair(4, 0) && routes.Remove(p) && pair(3, -1), "directional pressure");
    f.religions.religions.Edit() = {{1, 1, {1, 2}}};
    City population{2, 0};
    rel::Site site{true, true};
    rel::CityView view{population, p, center, {&site, 1}};
    CityReligion local{&view};
    local.majority = 1;
    const auto pressure = [&] { return local.GetPressureFromCity(f.religions); };
    p.SetTreatHolySitesAsHolyCities(false);
    TreatHolySiteAsHolyCity holy;
    check(!p.TreatHolySitesAsHolyCities() && pressure() == 512 && holy.Initialize(true) &&
          holy.Apply(p) && p.TreatHolySitesAsHolyCities() && pressure() == 1024 &&
          holy.Remove(p) && pressure() == 512, "holy site uses holy city multiplier");
    site.present = false;
    TreatCapitalAsHolyCity capital;
    p.SetTreatAllyCapitalAsHolyCity(true);
    check(capital.Initialize(false) && capital.Apply(p) && !p.TreatAllyCapitalAsHolyCity() &&
          capital.Remove(p) && p.TreatAllyCapitalAsHolyCity() && pressure() == 256,
          "inverse removal with no suzerain");
    p.suzerain = 1;
    check(pressure() == 1024, "suzerain founded the city's majority");
    f.unchanged_rng();
}

void wall_counts() {
    PlayerWalls walls;
    walls.same_religion_by_class.resize(2);
    ranged_operations::PromotionClasses classes{{10001, 10002}};
    AdjustUnitEnableWallAttackWholeGameSameReligion all;
    ChangeEnableWallAttackWholeGameSameReligion(walls, -1);
    check(all.Initialize() && all.Apply(walls) && !walls.GetEnableWallAttackWholeGameSameReligion() &&
          all.Apply(walls) && walls.GetEnableWallAttackWholeGameSameReligion() && all.Remove(walls) &&
          !walls.same_religion, "same religion wall attack stacks");
    AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass selected;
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
    AddReligiousBuilding building;
    check(building.Initialize(7) && !building.Apply(game, 9) && building.Apply(game, 1) &&
          !building.SupportsRemove() && !building.Remove(game, 1), "building requires religion");
    game.AddBuilding(1, 2);
    game.AddBuilding(1, 7);
    check(game.GetReligion(1)->enabled_buildings == std::vector<Id>{7, 2, 7} &&
          p.GetWorshipBuilding(game) == 7 && game.IsEnabledByThisReligion(1, 2),
          "first enabled building is worship and duplicate rows survive");
    AddReligiousUnit unit;
    check(unit.Initialize(5) && !unit.Apply(game, 9) && unit.Apply(game, 1) &&
          !unit.SupportsRemove() && !unit.Remove(game, 1), "unit requires religion");
    game.AddUnit(1, 5);
    check(game.GetReligion(1)->enabled_units == std::vector<Id>{5, 5} &&
          game.IsUnitEnabledByThisReligion(1, 5) && !game.IsUnitEnabledByThisReligion(2, 5) &&
          !game.IsUnitEnabledByThisReligion(1, 7), "unit and building lists are independent");
    AddReligiousBuildingMultiplier multiplier;
    p.AddReligiousBuildingModifier(5, 4, false);
    check(multiplier.Initialize(-257, 5, true) && multiplier.Apply(p) && multiplier.Apply(p) &&
          !multiplier.SupportsRemove() && !multiplier.Remove(p), "repeated founder modifier");
    WorshipYields yields{p.id, p.GetWorshipBuilding(game), p.worship_modifiers};
    check(yields.GetReligiousBuildingYieldMultiplier(5, true) == 0 &&
          yields.GetReligiousBuildingYieldMultiplier(5, false) == 4 && p.worship_modifiers.size() == 3,
          "worship bonus reads player rows");

    City city{2, 0};
    CityCitizens people;
    CityBuildQueue queue;
    CityBuildings owned;
    owned.entries.resize(8);
    plot_yield::Definitions defs{{0, 1, 2, 3, 4, 5}};
    plot_yield::Rules rules{f.map, defs};
    plot_yield::CityState state{{0, 9}, f.map.GetPlotIndex(center), &owned};
    CityYields rates{city, people, queue, rules, state};
    CityReligion local;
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
    AdjustReligionBuildingDiscount discount;
    check(discount.Initialize(25 * 256) && discount.Apply(p) &&
          purchase.GetBuildingPurchaseCost(PurchaseYield::faith, 7) == 150 && discount.Remove(p) &&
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
    CityReligion local{&view};
    local.majority = 1;
    local.entries = {{1, 3}};
    CityReligion* cities[]{&local};
    game.ever_alive_cities = cities;
    AddPlayerBeliefYield personal;
    AddReligiousBeliefYield communal;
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

// XP2 test 0x2343e50 AddPlayerBeliefYield::GetTypeName
// XP2 test 0x2343e60 AddPlayerBeliefYield::GetTypeInfo
// XP2 test 0x2430eb0 AddPlayerBeliefYield::~AddPlayerBeliefYield
// XP2 test 0x246a000 AddPlayerBeliefYield::AddPlayerBeliefYield

// XP2 test 0x2344160 AddReligiousBeliefYield::GetTypeName
// XP2 test 0x2344170 AddReligiousBeliefYield::GetTypeInfo
// XP2 test 0x2430ef0 AddReligiousBeliefYield::~AddReligiousBeliefYield
// XP2 test 0x246aab0 AddReligiousBeliefYield::AddReligiousBeliefYield

// XP2 test 0x2344390 AddReligiousBuilding::GetTypeName
// XP2 test 0x23443a0 AddReligiousBuilding::GetTypeInfo
// XP2 test 0x2430f10 AddReligiousBuilding::~AddReligiousBuilding
// XP2 test 0x246b010 AddReligiousBuilding::AddReligiousBuilding

// XP2 test 0x2344490 AddReligiousBuildingMultiplier::GetTypeName
// XP2 test 0x23444a0 AddReligiousBuildingMultiplier::GetTypeInfo
// XP2 test 0x2430f30 AddReligiousBuildingMultiplier::~AddReligiousBuildingMultiplier
// XP2 test 0x246b590 AddReligiousBuildingMultiplier::AddReligiousBuildingMultiplier

// XP2 test 0x23445f0 AddReligiousUnit::GetTypeName
// XP2 test 0x2344600 AddReligiousUnit::GetTypeInfo
// XP2 test 0x2430f50 AddReligiousUnit::~AddReligiousUnit
// XP2 test 0x246baf0 AddReligiousUnit::AddReligiousUnit

// XP2 test 0x23455b0 AdjustBuildingSpreadCharges::GetTypeName
// XP2 test 0x23455c0 AdjustBuildingSpreadCharges::GetTypeInfo
// XP2 test 0x24310c0 AdjustBuildingSpreadCharges::~AdjustBuildingSpreadCharges
// XP2 test 0x246f180 AdjustBuildingSpreadCharges::AdjustBuildingSpreadCharges

// XP2 test 0x2347980 AdjustCityReligionExtraPromotions::GetTypeName
// XP2 test 0x2347990 AdjustCityReligionExtraPromotions::GetTypeInfo
// XP2 test 0x2431460 AdjustCityReligionExtraPromotions::~AdjustCityReligionExtraPromotions
// XP2 test 0x2477f30 AdjustCityReligionExtraPromotions::AdjustCityReligionExtraPromotions

// XP2 test 0x23a3630 AdjustCityReligionIgnorePressure::GetTypeName
// XP2 test 0x23a3640 AdjustCityReligionIgnorePressure::GetTypeInfo
// XP2 test 0x2435bb0 AdjustCityReligionIgnorePressure::~AdjustCityReligionIgnorePressure
// XP2 test 0x257c830 AdjustCityReligionIgnorePressure::AdjustCityReligionIgnorePressure

// XP2 test 0x23a3700 AdjustCityReligionPressure::GetTypeName
// XP2 test 0x23a3710 AdjustCityReligionPressure::GetTypeInfo
// XP2 test 0x2435bd0 AdjustCityReligionPressure::~AdjustCityReligionPressure
// XP2 test 0x257cd90 AdjustCityReligionPressure::AdjustCityReligionPressure

// XP2 test 0x234bf70 AdjustFaithPeacefulReligionFounders::GetTypeName
// XP2 test 0x234bf80 AdjustFaithPeacefulReligionFounders::GetTypeInfo
// XP2 test 0x2431bf0 AdjustFaithPeacefulReligionFounders::~AdjustFaithPeacefulReligionFounders
// XP2 test 0x2488f80 AdjustFaithPeacefulReligionFounders::AdjustFaithPeacefulReligionFounders

// XP2 test 0x234c9b0 AdjustGainsAllFollowerBeliefs::GetTypeName
// XP2 test 0x234c9c0 AdjustGainsAllFollowerBeliefs::GetTypeInfo
// XP2 test 0x2431d40 AdjustGainsAllFollowerBeliefs::~AdjustGainsAllFollowerBeliefs
// XP2 test 0x248c540 AdjustGainsAllFollowerBeliefs::AdjustGainsAllFollowerBeliefs

// XP2 test 0x234caa0 AdjustGainsFounderBeliefMajorityReligion::GetTypeName
// XP2 test 0x234cab0 AdjustGainsFounderBeliefMajorityReligion::GetTypeInfo
// XP2 test 0x2431d60 AdjustGainsFounderBeliefMajorityReligion::~AdjustGainsFounderBeliefMajorityReligion
// XP2 test 0x248caa0 AdjustGainsFounderBeliefMajorityReligion::AdjustGainsFounderBeliefMajorityReligion

// XP2 test 0x234e690 AdjustPlayerFaithFromDispersal::GetTypeName
// XP2 test 0x234e6a0 AdjustPlayerFaithFromDispersal::GetTypeInfo
// XP2 test 0x2432060 AdjustPlayerFaithFromDispersal::~AdjustPlayerFaithFromDispersal
// XP2 test 0x2494c40 AdjustPlayerFaithFromDispersal::AdjustPlayerFaithFromDispersal

// XP2 test 0x23d57a0 AdjustPlayerTradeRouteReligiousPressure::GetTypeName
// XP2 test 0x23d57b0 AdjustPlayerTradeRouteReligiousPressure::GetTypeInfo
// XP2 test 0x2438120 AdjustPlayerTradeRouteReligiousPressure::~AdjustPlayerTradeRouteReligiousPressure
// XP2 test 0x2607720 AdjustPlayerTradeRouteReligiousPressure::AdjustPlayerTradeRouteReligiousPressure

// XP2 test 0x23536a0 AdjustReligionAwardsEnvoy::GetTypeName
// XP2 test 0x23536b0 AdjustReligionAwardsEnvoy::GetTypeInfo
// XP2 test 0x2432880 AdjustReligionAwardsEnvoy::~AdjustReligionAwardsEnvoy
// XP2 test 0x24a8980 AdjustReligionAwardsEnvoy::AdjustReligionAwardsEnvoy

// XP2 test 0x23a8610 AdjustReligionAwardsEnvoyReligiousPressure::GetTypeName
// XP2 test 0x23a8620 AdjustReligionAwardsEnvoyReligiousPressure::GetTypeInfo
// XP2 test 0x24363f0 AdjustReligionAwardsEnvoyReligiousPressure::~AdjustReligionAwardsEnvoyReligiousPressure
// XP2 test 0x2591cb0 AdjustReligionAwardsEnvoyReligiousPressure::AdjustReligionAwardsEnvoyReligiousPressure

// XP2 test 0x23537a0 AdjustReligionBuildingDiscount::GetTypeName
// XP2 test 0x23537b0 AdjustReligionBuildingDiscount::GetTypeInfo
// XP2 test 0x24328a0 AdjustReligionBuildingDiscount::~AdjustReligionBuildingDiscount
// XP2 test 0x24a8ee0 AdjustReligionBuildingDiscount::AdjustReligionBuildingDiscount

// XP2 test 0x2353880 AdjustReligionEnableAutoSpread::GetTypeName
// XP2 test 0x2353890 AdjustReligionEnableAutoSpread::GetTypeInfo
// XP2 test 0x24328c0 AdjustReligionEnableAutoSpread::~AdjustReligionEnableAutoSpread
// XP2 test 0x24a9440 AdjustReligionEnableAutoSpread::AdjustReligionEnableAutoSpread

// XP2 test 0x2353ab0 AdjustReligiousSpreadDistance::GetTypeName
// XP2 test 0x2353ac0 AdjustReligiousSpreadDistance::GetTypeInfo
// XP2 test 0x2432900 AdjustReligiousSpreadDistance::~AdjustReligiousSpreadDistance
// XP2 test 0x24a9f00 AdjustReligiousSpreadDistance::AdjustReligiousSpreadDistance

// XP2 test 0x2353be0 AdjustReligiousSpreadStrength::GetTypeName
// XP2 test 0x2353bf0 AdjustReligiousSpreadStrength::GetTypeInfo
// XP2 test 0x2432920 AdjustReligiousSpreadStrength::~AdjustReligiousSpreadStrength
// XP2 test 0x24aa460 AdjustReligiousSpreadStrength::AdjustReligiousSpreadStrength

// XP2 test 0x2356ef0 AdjustUnitEnableWallAttackWholeGameSameReligion::GetTypeName
// XP2 test 0x2356f00 AdjustUnitEnableWallAttackWholeGameSameReligion::GetTypeInfo
// XP2 test 0x2432e20 AdjustUnitEnableWallAttackWholeGameSameReligion::~AdjustUnitEnableWallAttackWholeGameSameReligion
// XP2 test 0x24b5cb0 AdjustUnitEnableWallAttackWholeGameSameReligion::AdjustUnitEnableWallAttackWholeGameSameReligion

// XP2 test 0x2356f70 AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass::GetTypeName
// XP2 test 0x2356f80 AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass::GetTypeInfo
// XP2 test 0x2432e40 AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass::~AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass
// XP2 test 0x24b6210 AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass

// XP2 test 0x23572f0 AdjustUnitEvictPercent::GetTypeName
// XP2 test 0x2357300 AdjustUnitEvictPercent::GetTypeInfo
// XP2 test 0x2432ec0 AdjustUnitEvictPercent::~AdjustUnitEvictPercent
// XP2 test 0x2432ef0 AdjustUnitEvictPercent::~AdjustUnitEvictPercent
// XP2 test 0x24b7790 AdjustUnitEvictPercent::AdjustUnitEvictPercent

// XP2 test 0x23a9430 AdjustUnitFaithOnDistrictPlunder::GetTypeName
// XP2 test 0x23a9440 AdjustUnitFaithOnDistrictPlunder::GetTypeInfo
// XP2 test 0x2436540 AdjustUnitFaithOnDistrictPlunder::~AdjustUnitFaithOnDistrictPlunder
// XP2 test 0x2594de0 AdjustUnitFaithOnDistrictPlunder::AdjustUnitFaithOnDistrictPlunder

// XP2 test 0x23a9510 AdjustUnitFaithOnImprovementPlunder::GetTypeName
// XP2 test 0x23a9520 AdjustUnitFaithOnImprovementPlunder::GetTypeInfo
// XP2 test 0x2436560 AdjustUnitFaithOnImprovementPlunder::~AdjustUnitFaithOnImprovementPlunder
// XP2 test 0x2595340 AdjustUnitFaithOnImprovementPlunder::AdjustUnitFaithOnImprovementPlunder

// XP2 test 0x2357910 AdjustUnitForeignSpread::GetTypeName
// XP2 test 0x2357920 AdjustUnitForeignSpread::GetTypeInfo
// XP2 test 0x2432fd0 AdjustUnitForeignSpread::~AdjustUnitForeignSpread
// XP2 test 0x2433000 AdjustUnitForeignSpread::~AdjustUnitForeignSpread
// XP2 test 0x24b9d30 AdjustUnitForeignSpread::AdjustUnitForeignSpread

// XP2 test 0x2359310 AdjustUnitInitiationYield::GetTypeName
// XP2 test 0x2359320 AdjustUnitInitiationYield::GetTypeInfo
// XP2 test 0x2433240 AdjustUnitInitiationYield::~AdjustUnitInitiationYield
// XP2 test 0x2433270 AdjustUnitInitiationYield::~AdjustUnitInitiationYield
// XP2 test 0x24bfe00 AdjustUnitInitiationYield::AdjustUnitInitiationYield

// XP2 test 0x23d80f0 AdjustUnitInitiationYieldPopulation::GetTypeName
// XP2 test 0x23d8100 AdjustUnitInitiationYieldPopulation::GetTypeInfo
// XP2 test 0x24385f0 AdjustUnitInitiationYieldPopulation::~AdjustUnitInitiationYieldPopulation
// XP2 test 0x2613e00 AdjustUnitInitiationYieldPopulation::AdjustUnitInitiationYieldPopulation

// XP2 test 0x2359460 AdjustUnitLandVictorySpread::GetTypeName
// XP2 test 0x2359470 AdjustUnitLandVictorySpread::GetTypeInfo
// XP2 test 0x2433290 AdjustUnitLandVictorySpread::~AdjustUnitLandVictorySpread
// XP2 test 0x24c0360 AdjustUnitLandVictorySpread::AdjustUnitLandVictorySpread

// XP2 test 0x2359c30 AdjustUnitNoForeignSpread::GetTypeName
// XP2 test 0x2359c40 AdjustUnitNoForeignSpread::GetTypeInfo
// XP2 test 0x24333e0 AdjustUnitNoForeignSpread::~AdjustUnitNoForeignSpread
// XP2 test 0x2433410 AdjustUnitNoForeignSpread::~AdjustUnitNoForeignSpread
// XP2 test 0x24c33c0 AdjustUnitNoForeignSpread::AdjustUnitNoForeignSpread

// XP2 test 0x235b560 AdjustUnitSpreadCharges::GetTypeName
// XP2 test 0x235b570 AdjustUnitSpreadCharges::GetTypeInfo
// XP2 test 0x24336e0 AdjustUnitSpreadCharges::~AdjustUnitSpreadCharges
// XP2 test 0x2433710 AdjustUnitSpreadCharges::~AdjustUnitSpreadCharges
// XP2 test 0x24c95b0 AdjustUnitSpreadCharges::AdjustUnitSpreadCharges

// XP2 test 0x235ced0 AdoptAllyFoundedReligions::GetTypeName
// XP2 test 0x235cee0 AdoptAllyFoundedReligions::GetTypeInfo
// XP2 test 0x2433940 AdoptAllyFoundedReligions::~AdoptAllyFoundedReligions
// XP2 test 0x24cebe0 AdoptAllyFoundedReligions::AdoptAllyFoundedReligions

// XP2 test 0x236bb10 GrantPlayerFaithFromHarvest::GetTypeName
// XP2 test 0x236bb20 GrantPlayerFaithFromHarvest::GetTypeInfo
// XP2 test 0x2434670 GrantPlayerFaithFromHarvest::~GrantPlayerFaithFromHarvest
// XP2 test 0x24e9710 GrantPlayerFaithFromHarvest::GrantPlayerFaithFromHarvest

// XP2 test 0x236bbf0 GrantPlayerFaithFromRemoveFeature::GetTypeName
// XP2 test 0x236bc00 GrantPlayerFaithFromRemoveFeature::GetTypeInfo
// XP2 test 0x2434690 GrantPlayerFaithFromRemoveFeature::~GrantPlayerFaithFromRemoveFeature
// XP2 test 0x24e9c70 GrantPlayerFaithFromRemoveFeature::GrantPlayerFaithFromRemoveFeature

// XP2 test 0x236beb0 GrantPlayerReligiousPressureGreatPersonActivated::GetTypeName
// XP2 test 0x236bec0 GrantPlayerReligiousPressureGreatPersonActivated::GetTypeInfo
// XP2 test 0x24346f0 GrantPlayerReligiousPressureGreatPersonActivated::~GrantPlayerReligiousPressureGreatPersonActivated
// XP2 test 0x24eac90 GrantPlayerReligiousPressureGreatPersonActivated::GrantPlayerReligiousPressureGreatPersonActivated

// XP2 test 0x23ae5d0 GrantReligiousPressureVersusEmergencyMembers::GetTypeName
// XP2 test 0x23ae5e0 GrantReligiousPressureVersusEmergencyMembers::GetTypeInfo
// XP2 test 0x2436d70 GrantReligiousPressureVersusEmergencyMembers::~GrantReligiousPressureVersusEmergencyMembers
// XP2 test 0x2436da0 GrantReligiousPressureVersusEmergencyMembers::~GrantReligiousPressureVersusEmergencyMembers
// XP2 test 0x25a1a10 GrantReligiousPressureVersusEmergencyMembers::GrantReligiousPressureVersusEmergencyMembers

// XP2 test 0x236fca0 NaturalWonderRelic::GetTypeName
// XP2 test 0x236fcb0 NaturalWonderRelic::GetTypeInfo
// XP2 test 0x2434b60 NaturalWonderRelic::~NaturalWonderRelic
// XP2 test 0x24f5110 NaturalWonderRelic::NaturalWonderRelic

// XP2 test 0x2371970 TreatCapitalAsHolyCity::GetTypeName
// XP2 test 0x2371980 TreatCapitalAsHolyCity::GetTypeInfo
// XP2 test 0x2434dc0 TreatCapitalAsHolyCity::~TreatCapitalAsHolyCity
// XP2 test 0x24fad50 TreatCapitalAsHolyCity::TreatCapitalAsHolyCity

// XP2 test 0x23af740 TreatHolySiteAsHolyCity::GetTypeName
// XP2 test 0x23af750 TreatHolySiteAsHolyCity::GetTypeInfo
// XP2 test 0x2436f20 TreatHolySiteAsHolyCity::~TreatHolySiteAsHolyCity
// XP2 test 0x25a4080 TreatHolySiteAsHolyCity::TreatHolySiteAsHolyCity
