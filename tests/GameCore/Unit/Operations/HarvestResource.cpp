#include "GameCore/Player/Religion/ArchiveValues.hpp"
#include "GameCore/Game/Instance/ComponentEntry.hpp"
#include "Simulation/Religion/City.hpp"
#include "PlotRows.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "GameCore/Map/Instance.hpp"
#include "UnitAmountEffectFixture.hpp"
#include "Simulation/Components/Game.hpp"
#include "Simulation/Components/Context.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Religion.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "ResearchFixture.hpp"
#include "GameEffects/Effects/CityFounding.hpp"
#include "GameEffects/Effects/Religion.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Player/CleanupOrders.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"

#include <iostream>
#include <stdexcept>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace {
using namespace Simulation;
using namespace Simulation::Harvest;
namespace init = Simulation::Initialization;
namespace ops = Simulation::SkipTurn;
namespace py = Simulation::PlotYield;

constexpr Hash actor = 196610, capital = 65536;
constexpr Id forest = 0, mining = 0, copper = 0;
constexpr PlotCoord site{19, 11};
constexpr Id chop = 28, harvest_id = 27;
constexpr py::YieldTypes types{0, 1, 2, 3, 4, 5};

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

struct Fixture : init::Effects, Simulation::Religion::FaithEffects, Simulation::Religion::Effects,
                 Simulation::Movement::Reporter, ops::Effects, Combat::HealthEffects {
    GameCore::Configuration::Game::Instance config;
    GameCore::Phase::Processor processor;
    GameCore::Random gameplay{true}, map_rng;
    Simulation::Map::LiveCityMap map{44, 26, true, false};
    init::Initializer game{config, processor, gameplay, map_rng, *this, &map};
    GameCore::Game::Techs techs;
    GameCore::Game::Culture culture;
    Policies::Rules policies;
    World::Religion faith;
    init::StartingGrants grants{game, techs, culture, policies, faith, *this, *this};
    GameCore::Game::Religion religions{map, *this};
    GameCore::City::Placement cities{grants, religions};
    GameCore::AI::ValueManager defs{types};
    GameCore::Map::Improvement::Yields yields{map, defs};
    py::Player viewer;
    GameCore::Map::Improvement::Builder build{cities, yields};
    GameCore::Map::Player::Visibility::Manager sight{game};
    Harvest::World w{build, sight};
    GameCore::Unit::Manager lifetime{cities};
    GameCore::Unit::Operations::HarvestResource harvest{w};
    GameCore::Unit::Operations::XP2::RemoveFeature remove{w};
    ops::Context context{0, actor, 0, -1, 5, 17, 8, true, true, true, false, false, true, true, 1, 1};
    GameCore::Pathfinder::ResultNodeArray cache;
    std::vector<ops::Event> events;
    std::vector<Id> faith_changes;
    const Plot& p = *map.GetPlot(site);
    py::Plot& plot = yields.plots.at(p.index);

    Fixture() {
        config.slots[0] = GameCore::Configuration::Player::Instance{3, 1, 2, init::major};
        game.grants = &grants;
        w.lifetime = &lifetime;
        game.allocation = {0};
        game.processor.players[0].valid = game.processor.players[0].alive = true;
        game.lists.alive = game.lists.ever_alive = {0};
        game.local_observer = 0;
        sight.Initialize(44, 26, true, false);
        sight.SetGroupRevealed(Visibility::own, 0, p.index, true);
        techs.definitions.resize(77);
        Simulation::Test::SetResearchNodes(techs, {{mining}});
        techs.iteration = {GameCore::TechTypes{mining}};
        culture.definitions.resize(61);
        Simulation::Test::SetResearchNodes(culture, {{0}, {1}});
        culture.iteration = {GameCore::CivicTypes{0}, GameCore::CivicTypes{1}};
        grants.types.resize(1);
        auto& def = grants.types.front();
        def.hash = GameCore::Utilities::MakeHash("UNIT_BUILDER");
        def.formation_class = GameCore::Utilities::MakeHash("FORMATION_CLASS_CIVILIAN");
        def.base_moves = 2;
        def.build_charges = 3;
        auto& state = grants.State(0);
        state.techs.acquired[mining] = true;
        state.units.emplace(actor, GameCore::Unit::Instance{0, 0, actor});
        state.movement.units.try_emplace(actor);
        grants.InitializeUnit(unit());
        grants.CreateFormation(unit());
        unit().operations.location = site;
        unit().layer = 0;
        state.movement.formations.at(*moving().formation).location = site;
        grants.occupants.AddUnit({PlayerTypes(0), actor, ComponentID::UNIT}, site, 0, map);
        grants.layer_zero_counts[p.index] = 1;
        cities.plots.resize(map.GetPlotCount());
        add_city(capital, {18, 11});
        context.handlers = {{chop, &remove}, {harvest_id, &harvest}};
        context.map = &map;
        context.visible_to_any_human = [](PlotCoord) { return false; };
        defs.terrains = PlotRows::terrains({{100}});
        defs.features = PlotRows::features({{200}, {201, true}});
        defs.resources = PlotRows::resources({{300, 301, "bonus"}});
        defs.districts = {{py::city_center}};
        viewer.unlocked.resize(1);
        yields.players.slots[0] = {0, &viewer};
        plot.owner = 0;
        plot.city_id = capital;
        plot.terrain = 0;
        cities.plots[p.index].owner = 0;
        cities.plots[p.index].feature = plot.feature = forest;
        cities.features[forest].removable = true;
        w.features[forest] = {mining, {{types.production, 20}}};
        w.resources[copper] = {{py::gold, 40, mining}};
        w.resource_count = w.land_resource_count = {0};
        gameplay.Initialize(3017048674u);
        gameplay.SetSynchronous(true);
        gameplay.calls = 601;
        events.clear();
    }

    GameCore::City::Instance& add_city(Hash id, PlotCoord location) {
        auto& result = cities.players[0].cities.try_emplace(id, WorkerCityID{0, id}, roster().religion).first->second;
        result.identity.location = location;
        result.city.ChangePopulation(1);
        return result;
    }
    GameCore::City::Instance& city() { return cities.players.at(0).cities.at(capital); }
    init::GrantPlayer& roster() { return grants.players.at(0); }
    GameCore::Unit::Instance& unit() { return roster().units.at(actor); }
    Simulation::Movement::Unit& moving() { return roster().movement.units.at(actor); }
    GameCore::Unit::Operations::Manager manager() { return {moving(), unit().operations, &cache, context, *this}; }
    ops::Result execute(Id id) { return execute(ops::Request{{id}}); }
    ops::Result execute(const ops::Request& request) {
        auto m = manager();
        ops::FormationState group{roster().movement.formations.at(*moving().formation), site,
                                  [&](Hash member) { return member == actor ? &m : nullptr; }};
        m.formation = &group;
        return m.Execute(request);
    }
    void Kill(Combat::MeleeUnit&, bool, Id) override { throw std::runtime_error("unexpected combat"); }
    void DamageChanged(const Combat::MeleeUnit&, Id, Id, Id) override {}
    bool HealOperationAtFront(const Combat::MeleeUnit&) override { return false; }
    void ClearOperations(Combat::MeleeUnit&) override {}
    void UnitHealed(const Combat::MeleeUnit&, Id, Id) override {}
    void Send(Simulation::Movement::Event) override {}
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
    bool CanTrain(Hash, Id) override { return false; }
    bool CanConstruct(Hash, Id) override { return false; }
    Id PurchaseCost(Hash, Simulation::Religion::FaithItem, Id, Id) override { return 0; }
    void NotifyPurchase(Id, Simulation::Religion::FaithItem, Id) override {}
    void Notify(Id, Simulation::Religion::FaithNotice) override {}
    void PurchaseSignal(Id, Id, Id) override {}
    void BalanceSignal(Id, Id amount) override { faith_changes.push_back(amount); }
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

void requests() {
    const UnitOperations::Definitions definitions({{GameCore::Unit::Operations::XP2::RemoveFeature::GetOperationHash()},
                                                   {GameCore::Unit::Operations::HarvestResource::GetOperationHash()}});
    Fixture base;
    UnitOperations::Registry registry(definitions);
    registry.Initialize();
    registry.Bind(base.context);
    check(BaseRemoveFeature::MakeRequest(base.context).runtime_id == -1 &&
          GameCore::Unit::Operations::HarvestResource::MakeRequest(base.context).runtime_id == -1 &&
          GameCore::Unit::Operations::XP2::RemoveFeature::GetOperationType(base.context) == -1, "unregistered operation IDs");
    check(BaseRemoveFeature::Register(registry, base.w), "base feature handler registration");
    registry.Bind(base.context);
    const auto request = BaseRemoveFeature::MakeRequest(base.context);
    check(request == ops::Operation{0} && !request.append && !request.from_user &&
          BaseRemoveFeature::GetOperationType(base.context) == 0 &&
          dynamic_cast<BaseRemoveFeature*>(registry.GetHandler(0)) &&
          !dynamic_cast<GameCore::Unit::Operations::XP2::RemoveFeature*>(registry.GetHandler(0)), "base handler and request defaults");
    base.game.players[0].chop_behaviors = {{forest, false, types.gold, 7}};
    base.roster().religion.ChangeFaithHarvestModifier(33);
    check(base.execute(request) == ops::Result::continued && base.plot.feature == -1 &&
          base.city().queue.overflow_q8 == 21 * 256 && base.faith_changes == std::vector<Id>{21 * 84} &&
          base.roster().treasury.GetGoldBalance() == 0 && base.unit().build_charges == 2 &&
          !base.moving().remaining_q8 && base.unit().operations.queue.empty(), "base chop omits XP2 gold");
    ops::StartData stale;
    auto manager = base.manager();
    registry.GetHandler(0)->Start(manager, {}, stale);
    check(!stale.action && base.unit().build_charges == 2, "stale base chop");

    Fixture expansion;
    UnitOperations::Worlds worlds;
    worlds.harvest = &expansion.w;
    UnitOperations::Registry xp2(definitions);
    xp2.Initialize();
    xp2.RegisterAvailable(worlds);
    xp2.Bind(expansion.context);
    const auto chop_request = GameCore::Unit::Operations::XP2::RemoveFeature::MakeRequest(expansion.context);
    const auto harvest_request = GameCore::Unit::Operations::HarvestResource::MakeRequest(expansion.context);
    ops::Request from_hash;
    check(dynamic_cast<GameCore::Unit::Operations::XP2::RemoveFeature*>(xp2.GetHandler(0)) && GameCore::Unit::Operations::XP2::RemoveFeature::GetOperationType(expansion.context) == 0 &&
          chop_request == request && xp2.MakeRequest(BaseRemoveFeature::GetOperationHash(), {}, from_hash) &&
          from_hash == chop_request && GameCore::Unit::Operations::HarvestResource::GetOperationType(expansion.context) == 1 &&
          harvest_request == ops::Operation{1} && !harvest_request.append && !harvest_request.from_user,
          "XP2 replacement preserves base request and resolves resource index");
    expansion.game.players[0].chop_behaviors = {{forest, true, types.gold, 7}};
    expansion.w.SetResourceType(expansion.p, copper, 1);
    expansion.w.players[0].prevent_harvest = 1;
    check(expansion.execute(from_hash) == ops::Result::rejected_removed &&
          expansion.execute(harvest_request) == ops::Result::rejected_removed &&
          expansion.unit().build_charges == 3 && expansion.moving().remaining_q8 == 512 &&
          expansion.plot.feature == forest && expansion.plot.resource == copper &&
          expansion.unit().operations.queue.empty(), "registered bans preserve plot and unit");
    expansion.game.players[0].chop_behaviors.front().ban = false;
    check(expansion.execute(from_hash) == ops::Result::continued && expansion.plot.feature == -1 &&
          expansion.city().queue.overflow_q8 == 21 * 256 && expansion.roster().treasury.GetGoldBalance() == 21 * 256,
          "base hash routes to XP2 extra gold");
    expansion.moving().remaining_q8 = 512;
    expansion.w.players[0].prevent_harvest = 0;
    check(expansion.execute(harvest_request) == ops::Result::continued && expansion.plot.resource == -1 &&
          expansion.roster().treasury.GetGoldBalance() == (21 + 43) * 256 && expansion.unit().build_charges == 1 &&
          expansion.unit().operations.queue.empty() && !expansion.moving().remaining_q8 &&
          expansion.gameplay.calls == 601, "registered resource request delivers gold with no RNG");
}

void eligibility() {
    Fixture f;
    auto m = f.manager();
    auto& w = f.w;
    auto& unit = f.unit();
    auto& player = w.players[0];
    const auto* p = &f.p;
    check(BaseRemoveFeature::GetOperationHash() == 0xd1fde2e6, "base RemoveFeature hash");
    check(f.harvest.hash == 0xf4027acc && f.harvest.GetOperationHash() == f.harvest.hash &&
          f.remove.hash == 0xd1fde2e6 && f.remove.GetOperationHash() == f.remove.hash, "registered hashes");
    check(NameToFormationClassType(GameCore::Utilities::MakeHash("FORMATION_CLASS_LAND_COMBAT")) == 0 &&
          NameToFormationClassType(GameCore::Utilities::MakeHash("FORMATION_CLASS_SUPPORT")) == 1 &&
          NameToFormationClassType(GameCore::Utilities::MakeHash("FORMATION_CLASS_CIVILIAN")) == 2 &&
          NameToFormationClassType(GameCore::Utilities::MakeHash("FORMATION_CLASS_NAVAL")) == 3 &&
          NameToFormationClassType(GameCore::Utilities::MakeHash("FORMATION_CLASS_AIR")) == 4 &&
          NameToFormationClassType(1) == -1 && GetFormationClass(f.grants, unit) == 2, "formation classes");
    unit.type = -1;
    check(GetFormationClass(f.grants, unit) == -1, "missing unit row");
    unit.type = 0;
    check(!w.CanUnitHarvestResource(p, nullptr, true) && !w.CanUnitRemoveFeature(nullptr, &unit, false) &&
          !w.CanPlayerRemoveFeature(nullptr, 0, true) && !w.CanPlayerHarvestResource(nullptr, 0, true, false),
          "missing plot and actor");
    check(!f.harvest.CanStart(m, {}, site, true) && f.remove.CanStart(m, {}, site, false),
          "raw resource absent");
    f.plot.resource = copper;
    check(f.harvest.CanStart(m, {}, site, false), "civilian on deposit");
    for (Id i = 0; i < 4; ++i) {
        unit.build_charges = i == 0 ? 0 : 3;
        f.moving().remaining_q8 = i == 1 ? 0 : 512;
        unit.EditGreatPerson().Set(GameCore::GreatPersonIndividualTypes(i == 2 ? 1 : -1),
                                   GameCore::GreatPersonClassTypes(i == 2 ? 1 : -1), 0);
        f.plot.owner = i == 3 ? 1 : 0;
        check(!f.harvest.CanStart(m, {}, site, true) && !f.remove.CanStart(m, {}, site, true),
              "charges, movement, great person and plot owner");
    }
    f.plot.owner = 0;
    f.grants.types[0].formation_class = GameCore::Utilities::MakeHash("FORMATION_CLASS_SUPPORT");
    check(!m.CanStart(ops::Operation{harvest_id}) && m.CanStart(ops::Operation{chop}), "only harvest checks formation class");
    f.grants.types[0].formation_class = GameCore::Utilities::MakeHash("FORMATION_CLASS_CIVILIAN");
    const py::DistrictState center{0};
    f.plot.district = &center;
    check(!w.CanUnitRemoveFeature(p, &unit, true) && f.remove.CanStart(m, {}, site, true) &&
          !f.harvest.CanStart(m, {}, site, true), "city center and district gates");
    auto& other = f.yields.plots.at(p->index + 1);
    other.owner = 0;
    other.resource = copper;
    check(!f.harvest.CanStart(m, {}, PlotCoord{20, 11}, false), "city check uses actor plot");
    f.plot.district = nullptr;
    f.plot.improvement = 0;
    check(!w.CanUnitHarvestResource(p, &unit, true) && !w.CanUnitRemoveFeature(p, &unit, false) &&
          w.CanPlayerHarvestResource(p, 0, false, true), "improvement gate");
    f.plot.improvement = -1;
    auto& tile = f.build.tiles[p->index];
    tile.national_park = true;
    check(!w.CanPlayerHarvestResource(p, 0, true, false) && !w.CanPlayerRemoveFeature(p, 0, false),
          "national park");
    tile.national_park = false;
    GameCore::Game::Fallout::Manager fallout{f.map};
    GameCore::Map::Player::Visibility::Instance local_visibility;
    CleanupOrders::World cleanup{f.build, fallout, local_visibility};
    fallout.OnMapInitialized();
    cleanup.BindBuilder();
    check(fallout.AddFallout(p->index, 1), "contaminate plot");
    check(!f.build.CanWorkFallout(-1, p->index) && f.build.CanWorkFallout(0, p->index) &&
          w.CanPlayerRemoveFeature(p, 0, true) && w.CanUnitHarvestResource(p, &unit, true),
          "live fallout permission follows the player");
    player.prevent_harvest = 1;
    f.game.players[0].chop_behaviors = {{0, false, types.gold, 4}, {0, true, types.gold, 2}};
    Preview banned;
    check(player.IsPreventHarvestResource() && f.game.players[0].IsChopBanned(0) && !f.game.players[0].IsChopBanned(1) &&
          f.game.players[0].GetChopExtraYield(0, types.gold) == 4 && f.game.players[0].GetChopExtraYield(0, 5) == 0 &&
          !w.CanPlayerRemoveFeature(p, 0, false, &banned) && banned.banned &&
          !w.CanUnitHarvestResource(p, &unit, true), "first match for yield, any match for ban");
    player.prevent_harvest = -1;
    f.game.players[0].chop_behaviors.clear();
    f.roster().techs.acquired[mining] = false;
    Preview a, b;
    check(!w.CanUnitHarvestResource(p, &unit, false, &a) && a.missing_tech == mining &&
          a.yields.size() == 1 && a.yields[0].amount == 40 &&
          !w.CanUnitRemoveFeature(p, &unit, true, &b) && b.missing_tech == mining && b.yields.empty() &&
          w.CanUnitHarvestResource(p, &unit, true) && f.remove.CanStart(m, {}, site, true),
          "technology checks bracket preview at different points");
    check(f.execute(chop) == ops::Result::rejected_removed &&
          f.execute(harvest_id) == ops::Result::rejected_removed && unit.operations.queue.empty() &&
          f.plot.feature == forest && f.plot.resource == copper && unit.build_charges == 3 &&
          f.moving().remaining_q8 == 512 && f.gameplay.calls == 601, "rejection preserves gameplay state");
}

void capture() {
    Fixture f;
    auto& unit = f.unit();
    auto& queue = f.city().queue;
    check(f.moving().remaining_q8 == 512 && unit.build_charges == 3 && !unit.operations.delayed_death &&
          queue.overflow_q8 == 0 && f.manager().CanStart(ops::Operation{chop}), "native chop setup");
    std::vector<Id> signals;
    f.w.feature_changed = [&](const Plot& p, Id type) {
        check(type == -1 && f.plot.feature == -1 && f.cities.plots[p.index].feature == -1,
              "both map views updated");
        signals.push_back(type);
    };
    f.w.feature_removed = [&](const Plot&, Id type) {
        check(!queue.overflow_q8 && unit.build_charges == 3, "signals before yield and spending");
        signals.push_back(type);
    };
    Preview preview;
    check(f.w.CanPlayerRemoveFeature(&f.p, 0, false, &preview) && preview.feature == forest &&
          preview.yields.size() == 1 && preview.yields.front().amount == 21, "forest preview");
    check(f.execute(chop) == ops::Result::continued && unit.operations.queue.empty(), "queue completed");
    check(signals == std::vector<Id>{-1, forest, forest} && f.plot.feature == -1 &&
          queue.overflow_q8 == 21 * 256 && unit.build_charges == 2 && f.moving().remaining_q8 == 0 &&
          !unit.operations.delayed_death && unit.operations.location == site, "recorded forest chop");
    check(f.gameplay.seed == 3017048674u && f.gameplay.calls == 601 && !f.gameplay.resets &&
          !f.gameplay.locks && f.gameplay.sync == 1, "recorded gameplay RNG");
}

void grant_plot() {
    Fixture f;
    auto& unit = f.unit();
    Wonders::World land{f.build};
    GameCore::Map::Instance map{f.map, land};
    f.game.map_instance = &map;
    Test::UnitAmountFixture live{f.cities, unit};
    auto effect = Test::CreateAmount<GameEffects::Effects::GrantPlot>(live, nullptr);
    f.cities.workers = [](GameCore::City::Instance& city) {
        WorkerInputs inputs{city.key};
        inputs.food_surplus_q8 = [] { return 0; };
        return inputs;
    };
    auto& tile = f.cities.plots.at(f.p.index);
    auto& distant = f.add_city(131073, {26, 11});
    f.plot.city_id = distant.key.id;
    f.game.map = nullptr;
    check(!effect->Apply(live.subject, 0) && !tile.purchased, "missing map");
    f.game.map = &f.map;
    unit.operations.location = init::invalid;
    check(!effect->Apply(live.subject, 0) && !tile.purchased, "unplaced unit");
    unit.operations.location = site;
    check(!effect->Apply(live.subject, 0) && tile.purchased == distant.key && tile.working == distant.key &&
          distant.turn.culture.plots_acquired == 1, "prefer current owning city even at a distance");
    check(!effect->SupportsRemove() && !effect->Remove(live.subject, 0) && tile.purchased == distant.key,
          "grant is permanent");
    f.plot.owner = -1;
    check(!effect->Apply(live.subject, 0) && tile.purchased == f.city().key &&
          f.city().turn.culture.plots_acquired == 1 && !distant.turn.culture.plots_acquired,
          "closest city receives the annexation when the owning city shortcut fails");
    unit.owner = 2;
    check(!effect->Apply(live.subject, 0) && tile.purchased == f.city().key && f.gameplay.calls == 601,
          "no city for unit owner leaves plot and RNG intact");
}

void closest_and_scaling() {
    Fixture f;
    auto& w = f.w;
    auto& close = f.add_city(131073, {20, 11});
    auto& far = f.city();
    far.identity.location = {12, 9};
    check(w.Find(0, 0x40000) == &far && !w.Find(0, init::none) && !w.Find(1, capital) &&
          w.FindClosest(0, f.p, true, 0) == &far && w.FindClosest(0, f.p, true, 1) == &close &&
          w.FindClosest(0, f.p, false, 0) == &close, "slot lookup and owning city preference");
    far.identity.location = {18, 11};
    f.plot.city_id = init::none;
    check(w.FindClosest(0, f.p, true, 0) == &far && !w.FindClosest(1, f.p, true, 0), "first slot wins tie");
    f.city().EditResources().ChangeHarvestBonusModifier(50);
    check(w.CalculateHarvestYield(20, 0, f.p) == 21, "resource bonus requires owning city");
    f.plot.city_id = capital;
    f.plot.improvement = 0;
    f.grants.economic = Economic{67};
    check(w.CalculateHarvestYield(20, 0, f.p) == 9, "21 to 10 to 6 to 9");
    f.plot.pillaged = true;
    check(w.CalculateHarvestYield(20, 0, f.p) == 3, "pillaged adds degradation");
    f.plot.improvement = -1;
    f.roster().culture.acquired[0] = f.roster().culture.acquired[1] = true;
    check(w.CalculateHarvestYield(20, 0, f.p) == 24, "civic percent wins, 25 to 16 to 24");
}

void obtain_yield() {
    Fixture f;
    auto& q = f.city().queue;
    q.units_q8.resize(1);
    q.entries = {{{ProductionKind::unit, 0}}};
    q.effects.rules_for = [](const auto&) { return ProductionRules{100}; };
    auto& rows = f.w.features[forest].yields;
    rows = {{-1, 46}, {types.production, 20}, {types.food, 10}, {types.gold, 6},
            {types.science, 5}, {types.culture, 4}, {types.faith, 2}, {types.gold, -1}, {42, 3}};
    check(f.remove.ObtainYield(0, forest, f.unit()) == 50 && q.GetCurrentBuildProgress() == 21 * 256 &&
          f.city().city.growth.food_q8 == 10 * 256 && f.roster().treasury.GetGoldBalance() == 5 * 256 &&
          f.roster().techs.overflow_q8 == 5 * 256 && f.roster().culture.overflow_q8 == 4 * 256 &&
          f.faith.players[0].GetFaithBalance() == 2 * 256, "ordered grants and signed total");
    f.cities.players[0].cities.clear();
    rows = {{types.food, 10}, {types.production, 10}, {types.gold, 4}};
    check(f.remove.ObtainYield(0, forest, f.unit()) == 24 &&
          f.roster().treasury.GetGoldBalance() == 9 * 256, "no city still totals rows and grants player yields");
}

void submerge_units() {
    Fixture f;
    const Id plot = f.p.index;
    f.defs.terrains.resize(16);
    f.defs.terrains[15].water = true;
    f.defs.resources[copper].valid_terrains = {15};
    f.w.SetResourceType(f.p, copper, 4);
    Wonders::World land{f.build};
    GameCore::Map::Terrain::Builder terrain{f.w, land};
    ResourceClimate carbon;
    GameCore::Map::Terrain::Manager coastManager{&f.map};
    GameCore::Game::Climate::Manager climate{carbon, &f.yields};
    climate.BindTerrain(coastManager);
    climate.effects.terrain = &terrain;
    coastManager.EditCoastalLowlands().EditList() = {{0, plot}};
    climate.sea_resources = {copper};
    auto& roster = f.roster();
    auto& occupants = f.grants.occupants;
    std::string log;
    py::DistrictState state{1};
    f.plot.district = &state;
    DistrictWork district{state, plot};
    GameCore::Player::Districts player{{}, {}};
    GameCore::City::Districts districts{player, f.yields, {&district}};
    f.city().queue.effects.districts = &districts;
    f.w.remove_district = [&](GameCore::City::Instance& city, DistrictWork& d) {
        check(&city == &f.city() && &d == &district && coastManager.IsSubmerged(plot), "resolved submerged district");
        f.plot.district = nullptr;
        log += 'D';
    };
    UnitPillage::World map{f.build, f};
    map.routes[plot].type = 0;
    GameCore::Map::Route::Builder routes{map, carbon};
    f.w.routes = &routes;
    routes.route_changed = [&](PlotCoord, Id type, Id owner) {
        check(type == -1 && owner == -1, "submerged route removal");
        log += 'R';
    };
    f.w.remove_portals = [&](PlotCoord p) { check(p == site, "portal location"); log += 'P'; };

    auto movement = f.manager();
    ops::MoveServices moves{roster.movement, f};
    ops::FormationState group{roster.movement.formations.at(*f.moving().formation), site,
                              [&](Hash) { return &movement; }};
    movement.formation = &group;
    movement.moves = &moves;
    const PlotCoord alternate{18, 11};
    moves.validate = [&](const auto&, PlotCoord p, Hash flags, PlotCoord* out, Id radius, auto filter) {
        check(f.plot.terrain == 0 && f.plot.feature == forest && p == site &&
              flags == 0x10 && out && radius == INT32_MAX && !filter, "submerge placement request");
        *out = alternate;
        return 2;
    };
    moves.placement = [&](GameCore::Unit::Operations::Manager& m, PlotCoord to, Hash options, Hash validate) {
        check(&m == &movement && options == 1 && validate == 0 && to == alternate, "alternate placement");
        occupants.RemoveUnit({PlayerTypes(0), actor, ComponentID::UNIT}, site, 0);
        occupants.AddUnit({PlayerTypes(0), actor, ComponentID::UNIT}, to, 0, f.map);
        m.operations.location = to;
        log += 'M';
        return 1;
    };

    f.grants.types.resize(3);
    f.grants.types[1].spy = true;
    f.grants.types[2].trader = true;
    const auto add = [&](Hash id, Id type, Id layer) -> GameCore::Unit::Instance& {
        auto& u = roster.units.emplace(id, GameCore::Unit::Instance{0, type, id, layer}).first->second;
        u.operations.location = site;
        occupants.AddUnit({PlayerTypes(0), id, ComponentID::UNIT}, site, layer, f.map);
        return u;
    };
    auto& spy = add(actor + 1, 1, 1);
    spy.operations.espionage_operation = 42;
    spy.operations.queue.emplace_back(ops::Request{{chop}});
    ops::Context spy_context = f.context;
    spy_context.unit_id = spy.id;
    GameCore::Unit::Operations::Manager spy_manager{roster.movement.units[spy.id], spy.operations, nullptr, spy_context, f};
    add(actor + 2, 1, 1); // An idle spy is left alone.
    occupants.AddUnit({PlayerTypes(0), actor + 99, ComponentID::UNIT}, site, 1, f.map);
    climate.effects.operations = [&](GameCore::Unit::Instance& unit) -> GameCore::Unit::Operations::Manager& {
        if (&unit == &spy) return spy_manager;
        check(&unit == &f.unit(), "only ordinary unit and active spy use operations");
        return movement;
    };
    climate.effects.abort_mission = [&](Id mission, GameCore::Unit::Operations::Manager& m) {
        check(&m == &spy_manager && mission == 42 && m.operations.queue.empty(), "clear before abort");
        log += 'S';
    };
    auto& active = add(actor + 3, 2, 2);
    auto& idle = add(actor + 4, 2, 3);
    add(actor + 5, 0, 4);
    GameCore::Trade::Manager trade{f.map};
    climate.effects.trade = &trade;
    const WorkerCityID from{0, capital}, to{1, capital};
    trade.cities = {{from, plot - 1}, {to, plot + 1}};
    trade.players[0].units = {{{0, active.id}, plot, from, to}, {{0, idle.id}, plot}};
    trade.graph.AddPath(from, to, {plot - 1, plot, plot + 1});
    GameCore::Trade::Route route;
    route.Initialize(0, 1, {0, active.id}, from, to, 6);
    trade.graph.AddRoute(from, to, route);
    trade.effects.placement = [&](GameCore::Unit::Trade& u, Id dest, Id) {
        check(dest == plot - 1, "trader returns to own city");
        u.plot = dest;
        log += u.key.id == active.id ? 'A' : 'I';
    };
    trade.effects.ended = [&](const GameCore::Trade::Route&, bool expired) {
        check(!expired, "cancel active route");
        log += 'C';
    };
    f.w.feature_removed = [&](const Plot&, Id) { log += 'F'; };
    climate.effects.resource_changed = [&](Id index, Id type, Id count) {
        check(index == plot && type == f.plot.resource && count == f.build.tiles[plot].resource_count &&
              f.cities.plots[plot].water && f.cities.plots[plot].terrain == 15, "resource after coast");
        log += count ? '+' : '-';
    };
    climate.SubmergeTile(plot);
    check(log == "DRPMSACIF-+" && !trade.HasOutgoingRoute(from, to) &&
          f.plot.resource == copper && f.w.resource_count[copper] == 1 &&
          f.gameplay.calls == 601, "submerged layer order, builders and no direct RNG");

    moves.validate = [](const auto&, auto, auto, auto*, auto, auto) { return 1; };
    occupants.RemoveUnit({PlayerTypes(0), actor, ComponentID::UNIT}, alternate, 0);
    occupants.AddUnit({PlayerTypes(0), actor, ComponentID::UNIT}, site, 0, f.map);
    movement.operations.location = site;
    for (auto key : {actor + 1, actor + 3, actor + 4}) occupants.RemoveUnit({PlayerTypes(0), key, ComponentID::UNIT}, site, -1);
    f.build.definitions.resize(1);
    f.plot.improvement = 0;
    f.plot.district = &state;
    f.build.destroyed = [&](const Plot&, Id, Id, bool) { log += 'B'; };
    log.clear();
    climate.SubmergeTile(plot);
    check(log == "BP-+" && f.plot.district == &state && f.plot.improvement == -1,
          "improvement takes precedence and valid placement keeps formation in place");
    log.clear();
    districts.districts.clear();
    moves.validate = [](const auto&, auto, auto, auto*, auto, auto) { return 0; };
    climate.SubmergeTile(plot);
    check(log == "P-+" && f.plot.district == &state && movement.operations.location == site,
          "missing district instance and failed placement leave occupants alone");
}

void impassable_city() {
    Fixture f;
    auto& city = f.city();
    auto& q = city.queue;
    auto& w = f.w;
    const auto index = std::int16_t(f.p.index);
    f.defs.districts.push_back({300});
    q.zoning_plots = {index, index};
    q.construction_plots = {index, -1, index};
    std::vector<Id> found{5};
    GetConstructionsAtLocation(q, index, found);
    check(found == std::vector<Id>{5, 0, 2} && w.GetDistrictZonedAtLocation(q, index) == 0 &&
          w.GetDistrictZonedAtLocation(q, index + 1) == -1, "append in definition order, first zone");
    py::DistrictState state{1};
    DistrictWork district{state, index};
    GameCore::Player::Districts player{{}, {}};
    GameCore::City::Districts districts{player, f.yields, {&district}};
    q.effects.districts = &districts;
    f.plot.district = &state;
    check(!IsCityCenter(nullptr, district, f.map) && !IsCityCenter(&city, district, f.map),
          "parent location decides city center");
    std::string order;
    w.remove_district = [&](GameCore::City::Instance& parent, DistrictWork& work) {
        check(&parent == &city && &work == &district, "district resolution");
        f.plot.district = nullptr;
        order += 'D';
    };
    w.dequeue_district = [&](GameCore::City::Instance&, Id type) {
        q.SetZoningPlot(type, -1);
        order += char('0' + type);
    };
    city.buildings.entries.resize(3);
    city.buildings.entries[1].location = index;
    w.wonder_at = [&](const GameCore::City::Buildings& b, Id plot) {
        check(&b == &city.buildings && plot == index, "wonder at plot");
        return 1;
    };
    w.remove_building = [&](GameCore::City::Instance&, Id type) {
        check(type == 1, "wonder removed");
        order += 'W';
    };
    BuildingWork work;
    work.remove = [&](Id type, Id plot) {
        check(plot == index, "queued location");
        order += char('a' + type);
    };
    BuildingCompletion completion{city.buildings, 0};
    completion.work = &work;
    std::array<BuildingDefinition, 3> defs{};
    for (auto& def : defs) def.completion = &completion;
    BuildingProduction buildings{defs};
    q.effects.buildings = &buildings;
    w.impassable_terrain.insert(0);
    w.OnTerrainOrFeatureChanged(f.p);
    check(order == "D1Wac0" && !city.buildings.HasBuilding(1) && q.GetConstructionPlot(0) == -1 &&
          q.GetConstructionPlot(2) == -1, "district, queue, wonder, constructions then zoning");
    f.plot.impassable = false;
    q.zoning_plots[1] = index;
    q.construction_plots[0] = index;
    order.clear();
    w.OnTerrainOrFeatureChanged(f.p);
    check(order == "1" && q.GetConstructionPlot(0) == index,
          "no district still checks zoning but skips building work");

    f.plot.impassable = false;
    city.identity.location = site;
    check(IsCityCenter(&city, district, f.map), "same location overrides district definition");
    f.plot.district = &state;
    q.zoning_plots[0] = index;
    city.buildings.entries[1].location = index;
    w.destroy_city_and_move_capital = [&](GameCore::City::Instance& c, bool flag) {
        check(&c == &city && !flag, "city center destruction");
        q.effects.delayed_death = true;
        order += 'X';
    };
    order.clear();
    w.OnTerrainOrFeatureChanged(f.p);
    check(order == "XW" && q.GetConstructionPlot(0) == index && q.GetZoningPlot(0) == index,
          "dying center still loses its wonder but skips both queue scans");
}

void impassable_units() {
    Fixture f;
    auto& w = f.w;
    Components::Context context;
    Components::Game game(context, {});
    GameCore::Unit::Manager::RegisterComponent(game, "UnitManager", [&] {
        return GameCore::Unit::Manager::CreateComponent(f.cities).release();
    });
    game.AddComponent(game.m_kComponentRegistry.front().m_kCreator(), "UnitManager");
    using Pairings = GameCore::ObjectPairing::Manager;
    Pairings::RegisterComponent(game, "ObjectPairing", [] { return Pairings::CreateComponent().release(); });
    game.AddComponent(game.m_kComponentRegistry[game.pairing_index].m_kCreator(), "ObjectPairing");
    Pairings::GetInstance(game).Initialize(&game);
    GameCore::Unit::Manager::Edit(game)->Initialize(&game);
    f.game.components = &game;
    w.lifetime = nullptr;
    std::string order;
    const Id index = f.p.index;
    GameCore::Game::NationalParks parks{f.build};
    parks.parks.emplace_back().plots = {index, index + 1};
    f.build.tiles[index].national_park = true;
    parks.removed = [&](Id, PlotCoord) { order += 'P'; };
    w.parks = &parks;
    UnitPillage::World map{f.build, f};
    ResourceClimate account;
    GameCore::Map::Route::Builder routes{map, account};
    map.routes[index].type = 1;
    w.routes = &routes;
    routes.route_changed = [&](PlotCoord loc, Id type, Id owner) {
        check(loc == site && type == -1 && owner == -1, "clear route");
        order += 'R';
    };
    w.remove_portals = [&](PlotCoord loc) { check(loc == site, "portals"); order += 'T'; };
    w.impassable_features = {forest};
    w.SetResourceType(f.p, copper, 3);
    w.resource_removed = [&](const Plot&, Id) { order += 'C'; };
    f.build.definitions.resize(1);
    f.plot.improvement = 0;
    f.build.destroyed = [&](const Plot&, Id, Id, bool) { order += 'I'; };
    f.cities.dispatch = [&](FoundCity::Step step, GameCore::City::Instance*, GameCore::Unit::Instance* unit, Id) {
        if (step == FoundCity::Step::delayed_death) order += char('0' + unit->layer);
    };
    auto& units = f.roster().units;
    auto& occupants = f.grants.occupants;
    for (Id layer : {0, 1, 2, 3, 4}) {
        const Hash id = actor + 1 + layer;
        auto& u = units.emplace(id, GameCore::Unit::Instance{0, 0, id, layer}).first->second;
        f.roster().movement.units.try_emplace(id);
        u.operations.location = site;
        occupants.AddUnit({PlayerTypes(0), id, ComponentID::UNIT}, site, layer, f.map);
    }
    ++f.grants.layer_zero_counts[index];
    units.at(actor + 3).operations.delayed_death = true;
    occupants.AddUnit({PlayerTypes(0), actor + 99, ComponentID::UNIT}, site, 1, f.map);
    f.game.visibility_disabled = true;
    w.terrain_report = [](Hash, PlotCoord, Id) { throw std::runtime_error("disabled terrain report"); };
    w.OnTerrainOrFeatureChanged(f.p);
    check(order == "PCRTI0013" && !f.build.tiles[index].national_park && !w.resource_count[0] &&
          !f.grants.layer_zero_counts[index] && units.size() == 2 && units.contains(actor + 3) &&
          units.contains(actor + 5) && f.gameplay.calls == 601,
          "map cleanup then immediate destruction by snapshot, skipping absent, delayed and higher layers");
}

void map_changes() {
    Fixture f;
    auto& w = f.w;
    auto& tile = f.build.tiles[f.p.index];
    tile.area = 3;
    w.area_resources[3] = {0};
    std::vector<Id> signals;
    f.game.GetSignals().resource_harvested.Subscribe([&](const Plot* p, Id old) {
        check(p == &f.p && old == copper && f.plot.resource == -1 && !tile.resource_count &&
              f.sight.GetRevealedResourceType(0, p->index) == copper, "harvest signal precedes reveal");
        signals.push_back(7);
    });
    w.resource_removed = [&](const Plot& p, Id old) {
        check(old == copper && f.plot.resource == -1 && tile.resource_count == 0 &&
              f.sight.GetRevealedResourceType(0, p.index) == copper, "removal before visibility");
        signals.push_back(9);
    };
    w.reveal.resource_revealed = [&](Id owner, Id raw) {
        check(owner == 0 && raw == f.sight.GetRevealedResourceType(owner, f.p.index), "reveal signal");
        signals.push_back(raw);
    };
    f.sight.effects.propagate = [&](Id, Id, Visibility::State, Hash mask, bool, Id, Id, auto) {
        check(mask == 4, "resource refresh mask");
        signals.push_back(8);
    };
    check(!w.SetResourceCount(f.p, 3) && w.SetResourceType(f.p, copper, 2) &&
          w.resource_count[0] == 1 && w.land_resource_count[0] == 1 && w.area_resources[3][0] == 1 &&
          f.sight.GetRevealedResourceType(1000, f.p.index) == copper, "deposit counts and observer");
    check(!w.SetResourceType(f.p, copper, 2) && w.SetResourceCount(f.p, 65537) &&
          tile.resource_count == 1 && signals == std::vector<Id>{0, 8}, "low word and unchanged deposit");
    check(!w.ChangeResourceCount(f.p, 0) && w.ChangeResourceCount(f.p, -2) &&
          tile.resource_count == 65535 && w.ChangeResourceCount(f.p, INT32_MAX) &&
          tile.resource_count == 65534 && w.resource_count[0] == 1 &&
          f.gameplay.calls == 601 && f.gameplay.seed == 3017048674u && !f.map_rng.calls,
          "wrapping quantity delta preserves deposit");
    check(w.SetResourceType(f.p, -1, 0) && !w.resource_count[0] && !w.land_resource_count[0] &&
          !w.area_resources[3][0] && signals == std::vector<Id>{0, 8, 7, 9, -1, 8} &&
          f.yields.ReadRevealedResource(0, f.p.index) == -1, "depletion signal order and live layer");
    check(!w.ChangeResourceCount(f.p, 7) && !tile.resource_count &&
          f.gameplay.calls == 601 && f.gameplay.seed == 3017048674u && !f.map_rng.calls,
          "cannot change quantity without a resource");
    f.plot.resource = copper;
    check(!w.reveal.UpdateRevealedAt(&f.p, -1) && !w.reveal.UpdateRevealedAt(&f.p, 1) &&
          !w.reveal.UpdateRevealedAt(f.map.GetPlot(0), 0) && w.reveal.UpdateRevealedAt(&f.p, 0) &&
          !w.reveal.UpdateRevealedAt(&f.p, 0), "dead, unknown, changed and unchanged visibility");
    f.game.visibility_disabled = true;
    f.plot.resource = -1;
    check(!w.reveal.UpdateRevealedAt(&f.p, 0) && f.sight.GetRevealedResourceType(0, f.p.index) == -1,
          "disabled messages still update layer");

    f.game.visibility_disabled = false;
    f.plot.impassable = f.cities.plots[f.p.index].impassable = true;
    f.plot.terrain = -1;
    w.OnTerrainOrFeatureChanged(f.p);
    check(f.plot.impassable, "unset terrain leaves flags untouched");
    f.plot.terrain = 0;
    w.impassable_features.insert(99);
    f.plot.feature = 99;
    w.OnTerrainOrFeatureChanged(f.p);
    check(!f.plot.impassable && !f.cities.plots[f.p.index].impassable, "restored passability");
    f.plot.feature = forest;
    int transitions = 0;
    w.impassable_features.insert(forest);
    w.became_impassable = [&](const Plot&) { ++transitions; };
    w.OnTerrainOrFeatureChanged(f.p);
    w.OnTerrainOrFeatureChanged(f.p);
    check(transitions == 1 && f.plot.impassable, "impassable cleanup boundary");
    w.feature_plots[f.p.index] = {true, 0, 4};
    Id appeals = 0;
    w.update_appeal = [&](const Plot&) { ++appeals; };
    f.build.definitions.resize(1);
    f.build.definitions[0].features = {{forest}};
    f.plot.improvement = 0;
    check(w.ClearFeature(f.p) && w.ClearFeature(f.p) && !f.plot.impassable && f.plot.improvement == -1 &&
          w.feature_plots[f.p.index].added && !w.feature_plots[f.p.index].direction && appeals == 1,
          "feature clearance, compatible improvement removal and persistent added flag");
    const auto other = f.p.index + 1;
    f.plot.feature = f.yields.plots[other].feature = 1;
    w.feature_plots[f.p.index].layout = w.feature_plots[other].layout = 7;
    w.layouts[7].Add(f.p.index);
    w.layouts[7].Add(other);
    w.area_wonders[3] = w.natural_wonders = 1;
    w.RemoveFeature(f.p, 0);
    check(f.plot.feature == -1 && f.yields.plots[other].feature == -1 && w.layouts.empty() &&
          !w.feature_plots[other].layout && !w.natural_wonders && !w.area_wonders[3] && appeals == 3,
          "layout removed in order with a single wonder decrement");
}

void remove_start() {
    Fixture f;
    auto m = f.manager();
    ops::StartData data;
    Test::GrantAmountFixture live{f};
    auto harvest = Test::CreateAmount<GameEffects::Effects::GrantPlayerFaithFromHarvest>(live, "33");
    auto feature = Test::CreateAmount<GameEffects::Effects::GrantPlayerFaithFromRemoveFeature>(live, "60");
    check(!harvest->Apply(live.recipient, 1) && !feature->Apply(live.recipient, 1) &&
          f.roster().religion.Values().faith_chop == 60, "both grants return false and persist");
    f.game.players[0].chop_behaviors = {{forest, false, types.gold, 7}};
    f.w.features[forest].yields = {{types.production, 10}, {types.food, 10}};
    f.remove.Start(m, {}, data);
    check(data.action && !data.remove && f.moving().remaining_q8 == 0 && f.unit().build_charges == 2 &&
          f.faith_changes == std::vector<Id>{20 * 84} && f.roster().treasury.GetGoldBalance() == 20 * 256 &&
          f.city().city.growth.food_q8 == 10 * 256 && f.city().queue.overflow_q8 == 10 * 256,
          "one faith credit and matching gold for the combined chop");
    check(f.events.size() == 2 && f.events[0].type == ops::EventType::started &&
          f.events[0].subtype == f.remove.hash && f.events[1].first == 2 && f.events[1].second == 3,
          "start then charge report");
    ops::StartData stale;
    f.remove.Start(m, {}, stale);
    check(!stale.action && !stale.remove && f.events.size() == 2, "empty feature skips start report");
    f.plot.feature = forest;
    auto& tile = f.w.feature_plots[f.p.index];
    tile.added = true;
    Preview preview;
    check(f.w.CanPlayerRemoveFeature(&f.p, 0, false, &preview) && preview.added && preview.yields.empty(),
          "planted forest preview");
    tile.added = false;
    Id count = 0;
    f.w.feature_removed = [&](const Plot&, Id) { tile.added = ++count == 2; };
    f.unit().build_charges = 1;
    f.moving().combat = 10;
    f.moving().remaining_q8 = 256;
    f.moving().embarked = true;
    f.remove.Start(m, {}, stale);
    check(stale.action && f.unit().build_charges == 0 && !f.unit().operations.delayed_death &&
          !f.moving().remaining_q8 && f.faith_changes.size() == 1 && f.city().queue.overflow_q8 == 10 * 256,
          "added flag after second listener, combat unit kept on last charge");
    f.plot.feature = forest;
    f.moving().combat = 0;
    f.unit().build_charges = 1;
    f.remove.Start(m, {}, stale);
    check(f.unit().operations.IsDelayedDeath() && !f.unit().operations.location.IsValid(),
          "civilian last charge enters delayed death");
}

void harvest_start() {
    Fixture f;
    auto m = f.manager();
    ops::StartData data;
    f.harvest.Start(m, {}, data);
    check(!data.action && !data.remove && f.events.size() == 1 &&
          f.events.front().type == ops::EventType::started && f.events.front().subtype == f.harvest.hash,
          "empty deposit still sends start report");
    f.w.SetResourceType(f.p, copper, 4);
    f.grants.State(0).religion.ChangeFaithHarvestModifier(33);
    f.city().EditResources().ChangeHarvestBonusModifier(50);
    f.w.resources[copper] = {{py::production, 20, mining}, {py::food, 10, 4},
                             {py::gold, 40}, {py::gold, -4}, {py::culture, 0}};
    check(f.manager().CanStart(ops::Operation{harvest_id}), "only first tech tested");
    check(f.execute(harvest_id) == ops::Result::continued && f.plot.resource == -1 &&
          f.unit().operations.queue.empty() && !f.moving().remaining_q8 && f.unit().build_charges == 2 &&
          f.city().queue.overflow_q8 == 31 * 256 && f.city().city.GetPopulation() == 2 &&
          f.roster().treasury.GetGoldBalance() == 64 * 256 &&
          f.faith_changes == std::vector<Id>{31 * 84, 46 * 84, 110 * 84} && f.gameplay.calls == 601,
          "per-row faith and live growth, queue and treasury");
    f.w.SetResourceType(f.p, copper, 1);
    f.build.definitions.resize(1);
    f.plot.improvement = 0;
    f.unit().build_charges = 1;
    f.moving().combat = 5;
    f.cities.players[0].cities.clear();
    f.harvest.Start(m, {}, data);
    check(f.plot.improvement == -1 && data.action && !data.remove && f.unit().operations.IsDelayedDeath() &&
          f.roster().treasury.GetGoldBalance() == 64 * 256 && f.faith_changes.size() == 3,
          "missing city skips every resource grant, final charge destroys even combat unit");
}

} // namespace

int main() {
    try {
        requests();
        eligibility();
        capture();
        grant_plot();
        closest_and_scaling();
        obtain_yield();
        map_changes();
        submerge_units();
        impassable_city();
        impassable_units();
        remove_start();
        harvest_start();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
