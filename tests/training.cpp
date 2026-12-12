#include "c6/training.hpp"

#include "c6/purchase.hpp"
#include "c6/found_city.hpp"

#include <algorithm>
#include <array>
#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::initialization;

constexpr PlotCoord center{18, 11}, east{19, 11}, west{17, 11};
constexpr Id scout = 20;
constexpr Hash scout_hash = 0x6f961899u;
constexpr std::size_t count = 22;

void Check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture : Effects, religion::FaithEffects, movement::Reporter, religion::Effects {
    Configuration config;
    Processor turns;
    Random gameplay, map_random;
    Map map{44, 26, true, false};
    Initializer game{config, turns, gameplay, map_random, *this, &map};
    research::GameTechs techs;
    civics::GameCulture culture;
    policies::Rules policies;
    world::Religion faith;
    StartingGrants grants{game, techs, culture, policies, faith, *this, *this};
    GrantPlayer& player = Init();
    congress::Player congress;
    std::array<stats::UnitDefinition, count> stats_defs{};
    stats::Stats stats{player.treasury, congress, {}, {}, stats_defs};
    City city{3, 0};
    CityBuildQueue queue;
    PlayerUnitProduction costs;
    std::array<TrainingDefinition, count> defs{};
    UnitTraining training{defs, costs, &city};
    CityTraining live{grants, stats, 0, 65536, center};
    religion::CityReligion city_religion;
    religion::GameReligion religions{map, *this};
    religion::FaithInputs faith_inputs{faith};
    CityPurchase purchase{queue, 65536, player.treasury, player.religion, faith_inputs, *this};
    plot_yield::Definitions plot_defs{{0, 1, 2, 3, 4, 5}};
    plot_yield::Rules plots{map, plot_defs};
    ZoningDefinition zones[2]{};
    PlayerDistrictProduction district_costs{zones, {10, 10}};
    plot_yield::DistrictState a{0, true}, b{1, true};
    DistrictWork first{a, 503, 10, nullptr, 2}, second{b, 501, 10, nullptr, 2};
    DistrictProduction districts{district_costs, plots, {}, 502};

    GrantPlayer& Init() {
        config.slots[0] = Slot{3, 0x1234, 0xabcd, major};
        grants.types.resize(count);
        return grants.State(0);
    }

    Fixture() {
        game.grants = &grants;
        gameplay.Initialize(3017048674u);
        gameplay.calls = 601;
        gameplay.SetSynchronous(true);
        grants.plot = [](const StartingUnit&, const Map::Plot&) { return PlacementPlot{}; };
        for (Hash i = 0; i < count; ++i) {
            auto& type = grants.types[i];
            type.hash = i == scout ? scout_hash : 0x10000 + i;
            type.base_moves = i == scout ? 3 : 2;
            type.formation_class = i == 0 ? 1 : 2;
            defs[i].combat = type.combat = i == 0 ? 0 : 10;
            defs[i].domain = type.domain;
            defs[i].cost = 30;
        }
        queue.effects.units = &training;
        queue.effects.districts = &districts;
        queue.units_q8.resize(count);
        queue.unit_modifiers.resize(count);
        costs.entries.resize(count);
        costs.entries[scout].cost = 30;
        stats.player = &player;
        training.creation = &live;
        live.city_religion = &city_religion;
        live.religions = &religions;
    }

    StartingUnit* Create(Id type = scout, Id formation = 0) {
        return live.CreateUnit(&training, &districts, type, center, formation, false);
    }

    void Run(Step, Id, Id) override {}
    bool AIActive() const override { return false; }
    Hash ComponentCount() const override { return 0; }
    Id EngineLocalPlayer() const override { return 0; }
    Id HistoricalAgenda(Id) const override { return -1; }
    void SelectRandomAgendas(const RandomAgenda&, Id) override {}
    Script ResolveScriptPath() override { return Script::lua; }
    bool GenerateRandomMap() override { return true; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(Error, Hash) override { throw std::runtime_error("setup failed"); }
    void Send(movement::Event) override {}
    bool CanTrain(Hash, Id) override { return false; }
    bool CanConstruct(Hash, Id) override { return false; }
    Id PurchaseCost(Hash, religion::FaithItem, Id, Id) override { return 0; }
    void NotifyPurchase(Id, religion::FaithItem, Id) override {}
    void Notify(Id, religion::FaithNotice) override {}
    void PurchaseSignal(Id, Id, Id) override {}
    void BalanceSignal(Id, Id) override {}
    void Report(Id, religion::FaithReport) override {}
    void GiveFreeTokenToPlayer(Id, Id) override {}
    void CityChangedReligion(religion::CityReligion&, Id, Id) override {}
    void ReportReligion(const religion::CityReligion&, Id) override {}
    void PlayerSignal(Id, Id, Id) override {}
    void SetHasCityConvertedBy(Id, Id, const religion::CityReligion&) override {}
    void ReportFollowers(const religion::CityReligion&) override {}
    bool ReligiousAlliance(Id, Id) const override { return false; }
    Id TradePressure(const religion::CityReligion&, const religion::CityReligion&, Id, bool) const override {
        return 0;
    }
};

void CheckScout() {
    for (bool buy : {true, false}) {
        Fixture f;
        auto& p = f.player;
        // Seed two occupied slots as in the selected player-zero snapshots.
        f.grants.InitUnit(0, 0, center);
        f.grants.InitUnit(0, 21, east);
        std::string trace;
        f.grants.dispatch = [&](GrantStep step, Id owner, StartingUnit* unit, Id value) {
            if (step == GrantStep::game_unit) {
                Check(owner == 0 && value == 65536 && !unit->operations.location.IsValid(),
                      "originating city reaches the pre-placement signal");
                trace += 'G';
            }
            if (step == GrantStep::player_unit) trace += 'P';
            if (step == GrantStep::entry_effects) trace += 'E';
        };
        f.live.created = [&](StartingUnit& u, Hash city) {
            Check(city == 65536 && u.operations.location == center && !f.stats.GetNumUnitsConstructed(scout),
                  "city signal between placement and stats");
            trace += 'C';
        };
        if (buy) {
            PurchaseRequest request;
            request.SetUnit(scout, 0, 502, PurchaseYield::gold);
            auto& purchase = f.purchase;
            p.treasury.SetGoldBalance(0);
            Check(!purchase.CanStart(request) && trace.empty(), "unfunded Scout");
            p.treasury.SetGoldBalance(256000);
            purchase.report = [&](ProductionItem) {
                Check(!p.movement.units.at(196610).remaining_q8, "finish moves before purchase report");
                trace += 'R';
            };
            Check(purchase.GetUnitPurchaseCost(PurchaseYield::gold, scout, 0) == 120 &&
                  purchase.CanStart(request) && purchase.Start(request), "funded Scout purchase");
            Check(!purchase.CanStart(request) && p.treasury.GetGoldBalance() == 225280 && trace == "GPECR",
                  "unit occupancy blocks a second Scout");
        } else {
            f.training.game_signal = [&](Hash id) {
                Check(id == 196610 && f.stats.GetNumUnitsConstructed(scout) == 1, "queue after stats");
                trace += 'Q';
            };
            f.training.player_signal = [&](Hash) { trace += 'S'; };
            f.queue.entries = {{{ProductionKind::unit, scout}}};
            Check(f.queue.AddProgress({30, scout_hash}, 8193, 7937, true) && f.queue.overflow_q8 == 257 &&
                  f.queue.entries.empty() && trace == "GPECQS", "trained Scout threshold and signals");
        }
        const auto& unit = p.units.at(196610);
        const auto& moving = p.movement.units.at(unit.id);
        const auto& group = p.movement.formations.at(196610);
        Check(unit.type == scout && unit.operations.location == center && moving.formation == 196610 &&
              p.formation_locations.at(196610) == center && group.members.size() == 1 &&
              group.members.front() == 196610 && moving.remaining_q8 == (buy ? 0 : 768) &&
              group.remaining_q8 == moving.remaining_q8 && group.domain == 2, "archived Scout fields");
        Check(f.gameplay.calls == 601 && f.gameplay.seed == 3017048674u && !f.map_random.calls &&
              !f.gameplay.resets && !f.gameplay.locks && f.gameplay.sync == 1 &&
              f.grants.layer_zero_counts.at(502) == 2 && f.stats.GetNumUnitsConstructed(scout) == 1,
              "live map, construction count and unchanged gameplay state");
    }
}

void CheckPurchaseEffects() {
    Fixture f;
    f.player.treasury.SetGoldBalance(256000);
    f.defs[scout].tracks_religion = true;
    PurchaseRequest request;
    request.SetUnit(scout, 0, 503, PurchaseYield::gold);
    Check(!f.purchase.Start(request) && f.player.treasury.GetGoldBalance() == 225280 &&
          f.player.units.empty() && f.gameplay.calls == 601, "failed creation retains payment");
    f.defs[scout].tracks_religion = false;
    f.defs[scout].move_after_purchase = true;
    Check(f.purchase.Start(request) && f.player.units.at(65536).operations.location == center &&
          f.player.movement.units.at(65536).remaining_q8 == 768 &&
          f.player.movement.formations.at(65536).remaining_q8 == 768,
          "purchase uses city center and honors movement exemption");
}

void CheckPlacement() {
    Fixture f;
    auto& live = f.live;
    Check(!live.CreateUnit(nullptr, nullptr, scout, center, 0, false) && !f.Create(-1) &&
          !live.CreateUnit(&f.training, nullptr, scout, invalid, 0, false) &&
          f.player.units.empty() && f.gameplay.calls == 601, "invalid inputs before allocation");
    f.districts.districts = {nullptr, &f.first, &f.second};
    std::vector<Id> visits;
    f.districts.district_occupied = [&](Id type) { visits.push_back(type); return false; };
    Check(f.Create()->operations.location == west && visits == std::vector<Id>{0, 0, 1, 1},
          "last matching district, repeated occupation queries");
    Check(f.Create()->operations.location == center, "blocked last district falls back to center");
    Check(f.Create()->operations.location == west, "both blocked keeps district");
    f.b.pillaged = true;
    Check(f.Create()->operations.location == east, "skip pillaged");
    f.districts.fallout_turns = [](Id plot) { return plot == 503 ? 1 : 0; };
    Check(f.Create()->operations.location == center, "skip fallout");
    f.districts.fallout_turns = {};
    f.grants.types[scout].layer = 2;
    Check(f.Create()->layer == 2 && f.grants.occupants.GetUnits(east, 2).size() == 1,
          "read occupancy only on selected layer");
    f.defs[scout].stackable = true;
    f.a.complete = false;
    Check(f.Create()->operations.location == center, "incomplete district");
    f.a.complete = true;
    f.districts.district_occupied = [](Id type) { return type == 0; };
    Check(f.Create()->operations.location == center, "enemy occupied district");
    f.districts.district_occupied = {};
    Check(f.Create()->operations.location == east, "stackable bypass");
    f.grants.plot = [](const StartingUnit&, const Map::Plot&) {
        return PlacementPlot{.impassable = true};
    };
    const auto before = f.stats.GetNumUnitsConstructed(scout);
    auto* failed = f.Create();
    Check(failed && !failed->operations.location.IsValid() && failed->layer == -1 &&
          f.stats.GetNumUnitsConstructed(scout) == before + 1 &&
          f.grants.occupants.GetUnits(east, 2).size() == 2, "rejected placement keeps roster and stats");

    Fixture sea;
    sea.grants.plot = [](const StartingUnit&, const Map::Plot&) {
        return PlacementPlot{.city_domain_valid = true};
    };
    sea.first.military_domain = sea.defs[scout].domain = sea.grants.types[scout].domain = 0;
    sea.districts.districts = {&sea.first};
    sea.grants.InitUnit(0, scout, east);
    Check(sea.Create()->operations.location == east, "noncoastal city retains blocked naval district");
    sea.live.coastal = true;
    Check(sea.Create()->operations.location == center, "coastal fallback");
}

void CheckDomains() {
    Fixture f;
    Check(NameToDomainType(MakeHash("DOMAIN_SEA")) == 0 && NameToDomainType(MakeHash("DOMAIN_AIR")) == 1 &&
          NameToDomainType(MakeHash("DOMAIN_LAND")) == 2 && NameToDomainType(MakeHash("DOMAIN_IMMOBILE")) == 3 &&
          NameToDomainType(0x44c22cdb) == 4 && NameToDomainType(0) == -1, "domain hash dispatch");
    auto& zone = f.zones[0];
    auto& work = f.districts;
    work.districts = {nullptr, &f.first};
    zone.military_domain = "DOMAIN_LAND";
    Check(f.first.GetMilitaryDomain(&zone) == 2 && !f.live.CanBuildUnitsOfDomain(&work, 1) &&
          f.live.CanBuildUnitsOfDomain(nullptr, 2), "land fallback");
    zone.military_domain = "DOMAIN_AIR";
    Check(f.first.GetMilitaryDomain(&zone) == 1 && f.live.CanBuildUnitsOfDomain(&work, 1), "air domain");
    zone.military_domain = "DOMAIN_IMMOBILE";
    Check(f.first.GetMilitaryDomain(&zone) == -1 && work.HasDistrictOfMilitaryDomain(3),
          "district placement uses narrower name list than city capability");
    zone.military_domain = "domain_air";
    Check(f.first.GetMilitaryDomain(&zone) == -1 && f.first.GetMilitaryDomain(nullptr) == -1,
          "exact names and missing definition");
    zone.military_domain = "DOMAIN_SEA";
    f.a.pillaged = true;
    f.defs[scout].domain = f.grants.types[scout].domain = 0;
    Check(f.first.GetMilitaryDomain(&zone) == 0 && work.HasDistrictOfMilitaryDomain(0) &&
          f.purchase.CanPlaceAtLocation(scout, 502), "pillaged completed district still grants domain");
    f.a.complete = false;
    Check(!work.HasDistrictOfMilitaryDomain(0) && !f.purchase.CanPlaceAtLocation(scout, 502),
          "incomplete district grants nothing");
    found_city::World world{f.grants, f.religions};
    world.plots.resize(f.map.GetPlotCount());
    world.plots[502].city = true;
    world.plots[503].water = true;
    world.plots[503].landmass = 8;
    world.landmass_sizes[8] = 1;
    world.SetValidDomains(*f.map.GetPlot(502));
    f.live.territory = &world;
    Check(f.purchase.CanPlaceUnit(scout), "small lake enables sea domain at center");
    f.a.complete = true;
    f.a.pillaged = false;
    f.grants.plot = [](const StartingUnit&, const Map::Plot&) {
        return PlacementPlot{.city_domain_valid = true};
    };
    f.grants.InitUnit(0, scout, east);
    Check(f.Create()->operations.location == east, "small lake misses coastal fallback");
    world.landmass_sizes[8] = 10;
    Check(f.Create()->operations.location == center, "ocean meets coastal threshold");
}

void CheckReligion() {
    Fixture f;
    constexpr Hash hashes[] = {0x3100, 0x4100, 0x5100, 0x6100, 0x7100, 0x8100};
    f.live.religion_hashes = hashes;
    f.grants.types[scout].spread_charges = 3;
    f.grants.types[scout].religious_strength = 75;
    f.defs[scout].tracks_religion = true;
    f.districts.districts = {&f.first, &f.second};
    f.zones[0].allows_holy_city = true;
    f.live.extra_promotions = 2;
    Check(!f.Create() && f.player.units.empty() && !f.stats.GetNumUnitsConstructed(scout),
          "religion required before allocation");
    religion::CityView view{f.city, f.player.religion, west};
    religion::CityReligion other{.parent = &view, .majority = 3};
    religion::CityReligion* cities[]{&other};
    f.religions.ever_alive_cities = cities;
    auto* unit = f.Create();
    Check(unit->operations.location == east && f.player.movement.units.at(unit->id).religion == 3 &&
          f.live.GetNumExtraPromotions() == 2 && unit->stored_promotions == 2,
          "player majority and holy site override military district");
    const auto& moving = f.player.movement.units.at(unit->id);
    Check(unit->religion.GetReligionType(moving) == 3 &&
          unit->religion.GetReligiousStrength(moving) == 75 && unit->religion.GetSpreadCharges() == 3,
          "training retains the initialized unit's religion, strength and charges");
    CityTraining::ChangeStoredPromotions(*unit, INT32_MAX);
    Check(unit->stored_promotions == INT32_MIN + 1, "stored promotion addition wraps");
    const religion::ReligionData religions[]{{4, 0, east}};
    f.religions.religions = religions;
    f.live.extra_promotions = -1;
    unit = f.Create();
    Check(unit->operations.location == center && f.player.movement.units.at(unit->id).religion == 4 &&
          unit->stored_promotions == 0, "blocked holy fallback and founder precedence");
    f.city_religion.majority = 5;
    unit = f.Create();
    Check(unit->operations.location == center && f.player.movement.units.at(unit->id).religion == 5,
          "city precedence and blocked center ignored for holy site fallback");
    f.defs[scout].tracks_religion = false;
    f.defs[scout].stackable = true;
    f.live.hero_at_holy_site = [](Id id) { return id == scout; };
    unit = f.Create();
    Check(unit->operations.location == east && f.player.movement.units.at(unit->id).religion == -1,
          "holy hero needs no religion");
}

void CheckFormationAndCost() {
    Fixture f;
    std::vector<Hash> trace;
    f.live.formation_report = [&](Hash event, const StartingUnit& unit) {
        Check(unit.military_formation == static_cast<Id>(unit.health.formation), "combat rank before report");
        trace.push_back(event);
    };
    f.live.formation_signal = [&](const StartingUnit& unit) { trace.push_back(unit.military_formation); };
    auto& def = f.defs[scout];
    def.model = 0;
    def.parameter = 7;
    auto* unit = f.Create(scout, 1);
    Check(f.player.max_melee == 20 && f.costs.GetCost(scout) == 37, "corps stats and next cost");
    f.live.SetMilitaryFormation(*unit, 1);
    f.live.SetMilitaryFormation(*unit, 2);
    Check(unit->health.GetCombat(false) == 27, "army combat");
    f.live.SetMilitaryFormation(*unit, 0);
    Check(trace == std::vector<Hash>{0x577efb25, 1, 0x1c3f4eb5, 2}, "rank transitions and signals");
    def.model = 6;
    Check(f.live.RecomputeCost(f.training, scout) == 37, "live standard count");
    unit->levied = true;
    Check(f.live.RecomputeCost(f.training, scout) == 30, "exclude levies");
    unit->levied = false;
    unit->health.delayed_death = true;
    Check(f.live.RecomputeCost(f.training, scout) == 30, "exclude pending deaths");
    f.Create(scout, 1);
    Check(f.costs.GetCost(scout) == 30, "exclude corps");
    f.Create();
    Check(f.costs.GetCost(scout) == 37 && f.stats.GetNumUnitsConstructed(scout) == 3,
          "current roster differs from historical count");
    def.model = 1;
    def.parameter = 150;
    Check(f.live.RecomputeCost(f.training, scout) == 45, "empty knowledge graphs count as complete");
    def.model = 2;
    def.parameter = 10;
    f.live.game_escalation = 200;
    Check(f.live.RecomputeCost(f.training, scout) == 80, "exponential increase before research scaling");
    def.model = 3;
    f.training.economic = Economic{50};
    Check(f.live.RecomputeCost(f.training, scout) == 15 && f.costs.GetCost(scout) == 15,
          "unused progression only scales for speed");
}

void CheckSpecialUnits() {
    Fixture f;
    ObjectPairing pairing;
    CaptureDistrict airport{{0, 3, 65536}, 502, 1};
    f.live.pairing = &pairing;
    std::vector<NotificationTarget> keys(f.map.GetPlotCount(), ObjectPairing::invalid);
    keys[502] = airport.key;
    TrainingDistricts districts{f.map, keys};
    districts.players[0] = {&airport, 1};
    f.live.district_map = &districts;
    Check(districts.GetDistrict(center) == airport.key && districts.GetDistrict(invalid) == ObjectPairing::invalid &&
          districts.GetDistrict(0, 65536) == &airport && !districts.GetDistrict(0, 42) &&
          !districts.GetDistrict(1, 65536), "district keys and player managers");
    Check(!districts.GetDistrictAt(invalid) && !districts.GetDistrictAt(east) &&
          districts.GetDistrictAt(center) == &airport, "district resolution");
    f.defs[1].domain = f.grants.types[1].domain = f.stats_defs[1].domain = 1;
    pairing.report = [&](Hash, NotificationTarget, NotificationTarget unit) {
        Check(!f.player.units.at(unit.id).operations.location.IsValid(), "pair before placement");
    };
    auto* aircraft = f.Create(1);
    Check(pairing.GetParent({0, 1, aircraft->id}) == airport.key, "air district child");
    airport.air_slots = 0;
    f.Create(1);
    airport.complete = false;
    airport.air_slots = 2;
    f.Create(1);
    Check(pairing.GetNumChildren(airport.key) == 1, "require air slots and complete district");

    f.player.names = {{true, false}};
    f.player.name_counts = {0};
    const Id buildings[]{-1, 7, 8};
    f.grants.types[2].archaeologist = true;
    f.defs[2].prerequisite_buildings = buildings;
    std::vector<Id> events;
    f.live.home_subscription = [&](StartingUnit& unit, bool subscribe) {
        events.push_back(subscribe ? unit.home_building : -unit.home_building);
    };
    auto* dig = f.Create(2);
    Check(dig->home_city == 65536 && dig->home_building == 7 && dig->citizen_name == 0 &&
          f.gameplay.calls == 602 && f.player.name_counts.front() == 1, "first resolved building, name draw");
    CityTraining::SetHomeCityID(*dig, 37);
    f.live.SetHomeBuilding(*dig, 8);
    f.live.SetHomeCityCallback(*dig);
    Check(dig->home_city == 37 && events == std::vector<Id>{-7, 7, -8, 8, -8, 8},
          "replace home signal subscription");
}

void CheckDistrictGrant() {
    Fixture f;
    const DistrictCreationUnit grant[]{{0, 1}};
    f.district_costs.creation_units = grant;
    f.player.build_units[1] = scout;
    f.districts.districts = {&f.first};
    f.a.complete = false;
    f.queue.entries = {{{ProductionKind::district, 0}, 0, 503}};
    f.queue.zoning_plots = {503};
    f.queue.districts_q8 = {10 * 256};
    BuildProgressStatus status;
    Check(f.queue.CheckIfDistrictFinished({10}, status) && f.a.complete && f.player.units.size() == 1 &&
          f.player.units.begin()->second.type == scout && f.player.units.begin()->second.operations.location == east,
          "district grant resolves replacement and uses newly complete district");
    Check(f.Create(1)->type == 1, "ordinary creation skips replacement");
    f.player.build_units[1] = -1;
    Check(!f.training.CreateAtCity(1, 0, &f.districts, true), "no definition after replacement");
}

} // namespace

int main() {
    try {
        CheckScout();
        CheckPurchaseEffects();
        CheckPlacement();
        CheckDomains();
        CheckReligion();
        CheckFormationAndCost();
        CheckSpecialUnits();
        CheckDistrictGrant();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
