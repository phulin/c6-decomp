#include "Simulation/FoundCity/Parameters.hpp"
#include "Simulation/Stats/Units.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "Simulation/Religion/City.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "ResearchFixture.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/City/Training.hpp"
#include "YieldEffectFixture.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "AmountEffectFixture.hpp"

#include "GameCore/City/Gold.hpp"
#include "GameCore/Unit/Promotions.hpp"
#include "GameEffects/Effects/Production.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Religion.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "Simulation/FoundCity/CityConstruction.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include "GameEffects/Effects/Religion.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Player/Bonuses.hpp"

#include <algorithm>
#include <array>
#include <iostream>
#include <stdexcept>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace {
using namespace Simulation;
using namespace Simulation::Initialization;
using GameCore::Utilities::MakeHash;

constexpr PlotCoord center{18, 11}, east{19, 11}, west{17, 11};
constexpr Id scout = 20;
constexpr Hash scout_hash = 0x6f961899u;
constexpr std::size_t count = 22;

void Check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture : Effects, Simulation::Religion::FaithEffects, Simulation::Movement::Reporter, Simulation::Religion::Effects {
    GameCore::Configuration::Game::Instance config;
    GameCore::Phase::Processor turns;
    GameCore::Random gameplay, map_random;
    Simulation::Map::LiveCityMap map{44, 26, true, false};
    Initializer game{config, turns, gameplay, map_random, *this, &map};
    GameCore::Game::Techs techs;
    GameCore::Game::Culture culture;
    Policies::Rules policies;
    World::Religion faith;
    StartingGrants grants{game, techs, culture, policies, faith, *this, *this};
    GrantPlayer& player = Init();
    GameCore::Player::Congress congress;
    std::array<Stats::UnitDefinition, count> stats_defs{};
    GameCore::Player::Stats stats{player.treasury, congress, {}, {}, stats_defs};
    City city{3, 0};
    GameCore::City::BuildQueue queue;
    PlayerUnitProduction costs;
    std::array<TrainingDefinition, count> defs{};
    UnitTraining training{defs, costs, &city};
    CityTraining live{grants, stats, 0, 65536, center};
    GameCore::City::Religion city_religion;
    GameCore::Game::Religion religions{map, *this};
    Simulation::Religion::FaithInputs faith_inputs{faith};
    CityPurchase purchase{queue, 65536, player.treasury, player.religion, faith_inputs, *this};
    GameCore::AI::ValueManager plot_defs{{0, 1, 2, 3, 4, 5}};
    GameCore::Map::Improvement::Yields plots{map, plot_defs};
    ZoningDefinition zones[2]{};
    GameCore::Player::Districts district_costs{zones, {10, 10}};
    PlotYield::DistrictState a{0, true}, b{1, true};
    DistrictWork first{a, 503, 10, nullptr, 2}, second{b, 501, 10, nullptr, 2};
    GameCore::City::Districts districts{district_costs, plots, {}, 502};

    GrantPlayer& Init() {
        config.slots[0] = GameCore::Configuration::Player::Instance{3, 0x1234, 0xabcd, major};
        grants.types.resize(count);
        return grants.State(0);
    }

    Fixture() {
        game.grants = &grants;
        gameplay.Initialize(3017048674u);
        gameplay.calls = 601;
        gameplay.SetSynchronous(true);
        grants.plot = [](const GameCore::Unit::Instance&, const GameCore::Map::IInstance::Plot&) { return PlacementPlot{}; };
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

    GameCore::Unit::Instance* Create(Id type = scout, Id formation = 0) {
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
    void Send(Simulation::Movement::Event) override {}
    bool CanTrain(Hash, Id) override { return false; }
    bool CanConstruct(Hash, Id) override { return false; }
    Id PurchaseCost(Hash, Simulation::Religion::FaithItem, Id, Id) override { return 0; }
    std::vector<Id> faith_notices;
    void NotifyPurchase(Id, Simulation::Religion::FaithItem, Id type) override { faith_notices.push_back(type); }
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
};

void CheckScout() {
    for (bool buy : {true, false}) {
        Fixture f;
        auto& p = f.player;
        // Seed two occupied slots as in the selected player-zero snapshots.
        f.grants.InitUnit(0, 0, center);
        f.grants.InitUnit(0, 21, east);
        std::string trace;
        f.grants.dispatch = [&](GrantStep step, Id owner, GameCore::Unit::Instance* unit, Id value) {
            if (step == GrantStep::game_unit) {
                Check(owner == 0 && value == 65536 && !unit->operations.location.IsValid(),
                      "originating city reaches the pre-placement signal");
                trace += 'G';
            }
            if (step == GrantStep::player_unit) trace += 'P';
            if (step == GrantStep::entry_effects) trace += 'E';
        };
        f.live.created = [&](GameCore::Unit::Instance& u, Hash city) {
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
              p.movement.formations.at(196610).GetLocation() == center && group.members.size() == 1 &&
              group.members.front() == 196610 && moving.remaining_q8 == (buy ? 0 : 768) &&
              group.remaining_q8 == moving.remaining_q8 && group.domain == 2, "archived Scout fields");
        Check(f.gameplay.calls == 601 && f.gameplay.seed == 3017048674u && !f.map_random.calls &&
              !f.gameplay.resets && !f.gameplay.locks && f.gameplay.sync == 1 &&
              f.grants.layer_zero_counts.at(502) == 2 && f.stats.GetNumUnitsConstructed(scout) == 1,
              "live map, construction count and unchanged gameplay state");
    }
}

void CheckCopyTraining() {
    Fixture f;
    GameCore::City::Placement cities{f.grants, f.religions};
    CityTransfer::World world{cities};
    CityTransfer::Player owner{world, 0};
    CityTransfer::Roster roster{owner};
    f.game.players[0].id = 0;
    PlayerPromotions promotions{f.gameplay, 5, {}, {}};
    UnitManager manager{f.player, f.training, promotions};
    f.player.unit_manager = &manager;
    GameCore::Tag::Repository tags{{"UNIT_SCOUT"}, {"TEST_TAG"}, {{scout_hash, 0}}, {{0, 0}}};
    f.training.tags = &tags;
    f.defs[scout].type = "UNIT_SCOUT";
    f.defs[scout].hash = scout_hash;
    f.defs[scout].formation_class = 1;
    GameCore::City::Instance city{{0, 65536}, f.player.religion};
    auto& q = city.queue;
    q = std::move(f.queue);
    city.per_unit.resize(2);
    q.parent = &city;
    Test::YieldEffectFixture args;
    auto yield = args.Create<GameEffects::Effects::GrantCityYieldUnitCreated>(
        "YIELD_PRODUCTION", "10.5", "UnitProductionPercent");
    auto unit = std::make_unique<GameCore::Definition::Unit>();
    unit->SetUnitType("UNIT_SCOUT");
    unit->SetCollectionIndex(scout);
    const_cast<GameCore::Definition::UnitCollection&>(GameCore::Definitions::GetUnitDefinitions()).push_back(std::move(unit));
    args.definition->arguments = {{"Amount", "1"}, {"UnitType", "UNIT_SCOUT"}};
    auto copy = GameEffects::Factories::CreateInitialized<GameEffects::Effects::AdjustExtraUnitCopy>(args.params);
    args.definition->arguments = {{"Amount", "1"}, {"Tag", "TEST_TAG"}};
    auto tagged = GameEffects::Factories::CreateInitialized<GameEffects::Effects::AdjustExtraUnitCopyTag>(args.params);
    Check(yield->Apply(&city) && copy && copy->Apply(&f.game.players[0]) && tagged && tagged->Apply(&city) &&
        q.GetExtraUnitCopy(scout) == 2, "two extra copies and production yields");
    std::string trace;
    f.training.grant_yield = [&](Id type, Id amount) {
        Check(type == 1 && amount == 768, "ten percent of each Scout");
        trace += 'Y';
    };
    f.training.game_signal = [&](Hash id) {
        Check(f.player.units.at(id).type == scout, "unit on live roster before signal");
        if (f.player.units.size() == 1) Check(copy->Remove(&f.game.players[0]), "remove one copy during creation");
        trace += 'G';
    };
    q.entries = {{{ProductionKind::unit, scout}}};
    Check(q.AddProgress({30, scout_hash}, 8193, 7937, true) && trace == "YGYG" && q.IsEmpty() &&
        f.player.units.size() == 2 && f.stats.GetNumUnitsConstructed(scout) == 2 &&
        f.gameplay.calls == 601 && f.gameplay.seed == 3017048674u && !f.map_random.calls,
        "live copy count checked again after each training signal without RNG");
    Check(tagged->Remove(&city) && yield->Remove(&city) && !q.GetExtraUnitCopy(scout) &&
        !city.GetYieldPerUnitComplete(GameCore::YieldTypes(1)), "city and player effects return to baseline");
}

void CheckLiveFaithPurchase() {
    Fixture f;
    Components::Context context;
    Components::Game components{context, {}};
    auto& manager = components.CreatePlayerManager();
    f.game.components = &components;
    GameCore::Player::Instance owner;
    owner.id = 0;
    const Hash keys[]{0x7530bd65u, 0xc25143f9u};
    auto component = std::make_unique<GameCore::Player::Bonuses>(keys);
    auto& bonuses = *component;
    bonuses.Initialize(owner);
    bonuses.policies = &f.player.policies;
    manager.bonuses_index = 0;
    manager.roster[0].AddComponent(component.release());
    GameCore::City::Placement world{f.grants, f.religions};
    GameCore::City::Instance city{{0, 65536}, f.player.religion,
        FoundCity::CityConstruction{.world = &world, .production = {1, count, 2, 0, 0}}};
    city.identity.location = center;
    city.queue.effects.units = &f.training;
    city.queue.effects.districts = &f.districts;
    f.defs[scout].hash = scout_hash;
    const Simulation::Religion::FaithCity cities[]{{.id = 65536, .record = &city}};
    f.faith_inputs.cities = cities;
    CityPurchase purchase{city.queue, 65536, f.player.treasury, f.player.religion, f.faith_inputs, f};
    PurchaseRequest request;
    request.SetUnit(scout, 0, 502, PurchaseYield::faith);
    const auto coins = static_cast<GameCore::YieldTypes>(PurchaseYield::gold);
    const auto faith = static_cast<GameCore::YieldTypes>(PurchaseYield::faith);
    const auto single = static_cast<GameCore::MilitaryFormationTypes>(0);
    auto& gold = city.gold;
    gold.ChangeUnitCostModifier(scout, 10);
    bonuses.ChangeFlatBonus(GameCore::GovernmentBonusTypes(keys[0]), 15);
    bonuses.ChangeFlatBonus(GameCore::GovernmentBonusTypes(keys[1]), 25);
    Check(gold.GetPurchaseCostByHash(coins, scout_hash, single) == 90 &&
          gold.GetPurchaseCostByHash(faith, scout_hash, single) == 35 &&
          purchase.GetUnitPurchaseCost(PurchaseYield::faith, scout, 0) == 35,
          "owner currency bonuses and city discount combine before rounding");
    f.player.policies.anarchy_end = 0;
    Check(gold.GetPurchaseCostByHash(faith, scout_hash, single) == 50,
          "anarchy suppresses the owner bonus while retaining the city discount");
    f.player.policies.anarchy_end = -1;

    BuildingCompletion completion{city.buildings, 0, nullptr, 100};
    BuildingDefinition rows[1]{};
    rows[0].rules.type_hash = 0x99991111u;
    rows[0].completion = &completion;
    BuildingProduction buildings{rows};
    city.queue.effects.buildings = &buildings;
    f.config.slots[1] = GameCore::Configuration::Player::Instance{3, 0x2345, 0xbcde, major};
    f.grants.State(1).religion.ChangeReligionBuildingDiscount(20);
    f.religions.religions.Edit().push_back({.type = 2, .founder = 1});
    city.faith.SetMajorityReligion(2);
    Check(gold.GetPurchaseCostByHash(faith, rows[0].rules.type_hash, single) == 150,
          "majority alone cannot confer a founder discount");
    f.religions.AddBuilding(2, 0);
    Check(gold.GetPurchaseCostByHash(faith, rows[0].rules.type_hash, single) == 110 &&
          purchase.GetBuildingPurchaseCost(PurchaseYield::gold, 0) == 260,
          "enabled building reads the foreign founder discount for either yield");

    auto& balance = f.faith.players[0].faith_q8;
    balance = 15 * 256 - 1;
    Check(!f.player.religion.CanAffordDistrict(65536, 0, f.faith_inputs, f),
          "district quote includes the live owner bonus");
    ++balance;
    Check(f.player.religion.CanAffordDistrict(65536, 0, f.faith_inputs, f) &&
          !f.player.religion.CanAffordBuilding(65536, 0, f.faith_inputs, f),
          "exact district balance cannot fund the building");
    balance = 110 * 256;
    Check(f.player.religion.CanAffordBuilding(65536, 0, f.faith_inputs, f) &&
          !f.grants.State(1).religion.CanAffordBuilding(65536, 0, f.faith_inputs, f),
          "owner can afford the discounted building, foreign founder cannot use this city");
    balance = 35 * 256 - 1;
    std::array<Simulation::Religion::FaithUnit, count> units{};
    units[scout].religious_strength = f.defs[scout].religious_strength = 1;
    f.faith_inputs.units = units;
    f.faith_inputs.accepts_notifications = true;
    f.live.city_religion = &city.faith;
    city.faith.SetMajorityReligion(-1);
    f.player.religion.CheckNewPurchases(1, f.faith_inputs, f);
    Check(f.faith_notices.empty(), "religious unit requires a city majority before the affordability scan");
    city.faith.SetMajorityReligion(2);
    f.player.religion.CheckNewPurchases(1, f.faith_inputs, f);
    Check(f.faith_notices == std::vector<Id>{scout} && balance == 35 * 256 - 1,
          "live training and faith quote reach the exact projected threshold without spending");
    f.defs[scout].religious_strength = 0;
    gold.SetUnitFaithPurchaseEnabled(scout, true);
    Check(gold.IsUnitFaithPurchaseEnabled(GameCore::HashID{scout_hash}) && !purchase.CanStart(request) &&
          purchase.CanStart(request, true) && f.player.units.empty(), "grant does not bypass affordability");
    balance += 4;
    gold.SetUnitFaithPurchaseEnabled(scout, false);
    Check(!gold.IsUnitFaithPurchaseEnabled(GameCore::HashID{scout_hash}) && purchase.CanStart(request) &&
          purchase.Start(request) && balance == 3 && f.player.units.size() == 1 &&
          f.player.units.begin()->second.type == scout && !f.player.treasury.GetGoldBalance() &&
          f.gameplay.calls == 601 && f.gameplay.seed == 3017048674u && !f.map_random.calls,
          "XP2 command tests training and placement separately from faith grants, then charges the live quote");
    f.game.components = nullptr;
}

void CheckPurchaseOccupation() {
    Fixture f;
    GameCore::City::Instance city{{0, 65536}, f.player.religion,
        FoundCity::CityConstruction{.production = {0, count, 2, 0, 0}}};
    city.identity.location = center;
    city.queue.effects.units = &f.training;
    city.queue.effects.districts = &f.districts;
    f.defs[scout].hash = scout_hash;
    CityPurchase purchase{city.queue, 65536, f.player.treasury, f.player.religion, f.faith_inputs, f};
    f.turns.phase = 0;
    f.turns.phases[0].segment->strategic = true;
    f.turns.players[0].active = true;
    CityCommandManager commands{f.turns, &purchase};
    PurchaseRequest request;
    request.SetUnit(scout, 0, 502, PurchaseYield::gold);
    f.grants.InitUnit(0, scout, center);
    f.districts.districts = {&f.first};
    f.districts.occupied_by_enemy = [](int plot, bool major_only) { return major_only && plot == 503; };
    f.player.treasury.SetGoldBalance(120 * 256);
    Check(city.queue.CanTrain(scout, 0, false) && commands.CanStart(request, true) &&
          !city.gold.CanPlaceUnitByHash(scout_hash) &&
          !purchase.CanPlaceUnit(scout) && !commands.Execute(request) && !purchase.CanStartBase(request),
          "blocked center and enemy-held military district reject a funded purchase after preview");
    f.districts.occupied_by_enemy = {};
    Check(city.gold.CanPlaceUnitByHash(scout_hash) && purchase.CanPlaceUnit(scout) && commands.CanStart(request) &&
          f.player.treasury.GetGoldBalance() == 120 * 256 && f.gameplay.calls == 601,
          "admission sees the liberated district without spending gold or drawing RNG");
    Check(commands.Execute(request) && f.player.treasury.GetGoldBalance() == 0 &&
          f.grants.occupants.GetUnits(east, f.grants.types[scout].layer).size() == 1,
          "purchase uses the liberated district");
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
    f.districts.districts = {&f.first, &f.second, nullptr};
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
    f.grants.plot = [](const GameCore::Unit::Instance&, const GameCore::Map::IInstance::Plot&) {
        return PlacementPlot{.impassable = true};
    };
    const auto before = f.stats.GetNumUnitsConstructed(scout);
    auto* failed = f.Create();
    Check(failed && !failed->operations.location.IsValid() && failed->layer == -1 &&
          f.stats.GetNumUnitsConstructed(scout) == before + 1 &&
          f.grants.occupants.GetUnits(east, 2).size() == 2, "rejected placement keeps roster and stats");

    Fixture sea;
    sea.grants.plot = [](const GameCore::Unit::Instance&, const GameCore::Map::IInstance::Plot&) {
        return PlacementPlot{.city_domain_valid = true};
    };
    sea.first.military_domain = sea.defs[scout].domain = sea.grants.types[scout].domain = 0;
    sea.districts.districts = {&sea.first};
    sea.grants.InitUnit(0, scout, east);
    Check(sea.Create()->operations.location == east, "noncoastal city retains blocked naval district");
    sea.live.coastal = true;
    Check(sea.Create()->operations.location == center, "coastal fallback");
}

void CheckCreationBindings() {
    Fixture f;
    auto& live = f.live;
    auto& work = f.districts;
    work.districts = {&f.first, &f.second};
    std::vector<Id> queried;
    work.occupied_by_enemy = [&](Id plot, bool include) {
        Check(include, "occupation includes enemy units");
        queried.push_back(plot);
        return plot == 501;
    };
    f.grants.hero_types = {scout_hash};
    f.zones[1].allows_holy_city = true;
    auto* unit = f.Create();
    Check(unit && unit->operations.location == east && unit->hero_class == 0 &&
          queried == std::vector<Id>{503, 503, 501}, "live plot occupation, stock hero skips holy pass");

    queried.clear();
    work.districts = {nullptr, &f.first, &f.second};
    Check(f.Create()->operations.location == west && queried.empty(),
          "missing first district ends type lookup but outer placement traversal continues");

    // A recycled ID in the map resolves to the current unit in that slot.
    work.occupied_by_enemy = {};
    work.districts = {&f.first};
    f.grants.occupants.RemoveUnit({PlayerTypes(0), unit->id, ComponentID::UNIT}, east, 0);
    f.grants.occupants.AddUnit({PlayerTypes(0), unit->id + 65536, ComponentID::UNIT}, east, 0, f.map);
    Check(f.Create()->operations.location == center, "resident lookup resolves the low word");
    auto& def = f.defs[scout];
    def.tracks_religion = true;
    def.stackable = true;
    GameCore::City::Placement world{f.grants, f.religions};
    auto& city = *world.Create(0, {});
    f.training.city = &city.city;
    live.territory = &world;
    live.city_religion = nullptr;
    live.religions = nullptr;
    city.faith.majority = 0x4302;
    const Hash hashes[]{0x4301, 0x4302};
    f.religions.religion_hashes = hashes;
    work.districts = {&f.first, &f.second};
    f.zones[0].allows_holy_city = true;
    queried.clear();
    work.occupied_by_enemy = [&](Id plot, bool) {
        queried.push_back(plot);
        // Occupation changes between the military and religious passes.
        return queried.size() > 4 && plot == 501;
    };
    unit = f.Create();
    Check(queried == std::vector<Id>{503, 503, 501, 501, 503, 501} && unit &&
          unit->operations.location == east && f.player.movement.units.at(unit->id).religion == 1,
          "holy pass checks current occupation and resolves the owning city's religion hash");
    f.city_religion.majority = 0x4301;
    f.training.city_religion = &f.city_religion;
    unit = f.Create();
    Check(f.player.movement.units.at(unit->id).religion == 0 && f.gameplay.calls == 601,
          "queue and creation share the bound city religion");
}

void CheckCreationExits() {
    Fixture f;
    auto& live = f.live;
    f.game.manager_initialized = true;
    Check(!f.Create() && f.player.units.empty(), "unallocated owner");
    f.turns.players[0].valid = true;
    Check(!live.CreateUnit(&f.training, nullptr, count, center, 0, true), "invalid replacement request");
    auto& def = f.defs[scout];
    def.hash = 0xaabbccdd;
    Check(!f.Create() && f.player.units.empty() && f.player.units.Slots().Generation() == 0,
          "unresolved initialization hash skips allocation");
    def.hash = scout_hash;
    f.grants.dispatch = [&](GrantStep step, Id, GameCore::Unit::Instance*, Id) {
        if (step == GrantStep::player_unit) def.tracks_religion = true;
    };
    f.costs.entries[scout].cost = 11;
    bool created = false;
    live.created = [&](GameCore::Unit::Instance&, Hash) { created = true; };
    Check(!f.Create(scout, 1) && f.player.units.size() == 1 && !created &&
          f.player.units.at(65536).military_formation == 1 &&
          !f.player.units.at(65536).operations.location.IsValid() &&
          !f.stats.GetNumUnitsConstructed(scout) && f.costs.GetCost(scout) == 11 &&
          f.gameplay.calls == 601, "second religion check exits after formation and before placement");

    Fixture scratch;
    scratch.live.owner = Initializer::scratch_id;
    scratch.game.scratch_player.scratch = true;
    auto& owner = scratch.grants.State(Initializer::scratch_id);
    scratch.stats.player = &owner;
    scratch.live.created = [&](GameCore::Unit::Instance&, Hash) { created = true; };
    Check(scratch.Create() && !created && owner.units.size() == 1 &&
          scratch.stats.GetNumUnitsConstructed(scout) == 1 && scratch.gameplay.calls == 601,
          "scratch owner skips only the city creation signal");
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
    f.training.sea_domain_valid = true;
    Check(f.queue.IsValidDomainForUnit(scout) && f.purchase.CanPlaceAtLocation(scout, 502),
          "training and purchases share coastal permission without a territory binding");
    f.training.sea_domain_valid = false;
    GameCore::City::Placement world{f.grants, f.religions};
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
    f.grants.plot = [](const GameCore::Unit::Instance&, const GameCore::Map::IInstance::Plot&) {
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
    Test::CityProductionFixture live;
    auto& religion = live.city.faith;
    f.live.city_religion = &religion;
    auto extra = Test::CreateAmount<GameEffects::Effects::AdjustCityReligionExtraPromotions>(live, "2.99609375");
    Check(Test::ApplyAmount(live, extra, "m_kReligion"), "extra promotion amount uses whole units");
    Check(!f.Create() && f.player.units.empty() && !f.stats.GetNumUnitsConstructed(scout),
          "religion required before allocation");
    Simulation::Religion::CityView view{f.city, f.player.religion, west};
    GameCore::City::Religion other{.parent = &view, .majority = 3};
    GameCore::City::Religion* cities[]{&other};
    f.religions.ever_alive_cities = cities;
    auto* unit = f.Create();
    Check(unit->operations.location == east && f.player.movement.units.at(unit->id).religion == 3 &&
          religion.GetNumExtraPromotions() == 2 && unit->stored_promotions == 2,
          "player majority and holy site override military district");
    const auto& moving = f.player.movement.units.at(unit->id);
    Check(unit->religion.GetReligionType(moving) == 3 &&
          unit->religion.GetReligiousStrength(moving) == 75 && unit->religion.GetSpreadCharges() == 3,
          "training retains the initialized unit's religion, strength and charges");
    CityTraining::ChangeStoredPromotions(*unit, INT32_MAX);
    Check(unit->stored_promotions == INT32_MIN + 1, "stored promotion addition wraps");
    const GameCore::Game::ReligionData religions[]{{4, 0, east}};
    f.religions.religions = religions;
    live.definition->arguments = {{"Amount", "-0.00390625"}};
    Check(Test::RemoveAmount(live, extra, "m_kReligion") && !religion.GetNumExtraPromotions() &&
          extra->Initialize(live.params) && extra->Apply(live.subject, 0) && religion.GetNumExtraPromotions() == -1,
          "removal reverses the configured promotion count and negative fractions round down");
    unit = f.Create();
    Check(unit->operations.location == center && f.player.movement.units.at(unit->id).religion == 4 &&
          unit->stored_promotions == 0, "blocked holy fallback and founder precedence");
    religion.majority = 5;
    unit = f.Create();
    Check(unit->operations.location == center && f.player.movement.units.at(unit->id).religion == 5,
          "city precedence and blocked center ignored for holy site fallback");
    f.defs[scout].tracks_religion = false;
    f.defs[scout].stackable = true;
    f.grants.hero_types = {scout_hash};
    unit = f.Create();
    Check(unit->hero_class == 0 && unit->operations.location == west &&
          f.player.movement.units.at(unit->id).religion == -1,
          "a stackable hero keeps the last military district and skips religion");
}

void CheckUnitManager() {
    Fixture f;
    std::array<PromotionUnitType, count> types{};
    PlayerPromotions promotions{f.gameplay, 5, types, {}};
    UnitManager manager{f.player, f.training, promotions};
    auto& player = f.game.players.at(0);
    player.id = 0;
    player.ever_alive = true;
    player.scratch = true;
    const BuildingCosts era{f.config, {}};
    f.player.SetSettlingDisabled(true);
    f.player.ChangeUpgradeCostModifier(15);
    f.player.ChangeEmbarkedMovementModifier(3);
    manager.Initialize(player, {major}, era, 2, 1);
    Check(manager.parent == &player && manager.archive_id == 0x280000 &&
          !f.player.IsSettlingDisabled() && !f.player.GetUpgradeCostModifier() &&
          !f.player.GetEmbarkedMovementModifier() && f.player.extra_build_by_type.size() == count &&
          f.player.wall_attack_by_class.size() == 1, "participant archive and shared unit reset");
    player.ever_alive = false;
    manager.Initialize(player, {major}, era, 0, 0);
    Check(manager.archive_id == none, "nonparticipant archive");
    f.defs[0].cost = 12;
    f.defs[0].resource_cost = 5;
    f.defs[0].strategic_resource = 2;
    f.defs.back().cost = 14;
    f.defs.back().resource_cost = 6;
    f.costs.entries.back().resource_cost = 41;
    f.training.economic = Economic{50};
    manager.RecomputeAllCosts();
    Check(f.costs.entries[0].cost == 6 && f.costs.entries[0].resource_cost == 2 &&
          f.costs.entries[1].cost == 15 && f.costs.entries.back().cost == 7 &&
          !f.costs.entries.back().resource_cost, "full production and resource cost refresh");

    struct Reports final : Simulation::Movement::Reporter {
        std::vector<Simulation::Movement::Event> events;
        void Send(Simulation::Movement::Event event) override { events.push_back(event); }
    } reports;
    manager.DoTechUpdates(reports);
    Check(reports.events.empty(), "no technology work on empty roster");
    auto& moving = f.player.movement;
    constexpr Hash active = 0x30000, delayed = 0x10001, detached = 0x20002;
    for (auto key : {active, delayed, detached}) {
        f.player.units.emplace(key, GameCore::Unit::Instance{0, 0, key});
        moving.units[key].remaining_q8 = 256;
        moving.units[key].can_embark = true;
        if (key != detached) {
            moving.units[key].formation = key;
            moving.formations[key].members = {key};
        }
    }
    f.player.units.at(delayed).operations.delayed_death = true;
    manager.DoTechUpdates(reports);
    Check(moving.formations.at(active).can_embark && !moving.formations.at(delayed).can_embark &&
          reports.events == std::vector<Simulation::Movement::Event>{{Simulation::Movement::EventType::unit_moves, active, 256}},
          "technology updates skip delayed death and absent formations");
    manager.UpdateTechUnlocks(delayed, reports);
    Check(moving.formations.at(delayed).can_embark && reports.events.size() == 2 &&
          reports.events.back().id == delayed, "formation refresh itself has no death filter");
}

void CheckFormationAndCost() {
    Fixture f;
    std::vector<Hash> trace;
    f.live.formation_report = [&](Hash event, const GameCore::Unit::Instance& unit) {
        Check(unit.military_formation == static_cast<Id>(unit.health.formation), "combat rank before report");
        trace.push_back(event);
    };
    f.live.formation_signal = [&](const GameCore::Unit::Instance& unit) { trace.push_back(unit.military_formation); };
    auto& def = f.defs[scout];
    def.model = 0;
    def.parameter = 7;
    auto* unit = f.Create(scout, 1);
    Check(f.player.max_melee == 20 && f.costs.GetCost(scout) == 37, "corps stats and next cost");
    f.live.SetMilitaryFormation(*unit, 1);
    f.live.SetMilitaryFormation(*unit, 2);
    Check(unit->health.GetCombat(false) == 27, "army combat");
    f.player.SetModifiedArmyCorpsStrength(false, false, 11);
    f.player.SetModifiedArmyCorpsStrength(true, false, -3);
    Check(unit->health.GetCombat(false) == 24, "live army reads only its land adjustment");
    f.live.SetMilitaryFormation(*unit, 0);
    Check(trace == std::vector<Hash>{0x577efb25, 1, 0x1c3f4eb5, 2}, "rank transitions and signals");
    Check(!unit->health.formation_adjustment, "unranked unit clears combat adjustment");
    f.player.SetModifiedArmyCorpsStrength(true, true, 4);
    def.model = 6;
    Check(f.live.RecomputeCost(f.training, scout) == 37, "live standard count");
    unit->levied = true;
    Check(f.live.RecomputeCost(f.training, scout) == 30, "exclude levies");
    unit->levied = false;
    unit->health.delayed_death = true;
    Check(f.live.RecomputeCost(f.training, scout) == 30, "exclude pending deaths");
    Check(f.Create(scout, 1)->health.GetCombat(false) == 24, "new corps uses current owner modifier");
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

void CheckAcquisitionCosts() {
    Fixture f;
    auto& owner = f.game.players[0];
    owner.id = 0;
    owner.game = &f.game;
    f.config.eras = {{1, 0}, {2, 2}};
    f.techs.definitions = {{20, 0}, {25}, {30}};
    Simulation::Test::SetResearchNodes(f.techs, {{0}, {1}, {2, false}});
    f.techs.iteration = {GameCore::TechTypes{1}, GameCore::TechTypes{0}};
    f.culture.definitions = {{15}, {20}};
    Simulation::Test::SetResearchNodes(f.culture, {{0}, {1}});
    f.culture.iteration = {GameCore::CivicTypes{0}, GameCore::CivicTypes{1}};
    auto& state = f.player;
    state.techs.Reset(f.techs);
    state.culture = GameCore::Player::Culture{f.culture, &owner};
    std::array<PromotionUnitType, count> types{};
    PlayerPromotions promotions{f.gameplay, 5, types, {}};
    UnitManager units{state, f.training, promotions};
    state.unit_manager = &units;
    owner.districts = &f.district_costs;
    f.district_costs.owner = &owner;
    f.defs[scout].model = 1;
    f.defs[scout].parameter = 300;
    f.zones[0].model = 1;
    f.zones[0].parameter = 200;
    f.zones[0].cost = 100;
    constexpr Hash key = 0x10000;
    state.units.emplace(key, GameCore::Unit::Instance{0, 0, key});
    auto& unit = state.movement.units[key];
    unit.can_embark = true;
    unit.formation = key;
    auto& formation = state.movement.formations[key];
    formation.members = {key};
    const auto costs = [&](Id unit_cost, Id district_cost) {
        return f.costs.GetCost(scout) == unit_cost && f.district_costs.GetCost(0) == district_cost;
    };
    constexpr PlotYield::YieldTypes yields{0, 1, 2, 3, 4, 5};
    state.techs.queue = {0};
    state.culture.queue = {1};
    f.grants.GrantYield(0, yields.science, 20 * 256 - 1, yields);
    state.techs.SetTech(f.techs, 2, true);
    Check(costs(30, 10) && !formation.can_embark, "partial research and inactive node leave costs alone");
    using enum Simulation::Research::ResearchStep;
    state.research_effects.dispatch = [&](Research::ResearchStep step, Id) {
        if (step == unit_costs) Check(costs(49, 10) && !formation.can_embark, "unit costs first");
        if (step == unit_tech_updates) Check(costs(49, 10) && formation.can_embark, "formation before districts");
        if (step == district_costs) Check(costs(49, 133), "district cost before global signal");
    };
    f.grants.GrantYield(0, yields.science, 1, yields);
    state.research_effects.dispatch = {};
    Check(costs(49, 133) && formation.can_embark && state.techs.queue.empty(),
          "one of three technology definitions contributes 33 percent");
    formation.can_embark = false;
    f.grants.GrantYield(0, yields.culture, 15 * 256, yields);
    Check(costs(49, 133), "incomplete civic leaves prices alone");
    f.grants.GrantYield(0, yields.culture, 5 * 256, yields);
    Check(costs(60, 150) && !formation.can_embark && state.culture.queue.empty(),
          "civic completion raises costs without technology updates or a dispatch binding");
    state.culture.SetCivic(f.culture, 1, false);
    state.techs.SetTech(f.techs, 0, false);
    Check(costs(60, 150), "clearing ownership bypasses acquisition costs");
    f.grants.SetAllTechsByPreviousEra(0, 1);
    Check(costs(49, 133) && !formation.can_embark && f.gameplay.calls == 601,
          "earlier era refreshes both costs without movement updates or gameplay draws");
}

void CheckLiveEligibility() {
    Fixture f;
    f.techs.definitions = {{20}, {25}};
    Simulation::Test::SetResearchNodes(f.techs, {{0}, {1}});
    f.culture.definitions = {{20}};
    Simulation::Test::SetResearchNodes(f.culture, {{0}});
    auto& player = f.player;
    player.techs.Reset(f.techs);
    player.culture = GameCore::Player::Culture{f.culture};
    auto& q = f.queue;
    auto& def = f.defs[scout];
    def.technology = 0;
    def.civic = 0;
    def.obsolete_tech = 1;
    f.player.treasury.SetGoldBalance(256000);
    PurchaseRequest request;
    request.SetUnit(scout, 0, 502, PurchaseYield::gold);
    Check(!q.CanTrain(scout, 0, false) && !f.purchase.CanStart(request, true), "locked technology");
    player.techs.SetTech(f.techs, 0, true);
    Check(!q.CanTrain(scout, 0, true), "civic still locked");
    player.culture.SetCivic(f.culture, 0, true);
    Check(q.CanTrain(scout, 0, false) && f.purchase.CanStart(request), "live player unlocks training and purchase");
    player.techs.SetTech(f.techs, 1, true);
    Check(!q.CanTrain(scout, 0, true) && !f.purchase.CanStart(request) &&
          q.CanTrain(scout, 1, false, false, false, true), "obsolescence and prerequisite bypass");
    player.techs.SetTech(f.techs, 1, false);
    const Id upgrades[]{-1, 1}, replacements[]{2}, bases[]{1};
    def.upgrades = upgrades;
    f.defs[1].replaced_by = replacements;
    f.defs[2].replaces = bases;
    f.defs[2].trait = 7;
    f.defs[2].technology = 1;
    f.defs[2].strategic_resource = 0;
    f.costs.entries[2].resource_cost = 4;
    f.training.SetCanEverTrain({major, true, {}, {{7}}});
    Check(player.GetBuildUnit(1) == 2 && !f.training.CanEverTrain(1) && f.training.GetNextUpgrade(def) == 2 &&
          q.CanTrain(scout, 0, false), "grant roster, upgrades and admission share replacement table");
    GameCore::Player::Resources stock{Economic{100}, {GameCore::Definition::Resource_Consumption{true, 0, 0, 50}}};
    f.training.resources = &stock;
    stock.Stock()[0].amounts[0] = 6;
    stock.Stock()[0].reserved = 3;
    player.techs.SetTech(f.techs, 1, true);
    def.obsolete_tech = -1;
    Check(f.training.GetAvailableUpgrade(def) == 2 && q.CanTrain(scout, 0, false) && f.purchase.CanStart(request),
          "existing reservations leave too little stock for replacement");
    stock.Stock()[0].reserved = 2;
    q.units_q8[scout] = 500;
    q.unit_modifiers[scout].formation_discount_q8 = 1;
    Check(!q.CanTrain(scout, 0, true) && !f.purchase.CanStart(request, true) && !f.purchase.CanStart(request) &&
          q.CanTrain(scout, 1, true), "upgrade checks formation and stock even for previews, purchases and saved orders");
    q.SetIgnoreStrategicResourceRequirements(true);
    Check(!q.CanTrain(scout, 1, true), "waiver enables upgrade without stock");
    q.SetIgnoreStrategicResourceRequirements(false);
    q.entries = {{{ProductionKind::unit, scout}}};
    ProgressUpdateParameters update;
    update.amount_q8 = 12;
    q.UpdateUnitProgress(*q.Front(), {}, update);
    Check(q.GetCurrentProduction(ProductionKind::unit) == 2 && q.units_q8[2] == 512 &&
          q.units_q8[scout] == -12 && stock.Stock()[0].amounts[0] == 2 && stock.Stock()[0].reserved == 2 &&
          player.treasury.GetGoldBalance() == 256000 && f.gameplay.calls == 601,
          "researched upgrade replaces the front, charges stock and transfers progress without drawing RNG");
}

void CheckTrainingSites() {
    Fixture f;
    auto& def = f.defs[scout];
    auto& work = f.districts;
    auto& q = f.queue;
    const auto eligible = [&] { return q.CanTrain(scout, 0, false); };
    def.prerequisite_district = 0;
    Check(!eligible() && q.CanTrain(scout, 0, false, false, true), "preview skips required district");
    f.first.plot = work.center;
    work.districts = {&f.first, &f.second};
    f.a.complete = false;
    Check(!eligible(), "incomplete prerequisite");
    f.a.complete = true;
    f.a.pillaged = true;
    def.build_charges = 1;
    Check(!eligible(), "charges do not waive damage alone");
    work.fallout_turns = [](int) { return 1; };
    Check(eligible(), "charges bypass fallout even with damage");
    def.build_charges = 0;
    Check(!eligible(), "fallout blocks ordinary units");
    f.a.pillaged = false;
    work.fallout_turns = {};
    work.occupied_by_enemy = [](int plot, bool include) { return include && plot == 502; };
    Check(work.IsOccupiedByEnemy(0) && work.IsOccupiedByEnemy(&f.first) &&
          !work.IsOccupiedByEnemy(1) && !work.IsOccupiedByEnemy(nullptr) && !work.IsOccupiedByEnemy(-1) &&
          !eligible(), "owner district occupation query");
    def.prerequisite_district = -1;
    f.first.military_domain = -1;
    Check(eligible(), "unoccupied military district");
    work.occupied_by_enemy = [](int, bool) { return true; };
    Check(!eligible(), "both sites occupied");
    work.occupied_by_enemy = {};
    f.a.pillaged = true;
    Check(eligible(), "intact military district offsets damaged center");
    f.b.pillaged = true;
    Check(!eligible(), "both sites damaged");
    f.a.pillaged = false;
    def.domain = 0;
    f.second.military_domain = 0;
    Check(q.IsValidDomainForUnit(scout) && !eligible(), "inland damaged harbor cannot fall back to center");
    f.training.sea_domain_valid = true;
    Check(eligible(), "coastal center can train despite damaged harbor");
    f.training.sea_domain_valid = false;
    f.b.complete = false;
    Check(!q.IsValidDomainForUnit(scout) && !q.IsValidDomainForUnit(-1) && !eligible(), "incomplete harbor");
    def.domain = 2;
    work.fallout_turns = [](int plot) { return plot == 502; };
    Check(!eligible(), "no alternative to contaminated center");
    f.training.train_when_contaminated = true;
    Check(eligible(), "city center contamination parameter");
}

void CheckTrainingRestrictions() {
    Fixture f;
    auto& q = f.queue;
    auto& def = f.defs[scout];
    const auto preview = [&] { return q.CanTrain(scout, 0, false, false, true); };
    const auto eligible = [&] { return q.CanTrain(scout, 0, false); };
    f.grants.hero_types = {scout_hash};
    Check(!eligible() && !preview(), "a hero without a claimant cannot be trained");
    f.grants.hero_types.clear();
    def.enabled_by_religion = true;
    const Id religions[]{0, 1, 2};
    f.training.religions = religions;
    f.training.enabled_by_religion = [](int r, int u) { return r > 0 && u == scout; };
    Check(!preview(), "religious enablement requires majority");
    f.city_religion.majority = 1;
    Check(eligible(), "majority grants unit");
    f.costs.gains_all_follower_beliefs = true;
    f.city_religion.entries = {{GameCore::ReligionTypes(1), 2, {}, false}};
    Check(!eligible(), "all enabling religions need followers");
    f.city_religion.entries.push_back({GameCore::ReligionTypes(2), 1, {}, false});
    f.city_religion.majority = -1;
    Check(eligible(), "follower beliefs bypass majority");
    def.religious_strength = 1;
    Check(!preview(), "religious strength separately requires majority");
    f.city_religion.majority = 2;
    def.requires_inquisition = true;
    Check(!preview(), "inquisition required");
    f.costs.launched_inquisition = true;
    Check(eligible(), "inquisition launched");

    GameCore::City::Citizens citizens;
    PlotYield::CityState state{{0, 65536}, 502};
    GameCore::City::BuildQueue other;
    CityYields local{f.city, citizens, q, f.plots, state}, remote{f.city, citizens, other, f.plots, state};
    const CityYields* cities[]{&local, &remote};
    f.stats.cities = cities;
    q.entries = {{{ProductionKind::unit, scout}}};
    def.trader = true;
    GameCore::Player::Trade trade;
    f.costs.trade = &trade;
    Check(!eligible() && preview(), "trader capacity only in execution");
    trade.capacity = 1;
    Check(eligible(), "current production excludes own queue");
    other.entries = q.entries;
    Check(!eligible(), "second queue counted");
    other.entries.clear();
    f.costs.free_cities = true;
    Check(!eligible(), "Free Cities cannot train traders");
    def.trader = false;
    GameCore::Player::Espionage spies{0};
    f.costs.espionage = &spies;
    spies.ChangeSpyCapacity(1);
    def.spy = true;
    Check(f.costs.GetSpyCapacity() == 1 && eligible(), "spy capacity");
    spies.off_map.emplace_back();
    Check(!preview(), "off-map spies also limit preview");
    spies.off_map.clear();
    auto* unit = f.Create();
    Check(!preview(), "newly trained spy is counted immediately");
    unit->levied = true;
    Check(eligible(), "levied units excluded from spy capacity");
}

void CheckSpecialUnits() {
    Fixture f;
    GameCore::ObjectPairing::Manager pairing;
    CaptureDistrict airport{{PlayerTypes(0), 65536, ComponentID::DISTRICT}, 502, 1};
    f.live.pairing = &pairing;
    std::vector<GameCore::Player::ComponentID> keys(f.map.GetPlotCount(), GameCore::ObjectPairing::Manager::invalid);
    keys[502] = airport.key;
    TrainingDistricts districts{f.map, keys};
    districts.players[0] = {&airport, 1};
    f.live.district_map = &districts;
    Check(districts.GetDistrict(center) == airport.key && districts.GetDistrict(invalid) == GameCore::ObjectPairing::Manager::invalid &&
          districts.GetDistrict(0, 65536) == &airport && !districts.GetDistrict(0, 42) &&
          !districts.GetDistrict(1, 65536), "district keys and player managers");
    Check(districts.GetDistrict(502u) == airport.key &&
          districts.GetDistrictXY(center.x, center.y) == airport.key &&
          districts.GetDistrict(UINT32_MAX) == GameCore::ObjectPairing::Manager::invalid &&
          districts.GetDistrictXY(invalid.x, invalid.y) == GameCore::ObjectPairing::Manager::invalid &&
          !districts.GetDistrictAt(UINT32_MAX) && !districts.GetDistrictAt(503u) &&
          districts.GetDistrictAt(502u) == &airport, "indexed district and coordinate overloads");
    Check(!districts.GetDistrictAt(invalid) && !districts.GetDistrictAt(east) &&
          districts.GetDistrictAt(center) == &airport, "district resolution");
    f.defs[1].domain = f.grants.types[1].domain = f.stats_defs[1].domain = 1;
    pairing.report = [&](Hash, GameCore::Player::ComponentID, GameCore::Player::ComponentID unit) {
        Check(!f.player.units.at(unit.GetID()).operations.location.IsValid(), "pair before placement");
    };
    f.first.plot = 502;
    f.districts.districts = {&f.first};
    f.defs[1].prerequisite_district = 0;
    Check(f.queue.CanTrain(1, 0, false), "free aircraft slot");
    auto* aircraft = f.Create(1);
    Check(!f.queue.CanTrain(1, 0, false), "paired aircraft fills last slot");
    Check(pairing.GetParent({PlayerTypes(0), aircraft->id, ComponentID::UNIT}) == airport.key, "air district child");
    airport.air_slots = 0;
    f.Create(1);
    airport.complete = false;
    airport.air_slots = 2;
    f.Create(1);
    Check(pairing.GetNumChildren(airport.key) == 1, "require air slots and complete district");

    f.player.names = {{true, false}};
    f.player.name_manager->EditUsageCounts().assign(1, 0);
    const Id buildings[]{-1, 7, 8};
    f.grants.types[2].archaeologist = true;
    f.defs[2].prerequisite_buildings = buildings;
    std::vector<Id> events;
    f.live.home_subscription = [&](GameCore::Unit::Instance& unit, bool subscribe) {
        events.push_back(subscribe ? unit.archaeology.home_building : -unit.archaeology.home_building);
    };
    GameCore::City::Buildings owned;
    owned.entries.resize(9);
    GameCore::City::CulturalIdentity identity{f.city, 0, center};
    Relics::Buildings works{identity, owned};
    works.works.push_back({7, {{1, 2}}});
    f.training.great_works = &works;
    Check(!f.queue.CanTrain(2, 0, false, false, true), "building required even for preview");
    owned.entries[7].location = 502;
    Check(owned.GetNumUnitsSupported(7) == -1 && f.queue.CanTrain(2, 0, false), "unlimited support ignores slots");
    owned.entries[7].units_supported = 1;
    Check(!f.queue.CanTrain(2, 0, false), "full artifact slots");
    owned.entries[8].location = 502;
    Check(f.queue.CanTrain(2, 0, false), "any alternative prerequisite suffices");
    owned.entries[8].pillaged = true;
    Check(!f.queue.CanTrain(2, 0, false), "pillaged alternative ignored");
    works.works[0].slots[0].work = -1;
    Check(f.queue.CanTrain(2, 0, false), "artifact slot now free");
    auto* dig = f.Create(2);
    Check(f.training.GetNumUnitsFromCity(2, 65536) == 1 && !f.training.GetNumUnitsFromCity(1, 65536) &&
          !f.queue.CanTrain(2, 0, false), "support limit follows same type in this city");
    Check(dig->archaeology.home_city == 65536 && dig->archaeology.home_building == 7 && dig->citizen_name == 0 &&
          f.gameplay.calls == 602 && f.player.name_manager->UsageCounts()[0] == 1, "first resolved building, name draw");
    CityTraining::SetHomeCityID(*dig, 37);
    Check(f.training.GetNumUnitsFromCity(2, 37) == 1 && f.queue.CanTrain(2, 0, false),
          "support released when home city changes");
    f.live.SetHomeBuilding(*dig, 8);
    f.live.SetHomeCityCallback(*dig);
    Check(dig->archaeology.home_city == 37 && events == std::vector<Id>{-7, 7, -8, 8, -8, 8},
          "replace home signal subscription");
    dig->archaeology.Reset();
    Check(events.size() == 7 && events.back() == 1 && dig->GetArchaeology().GetHomeCityID() == UINT32_MAX &&
          f.training.GetNumUnitsFromCity(2, 37) == 0, "reset releases home subscription after fields clear");
}

void CheckDistrictGrant() {
    Fixture f;
    auto& grant = f.district_costs.StreamValue(f.district_costs.m_aCreationUnits).emplace_back();
    grant.m_eDistrict = GameCore::DistrictTypes{0};
    grant.m_eUnitTypeHash = 1;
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
        CheckCopyTraining();
        CheckLiveFaithPurchase();
        CheckPurchaseOccupation();
        CheckPurchaseEffects();
        CheckPlacement();
        CheckCreationBindings();
        CheckCreationExits();
        CheckDomains();
        CheckReligion();
        CheckUnitManager();
        CheckFormationAndCost();
        CheckAcquisitionCosts();
        CheckLiveEligibility();
        CheckTrainingSites();
        CheckTrainingRestrictions();
        CheckSpecialUnits();
        CheckDistrictGrant();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
