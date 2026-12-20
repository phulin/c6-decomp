#include "GameCore/Player/Religion.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "PlotRows.hpp"
#include "Simulation/Religion/City.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "Simulation/Religion/Types.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "Simulation/Movement/Relations.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Rules/Placement/ExpelOptions.hpp"
#include "GameCore/Unit/Operations/FoundCity.hpp"
#include "Simulation/FoundCity/CityConstruction.hpp"
#include "Simulation/FoundCity/CityHexspace.hpp"
#include "Simulation/FoundCity/Parameters.hpp"
#include "Simulation/FoundCity/PlotYieldEffect.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "ResearchFixture.hpp"
#include "ModifierObjectViews.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "GameEffects/Effects/CityFounding.hpp"
#include "GameEffects/Collections/Roster.hpp"
#include "GameEffects/Validation.hpp"
#include "GameEffects/EventInterfaces.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "GameCore/Interfaces/Functions.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Improvement/Entry.hpp"
#include "GameCore/Map/Instance.hpp"

#include <algorithm>
#include <iostream>
#include <stdexcept>

namespace {

using namespace Simulation;
using namespace Simulation::FoundCity;
namespace init = Simulation::Initialization;
namespace ops = Simulation::SkipTurn;
constexpr PlotCoord center{18, 11}, second{16, 7};
constexpr Hash first = 65536, next = 131073;
constexpr Id command = 9; // Supplied registry index.
constexpr Hash ancient = 0x10000;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture : init::Effects, Simulation::Religion::FaithEffects, Simulation::Religion::Effects,
                 Simulation::Movement::Reporter, ops::Effects {
    GameCore::Configuration::Game::Instance config;
    GameCore::Phase::Processor processor;
    GameCore::Random gameplay, map_random;
    Simulation::Map::LiveCityMap map{44, 26, true, false};
    init::Initializer game{config, processor, gameplay, map_random, *this, &map};
    GameCore::Game::Techs techs;
    GameCore::Game::Culture culture;
    Policies::Rules policies;
    World::Religion faith;
    init::StartingGrants grants{game, techs, culture, policies, faith, *this, *this};
    GameCore::Game::Religion religions{map, *this};
    GameCore::City::Placement w{grants, religions};
    GameCore::AI::ValueManager worker_defs{{0, 1, 2, 3, 4, 5}};
    GameCore::Map::Improvement::Yields worker_rules{map, worker_defs};
    PlotYield::Player worker_player;
    std::map<Hash, Id> results{};
    GameCore::Unit::Operations::FoundCity handler{w, &results};
    ops::Context context{0, first, 0, -1, 0, 17, 8, true, true, true, false,
                         false, true, true, 1, 1};
    GameCore::Pathfinder::ResultNodeArray cache;
    std::vector<Step> steps;
    std::vector<ops::Event> events;
    std::vector<Id> annexed;
    std::map<Hash, std::vector<WorkerPlot>> plots;
    std::array<WorkerYield, 1> yields{{{0}}};
    bool chose = false;
    Id queries = 0;

    Fixture() {
        game.grants = &grants;
        config.slots[0] = GameCore::Configuration::Player::Instance{3, 1, 2, init::major};
        config.start_era = ancient;
        config.eras = {{ancient, 0}};
        game.players[0].location = center;
        game.players[0].era = 0;
        game.lists.ever_alive = game.lists.majors = {0, 1};
        grants.eras.resize(1);
        grants.eras[0].major_units = {{0}, {21, 1, true}};
        worker_defs.yields = {{PlotYield::food}, {PlotYield::production}, {PlotYield::gold},
                              {PlotYield::science}, {PlotYield::culture}, {PlotYield::faith}};
        worker_defs.terrains = PlotRows::terrains({{100}, {101}, {102}});
        worker_defs.terrain_changes = {{100, {PlotYield::food, 1}},
            {101, {PlotYield::food, 4}}, {102, {PlotYield::food, 8}}};
        for (auto& plot : worker_rules.plots) plot.terrain = 0;
        worker_rules.players.slots[0] = {0, &worker_player};
        grants.types.resize(22);
        grants.types[0].hash = 0xd0649d28;
        grants.types[0].formation_class = 1;
        grants.types[0].base_moves = 2;
        grants.types[21].hash = 0x10015;
        grants.types[21].formation_class = 2;
        grants.types[21].combat = 20;
        grants.types[21].base_moves = 2;
        grants.plot = [](const GameCore::Unit::Instance&, const GameCore::Map::IInstance::Plot&) {
            init::PlacementPlot p;
            p.revealed = true;
            return p;
        };
        grants.InitializeStartingState(0);
        context.handlers[command] = &handler;
        context.map = &map;
        context.visible_to_any_human = [](PlotCoord p) { return p == center; };
        w.plots.resize(map.GetPlotCount());
        w.founders.insert(0);
        w.starting_tiles[init::major] = 6;
        w.eras[0] = {};
        w.center_district = 0;
        w.capital_buildings = {false, true};
        tile(center).continent = 5;
        w.buyable = [&](const GameCore::City::Instance&) { ++queries; return std::vector<Id>{}; };
        w.workers = [&](GameCore::City::Instance& city) {
            auto& list = plots[city.key.id];
            list.clear();
            map.IterateNeighbors(city.identity.location.x, city.identity.location.y, 1,
                [&](const GameCore::Map::IInstance::Plot* p) {
                    list.push_back(WorkerPlot{p->location});
                    list.back().working_city_matches = tile(p->location).working == city.key;
                });
            for (std::size_t i = 0; i < list.size(); ++i) {
                if (const auto* plot = map.GetPlot(list[i].location))
                    worker_rules.plots.at(plot->index).terrain = i == 3 ? 1 : 0;
            }
            WorkerInputs inputs{city.key, list, yields};
            inputs.food_surplus_q8 = [] { return 0; };
            inputs.yield_rules = &worker_rules;
            return inputs;
        };
        w.dispatch = [&](Step step, GameCore::City::Instance* city, GameCore::Unit::Instance* unit, Id index) {
            steps.push_back(step);
            if (step == Step::annexed) annexed.push_back(index);
            if (step == Step::initialized) city->queue.effects.choose_production = [&] { chose = true; };
            if (step == Step::delayed_death) check(unit->operations.delayed_death, "death signal");
            if (step == Step::remove_sight) {
                check(unit->operations.location.IsValid(), "sight before invalidation");
                check(grants.occupants.GetUnits(unit->operations.location).empty(),
                      "sight after removal");
            }
        };
        gameplay.Initialize(3017048674u);
        gameplay.calls = 601;
        gameplay.SetSynchronous(true);
    }

    GameCore::Map::Plot::CityAttributes& tile(PlotCoord p) { return w.plots.at(map.GetPlot(p)->index); }
    init::GrantPlayer& roster() { return grants.players.at(0); }
    GameCore::Unit::Instance& unit() { return roster().units.at(context.unit_id); }
    GameCore::Unit::Operations::Manager manager() {
        return {roster().movement.units.at(context.unit_id), unit().operations, &cache, context, *this};
    }
    void Run(init::Step, Id, Id) override {}
    bool AIActive() const override { return false; }
    std::uint32_t ComponentCount() const override { return 0; }
    Id EngineLocalPlayer() const override { return 0; }
    Id HistoricalAgenda(Id) const override { return -1; }
    void SelectRandomAgendas(const init::RandomAgenda&, Id) override {}
    init::Script ResolveScriptPath() override { return init::Script::lua; }
    bool GenerateRandomMap() override { return true; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(init::Error, Hash) override { throw std::runtime_error("setup"); }
    void Send(Simulation::Movement::Event) override {}
    bool CanTrain(Hash, Id) override { return false; }
    bool CanConstruct(Hash, Id) override { return false; }
    Id PurchaseCost(Hash, Simulation::Religion::FaithItem, Id, Id) override { return 0; }
    void NotifyPurchase(Id, Simulation::Religion::FaithItem, Id) override {}
    void Notify(Id, Simulation::Religion::FaithNotice) override {}
    void PurchaseSignal(Id, Id, Id) override {}
    void BalanceSignal(Id, Id) override {}
    void Report(Id, Simulation::Religion::FaithReport) override {}
    void GiveFreeTokenToPlayer(Id, Id) override {}
    void CityChangedReligion(GameCore::City::Religion&, Id, Id) override {}
    void ReportReligion(const GameCore::City::Religion&, Id) override {}
    void PlayerSignal(Id, Id, Id) override {}
    void SetHasCityConvertedBy(Id, Id, const GameCore::City::Religion&) override {}
    void ReportFollowers(const GameCore::City::Religion&) override {}
    bool ReligiousAlliance(Id, Id) const override { return false; }
    Id TradePressure(const GameCore::City::Religion&, const GameCore::City::Religion&, Id, bool) const override {
        return 0;
    }
    std::optional<bool> CanStartOperation(Id, Id, Id) override { return true; }
    void Send(Id, Hash, ops::Event event) override { events.push_back(event); }
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(Id) override {}
};

void test_rules() {
    Fixture f;
    auto& w = f.w;
    f.config.start_era = 7;
    check(w.GetStartingCapitalPopulation() == 1 && w.GetStartingOtherPopulation() == 1 &&
          w.GetStartingCapitalHousing() == 1 && w.GetStartingOtherHousing() == 1 &&
          !w.GetStartingCapitalAmenities() && !w.GetStartingOtherAmenities() && !w.GetNumTiles(),
          "missing era defaults");
    f.config.start_era = ancient;
    w.eras[0] = {2, 3, 4, 5, 6, 7, 8};
    check(w.GetStartingCapitalPopulation() == 2 && w.GetStartingOtherPopulation() == 3 &&
          w.GetStartingCapitalHousing() == 4 && w.GetStartingOtherHousing() == 5 &&
          w.GetStartingCapitalAmenities() == 6 && w.GetStartingOtherAmenities() == 7 &&
          w.GetNumTiles() == 8, "configured era");
    w.eras.clear();
    auto& start = f.config.start_eras.emplace_back(ancient, -4000);
    start.starting_population_capital = 3;
    start.starting_population_other_cities = 4;
    start.starting_housing_capital = 5;
    start.starting_housing_other_cities = 6;
    start.starting_amenities_capital = 7;
    start.starting_amenities_other_cities = 8;
    start.tiles = 9;
    check(w.GetStartingCapitalPopulation() == 3 && w.GetStartingOtherPopulation() == 4 &&
          w.GetStartingCapitalHousing() == 5 && w.GetStartingOtherHousing() == 6 &&
          w.GetStartingCapitalAmenities() == 7 && w.GetStartingOtherAmenities() == 8 &&
          w.GetNumTiles() == 9, "live start-era catalog");
    f.config.start_eras.clear();
    w.eras[0] = {2, 3, 4, 5, 6, 7, 8};
    GameCore::City::Instance scratch{{0, 4}, f.roster().religion};
    f.game.SetCurrentGameTurn(14);
    w.Initialize(scratch, {});
    check(scratch.founded == 14 && !scratch.identity.location.IsValid() &&
          scratch.faith.parent == &scratch.view && scratch.city.population == 0, "initialize");
    scratch.ChangeHousingFromStartingEraModifier(7);
    scratch.ChangeHousingFromStartingEraModifier(-2);
    scratch.ChangeAmenitiesFromStartingEra(-1);
    check(scratch.growth.housing.starting_era == 5 && scratch.growth.amenities.starting_era == -1,
          "era modifiers");
    check(!w.CanSetOriginalCapital(-1) && w.CanSetOriginalCapital(0), "capital permitted");
    auto* captured = w.Create(1, {0, false, true, 13, 2});
    check(captured->key == WorkerCityID{1, first} && captured->identity.original_owner == 0 &&
          captured->founded == 2 && captured->transfer == 13, "unplaced creation");
    check(w.GetOriginalCapitalCity(0) == captured && !w.CanSetOriginalCapital(0) &&
          !w.GetOriginalCapitalCity(1), "captured original capital");
    w.players[0].modified_tiles = 3;
    check(w.GetNumStartingPlots(nullptr) == 0 && w.GetNumStartingPlots(&scratch) == 17 &&
          w.GetNumStartingPlots(captured) == 0, "starting tiles by level");
}

void test_instance_events() {
    Fixture f;
    auto& w = f.w;
    auto& city = *w.Create(0, {});
    check(city.GetComponentID() == GameCore::Player::ComponentID{GameCore::PlayerTypes(0), first, GameCore::Player::ComponentID::CITY} &&
          city.archive_id == city.GetComponentID().GetBits(), "creation assigns archive bits");
    check(city.IsHuman(f.game) && !city.IsAI(f.game) && !city.IsCityState(f.game),
          "city reads its player's configuration");
    f.config.slots[0].SetAsAI();
    f.config.slots[0].level = Simulation::Religion::minor_level;
    check(!city.IsHuman(f.game) && city.IsAI(f.game) && city.IsCityState(f.game),
          "control and civilization level are live");
    check(!IsGameStateLocked(f.game) && !city.IsStateLocked(f.game), "no game locks");
    f.game.game_state_locks = 0x80000000u;
    check(IsGameStateLocked(f.game) && city.IsStateLocked(f.game), "any nonzero lock count");

    std::string trace;
    w.dispatch = [&](Step step, GameCore::City::Instance* current, GameCore::Unit::Instance*, Id) {
        check(current == &city, "signal subject");
        if (step == Step::renamed) {
            check(city.name == "West" || city.name == "East", "name assigned before signal");
            trace += 'N';
            if (city.name == "East") city.identity.location = init::invalid;
        } else if (step == Step::capital_changed) {
            trace += city.original_capital ? 'Y' : 'n';
        }
    };
    w.city_report = [&](Hash event, GameCore::Player::ComponentID target) {
        check(target == city.GetComponentID(), "city report key");
        if (event == 0xd4820ab3) trace += 'R';
        else if (event == 0x7bbbe6e0) trace += 'C';
        else throw std::runtime_error("unexpected city report");
    };
    w.SetName(city, "North");
    check(trace.empty() && city.name == "North", "unplaced first name");
    city.identity.location = center;
    w.SetName(city, "North");
    w.SetName(city, "West");
    w.SetName(city, "East");
    check(trace == "RNRN", "same name reports, changed name checks location after signal");
    w.SetAsOriginalCapital(city, true);
    w.SetAsOriginalCapital(city, true);
    w.SetAsOriginalCapital(city, false);
    check(trace == "RNRNYCYCnC" && !city.original_capital && !city.IsCapital(),
          "original-capital signal and report even for repeated writes");
    city.identity.location = center;
    w.SetAsCapital(city, true);
    w.SetAsCapital(city, true);
    check(trace == "RNRNYCYCnCnC" && city.IsCapital() && f.gameplay.calls == 601,
          "ordinary capital uses the same signal and report on changes only");
}

void test_component_construction() {
    IInstance base;
    check(base.key == WorkerCityID{0, UINT32_MAX} && base.identity.location == PlotCoord::Default() &&
          !base.identity.owner && !base.identity.original_owner && base.properties.empty() &&
          base.attributes.empty() && base.attribute_arrays.empty(), "unassigned city interface");
    CInstance concrete;
    check(!concrete.queue.effects.delayed_death && concrete.key == base.key, "city starts alive");
    std::optional<CityYields> rates;
    int amenity = 0;
    GameCore::City::Resources resources{base.key, rates, amenity};
    check(!resources.parent && &resources.city == &base.key && &resources.rates == &rates &&
          resources.terrain_modifiers.empty() && resources.specific_modifiers.empty() &&
          resources.by_type.values.empty() && resources.by_count.values.empty() &&
          !resources.extra && !resources.diversity_bonus && !resources.harvest_bonus,
          "uninitialized resource lists and modifiers");
    GameCore::Rules::Placement::ExpelOptions options;
    const GameCore::Player::ComponentID target{GameCore::PlayerTypes(2), 0x80000005u, GameCore::Player::ComponentID::GAME};
    options.SetExpeller(target);
    options.SetFailureAction(1);
    check(options.expeller == target && options.mode == 1 && options.filter == -1 &&
          !options.reason && options.expelled.GetID() == UINT32_MAX, "independent expulsion options");
}

void test_city_archive() {
    struct Sync : ArchiveSync {
        std::vector<std::string_view> registered, released;
        std::uint64_t id = 0;
        int attached = 0, detached = 0;
        std::string_view reject;
        void Attach(FAutoArchive& a) override {
            check(a.owner && a.variables.empty() &&
                  (a.getHeader().m_typeName == "City" || (a.getHeader().m_typeName == "City::CulturalIdentity" && registered.size() == 72)),
                  "attach each archive before its fields, with identity immediately before power");
            ++attached;
        }
        void Register(FAutoArchive& a, const FAutoArchive::Variable& v) override {
            check(!a.getHeader().m_priority && !a.debug_full_payload_delta_union && !v.dirty && v.value,
                  "registration precedes component edits and archive configuration");
            if (v.name == reject) throw std::runtime_error("registration rejected");
            registered.push_back(v.name);
        }
        void SetID(FAutoArchive& a) override { id = a.GetID(); }
        void Release(FAutoArchive&, const FAutoArchive::Variable& v) noexcept override {
            released.push_back(v.name);
        }
        void Detach(FAutoArchive&) noexcept override { ++detached; }
    } sync;
    Fixture f;
    f.w.city_sync = &sync;
    auto& faith = f.roster().religion;
    const CityConstruction context{.world = &f.w};
    {
        GameCore::City::Instance city{{0, first}, faith, context};
        check(&city.GetAutoArchive() == &city.archive, "city returns its own archive");
        const auto& fields = city.archive.variables;
        check(sync.attached == 2 && !sync.detached && sync.registered.size() == 87 &&
              fields.size() == 73 && sync.registered[72] == "m_xLoyalty" &&
              sync.registered[85] == "m_xExtraIdentityPerTurnPerCitizen" &&
              fields.front().name == "m_id" && fields[6].name == "m_bDelayedDeath" &&
              fields[7].name == "m_eOwnerBeforeOccupation" && fields[48].value == &city.gold &&
              fields[57].value == &city.GetTrade() && fields[58].value == &city.queue && fields.back().value == &city.turn.power &&
              city.archive.getHeader().m_priority == 2 && city.archive.debug_full_payload_delta_union,
              "ordered base and concrete fields, header priority and debug delta union");
        for (std::size_t i = 0; i < fields.size(); ++i)
            check(fields[i].dirty == ((i >= 48 && i <= 58) || i == 72), "only the twelve edited components are dirty");
        city.SetComponentID(0, first);
        check(sync.id == city.GetComponentID().GetBits() && fields[0].dirty && fields[2].dirty,
              "both component assignments mark their fields before archive publication");
        city.queue.entries.push_back({{ProductionKind::project, 0}});
        bool queue_released = false;
        city.queue.effects.report = [&](QueueChange change) {
            if (change != QueueChange::cleared) return;
            queue_released = sync.released.back() == "m_kBuildQueue" &&
                             fields.back().name == "m_kTrade" && sync.detached == 1;
        };
        ReleaseCity(city);
        check(queue_released && fields.empty() && city.identity.archive.variables.empty() && sync.detached == 2 &&
              std::equal(sync.registered.begin(), sync.registered.end(), sync.released.rbegin(), sync.released.rend()) &&
              !city.ResetArchiveVariable("m_kGold"), "reverse archive release surrounds the queue destructor");
    }
    check(sync.detached == 2, "ordinary destruction after gameplay release does not detach twice");
    const auto reject = [&](std::string_view field, std::size_t count, int archives) {
        sync.reject = field;
        sync.registered.clear();
        sync.released.clear();
        bool rejected = false;
        try { GameCore::City::Instance city{{0, first}, faith, context}; }
        catch (const std::runtime_error& e) { rejected = std::string_view(e.what()) == "registration rejected"; }
        check(rejected && sync.attached == archives && sync.detached == archives && sync.registered.size() == count &&
              std::equal(sync.registered.begin(), sync.registered.end(), sync.released.rbegin(), sync.released.rend()) &&
              f.game.GetSignals().resource_traded.Empty() && f.gameplay.calls == 601 && !f.map_random.calls,
              "failed registration releases only completed fields and uses no RNG");
    };
    reject("m_kGrowth", 49, 3);
    reject("m_kTrade", 57, 4);
    reject("m_kBuildQueue", 58, 5);
    reject("m_eTransferTo", 80, 7);
    reject("m_kPower", 86, 9);
}

void test_city_construction() {
    Fixture f;
    GameCore::AI::ValueManager defs{{0, 4, 2, 3, 1, 5}};
    defs.yields.resize(7);
    defs.districts.resize(2);
    defs.terrains.resize(3);
    defs.resources.resize(4);
    GameCore::Map::Improvement::Yields rules{f.map, defs};
    auto& signals = f.game.GetSignals();
    auto& faith = f.roster().religion;
    const UnitBuildingPrerequisite prerequisites[]{{1, 6}};
    CityConstruction context{&f.w, &rules, {2, 3, 2, 1, 5}, prerequisites, 7, 83};
    const auto unused = [&] {
        return signals.resource_traded.Empty() && signals.gave_influence_token.Empty() &&
               signals.great_person_activated.Empty();
    };
    check(unused(), "no city listeners before construction");
    {
        GameCore::City::Instance city{{0, init::none}, faith, context};
        check(!city.GetLocation().IsValid() && !city.archive_id && !city.IsCapital() &&
              !city.original_capital && !city.IsDelayedDeath() && !city.identity.occupied &&
              !city.identity.owner_before_occupation && !city.identity.liberator &&
              !city.transfer && !city.founded && city.last_barbarian_invasion == -1 &&
              !city.city.population && !city.turn.combat.attacks_per_turn && !city.max_unit_level &&
              !city.settler_consume_pop && !city.has_city_build_ai && city.city_build_ai_id == init::none &&
              city.controller_id == init::none && !city.GetModifierObject(),
              "constructor defaults before component assignment and concrete initialization");
        check(&city.EditBuildQueue() == &city.GetBuildQueue() && &city.EditDistricts() == &city.GetDistricts() &&
              &city.EditReligion() == &city.GetReligion() && &city.EditTrade() == &city.GetTrade() &&
              &city.EditPower() == &city.GetPower() && &city.EditCulturalIdentity() == &city.GetCulturalIdentity() &&
              !city.EditDistrict(), "editors share city state before center creation");
        check(city.districts.parent == &city && city.districts.world == &f.w &&
              city.gold.record == &city && city.city.growth.parent == &city &&
              city.turn_manager.m_pCity == &city && city.events.parent == &city &&
              city.turn.combat.parent == &city && &city.GetTrade().GetCity() == &city &&
              city.citizens.parent == &city && city.turn.culture.parent == &city &&
              city.resources.parent == &city && city.queue.parent == &city &&
              city.buildings.parent == &city && city.faith.parent == &city.view &&
              &city.view.owner == &faith && &city.identity.city == &city.city &&
              city.turn.power.parent == &city, "component parents share the new record");
        check(city.gold.unit_discount.size() == 3 && city.gold.district_discount.size() == 2 &&
              city.gold.terrain_modifiers.size() == 3 && city.gold.building_discount.size() == 2 &&
              city.GetTrade().m_axYieldPerMajorTradePartner.size() == 7 && city.citizens.focus.size() == 7 &&
              city.citizens.plots.size() == 37 && city.resources.by_count.values.size() == 7 &&
              city.resources.specific_modifiers.size() == 4 && city.queue.units_q8.size() == 3 &&
              city.queue.production_yield == PurchaseYield(4) && city.queue.projects_q8.size() == 1 &&
              city.queue.valid_wonder_features.size() == 5 && city.buildings.entries.size() == 2 &&
              city.buildings.entries[1].units_supported == 6 && city.identity.loyalty_q8 == 83 * 256 &&
              !city.yields->project && city.per_unit.empty(), "definition sizes, loyalty and prerequisite before Initialize");
        check(!signals.resource_traded.Empty() && !signals.gave_influence_token.Empty() &&
              !signals.great_person_activated.Empty() && !city.subscriptions[2], "three live game listeners");
    }
    check(unused(), "discarding an unpublished record releases all listeners");
    const UnitBuildingPrerequisite invalid[]{{2, 1}};
    context.prerequisites = invalid;
    auto& roster = f.w.players[0];
    roster.AddBlock();
    const auto slots = roster.cities.Slots().FreeIndices();
    bool rejected = false;
    try { (void)roster.Add(0, faith, context); }
    catch (const std::out_of_range&) { rejected = true; }
    check(rejected && !roster.Size() && !roster.cities.Slots().Generation() && slots == roster.cities.Slots().FreeIndices() && unused(),
          "invalid local prerequisite unwinds the event handle and leaves the slot available");
    check(f.gameplay.seed == 3017048674u && f.gameplay.calls == 601 && !f.map_random.calls,
          "constructing or rejecting a city uses no RNG");
}

void test_city_subscriptions() {
    Fixture f;
    auto& original = f.game.GetSignals();
    GameCore::Game::Signals replacement;
    GameCore::City::Instance detached{{0, 1}, f.roster().religion};
    bool rejected = false;
    try { detached.SubscribeToSignals(&replacement); }
    catch (const std::logic_error&) { rejected = true; }
    check(rejected && replacement.gave_influence_token.Empty() && replacement.great_person_activated.Empty(),
          "local subscription needs a world binding");
    auto& city = *f.w.Create(0, {});
    city.SubscribeToSignals(nullptr);
    check(!original.gave_influence_token.Empty() && !original.great_person_activated.Empty(),
          "absent game preserves existing subscriptions");
    city.SubscribeToSignals(&replacement);
    check(original.gave_influence_token.Empty() && original.great_person_activated.Empty() &&
          !original.resource_traded.Empty() && !replacement.gave_influence_token.Empty() &&
          !replacement.great_person_activated.Empty(), "instance handles rebind independently of events");
    city.turn.culture.expended_person_tiles = 1;
    auto& unit = f.unit();
    f.tile(unit.operations.location).purchased = city.key;
    replacement.great_person_activated.Emit(nullptr, 1);
    original.great_person_activated.Emit(&unit, 1);
    check(!f.queries, "null unit and disconnected signal do not reach culture");
    replacement.great_person_activated.Emit(&unit, 1);
    check(f.queries == 1, "live listener reads the current tile modifier and owner");
    f.w.players.at(0).Remove(city.GetID());
    replacement.great_person_activated.Emit(&unit, 1);
    check(replacement.gave_influence_token.Empty() && replacement.great_person_activated.Empty() &&
          original.resource_traded.Empty() && f.queries == 1 && f.gameplay.calls == 601 &&
          f.gameplay.seed == 3017048674u && !f.map_random.calls, "ordinary removal releases both handles");
}

void test_initialize() {
    Fixture f;
    auto& w = f.w;
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    defs.yields.resize(7);
    GameCore::Map::Improvement::Yields rules{f.map, defs};
    w.BindPlotYields(rules);
    CityTransfer::World transfers{w};
    transfers.RefreshViews();
    auto& city = *w.Create(0, {2, false, true, 8, 14});
    auto& activation = transfers.state(city).activation;
    activation.just_conquered_from = activation.just_rebelled_from = 3;
    CityTransfer::SetTurnCityFounded(city, INT32_MIN);
    check(CityTransfer::GetTurnCityFounded(city) == INT32_MIN && f.gameplay.calls == 601 &&
          !f.map_random.calls, "the founding turn setter stores raw signed turns without a fallback");
    CityTransfer::SetTurnCityFounded(city, 14);
    city.name = "Old";
    city.EditDynamicProperties()[4].Set(22);
    city.attributes[4].Set(12);
    city.identity.owner_before_occupation = city.identity.liberator = 1;
    city.identity.location = city.view.location = center;
    city.city.population = 8;
    city.city.growth.food_q8 = 75;
    city.queue.units_q8[0] = 256;
    city.last_barbarian_invasion = city.wonder_envoys = 5;
    city.last_warmonger_penalty.fill(4);
    city.max_unit_level = city.unit_experience_q8 = 9;
    city.turn.combat.attacks_per_turn = city.great_person_bonus_percent = 3;
    city.settler_consume_pop = false;
    city.population_unit_created = {4};
    city.espionage_defense = city.prevent_bypass = city.prevent_melee = 1;
    city.turn.SetProjectProduction(true);
    city.growth.housing.housing_per_district = 2;
    auto& state = city.plot_state;
    state.terrain_modifiers.resize(1);
    state.valid_terrains.resize(1);
    state.class_modifiers.resize(1);
    city.AddImprovementAdjacencyBonus(GameCore::DistrictTypes(0), GameCore::ImprovementTypes(1),
        GameCore::YieldTypes(2), 1, 3, "LOC_OLD_BONUS");
    state.per_flood = {3};
    state.per_flood_fallback = 4;
    state.allowed_improvements = {7};
    rules.cities.push_back(state);
    auto& yields = *city.yields;
    yields.cache.assign(2, 75);
    yields.project = 44;
    city.AddYieldPerTerrainType(GameCore::TerrainTypes(2), GameCore::YieldTypes(0), GameCore::FixedPoint::FromRaw(128));
    yields.happiness_modifiers.resize(1);
    auto& food = yields.effects.front();
    food.change = food.modifier_percent = food.follower_percent = food.per_title_percent_q8 = 1;
    food.extra_per_population_q8 = food.per_district = food.from_faith_percent = 2;
    food.regional_stacking = food.project_q8 = food.powered_row_bonus = 3;
    food.great_works = 8;
    city.per_wonder = city.per_building = city.per_unit = city.per_terrain_class = {1};
    const std::vector<Id> zeros(7);
    f.game.SetCurrentGameTurn(20);
    w.create_city_build_ai = [&](GameCore::City::Instance& current, bool loading) {
        check(&current == &city && !loading && current.name.empty() && current.transfer == 99 &&
              current.identity.owner_before_occupation == 0 && current.identity.liberator == -1 &&
              activation.just_conquered_from == -1 && activation.just_rebelled_from == -1 &&
              current.last_barbarian_invasion == -1 && !current.wonder_envoys &&
              current.founded == 14 && current.last_warmonger_penalty.back() == 4,
              "component initializer sees reset owners before founding turn and penalties");
        f.game.SetCurrentGameTurn(21);
        return std::optional<Hash>{47};
    };
    w.Initialize(city, {4, false, false, 99, -2, "Later"});
    check(city.GetDynamicProperties().at(4).AsInt() == 22 && city.attributes.at(4).AsInt() == 12 &&
          city.GetGold().rates == &yields && city.GetResources().rates->religion == &city.GetReligion(),
          "concrete initialization bypasses base map clearing and binds live components");
    check(city.has_city_build_ai && city.city_build_ai_id == 47 && city.founded == 21 &&
          city.last_warmonger_penalty == std::array<Id, 64>{} && city.original_capital &&
          city.identity.original_owner == 2 && !city.identity.location.IsValid() &&
          !city.view.location.IsValid() && !city.city.population && city.city.growth.food_q8 == 75 &&
          city.queue.units_q8[0] == 256, "owner, capital and component progress preserved");
    check(city.max_unit_level == 2 && !city.unit_experience_q8 && city.turn.combat.attacks_per_turn == 1 &&
          !city.great_person_bonus_percent && city.settler_consume_pop &&
          city.population_unit_created == std::vector<Id>(22) && !city.espionage_defense &&
          !city.turn.GetProjectProduction() && !city.prevent_bypass && !city.prevent_melee &&
          !city.growth.housing.housing_per_district, "modifier and defense defaults");
    check(yields.cache == std::vector<std::optional<Id>>(7) && yields.project == init::none &&
          yields.terrain_yields.empty() && yields.happiness_modifiers.empty() &&
          !food.change && !food.modifier_percent && !food.follower_percent && !food.per_title_percent_q8 &&
          !food.extra_per_population_q8 && !food.per_district && !food.from_faith_percent &&
          !food.regional_stacking && !food.project_q8 && !food.powered_row_bonus && food.great_works == 8 &&
          city.per_wonder == zeros && city.per_building == zeros && city.per_unit == zeros &&
          city.per_terrain_class == zeros, "cache and yield lists use definition count");
    for (const auto* view : {&state, &rules.cities.front()}) {
        check(view->terrain_modifiers.empty() && view->valid_terrains.empty() &&
              view->class_modifiers.empty() && view->dynamic_adjacency.empty() &&
              view->per_flood == zeros && !view->per_flood_fallback && view->allowed_improvements.empty(),
              "reset city terrain, improvement, adjacency and flood lists");
    }
    w.create_city_build_ai = [](GameCore::City::Instance&, bool) { return std::nullopt; };
    w.Initialize(city, {.founded = 0});
    check(!city.has_city_build_ai && city.city_build_ai_id == init::none && !city.founded &&
          f.gameplay.calls == 601, "missing component and explicit turn zero");
}

void test_city_events() {
    Fixture f;
    auto& traded = f.game.GetSignals().resource_traded;
    check(traded.Empty() && !f.w.Create(0, {}, init::invalid, false) && traded.Empty() &&
          f.game.GetSignals().gave_influence_token.Empty() && f.game.GetSignals().great_person_activated.Empty(),
          "failed placement disconnects all three listeners");
    auto& city = *f.w.Create(0, {});
    check(!traded.Empty() && city.events.parent == &city, "new city subscribes to the game");
    city.EditGrowth().food_q8 = 18;
    city.city.population = 3;
    city.events.OnResourceTraded(4, {1, 22}, city.key);
    traded.Emit(4, city.key, {1, 22});
    check(city.city.population == 3 && city.GetGrowth().GetFood() == 18 && f.gameplay.calls == 601,
          "trade callback changes neither growth nor gameplay RNG");
    GameCore::Game::Signals other;
    std::optional<GameCore::City::EventManager> listener{std::in_place};
    listener->Uninitialize();
    check(!listener->parent && other.resource_traded.Empty() && !traded.Empty(),
          "new handle is empty and independent of the live city");
    listener->Initialize(city, other);
    check(!other.resource_traded.Empty(), "separate event manager subscribed");
    listener.reset();
    check(other.resource_traded.Empty() && !traded.Empty() && f.gameplay.calls == 601 &&
          !f.map_random.calls, "destroying an event manager releases only its own resource listener");
    city.events.Initialize(city, other);
    check(traded.Empty() && !other.resource_traded.Empty(), "rebind disconnects the old signal");
    city.events.Uninitialize();
    city.events.Uninitialize();
    check(other.resource_traded.Empty() && city.events.parent == &city, "disconnect preserves the parent");
    city.events.Initialize(city, f.game.GetSignals());
    auto& second_city = *f.w.Create(0, {});
    f.w.players.at(0).Remove(city.GetID());
    check(!traded.Empty(), "one subscription remains");
    f.w.players.at(0).Remove(second_city.GetID());
    check(traded.Empty(), "removal disconnects the final subscription");
}

void test_district_owner() {
    Fixture f;
    auto& w = f.w;
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    GameCore::Map::Improvement::Yields rules{f.map, defs};
    w.BindPlotYields(rules);
    PlotYield::DistrictState district{0};
    DistrictWork work{district, 9};
    auto& plot = rules.plots[9];
    auto& player = f.game.players[2];
    player.id = 2;
    auto& slot = f.config.slots[2];
    check(slot.GetCivilizationAdjective().empty() && w.GetOwnerCivilizationAdjective(nullptr) ==
          "Unknown Owner" && w.GetOwnerCivilizationAdjective(&work) == "Unknown Owner", "absent owner");
    plot.owner = 2;
    f.processor.players[2].valid = false;
    slot.civilization_adjective = "Riverine";
    check(w.GetOwnerCivilizationAdjective(&work) == "Unknown Owner", "unmapped player");
    f.processor.players[2].valid = true;
    check(player.GetCivilizationAdjective(f.config) == "Riverine" &&
          w.GetOwnerCivilizationAdjective(&work) == "Riverine", "owner configuration lookup");
    slot.civilization_adjective.clear();
    check(w.GetOwnerCivilizationAdjective(&work).empty(), "known owner lacks adjective");
    plot.owner = 64;
    f.game.scratch_turn.valid = true;
    f.game.scratch_player.id = 64;
    f.config.fallback.civilization_adjective = "Shared";
    check(w.GetOwnerCivilizationAdjective(&work) == "Shared", "scratch player uses configuration fallback");
    plot.owner = 65;
    check(w.GetOwnerCivilizationAdjective(&work) == "Unknown Owner", "out of range player");
}

void test_city_slots() {
    Fixture f;
    Player fresh(&f.game.players[0]);
    check(&fresh.GetPlayer() == &f.game.players[0] && !fresh.Capacity() && !fresh.Size() &&
          !fresh.GetPeakCities() && !fresh.HasCitiesFreshWaterHousingBonus() &&
          fresh.home_continent == -1 && !fresh.extra_off_continent && fresh.continents.empty(),
          "city manager retains its player before slot allocation");
    auto& w = f.w;
    auto& player = w.players[0];
    player.AddBlock();
    check(player.Capacity() == 8 && player.FreeSize() == 8 && !player.BeginFreeEntryIndex(),
          "first block has eight ascending slots");
    auto& faith = f.roster().religion;
    for (Hash i = 0; i < 9; ++i) {
        const auto* city = player.Add(0, faith);
        check(city && city->key.id == ((i + 1) << 16 | i), "allocation across blocks");
    }
    check(player.Capacity() == 16, "second block appended");
    player.Remove(0xeeee0002);
    player.Remove(0xeeee0002);
    player.Remove(0xffffff00);
    player.Remove(0x00010000);
    check(player.cities.size() == 7 && player.Add(0, faith)->key.id == 0x000a0000 &&
          player.Add(0, faith)->key.id == 0x000b0002, "stale generation removal, newest free slot first");
    player.cities.Slots().Generation() = 0xffff0000;
    check(player.Add(0, faith)->key.id == 9, "full generation wraps");
    RecycledIDContainer<unsigned, 8, 3> exhausted;
    for (unsigned i = 0; i < 8; ++i) check(exhausted.Add(nullptr) != UINT32_MAX, "fill a small block");
    const auto generation = exhausted.Generation();
    check(exhausted.Add(nullptr) == UINT32_MAX && exhausted.Generation() == generation,
          "slot exhaustion leaves generation alone");

    Fixture placed;
    auto& game = placed.w;
    game.Create(0, {});
    game.Create(0, {});
    auto& order = placed.game.players.at(0).city_order;
    game.players.at(0).Remove(first);
    std::erase(order, static_cast<Id>(first));
    const auto* replacement = game.Create(0, {});
    check(replacement->key.id == 0x30000 && order == std::vector<Id>{0x30000, next} &&
          game.players.at(0).peak == 2, "replacement inserted in slot order with unchanged peak");
    game.players.at(0).cities.at(next).original_capital = true;
    game.players.at(0).cities.at(replacement->key.id).original_capital = true;
    check(game.GetOriginalCapitalCity(0) == replacement, "capital traversal follows recycled slots");
    check(!game.Create(0, {}, init::invalid, false) && game.Create(0, {})->key.id == 0x50002,
          "failed placement releases slot but consumes generation");
}

void test_location() {
    Fixture f;
    auto& w = f.w;
    f.game.map = nullptr;
    check(!w.IsValidFoundLocation(0, center), "missing map");
    f.game.map = &f.map;
    check(!w.IsValidFoundLocation(0, 4, -1) && w.IsValidFoundLocation(-1, center), "bounds");
    auto& tile = f.tile(center);
    tile.owner = 0;
    check(!w.IsValidFoundLocation(-1, center) && !w.IsValidFoundLocation(1, center) &&
          w.IsValidFoundLocation(0, center), "owner");
    tile.district = 0;
    check(!w.IsValidFoundLocation(0, center), "district");
    tile.district = -1;
    tile.impassable = true;
    check(!w.IsValidFoundLocation(0, center), "impassable");
    tile.impassable = false;
    tile.water = true;
    check(!w.IsValidFoundLocation(0, center), "water");
    tile.water = false;
    tile.feature = 1;
    w.features[1] = {false, true};
    check(!w.IsValidFoundLocation(0, center), "feature");
    w.features[1].settlement = true;
    auto& other = f.tile({15, 11});
    other.city = true;
    const auto& p = *f.map.GetPlot(center);
    check(!w.FindCityWithinMinimumDistanceToCity(p) && !w.IsValidFoundLocation(0, center),
          "second scan catches missing ID");
    other.purchased = WorkerCityID{1, next};
    check(w.FindCityWithinMinimumDistanceToCity(p) == other.purchased, "first nearby ID");
    other.landmass = 8;
    check(w.IsValidFoundLocation(0, center), "distinct landmass outer ring");
    f.tile({16, 11}) = other;
    check(!w.IsValidFoundLocation(0, center), "distinct landmass inner ring");
    auto* city = w.Create(0, {});
    check(!w.IsValidLocation(*city, 18, 11) && w.IsValidLocation(*city, 0, 11), "new placement");
    f.tile({42, 11}).city = true;
    check(!w.IsValidFoundLocation(0, 0, 11), "wrapped adjacency");
    city->identity.location = center;
    check(!w.IsValidLocation(*city, 30, 11), "already placed");
    std::vector<PlotCoord> visited;
    w.EnumerateCityMinimumDistancePlots(city, [&](auto* q) { visited.push_back(q->location); });
    check(visited.size() == 36 && visited.front() == PlotCoord{16, 12} &&
          std::ranges::find(visited, PlotCoord{16, 11}) != visited.end(), "minimum range order");
}

void test_border_effects() {
    Test::CityProductionFixture f;
    auto& city = f.city;
    auto& culture = city.turn.culture;
    BorderExpansion border{f.map, f.gameplay, true, true, true, 50};
    border.culture_yield_q8 = [] { return 256; };
    border.buyable_plots = [] { return std::vector<Id>{}; };
    auto change = Test::CreateAmount<GameEffects::Effects::AdjustBorderExpansion>(f, "25.49609375");
    check(Test::ApplyAmount(f, change, "m_kCulture") &&
          culture.GetBorderExpansionModifier() == 25, "whole percentage from Q8 Amount");
    auto stop = Test::CreateAmount<GameEffects::Effects::NoCultureBorderExpansion>(f, nullptr);
    check(Test::ApplyAmount(f, stop, "m_kCulture") && stop->Apply(f.subject, 0), "disable cultural annexation");
    const auto calls = f.gameplay.calls;
    culture.DoBorderExpansion(border, f.grants.economic);
    check(!culture.stored_q8 && Test::RemoveAmount(f, stop, "m_kCulture") && !culture.GetNoCultureBorderExpansion(),
          "gate skips culture and removal clears even after repeated applications");
    culture.DoBorderExpansion(border, f.grants.economic);
    check(culture.stored_q8 == 320 && Test::RemoveAmount(f, change, "m_kCulture") && !culture.GetBorderExpansionModifier(),
          "live border modifier applies to the culture gain");
    f.definition->arguments = {{"Amount", "-0.00390625"}};
    check(change->Initialize(f.params) && change->Apply(f.subject, 0) &&
          culture.GetBorderExpansionModifier() == -1 && change->Remove(f.subject, 0), "negative amount");
    f.definition->arguments.clear();
    check(change->Initialize(f.params) && change->Apply(f.subject, 0) &&
          !culture.GetBorderExpansionModifier() && f.gameplay.calls == calls,
          "negative fractional amount, inverse and missing argument");
}

void test_preview() {
    Fixture f;
    auto manager = f.manager();
    auto& p = f.w.players[0];
    auto& h = f.handler;
    check(h.hash == 0x5733ac6c && GameCore::Unit::Operations::FoundCity::GetOperationHash() == h.hash, "handler");
    Test::GrantAmountFixture live{f, f.w};
    Simulation::Test::CheckBoolean<GameEffects::Effects::AdjustDisableSettling>(
        live, live.recipient, "Disabled", false, [&] { return f.roster().IsSettlingDisabled(); });
    auto effect = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustDisableSettling>(live, "true", "Disabled");
    check(effect->Apply(live.recipient, 0) && !h.CanStart(manager, {}, center, true), "disabled");
    check(effect->Remove(live.recipient, 0) && !f.roster().IsSettlingDisabled(), "settling restored");
    f.unit().type = -1;
    check(!h.CanStart(manager, {}, center, false), "missing type");
    f.unit().type = 21;
    check(!h.CanStart(manager, {}, center, true), "warrior");
    f.unit().type = 0;
    manager.unit.remaining_q8 = 0;
    check(!h.CanStart(manager, {}, center, true), "out of moves");
    manager.unit.remaining_q8 = 1;
    check(!h.CanStart(manager, {}, {}, false), "missing plot");
    f.tile(center).feature = 3;
    f.w.features[3] = {false, true};
    check(!h.CanStart(manager, {}, center, false) && f.results.empty(), "rejected feature");
    check(h.CanStart(manager, {}, center, true) && f.results.at(0x947248c1) == 3, "preview");
    f.results.clear();
    f.w.features[3] = {true, false};
    check(h.CanStart(manager, {}, center, false) && f.results.empty(), "retained feature");
    f.tile(center).water = true;
    manager.unit.remaining_q8 = 512;
    check(manager.Execute(ops::Request{{command}}) == ops::Result::rejected_removed &&
          !manager.operations.delayed_death && manager.operations.location == center &&
          f.tile(center).feature == 3 && f.steps.empty() && p.cities.empty() &&
          f.gameplay.calls == 601, "rejected command leaves game intact");
}

void test_opening() {
    Fixture f;
    const UnitOperations::Definitions definitions{{{ops::skip_hash}, {GameCore::Unit::Operations::FoundCity::GetOperationHash()}}};
    UnitOperations::Registry registry{definitions};
    ops::Request request{{command, 7, std::make_shared<GameCore::SharedParameters::SingleLocation>(), 43}, true, true};
    std::weak_ptr<ops::Parameters> previous = request.parameters;
    check(GameCore::Unit::Operations::FoundCity::GetOperationType(registry) == -1 && !GameCore::Unit::Operations::FoundCity::MakeRequest(registry, request) &&
          request.runtime_id == command && previous.lock() == request.parameters, "unregistered founding");
    check(GameCore::Unit::Operations::FoundCity::Register(registry, f.w) && GameCore::Unit::Operations::FoundCity::GetOperationType(registry) == 1 &&
          GameCore::Unit::Operations::FoundCity::MakeRequest(registry, request) && request.runtime_id == 1 &&
          previous.expired() && !request.parameters && request.directive == 7 && request.flags == 43 &&
          request.append && request.from_user, "registered request replaces only type and parameters");
    registry.Bind(f.context);
    request = {};
    check(GameCore::Unit::Operations::FoundCity::MakeRequest(registry, request), "opening request");
    auto manager = f.manager();
    check(manager.operations.location == center && manager.unit.remaining_q8 == 512 &&
          f.roster().units.at(next).operations.location == PlotCoord{17, 11}, "opening roster");
    check(manager.Execute(request) == ops::Result::started, "start operation");
    // Archived Linux small Found City, phases 1 and 4.
    check(manager.operations.IsDelayedDeath() && manager.operations.location == init::invalid &&
          manager.operations.timer == 1 && manager.unit.activity == ops::operation &&
          manager.unit.remaining_q8 == 512 && manager.unit.formation == first &&
          f.roster().movement.formations.at(first).GetLocation() == center && f.roster().units.size() == 2,
          "delayed death retains formation, moves and roster");
    check(f.gameplay.seed == 3017048674u && f.gameplay.calls == 601 && f.gameplay.resets == 0 &&
          !f.gameplay.locks && f.gameplay.sync == 1, "archived gameplay RNG");
    auto& player = f.w.players.at(0);
    auto& c = player.cities.at(first);
    check(c.key == WorkerCityID{0, first} && c.identity.location == center &&
          c.city.population == 1 && c.original_capital && c.identity.capital &&
          c.transfer == 0x61723064, "capital record");
    check(std::ranges::find(f.events, ops::Event{ops::EventType::started, 0x5733ac6c, 0}) !=
          f.events.end(), "started event");
    check(f.game.players[0].capital == center && f.game.players[0].city_order == std::vector<Id>{first}
          && player.home_continent == 5 && player.continents == std::vector<Id>{5}, "player state");
    check(f.tile(center).purchased == c.key && f.tile(center).working == c.key &&
          f.tile(center).district == 0 && c.center_complete && c.turn.culture.plots_acquired == 6 &&
          !f.queries && f.annexed.size() == 6, "first ring");
    check(c.citizens.assigned == 1 && !c.citizens.unassigned &&
          c.citizens.GetPlotIndexWorkers(0) == 1 && c.citizens.GetPlotIndexWorkers(3) == 1 &&
          c.buildings.GetBuildingLocation(1) == 502 && c.buildings.GetEraCreated(1) == 0 &&
          !c.queue.Front() && f.chose, "workers and palace");
    check(c.faith.entries.size() == 1 && c.faith.entries[0].m_xPressure.raw == 50 * 256 &&
          c.faith.entries[0].m_iFollowers == 1, "population pressure");
    check(f.grants.occupants.GetUnits(center).empty() && !f.grants.layer_zero_counts.at(502),
          "surface count");
    using enum Step;
    std::vector<Step> expected{initialized, appeal, district_complete, valid_domains, population};
    for (Id i : f.annexed) {
        if (i == 501) expected.push_back(expel); // Warrior.
        expected.insert(expected.end(), {activate_improvement, annexed});
    }
    expected.insert(expected.end(), {activate_improvement, district_costs, starting_buildings,
        expel, created, new_continent, capital_changed, identity_created, delayed_death, remove_sight});
    check(f.steps == expected, "founding order");

    // Continue on the same record with synthetic yields.
    BuildingCompletion completion{c.buildings, 0};
    BorderExpansion border{f.map, f.gameplay};
    CityTurnInputs inputs{completion, border, [] {}, [] {}};
    std::array<GameCore::Definition::Building_XP2, 2> buildings{};
    buildings[1].entertainment = 1;
    std::array<Id, 7> food{2, 0, 0, 2};
    inputs.growth = c.growth;
    inputs.growth.buildings = buildings;
    inputs.growth.food.plot_food = food;
    inputs.growth.housing.fresh_water = true;
    c.turn_manager.DoTurnActivate(inputs);
    check(c.city.growth.food_q8 == 512, "turn activation uses the founded city");
}

void test_second() {
    Fixture f;
    auto& w = f.w;
    check(f.manager().Execute(ops::Request{{command}}) == ops::Result::started, "first city");
    auto* capital = &w.players.at(0).cities.at(first);
    GameCore::Game::ReligionData religion{2, 0, center};
    f.religions.religions = {&religion, 1};
    capital->faith.SetMajorityReligion(2);
    std::array cities{&capital->faith};
    f.religions.ever_alive_cities = cities;
    f.religions.EditReligion(2)->SetAutoSpreadsToNewCities(true);
    f.context.unit_id = f.grants.InitUnit(0, 0, second)->id;
    check(f.context.unit_id == 196610, "second settler");
    f.tile(second).feature = 4;
    f.tile(second).continent = 8;
    w.features[4] = {true, true};
    f.steps.clear();
    ops::StartData data;
    {
        auto manager = f.manager();
        f.handler.Start(manager, {}, data);
    }
    auto& player = w.players.at(0);
    auto& city = player.cities.at(next);
    // Second-city capture supplies the two locations and the first city's existence.
    check(city.key == WorkerCityID{0, next} && city.identity.location == second &&
          city.city.population == 1 && !city.identity.capital && !city.original_capital &&
          city.transfer == 0x61723064, "second city record");
    check(data.action && !data.remove && f.steps.front() == Step::feature_removed &&
          f.tile(second).feature == -1 && !city.buildings.HasBuilding(1) &&
          player.home_continent == 5 && player.continents == std::vector<Id>{5, 8},
          "second city start and continent");
    check(city.faith.entries.size() == 2 && city.faith.entries[1].m_xPressure.raw == 202 * 256 &&
          city.faith.majority == 2, "pre-creation majority spreads double pressure");
    // The second fixture stops after roster cleanup. Timing is supplied here.
    const auto before = f.gameplay;
    GameCore::Unit::Manager lifetime{w};
    check(lifetime.DoDelayedDeath(f.roster().units.at(first)) &&
          !lifetime.DoDelayedDeath(f.roster().units.at(next)) &&
          lifetime.DoDelayedDeath(f.unit()), "only the two consumed Settlers are disposed");
    check(f.gameplay.seed == before.seed && f.gameplay.calls == before.calls &&
          f.gameplay.resets == before.resets && f.gameplay.locks == before.locks &&
          f.gameplay.sync == before.sync, "no gameplay draws in the supplied cleanup boundary");
    check(f.roster().units.size() == 1 && f.roster().units.contains(next) &&
          f.roster().movement.units.size() == 1 && f.roster().movement.formations.size() == 1 &&
          f.roster().movement.units.at(next).formation == next, "post-cleanup warrior roster");
}

void test_founding_reports() {
    Fixture f;
    f.game.local_observer = 1000;
    f.game.allocation = f.game.lists.ever_alive = f.game.lists.alive = {0};
    GameCore::Map::Player::Visibility::Manager sight{f.game};
    f.game.visibility = &sight;
    sight.Initialize(44, 26, true, false);
    f.w.features[4] = {true, true};
    f.tile(center).feature = 4;
    auto manager = f.manager();
    ops::StartData data;
    f.handler.Start(manager, {}, data);
    using Event = ops::EventType;
    const std::vector<ops::Event> expected{
        {Event(0x878cd252), 0, 0, {}, center},
        {Event(0xb6b48d9c), 0, center.x, center.y},
        {Event::started, 0x5733ac6c, 0},
        {Event(0x981a9186), 0x9308ffc2, 1, {}, center},
        {Event(0xc1300ee7), 0, 0}
    };
    check(f.events == expected && data.action && f.unit().operations.delayed_death,
          "feature, observer, operation, visible consumption and delayed death");
    Fixture rejected;
    rejected.game.local_observer = 1;
    rejected.w.center_district = -1;
    auto failed = rejected.manager();
    rejected.handler.Start(failed, {}, data);
    check(rejected.events == std::vector<ops::Event>{{Event::started, 0x5733ac6c, 0},
          {Event(0x981a9186), 0x9308ffc2, 0, {}, center}, {Event(0xc1300ee7), 0, 0}} &&
          rejected.unit().operations.delayed_death, "failed placement still reports consumption");
}

void test_founding_names() {
    Fixture f;
    Components::NameCatalog catalog;
    catalog.capitals = {{"A", "L", "Capital"}};
    catalog.cities = {{"A", {}, {}, "Capital"}, {"A", {}, {}, "Second"}};
    Components::Context context;
    Components::Game game{context, {}};
    f.game.components = &game;
    game.name_manager_index = game.GetComponentCount();
    game.AddComponent(GameCore::Game::NameManager::CreateComponent(f.w, catalog), "NameManager");
    f.game.InitializeBaseComponents();
    auto& names = *GameCore::Game::NameManager::Edit(game);
    f.config.slots[0].SetCivilizationTypeName("A");
    f.config.slots[0].SetLeaderTypeName("L");
    auto manager = f.manager();
    ops::StartData data;
    f.handler.Start(manager, {}, data);
    check(data.action && f.w.players.at(0).cities.begin()->second.name == "Capital" &&
          names.CityNameWasUsed("Capital") && f.gameplay.calls == 601, "founding uses leader capital");
    const auto* other = f.w.Create(0, {}, second, false);
    check(other && other->name == "Second" && names.CityNameWasUsed("Second") &&
          f.gameplay.calls == 602 && f.gameplay.seed == 184651763 && !f.map_random.calls,
          "second city draws on live gameplay RNG");
    check(!f.w.Create(0, {.name = "Explicit"}, center, false) &&
          names.CityNameWasUsed("Explicit") && f.gameplay.calls == 602,
          "explicit name marked before failed placement");
}

void test_placement() {
    {
        Fixture xy;
        GameCore::City::Placement::Parameters placement;
        check(placement.m_kWhere == PlotCoord::Default(), "invalid default placement");
        placement = GameCore::City::Placement::Parameters(second);
        auto* city = xy.w.Create(0, {}, center.x, center.y, &placement);
        check(city && city->GetLocation() == center && placement.m_kWhere == second &&
              city->IsKindOf(0) && city->IsFinalKindOf(0) &&
              !city->IsKindOf(1) && !city->IsFinalKindOf(UINT32_MAX), "placement override and city type");
        check(!xy.w.Create(0, {}, center.x, center.y, nullptr) && xy.w.players.at(0).Size() == 1,
              "occupied coordinate removes rejected city only");
    }
    Fixture f;
    auto& w = f.w;
    w.eras[0] = {2, 3, 4, 5, 6, 7, 0};
    auto* c = w.Create(0, {});
    f.tile(center).feature = 9;
    w.features[9] = {true, true};
    check(w.Set(*c, 18, 11, false) && !w.Set(*c, center, false) &&
          f.tile(center).feature == -1 && c->city.population == 2 &&
          c->growth.housing.starting_era == 4 && c->growth.amenities.starting_era == 6,
          "first-city modifiers by count");
    check(c->GetTrade().plot == 502 && c->GetTrade().continent == 5, "trade placement");
    w.SetAsCapital(*c, true);
    w.SetAsCapital(*c, true);
    w.SetAsCapital(*c, false);
    check(std::ranges::count(f.steps, Step::capital_changed) == 2 && !f.game.players[0].capital,
          "capital edge trigger");
    w.capital_buildings = {true, true};
    w.AddPalace(*c);
    check(c->buildings.GetNumBuildingsAtLocation(502) == 2, "all capital buildings");
    auto& player = w.players.at(0);
    player.SetHomeContinent(4);
    player.ChangeExtraStartingPopulationOffHomeContinent(2);
    f.tile(second).continent = 3;
    auto* other = w.Create(0, {});
    f.steps.clear();
    check(w.Set(*other, second, true) && other->city.population == 5 &&
          other->growth.housing.starting_era == 5 && other->growth.amenities.starting_era == 7 &&
          !std::ranges::count(f.steps, Step::starting_buildings), "off-continent transfer");
    w.unserializing = true;
    auto* loaded = w.Create(0, {}, {34, 20}, false);
    check(loaded && !loaded->turn.culture.plots_acquired &&
          !std::ranges::count(f.steps, Step::starting_buildings), "load skips founding hooks");
    const auto size = player.cities.size();
    check(!w.Create(0, {}, center, false) && player.cities.size() == size &&
          player.peak == size + 1 && f.tile(center).purchased == c->key, "failed placement");

    Fixture replaced;
    auto& territory = replaced.w;
    auto* previous = territory.Create(0, {});
    territory.SetPurchasedByCity(center, 0, previous->key.id);
    territory.SetWorkingCity(center, 0, previous->key.id);
    territory.center_district = -1;
    // 0x2a59103 destroys the failed city after it has acquired the center.
    check(!territory.Create(0, {}, center, false) && !replaced.tile(center).purchased &&
          !replaced.tile(center).yield_effect && territory.PlotModifiers().GetCollection().empty() &&
          territory.players.at(0).cities.contains(previous->key.id),
          "failed center placement clears the failed city's acquisitions");

    Fixture failure;
    failure.w.center_district = -1;
    auto manager = failure.manager();
    ops::StartData data;
    failure.handler.Start(manager, {}, data);
    check(data.action && manager.operations.delayed_death && failure.w.players.at(0).cities.empty()
          && failure.game.players[0].city_order.empty() && !failure.tile(center).purchased,
          "failed creation still consumes actor");
}

void test_territory() {
    Fixture f;
    auto& w = f.w;
    auto* c = w.Create(0, {});
    c->identity.location = center;
    c->citizens.plots.resize(7);
    auto& player = w.players.at(0);
    player.modified_tiles = -10;
    auto& tile = f.tile({17, 11});
    tile.owner = 1;
    Id remaining = 0;
    w.AcquireRingPlot(*c, *f.map.GetPlot(17, 11), remaining);
    check(!remaining && !tile.purchased, "foreign tile skipped");
    tile.owner = 0;
    tile.district = 2;
    w.AcquireRingPlot(*c, *f.map.GetPlot(17, 11), remaining);
    check(!remaining, "friendly district skipped");
    w.DoFoundCity(*c);
    check(c->turn.culture.plots_acquired == 5 && !f.queries, "full ring at zero budget");
    tile.district = -1;
    tile.improvement = 9;
    tile.improvement_owner = 1;
    w.capturable_improvements.insert(9);
    w.AcquireRingPlot(*c, *f.map.GetPlot(17, 11), remaining);
    check(remaining == -1 && tile.improvement == 9 && tile.improvement_owner == 0, "captured");
    auto* other = w.Create(0, {});
    other->identity.location = second;
    tile.improvement_owner = 1;
    tile.improvement = 8;
    w.AnnexPlot(*other, {17, 11});
    check(tile.purchased == other->key && tile.working == other->key && tile.improvement == -1 &&
          c->turn.culture.plots_acquired == 5 && other->turn.culture.plots_acquired == 1,
          "city reassignment");
    w.AcquirePlots(*c, 2, false);
    check(f.queries == 2 && f.gameplay.calls == 601, "missing candidates retry without RNG");
    player.modified_tiles = 0;
    player.most_tokens = 1;
    player.annex_with_tokens = true;
    w.buyable = [&](const GameCore::City::Instance&) { return std::vector<Id>{500 + (++f.queries) * 10}; };
    w.OnPlayerGaveInfluenceToken(c, 1, 0);
    check(f.gameplay.calls == 601, "nonpositive token count");
    w.OnPlayerGaveInfluenceToken(c, 1, 3);
    check(f.gameplay.calls == 603 && c->turn.culture.plots_acquired == 7,
          "most tokens less acquired surplus, singleton draws");
}

void test_live_buyable() {
    Fixture f;
    auto& world = f.w;
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    defs.yields.resize(6);
    defs.terrains = PlotRows::terrains({{101, true}});
    defs.features = PlotRows::features({{102, true}});
    defs.resources = PlotRows::resources({{103, 104, "strategic"}});
    defs.conditions = {PlotYield::Condition{103, true}};
    defs.improvements = {{105}};
    GameCore::Map::Improvement::Yields rules{f.map, defs};
    world.buyable = {};
    world.BindPlotYields(rules);
    rules.players.slots[0] = {0, &f.worker_player};
    auto& city = *world.Create(0, {}, center, false);
    rules.players.slots[0] = {};
    const auto choices = [&] { return world.buyable(city); };
    const std::vector<Id> ring{500, 545, 589, 457, 590, 413, 591, 414, 548, 415, 460, 504};
    // Without a player resource binding any attempted visibility query would fail.
    world.plot_influence.max_distance = 1;
    world.AcquirePlots(city, 2, false);
    world.plot_influence.max_distance = 5;
    world.plot_influence.distance_multiplier = 0;
    check(choices().empty() && f.gameplay.calls == 601 && f.gameplay.seed == 3017048674u,
          "owned and nonpositive candidates reject before visibility, yield or random calls");
    world.plot_influence.distance_multiplier = 100;
    PlotYield::Player viewer;
    viewer.unlocked = {false};
    viewer.revealed.emplace(f.map.GetPlotCount(), 0);
    rules.players.slots[0] = {0, &viewer};
    check(choices() == ring, "unowned second ring in signed delta order");
    auto& west = rules.plots[500];
    auto& east = rules.plots[504];
    east.terrain = east.resource = 0;
    west.improvement = 0;
    check(choices() == std::vector<Id>{500}, "hidden water resource and ordinary improvement");
    world.barbarian_camp = 0;
    auto others = ring;
    others.erase(others.begin());
    others.pop_back();
    check(choices() == others, "camp gets the ring penalty");
    viewer.unlocked[0] = true;
    check(choices() == std::vector<Id>{504}, "resource visibility refreshed even with unchanged fog");
    west.improvement = -1;
    west.feature = 0;
    check(choices() == std::vector<Id>{500, 504}, "resource bypasses water and ties wonder");
    rules.plots[505].resource = 0;
    check(choices() == std::vector<Id>{504}, "unowned resource beyond the candidate discounts its neighbor");
    rules.plots[505].resource = -1;
    rules.plots[499].feature = 0;
    check(choices() == std::vector<Id>{500}, "adjacent third-ring natural wonder");
    rules.plots[499].feature = -1;
    east.terrain = east.resource = west.feature = -1;
    rules.features.changes[500] = {2};
    GameEffects::PlotYieldData effect{nullptr, nullptr, GameCore::ImprovementTypes(-1)};
    effect.ChangePlotYield(GameCore::YieldTypes(5), 2);
    east.effects = &effect;
    check(choices() == std::vector<Id>{500, 504}, "all yield types and non-natural effects");
    rules.climate.droughts = {PlotYield::Drought{1, true, {500}}};
    check(choices() == std::vector<Id>{504}, "active drought changes the ranking");
    rules.climate.droughts.clear();
    auto& other = *world.Create(0, {});
    const auto* neighbor = f.map.GetPlot(501);
    world.SetPurchasedByCity(neighbor->location, 0, other.GetID());
    check(world.plots[501].working == city.key && choices() == std::vector<Id>{504},
          "same owner and working city do not replace the purchasing city");
    world.SetPurchasedByCity(neighbor->location, 0, city.GetID());
    check(choices() == std::vector<Id>{500, 504} && f.gameplay.calls == 601,
          "restored purchases affect ranking without a draw");
    world.AcquirePlots(city, 2, false);
    check(f.annexed.size() == 8 && f.annexed[6] == 500 && f.annexed[7] == 504 &&
          f.gameplay.calls == 603 && f.gameplay.seed == 0x327884b0 && !f.map_random.calls,
          "first draw breaks a tie and second draw takes the remaining singleton");
}

void test_founding_bonus_plots() {
    Fixture f;
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    defs.yields.resize(6);
    defs.improvements = {{100}};
    defs.improvements[0].appeal_yield = PlotYield::faith;
    defs.improvements[0].appeal_percent = 100;
    GameCore::Map::Improvement::Yields rules{f.map, defs};
    PlotYield::Player viewer;
    rules.players.slots[0] = {0, &viewer};
    rules.features.changes[500] = {2};
    rules.plots[499].improvement = f.w.plots[499].improvement = 0;
    std::vector<std::size_t> reads;
    rules.unowned_appeal = [&](const auto& p) {
        check(p.index == 499, "third ring improvement query");
        reads.push_back(f.annexed.size());
        return 250; // Enough to beat the extra distance once plot 500 is owned.
    };
    f.w.starting_tiles[init::major] = 8;
    f.w.buyable = {};
    f.w.BindPlotYields(rules);
    check(f.manager().Execute(ops::Request{{command}}) == ops::Result::started &&
          f.annexed.size() == 8 && f.annexed[6] == 500 && f.annexed[7] == 499 &&
          reads == std::vector<std::size_t>{7} && rules.plots[499].GetOwner() == 0 &&
          f.gameplay.calls == 603 && f.gameplay.seed == 0x327884b0 && !f.map_random.calls,
          "founding refreshes eligibility and yields between singleton claims");
}

void test_wrapped_buyable() {
    Fixture f;
    Simulation::Map::LiveCityMap grid{2, 3, true, false};
    f.game.map = &grid;
    auto& world = f.w;
    world.plots.resize(grid.GetPlotCount());
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    defs.yields.resize(6);
    defs.improvements = {{100}};
    defs.improvements[0].appeal_yield = PlotYield::faith;
    GameCore::Map::Improvement::Yields rules{grid, defs};
    PlotYield::Player viewer;
    rules.players.slots[0] = {0, &viewer};
    world.BindPlotYields(rules);
    auto& city = *world.Create(0, {});
    city.identity.location = {0, 1};
    world.SetOwner(*grid.GetPlot(2), 0, city.GetID());
    f.grants.State(1);
    for (Id i : {0, 1, 4, 5}) world.SetOwner(*grid.GetPlot(i), 1, city.GetID());
    for (auto& plot : rules.plots) plot.improvement = 0;
    std::vector<Id> reads;
    rules.unowned_appeal = [&](const auto& plot) { reads.push_back(plot.index); return 0; };
    const Map::CityPlotView purchases{world};
    const PlotInfluence::Live live{rules, purchases};
    PlotInfluence influence{{}, 2, 0, city.GetID(), {.max_distance = 1}, -1, &live};
    std::vector<Id> candidates{90};
    city.GetCulture().GetBuyablePlotList(grid, influence, candidates);
    check(candidates == std::vector<Id>{3, 3} && reads == candidates && f.gameplay.calls == 601,
          "each wrapped visit independently evaluates the reached plot");
    world.SetOwner(*grid.GetPlot(2), 1, city.GetID());
    reads.clear();
    candidates.clear();
    city.GetCulture().GetBuyablePlotList(grid, influence, candidates);
    check(candidates.empty() && reads.empty() && f.gameplay.calls == 601,
          "foreign owner with the same city ID cannot enable a yield read");
}

constexpr PlotCoord target{19, 13};
constexpr std::uint32_t target_index = 591;

struct PlotFixture : Fixture {
    GameCore::City::Instance& founded;
    Simulation::Religion::FaithInputs inputs{faith};
    CityPurchase purchase;
    CityCommandManager commands{processor, &purchase};
    PurchaseRequest request;

    GameCore::City::Instance& create_capital() {
        check(manager().Execute(ops::Request{{command}}) == ops::Result::started, "found purchase city");
        return w.players.at(0).cities.at(first);
    }

    PlotFixture() : founded(create_capital()),
        purchase{founded.queue, first, roster().treasury, roster().religion, inputs, *this} {
        processor.phase = 0;
        processor.phases[0].segment->strategic = true;
        processor.players[0].active = true;
        purchase.territory = &w;
        purchase.plot_purchase_enabled = true;
        techs.definitions.resize(4);
        culture.definitions.resize(5);
        Simulation::Test::SetResearchNodes(techs, {{0}, {1}, {2}, {3}});
        Simulation::Test::SetResearchNodes(culture, {{0}, {1}, {2}, {3}, {4}});
        techs.iteration = {GameCore::TechTypes{0}, GameCore::TechTypes{1}, GameCore::TechTypes{2}, GameCore::TechTypes{3}};
        culture.iteration = {GameCore::CivicTypes{0}, GameCore::CivicTypes{1}, GameCore::CivicTypes{2}, GameCore::CivicTypes{3}, GameCore::CivicTypes{4}};
        roster().techs.acquired.resize(4);
        roster().culture.acquired.resize(5);
        check(commands.MakePlot(target, request), "make purchase request");
    }
};

void test_culture_acquisitions() {
    PlotFixture f;
    auto& city = f.founded;
    auto& culture = city.turn.culture;
    auto border = f.w.CultureBorders(city);
    border.capability = true;
    border.can_annex = true;
    border.first_cost = 10;
    border.later_exponent = 1;
    border.later_multiplier = 4;
    border.culture_yield_q8 = [] { return 512; };
    const Economic speed{100};
    const auto calls = f.gameplay.calls;
    check(culture.plots_acquired == 6 && !culture.plots_from_culture &&
          culture.GetTurnsLeft(border, speed) == 5, "founding ring does not raise culture costs");
    bool rejected = false;
    try { f.w.AnnexPlot(city, -1); }
    catch (const std::out_of_range&) { rejected = true; }
    check(rejected && culture.plots_acquired == 6 && f.gameplay.calls == calls,
          "invalid plot index leaves city and RNG unchanged");
    f.w.AnnexPlot(city, Id(target_index));
    check(f.tile(target).purchased == city.key && culture.plots_acquired == 7 &&
          !culture.plots_from_culture && culture.GetCultureCostNextPlot(border, speed) == 10 &&
          f.gameplay.calls == calls, "index annexation changes only territory");
    constexpr Id candidate = 548, following = 504;
    check(border.owner(candidate) == -1 && border.owner(following) == -1, "unowned candidates");
    f.w.buyable = [&](const GameCore::City::Instance& owner) {
        check(&owner == &city && border.owner(candidate) == 0, "refreshed list sees the annexation");
        return std::vector<Id>{following};
    };
    bool observed = false;
    f.w.annex_signal = [&](Id owner, GameCore::City::Instance& subject, const GameCore::Map::IInstance::Plot& plot, auto prior) {
        observed = true;
        check(!owner && &subject == &city && plot.index == candidate && !prior &&
              culture.plots_acquired == 8 && !culture.plots_from_culture &&
              !culture.stored_q8 && culture.next_plot == -1, "annex signal precedes culture count");
    };
    culture.next_plot = candidate;
    culture.stored_q8 = 8 * 256;
    culture.DoBorderExpansion(border, speed);
    check(observed && culture.plots_acquired == 8 && culture.plots_from_culture == 1 &&
          culture.next_plot == following && f.gameplay.calls == calls + 1 &&
          culture.GetCultureCostNextPlot(border, speed) == 14 && culture.GetTurnsLeft(border, speed) == 7,
          "one culture acquisition and one singleton draw after cached annexation");
}

void test_city_plots() {
    Fixture f;
    auto& w = f.w;
    auto& buyer = *w.Create(0, {});
    auto& worker = *w.Create(0, {});
    const auto draws = f.gameplay.calls;
    const auto* plot = f.map.GetPlot(center);
    const PlotCoord diagonal{2, 2}, off_axis{2, 3};
    {
        GameCore::Map::CityPlots plots(w);
        check(!plots.initialized && w.free_attributes.capacity() >= 256 &&
              plots.Initialize(), "reserve live city slots before initialization");
        plots.SetPurchasedByCity(init::invalid, buyer.key);
        plots.SetWorkingCity(init::invalid, worker.key);
        check(!plots.EditWorkingCity(init::invalid) && !plots.EditPurchasedByCity(init::invalid) &&
              plots.GetWorkingCityID(init::invalid) == WorkerCityID{-1, UINT32_MAX} &&
              w.next_attribute == 1, "invalid coordinates leave allocation untouched");
        plots.SetPurchasedByCity(center, buyer.key);
        const auto handle = f.tile(center).attributes;
        plots.SetWorkingCity(center, {1, worker.key.id + 0x10000});
        check(handle == 1 && f.tile(center).attributes == handle &&
              plots.GetWorkingCityID(center) == WorkerCityID{0, worker.key.id + 0x10000} &&
              plots.EditWorkingCity(center) == &worker && plots.EditPurchasedByCity(center) == &buyer &&
              f.tile(center).valid_domains == 22 && w.PlotModifiers().GetCollection().size() == 1,
              "purchase establishes owner, working ID resolves a different live slot");
        plots.SetWorkingCity(center, {0, UINT32_MAX});
        check(!plots.EditWorkingCity(center) && plots.EditPurchasedByCity(center) == &buyer,
              "invalid working city retains purchase");
        plots.SetWorkingCity(center, {0, 321});
        check(!plots.EditWorkingCity(center), "unallocated working slot");
        plots.SetPurchasedByCity(diagonal, buyer.key);
        plots.SetPurchasedByCity(off_axis, worker.key);
        plots.Clear(2, 3);
        check(!plots.EditPurchasedByCity(diagonal) && plots.EditPurchasedByCity(off_axis) == &worker &&
              w.PlotModifiers().GetCollection().size() == 2, "XP2 coordinate clear passes x twice");
        std::vector<Id> removed;
        w.owner_report = [&](PlotCoord location, Id) { removed.push_back(f.map.GetPlotIndex(location)); };
        const auto other = f.map.GetPlotIndex(off_axis);
        plots.Clear(GameCore::Map::CityPlotArray{-1, other, other, 999999, plot->index});
        check(removed == std::vector<Id>{other, plot->index} && !f.tile(center).HasCityAttributes() &&
              w.PlotModifiers().GetCollection().empty() && !plots.EditPurchasedByCity(center) && !plots.EditWorkingCity(center),
              "indexed clear skips missing plots, releases effects and reports changes in input order");
        plots.SetWorkingCity(center, worker.key);
        check(f.tile(center).attributes == handle && !plots.EditWorkingCity(center),
              "unowned recycled attributes have no valid working player");
        plots.Uninitialize();
    }
    check(w.next_attribute == 1 && !w.free_attributes.capacity() && f.gameplay.calls == draws,
          "destroy sparse allocation without gameplay draws");
}

void test_ownership() {
    Fixture f;
    auto& w = f.w;
    const auto* plot = f.map.GetPlot(center);
    auto& tile = f.tile(center);
    auto& first_city = *w.Create(0, {});
    auto& second_city = *w.Create(0, {});
    auto& foreign = *w.Create(1, {});
    std::vector<Id> sight;
    std::string events;
    w.visibility = [&](Id player, Id index, Id delta) {
        check(player == tile.owner, "visibility changes while player owns plot");
        sight.push_back(index * delta);
    };
    w.owner_report = [&](PlotCoord location, Id before) {
        check(location == center && (before == -1 || before == 0 || before == 1), "owner report");
        events += 'R';
    };
    w.owner_signal = [&](PlotCoord location, auto current, auto before) {
        check(location == center && current == tile.purchased && current != before, "new and previous owner");
        events += 'S';
    };
    w.yield_added = [&](const auto& effect) {
        check(w.PlotModifiers().GetCollection().back().id == effect.id && effect.plot == 502, "yield appended before add signal");
        check(effect.object->GeometryPlot() == plot && effect.object->GetPlotIndex() == 502 &&
              effect.object->GetPlotLocation() == center && effect.object->data.GetCity()->key == effect.city, "yield subject bound before publication");
        events += '+';
    };
    w.yield_destroyed = [&](const auto& effect) {
        check(std::ranges::count(w.PlotModifiers().GetCollection(), effect.id, &PlotYieldEffect::id) == 0,
              "yield erased before destruction");
        events += '-';
    };
    w.SetPurchasedByCity(init::invalid, 0, first);
    w.SetWorkingCity(init::invalid, 0, first);
    check(!tile.working && events.empty(), "missing plot ignores city setters");
    w.SetPurchasedByCity(center, 0, first);
    w.SetWorkingCity(center, 0, first);
    check(tile.purchased == first_city.key && tile.working == first_city.key && events == "RS+" &&
          tile.yield_effect == 1 && tile.valid_domains == 22 &&
          sight == std::vector<Id>{502, 547, 503, 459, 458, 501, 546}, "owner and ordered visibility gain");
    sight.clear();
    w.SetOwner(*plot, 0, first);
    check(events == "RS+" && sight.empty(), "unchanged owner and city");
    w.SetPurchasedByCity(center, 0, next);
    check(events == "RS+RS+-" && sight.empty() && tile.purchased == second_city.key &&
          tile.working == first_city.key && tile.yield_effect == 2 && w.PlotModifiers().GetCollection().size() == 1,
          "same owner changes city and replaces yield before changing worker city");
    tile.SetWorkingCity(1, next);
    check(tile.working == second_city.key, "only the working ID changes");
    w.SetOwner(*plot, 1, first);
    check(tile.purchased == foreign.key && tile.working == WorkerCityID{1, next} &&
          sight == std::vector<Id>{-502, -547, -503, -459, -458, -501, -546,
                                     502, 547, 503, 459, 458, 501, 546}, "transfer removes then adds sight");
    const Hash id = w.AddPlotYields(*plot, foreign, 3);
    check(id == 3 && w.PlotModifiers().GetCollection().back().city == foreign.key &&
          w.PlotModifiers().GetCollection().back().improvement == 3, "ordered effect parameters");
    w.RemovePlotYields(4);
    w.RemovePlotYields(id);
    check(events == "RS+RS+-RS+-" && w.PlotModifiers().GetCollection().size() == 1, "remove only matching object");
    w.SetOwner(*plot, -1, init::none);
    check(!tile.purchased && !tile.working && !tile.valid_domains && !tile.yield_effect &&
          events == "RS+RS+-RS+--RS", "clear ownership and city attributes");
}

void test_annex_transition() {
    Fixture f;
    auto& w = f.w;
    auto& first_city = *w.Create(0, {});
    auto& receiving = *w.Create(0, {});
    first_city.identity.location = center;
    receiving.identity.location = second;
    const auto& p = *f.map.GetPlot(center);
    w.SetPurchasedByCity(center, 0, first);
    first_city.turn.culture.plots_acquired = 2;
    using Health = Combat::MeleeUnit;
    struct HealthHooks : Combat::HealthEffects {
        void DamageChanged(const Health&, Id, Id, Id) override {}
        void Kill(Health&, bool, Id) override {}
        bool HealOperationAtFront(const Health&) override { return false; }
        void ClearOperations(Health&) override {}
        void UnitHealed(const Health&, Id, Id) override {}
    } health;
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    defs.improvements = {{77}};
    GameCore::Map::Improvement::Yields rules{f.map, defs};
    PlotYield::Player viewer;
    rules.players.slots[0] = {0, &viewer};
    GameCore::Map::Improvement::Builder build{w, rules};
    build.players.try_emplace(0);
    build.players.try_emplace(1);
    build.definitions.resize(1);
    Simulation::Movement::Relations relations{2, {0, 0}};
    ImprovementEntry::Rules entry{build, relations, health};
    f.grants.entry = &entry;
    auto& live = rules.plots.at(p.index);
    auto& tile = f.tile(center);
    live.improvement = tile.improvement = 0;
    live.pillaged = true;
    tile.improvement_owner = 1;
    w.capturable_improvements.insert(0);
    std::string trace;
    build.destroyed = [&](const auto&, Id old, Id type, bool pillaged) {
        check(old == 1 && !type && pillaged && tile.improvement == -1 && live.owner == 0 &&
              tile.working == receiving.key, "clear old improvement after transfer");
        trace += 'D';
    };
    build.constructed = [&](const auto&, const auto& params) {
        check(!int(params.m_eType) && !int(params.m_eBuilder) && int(params.m_eDirection) == -1 && !live.pillaged &&
              tile.improvement_owner == 0, "captured improvement rebuilt");
        trace += 'C';
    };
    auto& actor = f.unit();
    auto& movement = f.roster().movement.units.at(actor.id);
    movement.domain = 2;
    check(w.AnnexFailure(nullptr, center) == 0 && !w.AnnexFailure(&actor, center), "land or absent unit");
    movement.domain = 1;
    w.notify = [&](Hash event, const auto& unit, auto at) {
        check(event == 0xf9daff70 && &unit == &actor && at == center, "air expulsion notification");
        trace += 'N';
    };
    f.grants.layer_zero_counts[p.index] = 1;
    w.expel = [&](PlotCoord at, const GameCore::Rules::Placement::ExpelOptions& options) {
        check(at == center && options.mode == 0 && options.filter == 0 &&
              options.failure(&actor, at, nullptr) == 1, "annex failure action for air");
        trace += 'E';
    };
    w.plot_report = [&](Hash event, WorkerCityID key, auto at) {
        check(event == 0xfb5f1edb && at == center, "annex reports");
        if (key == receiving.key) trace += 'R';
        else {
            check(key == first_city.key && first_city.turn.culture.plots_acquired == 1, "previous owner adjusted");
            trace += 'P';
        }
    };
    w.annex_signal = [&](Id owner, GameCore::City::Instance& city, const auto& site, auto previous) {
        check(!owner && &city == &receiving && &site == &p && previous == first_city.key &&
              first_city.turn.culture.plots_acquired == 2 && receiving.turn.culture.plots_acquired == 1,
              "annex signal before previous owner changes");
        trace += 'S';
    };
    w.AnnexPlot(receiving, init::invalid);
    w.AnnexPlot(receiving, center);
    check(trace == "DCNERSP" && f.gameplay.calls == 601, "destruction, reconstruction, expulsion, new and old reports");

    // With only the improvement manager bound, use its map and camp definition.
    receiving.identity.location = center;
    rules.plots[501].improvement = 0;
    check(w.BuyablePlots(receiving) == std::vector<Id>{501}, "builder supplies regular improvement");
    build.definitions[0].camp = true;
    check(w.BuyablePlots(receiving) == std::vector<Id>{546, 458, 547, 459, 503} &&
          f.gameplay.calls == 601, "live camp definition takes precedence and excludes the camp");
}

void test_placement_effects() {
    Fixture f;
    auto& w = f.w;
    f.game.local_observer = 0;
    f.game.allocation = f.game.lists.ever_alive = f.game.lists.alive = {0};
    GameCore::Map::Player::Visibility::Manager sight{f.game};
    f.game.visibility = &sight;
    sight.Initialize(44, 26, true, false);
    auto& city = *w.Create(0, {});
    const auto* site = f.map.GetPlot(center);
    const Id index = site->index;
    std::array<ZoningDefinition, 2> zones{};
    zones[0].cost = 20;
    zones[1].cost = 40;
    const std::array<Id, 2> replacements{0, 0};
    GameCore::Player::Districts player{zones, {0, 0}};
    player.build_districts = replacements;
    GameCore::City::Placement::RecomputeAllCosts(player);
    check(std::ranges::equal(player.costs, std::vector<Id>{20, 40}), "costs in full definition order");
    zones[1].cost = 60;
    f.worker_defs.districts = {{PlotYield::city_center}};
    auto& rules = f.worker_rules;
    GameCore::City::Districts districts{player, rules, {}};
    city.queue.effects.districts = &districts;
    PlotYield::DistrictState state{0};
    DistrictWork district{state, index};
    std::string trace;
    districts.set_district_type = [&](Id type, Id at) {
        check(type == 0 && at == index && !w.HasDistrict(city) && rules.plots.at(at).owner == 0,
              "center requested after ownership");
        districts.districts.push_back(&district);
        trace += 'D';
        return true;
    };
    districts.completed = [&](auto& item) {
        check(city.EditDistrict() == &item, "editable district at the city location");
        check(w.HasDistrict(city) && item.IsComplete() && !city.city.population,
              "complete district before changing population");
        trace += 'C';
    };
    std::array<BuildingDefinition, 2> buildings{};
    BuildingWork building;
    building.center = index;
    BuildingCompletion completion{city.buildings, 2};
    completion.work = &building;
    for (auto& def : buildings) def.completion = &completion;
    BuildingProduction work{buildings};
    work.build_building = [](Id id) { return id == 0 ? 1 : 0; };
    city.queue.effects.buildings = &work;
    f.game.players[0].difficulty = 2;
    f.config.eras = {{ancient, 0}, {78, 4}, {79, 3}};
    w.eras[0].buildings = {{-1, 0}, {0, -1}, {1, 0, 3}, {1, 0, {}, true}, {0, 1, 2}};
    w.eras[1].buildings = {{1, 0}};
    w.StartingBuildings(city, center, 0);
    check(!city.buildings.HasBuilding(1), "chronology zero has no grants");
    f.config.start_era = 79;
    w.plot_report = [&](Hash event, WorkerCityID key, PlotCoord at) {
        check(key == city.key, "placement report city");
        if (event == 0xfa5b1159) trace += 'B';
        if (event == 0x24a71ff8) {
            check(f.tile(at).purchased != key && city.buildings.HasBuilding(1),
                  "exclude owned tiles, report after starting buildings");
            trace += 'M';
        }
        if (event == 0x2b1ba0f8) trace += 'F';
    };
    w.revealed_report = [&](auto key, Id value) {
        check(key == city.key && value == 2, "local observer sees new city");
        trace += 'V';
    };
    w.expel = [&](PlotCoord at, const GameCore::Rules::Placement::ExpelOptions& options) {
        if (at != center) return; // A unit on the ring also receives annexation handling.
        check(at == center && options.mode == 1 && options.filter == -1 && !options.failure, "center expulsion options");
        trace += 'E';
    };
    check(w.Set(city, 18, 11, false) && trace == "BDC" + std::string(30, 'M') + "VEF" &&
          city.buildings.HasBuilding(1) && !city.buildings.HasBuilding(0) && player.costs[1] == 60 &&
          rules.plots.at(index).district == &state, "placement chronology, replacement and visibility order");
    trace.clear();
    w.ReportMinimumDistance(city, *site);
    w.ReportMinimumDistance(city, *f.map.GetPlot(20, 11));
    check(trace == "M", "only a different owning city reports");
    w.eras[2].buildings = {{1, 0, 2, true}};
    f.config.slots[0].level = Simulation::Religion::minor_level;
    w.StartingBuildings(city, center, 0);
    check(city.buildings.HasBuilding(0), "minor receives matching start-era grant");
    city.buildings.RemoveBuilding(0);
    buildings[0].capital = true;
    work.game = &w;
    work.city = &city;
    w.AddPalace(city);
    check(city.buildings.HasBuilding(0) && city.buildings.GetEraCreated(0) == 2,
          "palace uses the live definitions and queue without replacement");
    auto& rejected = *w.Create(0, {});
    rejected.queue.effects.districts = &districts;
    districts.set_district_type = [](Id, Id) { return false; };
    w.plot_report = {};
    check(!w.Set(rejected, second, false) && !rejected.city.population && !w.HasDistrict(rejected),
          "failed district placement stops before growth and expulsion");
}

void test_attributes() {
    Fixture f;
    auto& w = f.w;
    const auto& a = *f.map.GetPlot(14);
    const auto& b = *f.map.GetPlot(15);
    const auto& c = *f.map.GetPlot(16);
    check(!w.GetAttributes(nullptr).HasCityAttributes() && !w.GetAttributes(-1).IsValid() &&
          !w.GetAttributes(&a).HasCityAttributes() && !w.plots[14].HasCityAttributes() &&
          w.next_attribute == 1, "reading default attributes does not allocate");
    auto& tile = w.EditAttributes(&a);
    check(&w.GetAttributes(a.index) == &tile && &w.GetAttributes(a.location) == &tile &&
          &w.GetAttributes(a.location.x, a.location.y) == &tile && &w.GetAttributes(&a) == &tile &&
          &w.EditAttributes(a.index) == &tile && &w.EditAttributes(a.location) == &tile &&
          &w.EditAttributes(a.location.x, a.location.y) == &tile, "manager aliases the same sparse slot");
    check(&w.GetAttributes(14 + 44, -1) == &tile, "coordinate overload uses flat index arithmetic");
    check(tile.HasCityAttributes() && tile.attributes == 1 && &w.EditCityAttributes(a) == &tile &&
          w.next_attribute == 2, "first edit allocates one sparse slot");
    tile.SetWorkingCity(7, next);
    tile.SetOwningCity({257, first});
    tile.SetPlotYieldEffect(0x80001234);
    check(tile.owner == 1 && tile.purchased == WorkerCityID{1, first} &&
          tile.working == WorkerCityID{1, next} && tile.GetPlotYieldEffect() == 0x80001234,
          "shared signed owner byte with independent full-width IDs");
    w.SetWorkingCity(b.location, 1, init::none);
    w.plots[b.index].water = true;
    w.plots[c.index].valid_domains = 5;
    w.RestoreValidDomainData();
    check(tile.valid_domains == 22 && w.plots[b.index].valid_domains == 19 &&
          w.plots[c.index].valid_domains == 5 && !w.plots[c.index].HasCityAttributes(),
          "restore visits only allocated plots");
    w.ClearCityAttributes(a);
    w.ClearCityAttributes(a);
    w.ClearCityAttributes(b);
    check(!tile.HasCityAttributes() && !tile.purchased && !tile.working && !tile.GetPlotYieldEffect() &&
          w.EditCityAttributes(c).attributes == 1 && w.EditCityAttributes(a).attributes == 2,
          "release once and reuse sparse slots");
    auto& city = *w.Create(0, {});
    w.SetPurchasedByCity(a.location, 0, 0x12340000);
    check(tile.purchased == WorkerCityID{0, 0x12340000} && w.PlotModifiers().GetCollection().back().city == city.key,
          "stored requested generation and resolved city slot are distinct");
    std::string events;
    w.yield_destroyed = [&](const auto&) {
        check(tile.HasCityAttributes() && tile.owner == 0, "destruction before attribute release");
        events += 'D';
    };
    w.owner_report = [&](auto, Id) { events += 'R'; };
    w.owner_signal = [&](auto, auto, auto) { events += 'S'; };
    w.SetOwner(a, 65, next);
    w.SetOwner(a, 65, first);
    check(events == "DRS" && !tile.HasCityAttributes() && w.PlotModifiers().GetCollection().empty(),
          "invalid player normalizes to no owner and repeated clear is inert");
}

void test_yield_interfaces() {
    namespace ev = Modifiers::Events;
    Fixture f;
    GameEffects::ModifierSystem system;
    f.game.game_effects = &system;
    auto& world = f.w;
    GameEffects::PlotYields isolated{&system};
    check(isolated.system == &system && isolated.GetCollectionItemAddedEvent().Empty(),
          "registry starts with an empty signal");
    auto& bindings = world.PlotModifiers();
    check(bindings.system == &system && bindings.GetCollectionItemAddedEvent().Empty() &&
          bindings.GetCollection().empty() && !world.yield_serial, "initial plot yield registry");
    const auto& p = *f.map.GetPlot(center);
    auto& tile = f.tile(center);
    auto& first_city = *world.Create(0, {});
    auto& second_city = *world.Create(0, {});
    const auto handle = world.AddPlotYields(p, first_city, 2);
    auto subject = world.PlotModifiers().GetCollection().front().object;
    auto& object = *subject;
    static_assert(sizeof(Modifiers::ObjectTypeId) == sizeof(GameEffects::ModifierObjectTypeId));
    const GameEffects::Objects::ModifierObject& modifier = object;
    check(modifier.GetTypeName() == "LOC_MODIFIER_OBJECT_PLOT_YIELDS" && modifier.GetName() == "PlotYields",
          "plot yield owner labels");
    check(modifier.GetTypeId().bytes == std::array<std::uint8_t, 16>{
              0xa4, 0xe7, 0x0c, 0xd3, 0x94, 0xd0, 0x03, 0x40,
              0xa9, 0x0f, 0x7b, 0xc6, 0x89, 0x8c, 0xff, 0xf7},
          "plot yield object reports its GUID through the modifier interface");
    check(handle == 1 && Simulation::Test::UsesCurrentGame(object) && object.GetInitializer() == &f.game &&
          &object.EditPlotYields() == world.GetPlotYields(handle) &&
          &object.GetPlotYields() == &object.EditPlotYields() && object.GeometryPlot() == &p &&
          object.GetPlotLocation() == center && object.GetPlotIndex() == p.index,
          "live plot and embedded yield data");
    const auto query = [&](auto guid) { return object.QueryInterface(guid, true); };
    check(query(GameEffects::IPlotYieldsInterface::GetInterfaceTypeId()) == static_cast<GameEffects::IPlotYieldsInterface*>(&object) &&
          query(GameEffects::IPlayerInterface::GetInterfaceTypeId()) == static_cast<ev::PlayerInterface*>(&object) &&
          query(GameEffects::ICityInterface::GetInterfaceTypeId()) == static_cast<ev::CityInterface*>(&object) &&
          query(GameEffects::IGameInterface::GetInterfaceTypeId()) == static_cast<GameEffects::IGameInterface*>(&object) &&
          query(GameEffects::IPlotInterface::GetInterfaceTypeId()) == static_cast<GameEffects::IPlotInterface*>(&object),
          "five supported interfaces");
    const auto team_guid = GameEffects::ITeamInterface::GetInterfaceTypeId();
    Id reports = 0;
    bindings.unsupported_interface = [&](const auto& source, auto type) {
        check(&source == subject.get() && type == team_guid, "unsupported interface details");
        ++reports;
    };
    check(!object.QueryInterface(team_guid, false) && !reports && !query(team_guid) && reports == 1,
          "team accessors exist but team interface is absent");
    Modifiers::Collections::Roster roster;
    GameEffects::Collections::MajorOpposingPlayers opponents(roster);
    check(!opponents.Initialize(subject) && reports == 2 && roster.revived.Empty(),
          "collection honors the denied team GUID despite the inherited team interface");
    check(!object.GetCity() && !object.EditCity() && !object.GetPlayer() && !object.EditPlayer() &&
          object.GetTeam() == GameCore::TeamTypes(-1) && !object.GetTeamPlayers(), "unowned plot ignores initial city");
    f.processor.players[0].valid = true;
    f.game.players[0].id = 0;
    f.config.slots[0].team = 4;
    auto& members = f.game.EditTeamPlayers(GameCore::TeamTypes(4));
    members = {&f.game.players[0], &f.game.players[1]};
    tile.improvement_owner = 0;
    check(object.GetPlayer() == &f.game.players[0] && object.EditPlayer() == object.GetPlayer() &&
          object.GetTeam() == GameCore::TeamTypes(4) && object.GetTeamPlayers() == &members, "improvement owner and roster");
    tile.purchased = second_city.key;
    check(object.GetCity() == &second_city && object.EditCity() == &second_city &&
          bindings.GetPlotYields(handle)->GetCity() == &first_city,
          "current purchasing city differs from preview");
    GameEffects::Collections::CityPlotYields local(world);
    GameEffects::Collections::PlayerPlotYields empire(world);
    GameEffects::Collections::SinglePlotYields single(world);
    check(local.Initialize(subject) && empire.Initialize(subject) && single.Initialize(subject) &&
          local.ObjectRelevant(subject) && empire.ObjectRelevant(subject) && single.ObjectRelevant(subject),
          "collections read owner interfaces without custom resolvers");
    tile.purchased = WorkerCityID{0, second_city.key.id + 65536};
    f.game.player_to_index[0] = -1;
    check(!object.GetCity() && !object.EditCity() && !object.EditPlayer() && !object.GetPlayer() &&
          !object.GetTeamPlayers() && !local.ObjectRelevant(subject), "stale city generation and player slot");
    GameEffects::Objects::PlotYields empty{world, -1, &first_city, -1};
    check(!empty.GeometryPlot() && empty.GetPlotIndex() == -1 && empty.GetPlotLocation() == PlotCoord::Default() &&
          !empty.GetCity() && !empty.EditCity() && empty.GetCityComponentId().IsInvalid(),
          "null plot fallback");
}

void test_yield_objects() {
    Fixture f;
    auto& w = f.w;
    const auto& p = *f.map.GetPlot(center);
    auto& tile = f.tile(center);
    const auto& city = *w.Create(0, {});
    tile.improvement_owner = 1;
    auto object = std::make_shared<GameEffects::Objects::PlotYields>(w, p.index, &city, 4);
    check(object->IsTemporary() && object->IsFixedLocation(), "plot yields use temporary fixed-location objects");
    check(object->temporary && object->plot == 502 && object->data.GetCity() == &city &&
          int(object->data.GetImprovementOverride()) == 4 && object->data.GetPlotYields().empty() && int(object->GetPlayerId()) == 1 &&
          object->GetCityComponentId().IsInvalid(), "temporary subject reads improvement owner on unowned land");
    w.SetOwner(p, 0, first);
    check(int(object->GetPlayerId()) == 0 && object->GetCityComponentId() == city.GetComponentID(), "live ownership interfaces");
    object->EditPlotYields().ChangePlotYield(GameCore::YieldTypes(3), INT32_MAX);
    object->EditPlotYields().ChangePlotYield(GameCore::YieldTypes(3), 1);
    object->EditPlotYields().ChangePlotYield(GameCore::YieldTypes(1), 0);
    check(object->data.GetPlotYields().size() == 2 && object->data.GetPlotYield(GameCore::YieldTypes(3)) == INT32_MIN &&
          std::get<0>(object->data.GetPlotYields()[1]) == GameCore::YieldTypes(1), "wrap, first match and zero row retained");
    GameEffects::Effects::AdjustPlotYield rule, empty, mismatch;
    const auto plain = std::make_shared<GameEffects::Objects::ModifierObject>(12);
    GameEffects::Objects::PlotYields same{w, 0, &city, -1};
    object->SetInstanceId(12);
    check(!object->Equal(*plain) && !object->Equal(same), "yield identity includes object type and instance ID");
    same.SetInstanceId(12);
    check(object->Equal(same), "temporary objects compare by ID within the same type");
    check(!empty.Initialize({}, {}) && !empty.Apply(object, 1) && !empty.Remove(object, 1) &&
          !mismatch.Initialize(std::array{256, 512}, std::array{1, 2, 3}) &&
          rule.Initialize(std::array{511, -257, 512}, std::array{0, 1, 0}) &&
          !rule.Apply(plain, 1) && !rule.Remove(plain, 1), "reject invalid cardinalities and interfaces");
    check(rule.Apply(object, 2) && object->data.GetPlotYield(GameCore::YieldTypes(0)) == 3 &&
          object->data.GetPlotYield(GameCore::YieldTypes(1)) == -2 && rule.Remove(object, 2) &&
          !object->data.GetPlotYield(GameCore::YieldTypes(0)) && !object->data.GetPlotYield(GameCore::YieldTypes(1)),
          "arithmetic Q8 shifts, duplicate references and inverse removal");
    const auto id = w.AddPlotYields(p, city, 4);
    check(id == 1 && w.GetPlotYields(id) == &w.PlotModifiers().GetCollection().back().object->data &&
          w.PlotModifiers().GetCollection().back().object->GetInstanceId() == 1 && !w.GetPlotYields(2), "live handle lookup");
    w.RemovePlotYields(id);
    check(!w.GetPlotYields(id), "removed handle no longer resolves");
    auto temporary = std::make_unique<GameEffects::Objects::PlotYields>(w, p.index, &city, 4);
    temporary->EditPlotYields().ChangePlotYield(GameCore::YieldTypes(1), 2);
    std::unique_ptr<GameEffects::Objects::ModifierObject> disposable = std::move(temporary);
    disposable.reset();
    check(object->data.GetCity() == &city && object->GeometryPlot() == &p,
          "virtual deletion leaves borrowed city and plot alive");
}

void test_remove_all_yields() {
    Fixture f;
    GameEffects::ModifierSystem system;
    auto& w = f.w;
    auto& registry = w.PlotModifiers();
    registry.system = &system;
    const auto& city = *w.Create(0, {});
    const auto& p = *f.map.GetPlot(center);
    std::vector<Id> changes;
    registry.GetCollectionItemAddedEvent().Subscribe([&](const auto& item) {
        changes.push_back(item->GetInstanceId());
    });
    const auto first_id = w.AddPlotYields(p, city, 1);
    const auto second_id = w.AddPlotYields(p, city, 2);
    const auto& collection = registry.GetCollection();
    check(collection.size() == 2 && changes == std::vector<Id>{1, 2}, "published collection");
    collection.front().object->GetOnDestroyed().Subscribe([&](const auto&) {
        check(collection.empty() && !w.GetPlotYields(first_id) && !w.GetPlotYields(second_id),
              "all indexes detached before notification");
        changes.push_back(-1);
        w.AddPlotYields(p, city, 3);
    });
    collection.back().object->GetOnDestroyed().Subscribe([&](const auto&) { changes.push_back(-2); });
    registry.RemoveAllPlotYields(w);
    check(changes == std::vector<Id>{1, 2, -1, 3, -2} && collection.size() == 1 && w.GetPlotYields(3),
          "ordered cleanup preserves new entries and serial");
    registry.RemoveAllPlotYields(w);
    registry.RemoveAllPlotYields(w);
    check(collection.empty() && !w.GetPlotYields(3), "clear empty registry");
}

void test_yield_collections() {
    Fixture f;
    auto& w = f.w;
    const auto& p = *f.map.GetPlot(center);
    const auto& city = *w.Create(0, {});
    const auto& other = *w.Create(0, {});
    const auto owner = std::make_shared<GameEffects::Objects::ModifierObject>(45);
    auto& added = w.PlotModifiers().GetCollectionItemAddedEvent();
    {
        GameEffects::Collections::CityPlotYields observer(w);
        struct CitySubject final : GameEffects::Objects::ModifierObject, Modifiers::Events::CityInterface {
            GameCore::Player::ComponentID component{};
            GameEffects::IModifierObjectInterface* QueryInterface(const Modifiers::ObjectTypeId& type, bool) override {
                return type == GameEffects::ICityInterface::GetInterfaceTypeId() ? static_cast<GameEffects::ICityInterface*>(this) : nullptr;
            }
            GameCore::Player::ComponentID GetCityComponentId() const override { return component; }
            GameCore::City::Instance* EditCity() override { return nullptr; }
            GameCore::City::Instance* GetCity() const override { return nullptr; }
        };
        auto subject = std::make_shared<CitySubject>();
        check(observer.ObjectRelevant(subject), "initial component has an invalid owner and ID with type zero");
        subject->component.SetType(GameCore::Player::ComponentID::CITY);
        check(!observer.ObjectRelevant(subject), "component identity includes type");
        Modifiers::Objects untouched{owner};
        check(!observer.GetOwner() && observer.GetItems(untouched) && untouched == Modifiers::Objects{owner} &&
              added.Empty() && !observer.Initialize(owner) && added.Empty(), "unbound city yield observer");
        subject->component = city.GetComponentID();
        check(observer.Initialize(subject) && observer.OnInitialize() && !added.Empty(),
              "bind city yield event with a resolved component");
    }
    check(added.Empty(), "release city yield signal after rebinding");
    {
        auto player = std::make_shared<GameEffects::Collections::PlayerPlotYields>(w);
        auto item = std::make_shared<GameEffects::Objects::PlotYields>(w, 0, &city, -1);
        const auto old_owner = std::exchange(w.plots.at(0).owner, 0);
        check(player->Initialize(item) && player->OnInitialize() && !added.Empty(), "rebind player yield event");
        int hits = 0;
        player->GetOnItemsAddedOrRemoved().Subscribe([&](const auto&, bool) { ++hits; });
        added.Emit(item);
        check(hits == 1, "one player event after rebinding");
        player.reset();
        check(added.Empty(), "release player yield event");
        std::unique_ptr<GameEffects::Collections::SimpleCollection> plot =
            std::make_unique<GameEffects::Collections::SinglePlotYields>(w);
        check(plot->Initialize(owner) && plot->OnInitialize() && !added.Empty(), "rebind plot yield event");
        plot->GetOnItemsAddedOrRemoved().Subscribe([&](const auto&, bool) { ++hits; });
        added.Emit(item);
        check(hits == 2, "one plot event after rebinding");
        w.plots.at(0).owner = old_owner;
    }
    check(added.Empty(), "virtual deletion detaches plot yield event");
    {
        auto other = std::make_unique<Fixture>();
        GameEffects::Collections::SinglePlotYields observer(other->w);
        check(observer.Initialize(owner), "bind before replacing the registry");
        std::weak_ptr<GameEffects::PlotYields> registry = other->w.plot_modifiers;
        other->w.plot_modifiers.reset();
        check(!registry.expired(), "subscription protects the old signal");
        auto invalid = std::make_shared<GameEffects::Objects::PlotYields>(other->w, -1, nullptr, -1);
        Modifiers::Objects items;
        check(!observer.Initialize(invalid) && registry.expired() && observer.GetItems(items) && items.empty(),
              "rejected rebind releases the old registry immediately and clears the borrowed pointer");
    }
    {
        std::weak_ptr<GameEffects::PlotYields> registry;
        std::unique_ptr<GameEffects::Collections::SinglePlotYields> observer;
        {
            auto other_world = std::make_unique<Fixture>();
            observer = std::make_unique<GameEffects::Collections::SinglePlotYields>(other_world->w);
            check(observer->Initialize(owner), "bind short-lived world's plot signal");
            registry = other_world->w.plot_modifiers;
        }
        check(!registry.expired(), "bound message handle retains the registry");
        observer.reset();
        check(registry.expired(), "unsubscription releases the registry");
    }
    auto local = std::make_shared<GameEffects::Collections::CityPlotYields>(w);
    auto empire = std::make_shared<GameEffects::Collections::PlayerPlotYields>(w);
    auto single = std::make_shared<GameEffects::Collections::SinglePlotYields>(w);
    check(!local->OnInitialize() && !empire->OnInitialize() && single->OnInitialize(),
          "missing interfaces reject city and player, plot retains index zero");
    auto zero = std::make_shared<GameEffects::Objects::PlotYields>(w, 0, &city, -1);
    check(single->ObjectRelevant(zero), "default plot zero");
    auto invalid = std::make_shared<GameEffects::Objects::PlotYields>(w, -1, nullptr, -1);
    check(!single->Initialize(invalid), "negative single plot rejected");
    auto source = std::make_shared<GameEffects::Objects::PlotYields>(w, p.index, &city, -1);
    w.SetOwner(p, 0, city.key.id);
    check(local->Initialize(source) && empire->Initialize(source) && single->Initialize(source),
          "initialize live plot collections");
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    GameCore::Map::Improvement::Yields rules{f.map, defs};
    PlotYield::Player viewer;
    rules.players.slots[0] = {0, &viewer};
    w.BindPlotYields(rules);
    GameEffects::ModifierSystem system;
    w.PlotModifiers().system = &system;
    w.SetPurchasedByCity(center, 0, first);
    const auto old = w.PlotModifiers().GetCollection().front().object;
    check(*source < *old && !(*old < *source) && !(*old < *old) && source->Less(*old) &&
          (*old < *owner) == (owner->GetTypeId() < old->GetTypeId()), "plot order uses signed ID within type and reversed GUID otherwise");
    check(local->ObjectRelevant(old) && empire->ObjectRelevant(old) && single->ObjectRelevant(old) &&
          !local->ObjectRelevant(owner) && !empire->ObjectRelevant(owner) && !single->ObjectRelevant(owner),
          "match current ownership, player and plot interfaces");
    Modifiers::Objects items{owner};
    check(local->GetItems(items) && items == Modifiers::Objects{owner, old}, "enumeration appends in collection order");
    items.clear();
    check(empire->GetItems(items) && items == Modifiers::Objects{old}, "player enumeration");
    items.clear();
    check(single->GetItems(items) && items == Modifiers::Objects{old}, "single plot enumeration");
    Id notices = 0;
    auto observe = [&](const auto& item, bool add) { check(add && item == old, "matching addition"); ++notices; };
    auto a = local->GetOnItemsAddedOrRemoved().Subscribe(observe);
    auto b = empire->GetOnItemsAddedOrRemoved().Subscribe(observe);
    auto c = single->GetOnItemsAddedOrRemoved().Subscribe(observe);
    local->ItemAdded(owner);
    empire->ItemAdded(owner);
    single->ItemAdded(owner);
    local->ItemAdded(old);
    empire->ItemAdded(old);
    single->ItemAdded(old);
    a(); b(); c();
    check(notices == 3, "listeners forward only relevant additions");
    GameEffects::Effects::AdjustPlotYield bonus;
    check(bonus.Initialize(std::array{512}, std::array{0, 1}), "one amount applies to multiple yields");
    auto definition = std::make_shared<GameEffects::SimpleModifierDefinition>();
    definition->id = "territory";
    auto collection = std::make_shared<Modifiers::CollectionFactory>();
    collection->type = 1;
    collection->create = [local](const auto&) { return local; };
    auto effect = std::make_shared<Modifiers::EffectFactory>();
    effect->type = 2;
    effect->create = [bonus](const auto&, const auto&) { return bonus.Bind(); };
    definition->type = 3;
    system.GetLibrary().factories[3] = std::make_shared<GameEffects::Factories::DynamicModifierFactory>(
        Modifiers::Resolve{}, collection, effect);
    system.AddModifierDefinition(definition);
    const auto attached = system.AttachModifier(owner, "territory", true);
    check(!attached.code && attached.modifier && attached.modifier->IsActivated(), "attach plot effect");
    auto& modifier = *attached.modifier;
    auto& registry = w.PlotModifiers();
    const auto snapshot = registry.GetModifiers(1);
    check(snapshot.size() == 1 && snapshot.front() == attached.modifier &&
          registry.GetModifiers(0).empty() && registry.GetModifiers(UINT32_MAX).empty(),
          "typed affecting modifier and missing unsigned handles");
    {
        auto extra = system.AttachModifier(owner, "territory", true);
        auto both = registry.GetModifiers(1);
        check(extra.modifier && both == GameEffects::ModifierReferenceList{extra.modifier, attached.modifier} &&
              rules.GetYield(p, 1, 0) == 4, "affected order differs from attachment order");
        system.ClearModifier(extra.modifier);
        extra.modifier.reset();
        check(registry.GetModifiers(1) == GameEffects::ModifierReferenceList{nullptr, attached.modifier} &&
              both.front()->IsActivated(), "an outstanding list retains the removed instance and its affected slot");
    }
    check(registry.GetModifiers(1) == snapshot, "last reference release removes the extra yield");
    bool preview = false;
    w.yield_added = [&](const auto& effect) {
        const auto active = registry.GetModifiers(effect.id);
        preview = effect.id == 2 && active == snapshot && int(effect.object->data.GetImprovementOverride()) == 4;
    };
    check(rules.GetYield(p, 0, 0) == 2 && rules.GetYield(p, 1, 0) == 2 && !rules.GetYield(p, 0, 0, true),
          "worked plot consumes the existing modifier subject");
    check(rules.GetPlayerBonusYieldFromModifiers(4, p, 1) == 512 && preview && registry.GetModifiers(2).empty() && !w.GetPlotYields(2) &&
          modifier.GetSubjects() == Modifiers::Objects{old} && old->data.GetPlotYield(GameCore::YieldTypes(1)) == 2,
          "preview streams a temporary subject, then destroys it without replacing the permanent handle");
    w.yield_added = {};
    w.SetPurchasedByCity(center, 0, next);
    check(registry.GetModifiers(1).empty() && registry.GetModifiers(3).empty() &&
          snapshot.front() == attached.modifier, "removed and unmatched handles do not invalidate returned lists");
    check(!local->ObjectRelevant(old) && modifier.GetSubjects().empty() && modifier.GetTrackedObjects().empty() &&
          !rules.GetYield(p, 0, 0) && old->data.GetPlotYield(GameCore::YieldTypes(0)) == 2 &&
          rules.plots.at(p.index).effects == w.GetPlotYields(3), "transfer drops temporary subject without reversing it");
    w.SetPurchasedByCity(center, 0, city.key.id);
    check(rules.GetYield(p, 0, 0) == 2 && modifier.GetSubjects().size() == 1,
          "replacement streams to active modifier");
    modifier.Deactivate();
    check(!rules.GetYield(p, 0, 0) && registry.GetModifiers(4).empty(), "deactivation reverses the applied changes");
    modifier.Activate();
    w.center_district = -1;
    CityTransfer::World transfers{w};
    transfers.RefreshViews();
    Id destroyed = 0, sight = 0;
    transfers.effects.signal = [&](CityTransfer::Step step, GameCore::City::Instance& failed, Id) {
        if (step == CityTransfer::Step::destroying) {
            check(failed.key.id == 0x30002 && failed.identity.location == center,
                  "teardown sees failed center and city ID");
            ++destroyed;
        }
        check(step != CityTransfer::Step::displace_spies && step != CityTransfer::Step::remove_parks,
              "failed placement always uses transfer teardown");
    };
    w.visibility = [&](Id, Id, Id delta) { sight += delta; };
    check(!w.Create(0, {}, center, false) && !f.tile(center).yield_effect &&
          !rules.plots.at(p.index).effects && modifier.GetSubjects().empty() &&
          w.PlotModifiers().GetCollection().empty() && destroyed == 1 && sight == -7,
          "failed replacement clears ownership, modifier subjects and sight");
    w.SetPurchasedByCity(center, 0, city.key.id);
    check(rules.GetYield(p, 0, 0) == 2 && modifier.GetSubjects().size() == 1 && sight == 0,
          "subsequent purchase restores modifiers and sight");
    w.SetOwner(p, -1, init::none);
    check(!rules.plots.at(p.index).effects && modifier.GetSubjects().empty() && w.PlotModifiers().GetCollection().empty() &&
          f.gameplay.calls == 601 && other.key.id == next, "release destroys current subject without RNG consumption");
}

void test_plot_domains() {
    Fixture f;
    auto& w = f.w;
    auto& tile = f.tile(center);
    const auto& plot = *f.map.GetPlot(center);
    tile.SetDomainValid(0x8001, true);
    tile.SetDomainValid(1, false);
    check(tile.valid_domains == -32768, "16-bit domain mask");
    w.SetValidDomains(plot);
    check(tile.valid_domains == 22 && w.IsValidForDomain(plot, 1) && w.IsValidForDomain(plot, 2) &&
          w.IsValidForDomain(plot, 4) && !w.IsValidForDomain(plot, 3) && !w.IsValidForDomain(plot, 5),
          "ordinary land domain reset");
    auto& water = f.tile({19, 11});
    water.water = true;
    water.landmass = 2;
    check(w.IsCoastalLand(plot, 0) && !w.IsCoastalLand(plot, 1), "positive minimum needs landmass");
    w.landmass_sizes[2] = 9;
    check(!w.IsCoastalLand(plot, -1) && w.IsCoastalLand(plot, 9) && !w.IsValidForDomain(plot, 0),
          "stock minimum ten, ordinary coast cannot accept ships");
    tile.city = true;
    w.SetValidDomains(plot);
    check(tile.valid_domains == 23, "coastal city");
    water.impassable = true;
    check(!w.IsCoastalLand(plot, 0) && !w.IsValidForDomain(plot, 0), "impassable water excluded");
    tile.water = true;
    w.SetValidDomains(plot);
    check(!w.IsCoastalLand(plot, 0) && tile.valid_domains == 19, "water domains");
}

void test_city_hexspace() {
    Fixture f;
    GameCore::City::Instance city{{0, first}, f.roster().religion};
    using Hex = CityHexspace;
    check(Hex::ComputePlotsFromRadius(-1) == 0 && Hex::ComputePlotsFromRadius(0) == 1 &&
          Hex::ComputePlotsFromRadius(2) == 19 && Hex::ComputePlotsFromRadius(4) == 61 &&
          Hex::GetNumPlots() == 37, "city ring sizes");
    check(!Hex::GetPlotFromCityIndex(f.map, city, 0) &&
          !Hex::GetPlotFromCenterLocation(f.map, center, -1) &&
          !Hex::GetPlotFromCenterLocation(f.map, center, 37), "invalid city or index");
    city.identity.location = center;
    check(Hex::GetPlotFromCityIndex(f.map, city, 0) == f.map.GetPlot(center) &&
          Hex::GetPlotFromCityIndex(f.map, city, 7) == f.map.GetPlot(target) &&
          Hex::GetPlotFromCityIndex(f.map, city, 36) == f.map.GetPlot(635), "center and ring positions");
    check(!Hex::GetPlotFromCenterLocation(f.map, {0, 0}, 4) &&
          Hex::GetPlotFromCenterLocation(f.map, {0, 0}, 5) == f.map.GetPlot(43),
          "clipped ring retains indices and wraps horizontally");
}

void test_plot_quotes() {
    PlotFixture f;
    auto& p = f.purchase;
    check(p.GetPlotPurchaseCost(init::invalid) == -1 && p.GetPlotPurchaseCost({18, 26}) == -1 &&
          p.GetPlotPurchaseCost(center, true) == -1 && p.GetPlotPurchaseCost({22, 11}, true) == -1,
          "invalid, owned and distant tiles");
    check(p.GetPlotPurchaseCost({21, 11}) == -1 && p.GetPlotPurchaseCost({21, 11}, true) == 75,
          "bypass relaxes only owner adjacency");
    f.roster().techs.acquired[0] = true;
    f.roster().culture.acquired[0] = true;
    check(p.GetPlotPurchaseCost(target) == 100, "25 percent technology outruns 20 percent civics");
    f.roster().culture.acquired[1] = true;
    check(p.GetPlotPurchaseCost(target) == 130, "40 percent civics outruns technology");
    f.grants.economic = Economic{67};
    check(p.GetPlotPurchaseCost(target) == 85, "speed applied before divisor");
    f.founded.EditGold().terrain_modifiers.resize(2);
    p.ChangePlotCostModifier(-21);
    p.ChangePlotCostTerrainModifier(1, 33);
    check(p.gold == &f.founded.GetGold() && p.gold->plot_cost_modifier == -21 &&
          p.gold->terrain_modifiers[1] == 33 && p.GetPlotCostModifier() == -21 && p.GetPlotCostTerrainModifier(0) == 0 &&
          p.GetPlotCostTerrainModifier(1) == 33 && p.GetPlotPurchaseCost(target) == 67,
          "city percentage follows rounding, unknown terrain skips modifier");
    f.tile(target).terrain = 1;
    check(p.GetPlotPurchaseCost(target) == 89, "terrain percentage applied to truncated city quote");
    p.ChangePlotCostModifier(-79);
    std::vector<Hash> result{999};
    check(p.GetPlotPurchaseCost(target) == 0 && !p.CanPurchasePlots(&result) &&
          result == std::vector<Hash>{999}, "no positive quotes leaves result untouched");
    p.ChangePlotCostModifier(-10);
    check(p.GetPlotPurchaseCost(target) == -10 && !p.CanPurchasePlots(), "no minimum price");
    p.ChangePlotCostModifier(110);
    f.founded.identity.location = {0, 11};
    f.tile({43, 11}).owner = 0;
    check(p.GetPlotPurchaseCost({42, 11}) == 85, "seam adjacency and wrapped pricing distance");
    p.treasury.SetGoldBalance(0);
    check(p.treasury.CanAffordUnit(first, 0, 0, p), "bound live city with zero quote");
    p.city = next;
    check(!p.treasury.CanAffordUnit(next, 0, 0, p) && !p.treasury.CanAffordBuilding(next, 0, p) &&
          !p.treasury.CanAffordDistrict(next, 0, p), "missing live roster entry cannot quote");
    p.city = first;
    p.territory = nullptr;
    check(!p.CanPurchasePlots() && !p.treasury.CanAffordPlot(first, target, p), "no parent city");
}

void test_plot_admission() {
    PlotFixture f;
    auto& p = f.purchase;
    std::vector<Hash> result{999};
    p.plot_purchase_enabled = false;
    check(p.CanPurchasePlots() && !p.CanStart(f.request, true, &result) && result.front() == 999,
          "capability checked in command even in preview");
    p.plot_purchase_enabled = true;
    f.config.slots[0].level = init::none;
    check(!p.CanPurchasePlots(&result) && !f.commands.CanStart(f.request), "missing level");
    f.config.slots[0].level = init::major;
    f.w.annex_with_gold.clear();
    check(!p.CanPurchasePlots(&result) && result.front() == 999, "level cannot annex with gold");
    f.w.annex_with_gold.insert(init::major);
    check(p.CanPurchasePlots(&result) && result == std::vector<Hash>{
        591, 548, 504, 460, 415, 414, 413, 457, 500, 545, 589, 590}, "city index order");
    auto& neighbor = f.w.plots.at(547);
    bool found = false;
    neighbor.purchased = WorkerCityID{1, first};
    p.CheckOwningCity(f.map.GetPlot(547), found);
    check(!found, "component owner mismatch");
    neighbor.purchased = WorkerCityID{0, next};
    p.CheckOwningCity(f.map.GetPlot(547), found);
    check(!found && p.GetPlotPurchaseCost(target) == 50 &&
          std::ranges::count(p.GetPurchasablePlots(), target_index) == 0,
          "owner adjacency permits quote while list requires matching city");
    neighbor.purchased = f.founded.key;
    p.CheckOwningCity(f.map.GetPlot(547), found);
    p.CheckOwningCity(nullptr, found);
    p.CheckOwningCity(f.map.GetPlot(target), found);
    check(found, "ring match retained");
    std::vector<Hash> base_plots;
    check(p.CanStartBase(f.request, true, &base_plots) && base_plots == result &&
          p.CanStartXP1(f.request, false, &base_plots) && base_plots == result,
          "base and XP1 plot lists share capability and city eligibility");
    f.request.SetPlot(init::invalid);
    int completions = 0;
    p.base_start = [&] { ++completions; };
    p.treasury.SetGoldBalance(50 * 256 - 1);
    check(p.CanStart(f.request) && !p.StartBase(f.request) && completions == 1, "invalid location reaches base");
    f.request.SetPlot(target);
    check(!p.treasury.CanAffordPlot(next, target, p) && !p.treasury.CanAffordPlot(first, target, p) &&
          p.CanStart(f.request) && !p.Start(f.request) && completions == 2 &&
          p.treasury.GetGoldBalance() == 50 * 256 - 1 && f.tile(target).owner == -1 &&
          f.founded.turn.culture.plots_acquired == 6 && f.gameplay.calls == 601, "one Q8 short");
    p.treasury.ChangeGoldBalance(1);
    check(p.treasury.CanAffordPlot(first, target, p) && !p.treasury.CanAffordPlot(next, target, p),
          "exact balance and city lookup");
    p.plot_purchase_enabled = false;
    check(!p.CanStart(f.request) && p.StartXP1(f.request) && completions == 3 &&
          !p.treasury.GetGoldBalance(), "direct execution trusts command capability");
    check(!p.Start(f.request) && completions == 4 && f.founded.turn.culture.plots_acquired == 7,
          "owned plot cannot be purchased twice");
}

void test_base_plot_purchase() {
    PlotFixture f;
    auto& p = f.purchase;
    p.treasury.SetGoldBalance(50 * 256);
    std::string order;
    p.plot_report = [&](PlotCoord location) {
        check(location == target && f.tile(target).owner == 0 && !p.treasury.GetGoldBalance(),
              "base plot report follows debit and annexation");
        order += 'R';
    };
    p.plot_signal = [&](const GameCore::Map::IInstance::Plot& tile) { check(tile.index == target_index, "plot signal"); order += 'S'; };
    p.base_start = [&] { order += 'C'; };
    check(p.StartBase(f.request) && !p.StartBase(f.request) && order == "RSCC" && f.gameplay.calls == 601,
          "base plot success then duplicate rejection still completes command");
}

void test_recorded_plot_purchase() {
    // Archived native-small-city-plot-purchase-2, case 63283. The worker
    // yields, cached next plot and callback observations are synthetic.
    PlotFixture f;
    auto& p = f.purchase;
    auto& treasury = p.treasury;
    auto& city = f.founded;
    const auto& tile = f.tile(target);
    auto& border = city.turn.culture;
    std::vector<Hash> list;
    treasury.SetGoldBalance(2560);
    treasury.SetGoldBalance(0);
    check(f.request.plot == target && !f.request.parameters && tile.owner == -1 &&
          p.GetPlotPurchaseCost(target) == 50 && f.commands.CanStart(f.request, false, &list) &&
          list.size() == 12 && list.front() == target_index &&
          !treasury.CanAffordPlot(first, target, p), "zero-gold probe without execution");
    treasury.SetGoldBalance(256000);
    check(f.commands.CanStart(f.request) && treasury.CanAffordPlot(first, target, p) &&
          f.commands.CanStart(f.request), "funded and selected");
    border.next_plot = 591;
    border.stored_q8 = 712;
    std::string events;
    treasury.gold_report = [&](Id player) {
        check(!player && treasury.GetGoldBalance() == 243200 && tile.owner == -1, "debit before ownership");
        events += 'G';
    };
    treasury.gold_signal = [&](Id player, Id amount) {
        check(!player && amount == 950 && tile.owner == -1, "gold signal before annexation");
        events += 'S';
    };
    const auto workers = f.w.workers;
    city.citizens.plots.resize(8);
    f.w.workers = [&](GameCore::City::Instance& record) {
        auto inputs = workers(record);
        auto& plots = f.plots.at(first);
        plots.push_back(WorkerPlot{target, true, tile.working == record.key});
        inputs.plots = plots;
        f.worker_rules.plots.at(f.map.GetPlotIndex(target)).terrain = 2;
        return inputs;
    };
    f.w.dispatch = [&](Step step, GameCore::City::Instance* record, GameCore::Unit::Instance*, Id index) {
        check(record == &city && index == 591 && tile.purchased == city.key && tile.working == city.key,
              "new ownership visible during annexation");
        if (step == Step::activate_improvement) events += 'I';
        if (step == Step::annexed) {
            check(border.next_plot == -1 && border.plots_acquired == 7 &&
                  city.citizens.GetPlotIndexWorkers(7) == 1, "border and workers updated before report");
            events += 'A';
        }
    };
    p.plot_report = [&](PlotCoord location) { check(location == target, "report location"); events += 'R'; };
    p.plot_signal = [&](const GameCore::Map::IInstance::Plot& plot) { check(plot.index == 591, "signal tile"); events += 'P'; };
    p.base_start = [&] { events += 'B'; };
    check(f.commands.Start(f.request) && events == "GSIARPB", "funded execution order");
    check(treasury.GetGoldBalance() == 243200 && tile.owner == 0 && p.GetPlotPurchaseCost(target) == -1 &&
          f.commands.CanStart(f.request, false, &list) && treasury.CanAffordPlot(first, target, p),
          "completed probe, invalid quote still affordable");
    check(f.w.yield_serial == 8 && f.w.PlotModifiers().GetCollection().size() == 8 && tile.yield_effect == 8 &&
          f.w.PlotModifiers().GetCollection().back().city == city.key && f.w.PlotModifiers().GetCollection().back().plot == 591 &&
          tile.valid_domains == 22, "yield effect follows center and first ring on supplied land");
    // Comparison-only territory snapshot for case 63283, in yield-effect ID order.
    constexpr std::array<Id, 8> plots_by_effect{502, 547, 501, 459, 458, 503, 546, 591};
    for (Hash index = 0; index < plots_by_effect.size(); ++index) {
        const auto& attr = f.w.GetCityAttributes(*f.map.GetPlot(plots_by_effect[index]));
        check(attr.GetPlayer() == 0 && attr.purchased == WorkerCityID{0, first} &&
              attr.GetPlotYieldEffect() == index + 1 && attr.valid_domains == 22 &&
              attr.AreAllDomainsValid(22), "archived purchase plot owner, effect and domain mask");
    }
    BorderExpansion costs{f.map, f.gameplay, true, true, true, 10, 4, 1.0f};
    check(!border.plots_from_culture && border.GetCultureCostNextPlot(costs, Economic{100}) == 10,
          "gold purchase leaves culture cost unchanged");
    check(border.stored_q8 == 712 && list.size() == 14 && list.front() == 548 &&
          p.GetPlotPurchaseCost({20, 14}) == 75 && city.citizens.assigned == 1 && !city.queue.Front(),
          "new third-ring options without culture or production spending");
    check(f.gameplay.seed == 3017048674u && f.gameplay.calls == 601 && !f.gameplay.resets &&
          !f.gameplay.locks && f.gameplay.sync == 1, "recorded gameplay random state");
}

void test_split_reports() {
    Fixture f;
    auto& w = f.w;
    GameCore::Unit::Manager lifetime{w};
    FormationCommands::State manager{lifetime, {}, {}, {}};
    f.grants.formations = &manager;
    auto& player = f.roster();
    auto& roster = player.movement;
    auto& group = roster.formations.at(first);
    auto* third = f.grants.Create(0, f.grants.types[21].hash, init::none);
    check(third, "third member");
    group.members = {first, next, third->id};
    roster.units.at(next).formation = first;
    roster.units.at(third->id).formation = first;
    roster.units.at(next).remaining_q8 = 127;
    roster.units.at(third->id).remaining_q8 = 333;
    using Component = UnitLifetime::Component;
    using Report = std::tuple<Hash, Component, Component>;
    const auto a = UnitLifetime::GetComponentID(f.unit());
    const auto b = UnitLifetime::GetComponentID(player.units.at(next));
    const auto c = UnitLifetime::GetComponentID(*third);
    const auto none = FormationCommands::no_unit;
    constexpr Hash split = 0x45b4e4f8, refresh = 0xcc1b6864;
    std::vector<Report> reports;
    manager.report = [&](Hash type, Component unit, Component partner) {
        reports.emplace_back(type, unit, partner);
    };
    w.dispatch = [&](Step step, GameCore::City::Instance*, GameCore::Unit::Instance* unit, Id) {
        check(step == Step::formation_changed && !roster.units.at(unit->id).formation &&
              reports.empty() && group.remaining_q8 == (unit->id == first ? 127 : 333),
              "detachment and attribute update precede split signal and report");
        f.steps.push_back(step);
    };
    w.RemoveUnit(0, first, first);
    check(group.members == std::vector<Hash>{next, third->id} &&
          reports == std::vector<Report>{{split, a, none}, {refresh, c, none}, {refresh, c, none}},
          "old end and shifted suffix repeat last member for three-unit group");
    reports.clear();
    w.RemoveUnit(0, first, first);
    check(reports == std::vector<Report>{{refresh, b, none}, {refresh, c, none}} &&
          f.steps.size() == 1, "absent member still refreshes live formation reports");
    reports.clear();
    w.RemoveUnit(0, first, next);
    check(reports == std::vector<Report>{{split, b, c}, {refresh, c, none}},
          "exactly one remaining member supplies the partner component");
    reports.clear();
    group.members.push_back(0xff01);
    w.RemoveUnit(0, first, 0xff01);
    check(reports == std::vector<Report>{{refresh, c, none}} && f.steps.size() == 2,
          "unresolved ID erased without split signal");
    reports.clear();
    group.has_moved = group.can_capture = group.embarked = true;
    w.RemoveUnit(0, first, third->id);
    w.RemoveUnit(0, first, third->id);
    check(group.members.empty() && group.domain == -1 && group.remaining_q8 == 9001 * 256 &&
          group.has_moved && !group.can_capture && !group.embarked && reports.empty() &&
          f.steps.size() == 2 && f.gameplay.calls == 601, "empty formation is refreshed without reports");
}

void test_removal() {
    Fixture f;
    auto& w = f.w;
    auto& u = f.unit();
    w.Remove(u);
    w.Remove(u);
    check(!u.operations.delayed_death && !u.operations.location.IsValid() &&
          f.steps == std::vector<Step>{Step::remove_sight}, "direct removal once");
    w.DelayedDestroy(nullptr);
    w.DelayedDestroy(&u);
    w.DelayedDestroy(&u);
    check(u.operations.delayed_death && f.steps.size() == 2, "delayed destroy once");
    w.Destroy(nullptr);
    w.RemoveUnit(0, first, next);
    check(f.roster().movement.units.at(first).formation == first, "missing member");
    w.RemoveUnit(0, first, first);
    check(!f.roster().movement.units.at(first).formation, "detach");
    w.DestroyFormation(0, {});
    w.DestroyFormation(0, first);
    check(!f.roster().movement.formations.contains(first), "erase empty formation");
    Fixture group;
    auto& movement = group.roster().movement;
    movement.formations.at(first).members.push_back(next);
    group.w.DestroyFormation(0, next);
    movement.units.at(next).formation = first;
    constexpr Hash split = 0x30001;
    group.w.DelayedDestroy(&group.unit());
    check(movement.formations.at(first).members == std::vector<Hash>{next} &&
          movement.formations.at(split).members == std::vector<Hash>{first} &&
          movement.units.at(first).formation == split, "group split reuses the freed slot");
}

void test_localized_name() {
    struct LocalEngine final : GameCore::Interfaces::IEngineUtility1, private GameCore::Context::Globals {
        IEngineUtility1* prev_engine = ms_pkEngineUtility;
        GameCore::Game::Instance* prev_game = ms_pkCurrentGame;
        std::vector<unsigned int> events;
        explicit LocalEngine(GameCore::Game::Instance* game) {
            ms_pkEngineUtility = this;
            ms_pkCurrentGame = game;
        }
        ~LocalEngine() {
            ms_pkEngineUtility = prev_engine;
            ms_pkCurrentGame = prev_game;
        }
        int SendEvent(unsigned int event, const Data::TypedVariantMap&) override {
            events.push_back(event);
            return 0;
        }
        bool HasGameCoreLock() override { return true; }
        void ReleaseGameCoreLock() override {}
        void GetGameCoreLock() override {}
        void SendCacheEvent(unsigned, GameCore::Events::CacheEventStreamID) override {}
        void BeginEventBlock(unsigned) override {}
        void EndEventBlock(unsigned) override {}
    };

    Simulation::Test::ConstructionFixture fixture;
    Simulation::Components::Context context;
    GameCore::XP2::Game::Instance game{context, {}, fixture.config, fixture.map_rng, fixture};
    game.state->game.signals = Simulation::Initialization::make_signals();
    LocalEngine engine(&game);
    std::vector<std::string> renamed;
    const auto sub = game.state->game.GetSignals().city_renamed.Subscribe([&](const GameCore::City::Instance& city) {
        renamed.push_back(city.name);
    });

    GameCore::Player::Religion religion;
    GameCore::City::Instance city({0, 1}, religion);
    city.SetComponentID(0, 1);
    city.SetLocalizedName(GameCore::LocalizationString("Alpha"));
    check(city.name == "Alpha" && renamed.empty() && engine.events.empty(),
          "unplaced first localized name emits neither signal nor report");

    city.identity.location = center;
    city.SetLocalizedName(GameCore::LocalizationString("Alpha"));
    check(renamed.empty() && engine.events == std::vector<unsigned int>{0xd4820ab3u},
          "placed same localized name sends report without rename signal");

    city.SetLocalizedName(GameCore::LocalizationString("Beta"));
    check(city.name == "Beta" && renamed == std::vector<std::string>{"Beta"} &&
          engine.events == std::vector<unsigned int>{0xd4820ab3u, 0xd4820ab3u},
          "placed changed localized name emits signal and sends report");
}

} // namespace

int main() {
    try {
        test_rules();
        test_instance_events();
        test_component_construction();
        test_city_archive();
        test_city_construction();
        test_city_subscriptions();
        test_initialize();
        test_city_events();
        test_district_owner();
        test_city_slots();
        test_location();
        test_border_effects();
        test_preview();
        test_opening();
        test_second();
        test_founding_reports();
        test_founding_names();
        test_placement();
        test_territory();
        test_culture_acquisitions();
        test_live_buyable();
        test_founding_bonus_plots();
        test_wrapped_buyable();
        test_city_plots();
        test_ownership();
        test_attributes();
        test_annex_transition();
        test_placement_effects();
        test_yield_interfaces();
        test_yield_objects();
        test_remove_all_yields();
        test_yield_collections();
        test_plot_domains();
        test_city_hexspace();
        test_plot_quotes();
        test_plot_admission();
        test_base_plot_purchase();
        test_recorded_plot_purchase();
        test_split_reports();
        test_removal();
        test_localized_name();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2894b40 Instance::GetLocalizedName
// XP2 test 0x2898500 Instance::RestoreVisualState
// XP2 test 0x2898630 Instance::RestoreVisibility

// XP2 test 0x28c6d10 Resources::toString
