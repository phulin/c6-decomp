#include "Simulation/Religion/City.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "UnitAmountEffectFixture.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameEffects/Effects/Religion.hpp"
#include "GameEffects/Requirements/Religion.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"

#include <array>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {
using namespace Simulation;
using namespace Simulation::ReligiousUnits;
namespace init = Simulation::Initialization;

constexpr Id faith = 5, gold = 2, culture = 4;
constexpr PlotYield::YieldTypes indices{0, 1, gold, 3, culture, faith};
constexpr Id own = 1, other = 2;
constexpr Hash actor = 65536;
constexpr std::array<Hash, 3> hashes{0x7ff, 0xaabbccdd, 0x800};
constexpr std::array<Id, 3> yields{faith, culture, gold};
constexpr PlotCoord origin{0, 4};
constexpr auto changed = static_cast<ops::EventType>(0xb2176dc4);
constexpr auto depleted = static_cast<ops::EventType>(0xc1300ee7);

void check(bool value, const char* reason) {
    if (!value) throw std::runtime_error(reason);
}

struct Fixture : init::Effects, Simulation::Religion::FaithEffects, Simulation::Religion::Effects,
                 Simulation::Movement::Reporter, ops::Effects {
    GameCore::Configuration::Game::Instance config;
    GameCore::Phase::Processor processor;
    GameCore::Random gameplay, map_rng;
    Simulation::Map::LiveCityMap map{12, 9, true, false};
    init::Initializer game{config, processor, gameplay, map_rng, *this, &map};
    GameCore::Game::Techs techs;
    GameCore::Game::Culture civics;
    Policies::Rules policies;
    World::Religion balances;
    init::StartingGrants grants{game, techs, civics, policies, balances, *this, *this};
    GameCore::Game::Religion religions{map, *this};
    GameCore::City::Placement cities{grants, religions};
    std::vector<GameCore::City::Religion*> alive;
    std::optional<bool> inquisitor = false;
    std::vector<std::string> trace;
    std::vector<ops::Event> events;
    std::vector<std::pair<Id, Q8>> rewards;
    SpreadRules rules{cities, yields,
        [this](const GameCore::Unit::Instance&) { return inquisitor; }, indices};
    Preview preview;
    GameCore::Unit::Operations::SpreadReligion base{rules, &preview};
    GameCore::Unit::Operations::XP2::SpreadReligion xp{rules};
    GameCore::Unit::Operations::RemoveHeresy heresy{rules};
    ops::Context context{0, actor, 0, -1, 5, 17, 8, true, true, true, false, false, true, true, 1, 1};
    GameCore::Pathfinder::ResultNodeArray cache;
    ops::Operation request{38};
    GameCore::Unit::Operations::Node node{request};

    Fixture() {
        config.slots[0] = GameCore::Configuration::Player::Instance{3, 1, 2, init::major};
        config.slots[1] = GameCore::Configuration::Player::Instance{3, 2, 3, init::major};
        game.grants = &grants;
        auto& row = grants.types.emplace_back();
        row.base_moves = 4;
        row.religious_strength = 100;
        row.spread_charges = 2;
        row.religious_heal_charges = 3;
        row.religion_evict_percent = 50;
        auto& player = grants.State(0);
        player.units.emplace(actor, GameCore::Unit::Instance{0, 0, actor});
        player.movement.units.try_emplace(actor);
        player.treasury.gold_report = [this](Id) {
            rewards.emplace_back(gold, roster().treasury.GetGoldBalance());
            trace.push_back("grant");
        };
        grants.InitializeUnit(unit());
        grants.CreateFormation(unit());
        unit().religion.SetReligionType(moving(), hashes[own], hashes);
        unit().operations.location = origin;
        grants.occupants.AddUnit({GameCore::PlayerTypes(0), actor, GameCore::Player::ComponentID::UNIT}, origin, 0, map);
        grants.layer_zero_counts[map.GetPlotIndex(origin)] = 1;
        cities.plots.resize(map.GetPlotCount());
        cities.dispatch = [this](FoundCity::Step step, auto*, auto*, Id) {
            if (step == FoundCity::Step::delayed_death) trace.push_back("death");
            if (step == FoundCity::Step::remove_sight) trace.push_back("sight");
        };
        context.map = &map;
        context.visible_to_any_human = [](PlotCoord) { return false; };
        context.handlers = {{38, &xp}, {29, &heresy}};
        gameplay.Initialize(123);
        map_rng.Initialize(321);
        trace.clear();
    }

    init::GrantPlayer& roster() { return grants.players.at(0); }
    GameCore::Unit::Instance& unit() { return roster().units.at(actor); }
    Simulation::Movement::Unit& moving() { return roster().movement.units.at(actor); }
    GameCore::Unit::Operations::Manager manager() { return {moving(), unit().operations, &cache, context, *this}; }

    GameCore::City::Instance& city(Id owner, Id direction) {
        const auto* p = direction < 0 ? map.GetPlot(origin) : map.GetAdjacentPlot(origin, direction);
        auto& tile = cities.plots.at(p->index);
        tile.city = true;
        tile.owner = owner;
        const auto id = Hash(65536 + p->index);
        auto& row = cities.players[owner].cities.try_emplace(id, WorkerCityID{owner, id},
                                                             grants.State(owner).religion).first->second;
        row.city.population = 3;
        row.view.location = p->location;
        row.faith.Initialize(row.view);
        row.faith.entries = {{GameCore::ReligionTypes(other), 3, 200, false}};
        row.faith.majority = other;
        alive.push_back(&row.faith);
        religions.alive_cities = alive;
        return row;
    }

    void unchanged_rng() const {
        check(gameplay.GetSeed() == 123 && gameplay.GetCallCount() == 0 &&
              map_rng.GetSeed() == 321 && map_rng.GetCallCount() == 0, "unexpected RNG use");
    }

    void Run(init::Step, Id, Id) override {}
    bool AIActive() const override { return false; }
    Hash ComponentCount() const override { return 0; }
    Id EngineLocalPlayer() const override { return 0; }
    Id HistoricalAgenda(Id) const override { return -1; }
    void SelectRandomAgendas(const init::RandomAgenda&, Id) override {}
    init::Script ResolveScriptPath() override { return init::Script::lua; }
    bool GenerateRandomMap() override { return true; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(init::Error, Hash) override { throw std::runtime_error("setup"); }
    bool CanTrain(Hash, Id) override { return false; }
    bool CanConstruct(Hash, Id) override { return false; }
    Id PurchaseCost(Hash, Simulation::Religion::FaithItem, Id, Id) override { return 0; }
    void NotifyPurchase(Id, Simulation::Religion::FaithItem, Id) override {}
    void Notify(Id, Simulation::Religion::FaithNotice) override {}
    void PurchaseSignal(Id, Id, Id) override {}
    void BalanceSignal(Id owner, Id balance) override {
        check(owner == 0 && unit().religion.GetSpreadCharges() > 0, "grant before spend");
        rewards.emplace_back(faith, balance);
        trace.push_back("grant");
    }
    void Report(Id, Simulation::Religion::FaithReport) override {}
    void GiveFreeTokenToPlayer(Id, Id) override {}
    void CityChangedReligion(GameCore::City::Religion&, Id, Id) override { trace.push_back("city"); }
    void ReportReligion(const GameCore::City::Religion&, Id) override {}
    void PlayerSignal(Id responsible, Id owner, Id current) override {
        if (responsible == 0 && owner == 1 && current == own) trace.push_back("foreign");
    }
    void SetHasCityConvertedBy(Id, Id, const GameCore::City::Religion&) override {}
    void ReportFollowers(const GameCore::City::Religion&) override { trace.push_back("followers"); }
    bool ReligiousAlliance(Id, Id) const override { return false; }
    Id TradePressure(const GameCore::City::Religion&, const GameCore::City::Religion&, Id, bool) const override {
        return 0;
    }
    void Send(Simulation::Movement::Event event) override {
        if (event.type == Simulation::Movement::EventType::unit_moves) trace.push_back("moves");
    }
    std::optional<bool> CanStartOperation(Id, Id, Id) override { return true; }
    void Send(Id owner, Hash id, ops::Event event) override {
        check(owner == 0 && id == actor, "event identity");
        events.push_back(event);
        if (event.type == ops::EventType::started) trace.push_back("start");
        if (event.type == changed) trace.push_back("charges");
        if (event.type == depleted) trace.push_back("depleted");
    }
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(Id) override {}
};

void component() {
    GameCore::Unit::Religion fresh;
    check(!fresh.ParentUnit() && !fresh.GetInitiationYieldPopulation(4), "new religion is detached and empty");
    fresh.ChangeInitiationYieldPopulation(4, 7);
    {
        auto copy = fresh;
        copy.ChangeInitiationYieldPopulation(4, 2);
        check(copy.GetInitiationYieldPopulation(4) == 9, "copied yield rows");
    }
    check(fresh.GetInitiationYieldPopulation(4) == 7, "destroying copy leaves source rows intact");
    Fixture f;
    auto& state = f.unit().religion;
    auto& mover = f.moving();
    check(state.GetSpreadCharges() == 2 && state.GetReligiousHealCharges() == 3 &&
          state.GetEvictPercent() == 50 && state.GetReligiousStrength(mover) == 100, "roster setup");
    ReligionDefinitions defs{hashes};
    check(defs.GetTypeIndex(0) == 0 && defs.GetTypeIndex(1) == 1 &&
          defs.GetTypeIndex(0x7ff) == -1 && defs.GetTypeIndex(0x800) == other &&
          defs.GetIndex(30) == -1 && defs.GetIndex(hashes[own]) == own, "religion index or hash");
    state.SetReligionType(mover, 0x11111111, hashes);
    check(state.GetReligionType(mover) == -1, "unknown religion");
    state.SetReligionType(mover, other, hashes);
    state.ChangeReligiousStrength(mover, -11);
    check(mover.religion == other && mover.religious_strength == 89, "movement shares state");

    GameCore::Unit::Religion detached;
    detached.ChangeSpreadCharges(1, f);
    detached.ChangeReligiousHealCharges(1, f);
    state.ChangeSpreadCharges(0, f);
    state.ChangeReligiousHealCharges(0, f);
    check(f.events.empty() && detached.GetSpreadCharges() == 1 &&
          detached.GetReligiousHealCharges() == 1, "detached or zero delta");
    state.ChangeSpreadCharges(-4, f);
    state.ChangeReligiousHealCharges(5, f);
    check(state.GetSpreadCharges() == -2 && state.GetReligiousHealCharges() == 8 &&
          f.events == std::vector<ops::Event>{{changed, 0, -2, 2}, {changed, 0, 8, 3}},
          "signed charge update and event order");
    state.ChangeNWDeferredCharges(-5);
    state.SetEvictPercent(11);
    state.ChangeEvictPercent(-12);
    state.SetForeignSpreadModifier(33);
    state.ChangeForeignSpreadModifier(13);
    state.SetNoForeignSpread(true);
    check(state.GetNWDeferredCharges() == -5 && state.GetEvictPercent() == -1 &&
          state.GetForeignSpreadModifier() == 46 && state.IsNoForeignSpread(), "spread modifiers");
    state.SetInitiationYield(faith);
    state.SetInitiationAmount(7);
    state.ChangeInitiationYieldPopulation(faith, 2);
    state.ChangeInitiationYieldPopulation(faith, 3);
    state.ChangeInitiationYieldPopulation(faith, 2);
    state.ChangeInitiationYieldPopulation(gold, 2);
    check(state.GetInitiationYield() == faith && state.GetInitiationAmount() == 7 &&
          state.GetInitiationYieldPopulation(faith) == 7, "stacked initiation");
    state.ChangeInitiationYieldPopulation(faith, 0);
    state.ChangeInitiationYieldPopulation(faith, -2);
    check(state.GetInitiationYieldPopulation(faith) == 3 &&
          state.GetInitiationYieldPopulation(gold) == 2, "erase every exact pair");
    state.SetConvertsBarbarians(true);
    state.RemoveLandVictorySpread();
    state.AddLandVictorySpread();
    check(!state.IsLandVictorySpread(), "signed land counter");
    state.AddLandVictorySpread();
    state.ChangeDistrictFaithOnPlunder(4);
    state.ChangeImprovementFaithOnPlunder(8);
    state.SetRelicUponDeath(6);
    check(state.IsConvertsBarbarians() && state.IsLandVictorySpread() &&
          state.GetDistrictFaithOnPlunder() == 4 && state.GetImprovementFaithOnPlunder() == 8 &&
          state.IsRelicUponDeath() == 6, "other religious modifiers");
    state.Reset(mover, f.grants.types[0]);
    check(!state.IsLandVictorySpread() && !state.IsConvertsBarbarians() && !state.IsNoForeignSpread() &&
          state.GetDistrictFaithOnPlunder() == 0 && state.GetImprovementFaithOnPlunder() == 0 &&
          state.IsRelicUponDeath() == -1 && state.GetNWDeferredCharges() == 0 &&
          state.GetForeignSpreadModifier() == 0 && state.GetInitiationYieldPopulation(faith) == 0 &&
          state.GetInitiationYield() == -1 && state.GetInitiationAmount() == 0 &&
          state.GetReligionType(mover) == -1 && state.GetReligiousStrength(mover) == 100, "reset");
    detached.Initialize(f.unit(), mover, f.grants.types[0]);
    detached.ChangeSpreadCharges(-1, f);
    check(f.events.back() == ops::Event{changed, 0, 1, 2}, "initialize attaches parent");
}

void dispatch() {
    Fixture f;
    check(f.base.hash == 0x5eea3a1a && f.base.GetOperationHash() == f.base.hash &&
          f.xp.GetOperationHash() == f.base.hash && f.xp.hash == f.base.hash &&
          f.heresy.hash == 0xe24f39a9 && f.heresy.GetOperationHash() == f.heresy.hash, "handler hashes");
    check(f.base.GetOperationType(f.context) == 38 && f.xp.GetOperationType(f.context) == 38 &&
          f.heresy.GetOperationType(f.context) == 29, "registered operation types");
    const auto spread = f.base.MakeRequest(f.context);
    const auto heresy = f.heresy.MakeRequest(f.context);
    check(spread == f.request && !spread.append && !spread.from_user &&
          heresy == ops::Operation{29} && !heresy.append && !heresy.from_user, "parameterless requests");
    f.context.handlers.clear();
    check(f.base.MakeRequest(f.context).runtime_id == -1 && f.xp.GetOperationType(f.context) == -1 &&
          f.heresy.MakeRequest(f.context).runtime_id == -1, "unregistered");
}

void targets() {
    Fixture f;
    auto manager = f.manager();
    const auto* center = f.map.GetPlot(origin);
    auto& h = f.base;
    check(!h.GetEligibleTargetCity(manager, nullptr) && !h.GetEligibleTargetCity(manager, center),
          "no plot or no target");
    auto& owned = f.city(0, 5);
    check(owned.view.location.x == 11 && h.GetEligibleTargetCity(manager, center) == &owned,
          "final neighbor across map seam");
    auto& foreign = f.city(1, 1);
    check(h.GetEligibleTargetCity(manager, center) == &foreign, "direction order before owner");
    auto& center_city = f.city(1, -1);
    check(h.GetEligibleTargetCity(manager, center) == &foreign, "foreign center skipped");
    auto& origin_tile = f.cities.plots.at(center->index);
    origin_tile.owner = 0;
    check(h.GetEligibleTargetCity(manager, center) == &center_city, "owned plot first");
    f.unit().religion.SetNoForeignSpread(true);
    check(h.GetEligibleTargetCity(manager, center) == &owned, "city owner rechecked");
    f.cities.plots.at(f.map.GetPlotIndex(owned.view.location)).city = false;
    check(!h.GetEligibleTargetCity(manager, center), "noncenter excluded");
    f.cities.plots.at(f.map.GetAdjacentPlot(origin, 0)->index).city = true;
    check(!h.GetEligibleTargetCity(manager, center), "missing city skipped");
}

void pressure() {
    Fixture f;
    auto manager = f.manager();
    auto& state = f.unit().religion;
    check(f.xp.ComputePressure(manager, false) == 200 * 256, "stock pressure");
    f.rules.strength_multiplier = 125;
    state.ChangeReligiousStrength(manager.unit, -1);
    f.unit().health.damage = 20;
    state.SetForeignSpreadModifier(33);
    check(f.xp.ComputePressure(manager, false) == 103 * 256 &&
          f.xp.ComputePressure(manager, true) == 35069, "truncate base then damage then bonus");
    state.SetForeignSpreadModifier(-10);
    check(f.xp.ComputePressure(manager, true) == 103 * 256, "negative foreign modifier ignored");
    f.unit().health.damage = 124;
    check(f.xp.ComputePressure(manager, true) == 0, "damage floor");
}

void eligibility() {
    Fixture f;
    auto manager = f.manager();
    auto& h = f.base;
    auto& unit = f.unit();
    check(!h.CanStart(manager, f.request, origin, false) &&
          h.CanStart(manager, f.request, std::nullopt, true), "visible-only skips targeting");
    auto& city = f.city(1, 2);
    const auto before = city.faith.entries;
    check(h.CanStart(manager, f.request, origin, false) && f.preview.majority == own &&
          f.preview.followers == 2, "simulate before spread");
    check(before == city.faith.entries && city.faith.majority == other && f.trace.empty(),
          "preview does not convert");
    unit.religion.SetNoForeignSpread(true);
    check(!h.CanStart(manager, f.request, origin, false), "foreign blocked");
    unit.religion.SetNoForeignSpread(false);
    check(!f.heresy.CanStart(manager, f.request, origin, false), "ordinary missionary");
    f.inquisitor = true;
    check(!h.CanStart(manager, f.request, origin, true) &&
          f.heresy.CanStart(manager, f.request, origin, false), "inquisitor only");
    f.inquisitor.reset();
    check(h.CanStart(manager, f.request, origin, false) &&
          f.heresy.CanStart(manager, f.request, origin, false), "missing cached definition");
    unit.type = -1;
    f.inquisitor = false;
    check(!h.CanStart(manager, f.request, origin, true) &&
          f.heresy.CanStart(manager, f.request, origin, false), "missing collection definition");
    unit.type = 0;
    manager.unit.religion = -1;
    check(!h.CanStart(manager, f.request, origin, true), "spread requires religion");
    f.inquisitor = true;
    check(f.heresy.CanStart(manager, f.request, origin, false), "heresy omits religion check");
    manager.unit.religion = own;
    manager.unit.remaining_q8 = 0;
    check(!f.heresy.CanStart(manager, f.request, origin, true), "heresy requires movement");
    f.inquisitor = false;
    check(!h.CanStart(manager, f.request, origin, true), "spread requires movement");
    manager.unit.remaining_q8 = 1;
    unit.religion.ChangeSpreadCharges(-2, f);
    check(!h.CanStart(manager, f.request, origin, true), "spread charges exhausted");
    f.inquisitor = true;
    check(!f.heresy.CanStart(manager, f.request, origin, true), "heresy charges exhausted");
    f.unchanged_rng();
}

void grant_yield() {
    Fixture f;
    const auto give = [&](Id yield, Q8 amount) { f.grants.GrantYield(0, yield, amount, indices); };
    give(indices.culture, 510);
    give(indices.science, 770);
    give(indices.faith, 258);
    give(indices.gold, -13);
    give(indices.food, 89);
    give(indices.production, 93);
    give(19, 500);
    check(f.roster().culture.overflow_q8 == 510 && f.roster().techs.overflow_q8 == 770 &&
          f.roster().treasury.GetGoldBalance() == -13 &&
          f.balances.players[0].GetFaithBalance() == 258 && f.rewards.size() == 2,
          "four supported yields preserve Q8, others ignored");
}

void base_start() {
    Fixture f;
    auto manager = f.manager();
    auto& state = f.unit().religion;
    ops::StartData missed;
    f.base.Start(manager, f.node, missed);
    check(missed.remove && !missed.action && f.events.empty() && state.GetSpreadCharges() == 2,
          "missing target removes node only");
    auto& city = f.city(0, -1);
    state.SetInitiationYield(gold);
    state.SetInitiationAmount(-4);
    state.ChangeInitiationYieldPopulation(gold, 5);
    ops::StartData data;
    f.base.Start(manager, f.node, data);
    check(data.remove && data.action && state.GetSpreadCharges() == 1 &&
          !manager.unit.CanMove() && city.faith.HasBeenInitiated(own), "base spread");
    check(f.rewards == std::vector<std::pair<Id, Q8>>{{gold, -4 * 256}}, "base flat even if negative");
    check(f.events == std::vector<ops::Event>{{ops::EventType::started, f.base.hash, 0},
          {changed, 0, 1, 2}}, "base events");

    Fixture g;
    auto& target = g.city(0, -1);
    const auto previous = target.faith.entries;
    g.inquisitor = true;
    g.moving().religion = -1;
    check(g.manager().Execute(g.heresy.MakeRequest(g.context)) == ops::Result::started &&
          g.unit().religion.GetSpreadCharges() == 1 && previous == target.faith.entries &&
          g.moving().remaining_q8 == 0 && g.rewards.empty(), "heresy without assigned religion");
    g.unchanged_rng();
}

void xp2_start() {
    Fixture f;
    auto manager = f.manager();
    auto& state = f.unit().religion;
    auto& target = f.city(1, 2);
    auto& city = target.faith;
    f.grants.economic = Economic{67};
    state.SetInitiationYield(faith);
    state.SetInitiationAmount(5);
    state.ChangeInitiationYieldPopulation(faith, 2);
    state.ChangeInitiationYieldPopulation(gold, 3);
    state.SetForeignSpreadModifier(25);
    ops::StartData data;
    f.xp.Start(manager, f.node, data);
    check(data.remove && data.action && !manager.unit.CanMove() && state.GetSpreadCharges() == 1 &&
          !manager.operations.IsDelayedDeath(), "XP2 consumes movement");
    check(city.entries.size() == 2 && city.entries[0].m_xPressure.raw == 100 * 256 &&
          city.entries[1].m_xPressure.raw == 250 * 256 && city.GetNumFollowers(own) == 2 &&
          city.GetMajorityReligion() == own && city.HasBeenInitiated(own) && city.turns == -1,
          "evict then apply foreign pressure");
    check(f.rewards == std::vector<std::pair<Id, Q8>>{{faith, 9 * 256}, {gold, 6 * 256}} &&
          f.roster().treasury.GetGoldBalance() == 6 * 256 &&
          f.balances.players[0].GetFaithBalance() == 9 * 256, "speed before flat, positive only");
    check(f.trace == std::vector<std::string>{"start", "city", "foreign", "followers",
          "grant", "grant", "charges", "moves", "moves"}, "XP2 order");

    f.roster().movement.RestoreFormationMovement(*f.moving().formation, f);
    f.trace.clear();
    f.events.clear();
    check(manager.Execute(f.xp.MakeRequest(f.context)) == ops::Result::started &&
          manager.operations.queue.empty(), "registered XP2 consumes order");
    check(state.GetSpreadCharges() == 0 && f.rewards.size() == 2 &&
          city.entries[0].m_xPressure.raw == 50 * 256 && city.entries[1].m_xPressure.raw == 500 * 256,
          "later spread without repeat grant");
    check(manager.operations.IsDelayedDeath() && f.unit().health.delayed_death &&
          !manager.operations.location.IsValid() && f.grants.occupants.GetUnits(origin).empty() &&
          f.grants.layer_zero_counts.at(f.map.GetPlotIndex(origin)) == 0, "delayed destruction");
    check(f.trace == std::vector<std::string>{"start", "city", "foreign", "followers",
          "charges", "depleted", "death", "sight"}, "charge report precedes removal");
    f.unchanged_rng();
}

void spread_and_reception() {
    namespace req = Simulation::Requirements;
    struct Scenario : Fixture {
        req::ReligionSignals signals;
        void CityChangedReligion(GameCore::City::Religion& row, Id old, Id current) override {
            Fixture::CityChangedReligion(row, old, current);
            const req::ReligionCity city{cities.players.at(1).cities.begin()->first, &row};
            signals.conversion.Emit(&city, old, current);
        }
    } f;
    auto& city = f.city(1, 2);
    f.religions.religions.Edit().push_back({own, 0, origin, false, 1});
    f.religions.ever_alive_cities = f.alive;
    req::ReligionQueries queries{f.signals, f.balances, &f.religions, 10,
        [](const auto& obj) { return obj->GetInstanceId(); },
        [&](Id player) { return &f.grants.State(player).religion; }, {}, {}, {}, {}};
    GameEffects::Requirements::PlayerReligionReceived received{queries};
    check(received.Initialize({std::make_shared<GameEffects::SimpleRequirementDefinition>(),
          std::make_shared<req::ModifierObject>(1), std::make_shared<req::ModifierObject>(0)}) &&
          !received.IsMet(), "recipient starts with a different majority");
    auto& unit = f.unit().religion;
    f.processor.players[0].valid = true;
    Test::UnitAmountFixture live{f.cities, f.unit()};
    Test::DefinitionContext context{f.game};
    context.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    auto& definitions = const_cast<GameCore::Definition::YieldCollection&>(GameCore::Definitions::GetYieldDefinitions());
    auto row = std::make_unique<GameCore::Definition::Yield>();
    row->SetCollectionIndex(faith);
    row->SetYieldType("YIELD_FAITH");
    definitions.push_back(std::move(row));
    live.definition->arguments = {{"Amount", "2"}, {"YieldType", "YIELD_FAITH"}};
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitInitiationYieldPopulation> factory;
    auto reward = factory.Create(live.params);
    check(reward != nullptr, "population reward");
    const auto stop = received.GetOnStateChanged().Subscribe([&](auto*, auto previous, auto current) {
        check(previous == GameEffects::RequirementState::NotMet && current == GameEffects::RequirementState::Met && !city.faith.HasBeenInitiated(own) &&
              unit.GetSpreadCharges() == 2, "reception before initiation and charge spend");
        check(reward->Apply(live.subject, 1), "apply reward during conversion");
    });
    check(f.manager().Execute(f.xp.MakeRequest(f.context)) == ops::Result::started &&
          received.IsMet() && city.faith.HasBeenInitiated(own) &&
          f.balances.players.at(0).GetFaithBalance() == 6 * 256,
          "spread reads the live modifier after conversion");
    stop();
    f.unchanged_rng();
}

void spread_reports() {
    constexpr auto location = ops::EventType(0xb6b48d9c);
    constexpr auto visible = ops::EventType(0x981a9186);
    constexpr auto report = ops::EventType(0x45b517d6);
    Fixture f;
    auto manager = f.manager();
    f.rules.observer_can_see = [](Id owner) { return owner == 0; };
    f.rules.local_visibility = [&](PlotCoord plot) {
        check(plot == origin && f.events.size() == 1, "visibility sampled before start");
        return true;
    };
    ops::StartData data;
    f.base.Start(manager, f.node, data);
    check(!data.action && data.remove && f.events == std::vector<ops::Event>{
          {location, 0, origin.x, origin.y}}, "observer report even without a target");
    f.events.clear();
    auto& target = f.city(1, 2);
    f.unit().religion.SetInitiationYield(gold);
    f.unit().religion.SetInitiationAmount(-4);
    f.unit().religion.SetForeignSpreadModifier(33);
    f.rules.strength_multiplier = 125;
    f.unit().health.damage = 22;
    f.rules.city_report = [&](const auto& city, ops::Event event, NameArgument name) {
        check(&city == &target && name == NameArgument::omitted &&
              event == ops::Event{report, faith, 136, own, city.view.location} &&
              city.faith.majority == own && f.rewards.empty(), "base pressure report after conversion");
        f.trace.push_back("pressure");
    };
    f.base.Start(manager, f.node, data);
    check(f.events == std::vector<ops::Event>{{location, 0, 0, 4},
          {ops::EventType::started, f.base.hash, 0}, {visible, 0xcfeda39a},
          {report, gold, -4, {}, origin}, {changed, 0, 1, 2}} &&
          f.trace == std::vector<std::string>{"start", "city", "foreign", "followers",
          "pressure", "grant", "charges", "moves", "moves"}, "base report order");
    f.unchanged_rng();

    Fixture g;
    auto xp = g.manager();
    auto& city = g.city(0, -1);
    auto& state = g.unit().religion;
    state.ChangeInitiationYieldPopulation(faith, 1);
    state.ChangeInitiationYieldPopulation(gold, 2);
    int queries = 0;
    g.rules.observer_can_see = [&](Id) { return ++queries == 3; };
    g.rules.local_visibility = [](PlotCoord) { return false; };
    std::vector<NameArgument> names;
    g.rules.city_report = [&](const auto& row, ops::Event event, NameArgument name) {
        check(&row == &city && event == ops::Event{report, faith, 200, own, origin},
              "XP2 city report independent of visibility");
        names.push_back(name);
    };
    g.xp.Start(xp, g.node, data);
    check(queries == 3 && g.events == std::vector<ops::Event>{
          {ops::EventType::started, g.xp.hash, 0}, {report, gold, 6, {}, origin},
          {changed, 0, 1, 2}}, "XP2 observer rechecked for each positive grant");
    g.religions.religions.Edit().push_back({own, 0, origin});
    g.xp.Start(xp, g.node, data);
    check(names == std::vector<NameArgument>{NameArgument::empty, NameArgument::religion} &&
          queries == 4, "XP2 missing name argument and already initiated report");
    g.unchanged_rng();

    Fixture h;
    auto other_manager = h.manager();
    h.city(0, -1);
    h.rules.observer_can_see = [](Id) { return true; };
    h.unit().religion.SetInitiationYield(indices.food);
    h.base.Start(other_manager, h.node, data);
    check(h.events.at(2) == ops::Event{report, Hash(indices.food), {}, {}, origin},
          "unsupported yield still reports with empty text");
}

void rejection() {
    Fixture f;
    auto manager = f.manager();
    const auto moves = manager.unit.remaining_q8;
    check(manager.Execute(f.base.MakeRequest(f.context)) == ops::Result::rejected_removed &&
          manager.operations.queue.empty() && f.trace.empty() && f.unit().religion.GetSpreadCharges() == 2 &&
          manager.unit.remaining_q8 == moves, "rejected queue has no spread effects");
    ops::StartData data;
    f.xp.Start(manager, f.node, data);
    check(data.remove && !data.action && f.trace.empty(), "XP2 missing target");
    auto& city = f.city(1, 1);
    auto& state = f.unit().religion;
    state.SetEvictPercent(-5);
    state.SetInitiationYield(faith);
    state.SetInitiationAmount(20);
    f.unit().health.damage = 99;
    f.xp.Start(manager, f.node, data);
    check(data.action && city.faith.entries.front().m_xPressure.raw == 200 * 256 &&
          city.faith.GetMajorityReligion() == other && f.rewards.empty(), "no new majority");
    f.unchanged_rng();

    Fixture g;
    auto& owned = g.city(0, -1);
    auto& u = g.unit().religion;
    u.SetInitiationYield(culture);
    u.SetInitiationAmount(-8);
    u.ChangeInitiationYieldPopulation(culture, 2);
    auto second = g.manager();
    g.xp.Start(second, g.node, data);
    check(owned.faith.GetMajorityReligion() == own && g.roster().culture.overflow_q8 == 0 &&
          g.rewards.empty(), "XP2 omits nonpositive combined grants");
}
} // namespace

int main() {
    try {
        component();
        dispatch();
        targets();
        pressure();
        eligibility();
        grant_yield();
        base_start();
        xp2_start();
        spread_and_reception();
        spread_reports();
        rejection();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2c43fb0 Religion::toString
