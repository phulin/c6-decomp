#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Game/Religion.hpp"
#include "PlotRows.hpp"
#include "Simulation/Religion/City.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Rules/Yields/Instance.hpp"
#include "Simulation/Components/Context.hpp"
#include "GameCore/Map/Instance.hpp"
#include "Simulation/Components/Game.hpp"

#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "Simulation/MapTurn/VolcanoManager.hpp"

#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/DistrictID.hpp"

#include <iostream>
#include <stdexcept>
#include <utility>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace {
using namespace Simulation;
using GameCore::DistrictTypes;
using GameCore::FeatureTypes;
using GameCore::ImprovementTypes;
using GameCore::TerrainTypes;
using GameCore::YieldTypes;
using namespace Simulation::PlotViews;
namespace init = Simulation::Initialization;
namespace py = Simulation::PlotYield;

void check(bool value, const char* message) {
    if (!value) throw std::runtime_error(message);
}

struct Fixture : init::Effects, Simulation::Religion::FaithEffects, Simulation::Religion::Effects, Combat::HealthEffects,
                 Simulation::Movement::Reporter {
    GameCore::Configuration::Game::Instance config;
    GameCore::Phase::Processor processor;
    GameCore::Random gameplay{true}, map_rng;
    Simulation::Map::LiveCityMap map{8, 6, true, false};
    init::Initializer game{config, processor, gameplay, map_rng, *this, &map};
    GameCore::Game::Techs techs;
    GameCore::Game::Culture culture;
    Policies::Rules policies;
    World::Religion faith;
    init::StartingGrants grants{game, techs, culture, policies, faith, *this, *this};
    GameCore::Game::Religion religions{map, *this};
    GameCore::City::Placement cities{grants, religions};
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    GameCore::Map::Improvement::Yields yields{map, defs};
    GameCore::Map::Improvement::Builder build{cities, yields};
    Wonders::World land{build};
    GameCore::Map::Instance mapInstance{map, land};
    GameCore::Map::Player::Visibility::Manager& sight = mapInstance.EditPlayerVisibility();
    GameCore::Map::Terrain::Builder& terrain = mapInstance.GetTerrainBuilder();
    Harvest::World& harvest = terrain.world;
    const GameCore::Map::IInstance::Plot& p = *map.GetPlot(0, 2);
    py::Plot& live = yields.plots.at(p.index);
    GameCore::Map::Plot::Instance view{terrain, p};

    Fixture() {
        cities.plots.resize(map.GetPlotCount());
        defs.terrains = PlotRows::terrains({{1}, {2}, {3}, {4, true}});
        defs.terrains[1].hills = true;
        defs.features = PlotRows::features({{10}, {11}});
        defs.features[1].adds_fresh_water = true;
        defs.districts = {{py::city_center}, {12, true}};
        for (auto& tile : yields.plots) tile.terrain = 0;
        cities.BindPlotYields(yields);
    }

    Id neighbor(Id direction) const {
        return map.GetAdjacentPlot(p.location, direction)->index;
    }
    void Send(Simulation::Movement::Event) override {}
    void Kill(Combat::MeleeUnit&, bool, Id) override { throw std::runtime_error("unexpected death"); }
    void DamageChanged(const Combat::MeleeUnit&, Id, Id, Id) override {}
    bool HealOperationAtFront(const Combat::MeleeUnit&) override { return false; }
    void ClearOperations(Combat::MeleeUnit&) override {}
    void UnitHealed(const Combat::MeleeUnit&, Id, Id) override {}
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

void attributes() {
    Fixture f;
    auto& world = f.cities;
    check(!world.GetCityAttributes(f.p).IsValid() && world.next_attribute == 1, "reserved zero");
    auto& a = world.EditCityAttributes(f.p);
    check(&world.GetCityAttributes(f.p) == &a, "allocated attribute lookup");
    a.SetPlayer(0x180);
    a.SetOwningCity(0xffff0001);
    a.SetWorkingCity(0x80000006);
    a.SetDistrict(0x80000009);
    check(a.GetPlayer() == -128 && a.IsValid() && a.purchased == WorkerCityID{-128, 0xffff0001} &&
          a.working == WorkerCityID{-128, 0x80000006} &&
          a.GetDistrict() == ComponentID{PlayerTypes(-128), 0x80000009, ComponentID::DISTRICT}, "packed player, full IDs");
    a.SetWorkingCity(WorkerCityID{11, 88});
    a.SetPlayer(257);
    check(a.working == WorkerCityID{1, 88} && a.purchased->owner == 1 &&
          a.GetDistrict() == DistrictID(1, 0x80000009), "one player for all components");
    check(DistrictID(0x10002, 8) == ComponentID{PlayerTypes(2), 8, ComponentID::DISTRICT}, "component owner width");
    a.SetDomainTypeValid(2, true);
    a.SetDomainTypeValid(4, true);
    a.SetDomainTypeValid(-1, true);
    check(a.AreAllDomainsValid(0) && a.AreAllDomainsValid(20) && !a.AreAllDomainsValid(21) &&
          a.valid_domains == 28, "all bits and invalid domain fallback");
    a.SetDomainTypeValid(4, false);
    check(!a.AreAllDomainsValid(20) && a.valid_domains == 12, "clear domain");
    a.Update({4, 5, 6, INT16_MIN, 0xdeadbeef, 7, -1234}, f.live);
    check(a.working == WorkerCityID{7, 4} && a.purchased == WorkerCityID{7, 5} &&
          a.GetDistrict() == ComponentID{PlayerTypes(7), 6, ComponentID::DISTRICT} && a.AreAllDomainsValid(0x10000) &&
          a.GetPlotYieldEffect() == 0xdeadbeef && f.live.GetOwner() == 7 && f.live.city_id == 5 &&
          f.live.GetWonderType() == -1234 && f.live.IsOwned(), "reflection, signed short mask");
    using Attributes = GameCore::Map::Plot::CityAttributes;
    static_assert(std::is_abstract_v<GameCore::Map::Plot::ICityAttributes>);
    const Attributes empty;
    check(!empty.IsValid() && !empty.purchased && !empty.working && empty.district_id == UINT32_MAX &&
          !empty.valid_domains && !empty.yield_effect, "empty city attributes");
    Attributes copied(a);
    Attributes moved(std::move(copied));
    a.Initialize(f.live);
    for (const auto* record : {&copied, &moved}) {
        check(record->working == WorkerCityID{7, 4} && record->purchased == WorkerCityID{7, 5} &&
              record->district_id == 6 && record->valid_domains == INT16_MIN &&
              record->yield_effect == 0xdeadbeef && record->attributes == 1,
              "copy and move retain packed IDs and mask independently of live reset");
    }
    check(!a.working && !a.purchased && a.district_id == UINT32_MAX && !a.valid_domains &&
          !a.yield_effect && !a.IsValid() && a.attributes == 1 &&
          !f.live.IsOwned() && f.live.GetWonderType() == -1 && f.live.terrain == 0, "attributes only");
    a.SetPlayer(6);
    a.InitializeCityAttributes();
    check(!a.HasCityAttributes() && a.IsValid() && !world.GetCityAttributes(f.p).IsValid() &&
          world.free_attributes.empty(), "reset handle without freeing the slot");
    a.attributes = 50;
    check(!world.GetCityAttributes(f.p).IsValid(), "unallocated slot");
    a.attributes = 1;
    DeallocateAttributes(world, a);
    DeallocateAttributes(world, a);
    a.attributes = 0;
    DeallocateAttributes(world, a);
    a.attributes = 80;
    DeallocateAttributes(world, a);
    a.attributes = 1;
    check(world.free_attributes == std::vector<std::uint16_t>{1} &&
          !GetAttributes(world, a).IsValid(), "deallocate once and reject invalid handles");
    check(!world.GetCityAttributes(f.p).IsValid(), "free slot");
    check(AllocateAttributes(world) == 1 && AllocateAttributes(world) == 2 &&
          world.next_attribute == 3 && &GetAttributes(world, a) == &a, "reuse then grow");
}

void workers() {
    Fixture f;
    auto& world = f.cities;
    check(!world.IsBeingWorked(f.p) && !world.GetWorkerCount(f.p), "no working city");
    auto& a = world.EditCityAttributes(f.p);
    a.SetWorkingCity(3);
    check(!world.GetWorkerCount(f.p), "invalid player");
    a.SetOwningCity({0, 17});
    check(!world.GetWorkerCount(f.p), "missing roster");
    GameCore::Player::Religion religion{0};
    auto& city = world.players[0].cities.try_emplace(65539, WorkerCityID{0, 65539}, religion).first->second;
    city.identity.location = f.p.location;
    city.citizens.plots = {{1, 2}, {3, 4}};
    check(world.GetWorkerCount(f.p) == 3 && world.IsBeingWorked(f.p), "working city slot at center");
    city.plot_state.plots = {0, f.p.index};
    city.yields.emplace(CityYields{city.city, city.citizens, city.queue, f.yields, city.plot_state});
    check(world.GetWorkerCount(f.p) == 3 && city.yields->GetPlotWorkers(f.p) == 3,
          "a bound yield list cannot override the center index");
    city.identity.location = {7, 1};
    check(world.GetWorkerCount(f.p) == 7 && city.yields->GetPlotWorkers(f.p) == 7,
          "both queries use the live city location across the seam");
    city.citizens.plots[1] = {-3, 1};
    check(world.GetWorkerCount(f.p) == -2 && !world.IsBeingWorked(f.p), "signed positive test");
    a.SetWorkingCity(5);
    check(!world.GetWorkerCount(f.p), "missing city slot");
    a.SetWorkingCity(UINT32_MAX);
    check(!a.working && !world.GetWorkerCount(f.p), "invalid working ID");

    const CaptureDistrict district{{PlayerTypes(0), 45, ComponentID::DISTRICT}, f.p.index, 0};
    TrainingDistricts districts{f.map, {}};
    districts.players[0] = {&district, 1};
    TeleportOperations::World manager{f.land, districts};
    const ComponentID key{PlayerTypes(0), 3, ComponentID::CITY};
    check(!FindCity(manager, key) && !FindDistrict(manager, district.key), "unmapped player");
    py::Player viewer;
    f.yields.players.slots[0] = {0, &viewer};
    const GameCore::Map::Plot::ICityAttributes& attributes = a;
    GameCore::Player::DistrictID id;
    id.SetOwner(PlayerTypes(0));
    id.SetID(45);
    check(FindCity(manager, key) == &city && attributes.GetCity(manager, {PlayerTypes(0), 3}) == &city &&
          !FindCity(manager, {}) && !attributes.GetCity(manager, {PlayerTypes(0), UINT32_MAX}), "city manager dispatch");
    check(FindDistrict(manager, district.key) == &district && attributes.GetDistrict(manager, id) == &district &&
          !FindDistrict(manager, {}), "district manager dispatch");
    id.SetID(43);
    check(!attributes.GetDistrict(manager, id), "missing district");
}

void terrain_flags() {
    Fixture f;
    auto& p = f.live;
    const std::array<Id, 2> classes{90, 83};
    check(p.GetTerrainType() == 0 && !p.IsHills(f.defs) && p.IsFlatlands(f.defs) &&
          p.IsOpenGround(f.defs) && !p.IsRoughGround(f.defs) && !p.IsCanyon() &&
          !p.IsAllowImpassableMovement() && !p.HasSpecialImprovement(), "flat plot");
    check(p.IsKindOf(0) && !p.IsKindOf(1), "plot kind");
    p.rough_feature = true;
    check(!p.IsOpenGround(f.defs) && p.IsRoughGround(f.defs) && p.IsFlatlands(f.defs),
          "rough feature still flat");
    p.rough_feature = false;
    p.terrain = 1;
    check(f.defs.terrains[1].IsHills() && p.IsHills(f.defs) && p.IsRoughGround(f.defs) &&
          !p.IsFlatlands(f.defs) && !p.IsOpenGround(f.defs), "hills from definition");
    check(f.view.GetTerrainClassType(classes) == 83 && GetTerrainClassType(classes, 0) == 90 &&
          GetTerrainClassType(classes, 2) == -1, "class vector");
    p.terrain = 2;
    check(!p.IsOpenGround(f.defs) && !p.IsFlatlands(f.defs) && p.IsRoughGround(f.defs), "mountains");
    p.terrain = 3;
    check(p.IsOpenGround(f.defs) && !p.IsFlatlands(f.defs), "water can be open");
    p.terrain = -2;
    check(!p.IsHills(f.defs) && p.GetTerrainType() == -2 && f.view.GetTerrainClassType(classes) == -1,
          "signed missing terrain");
    check(!f.view.IsDistrict() && f.view.GetDistrictType() == -1 && !p.IsInternalOnlyDistrict(f.defs),
          "absent district");
    py::DistrictState d{1};
    p.district = &d;
    check(f.view.IsDistrict() && f.view.GetDistrictType() == 1 && p.IsInternalOnlyDistrict(f.defs),
          "internal district");
    d.type = 0;
    check(!p.IsInternalOnlyDistrict(f.defs) && f.view.GetDistrictType() == 0, "live district type");
}

void features() {
    Fixture f;
    auto& p = f.live;
    auto& storage = f.harvest;
    Feature empty(nullptr, nullptr);
    Feature direct(&storage, &f.p);
    auto view = f.view.GetFeature();
    check(!empty.IsValid() && direct.IsValid() && view.IsValid() && view.GetType() == -1 &&
          !view.GetLayout() && view.GetDirection() == -1 && view.GetProperties().empty() &&
          storage.feature_plots.empty(), "feature identity is independent of type");
    p.feature = 1;
    p.SetFeatureAsVolatile(true);
    auto& data = storage.feature_plots[f.p.index];
    data.SetDirection(5);
    data.SetFeatureLayoutIndex(-1);
    check(p.feature_volatile && view.GetType() == 1 && view.GetDirection() == 5 &&
          data.GetFeatureLayoutIndex() == 65535 && !f.view.GetFeatureLayout(), "live feature fields");
    p.SetFeatureAsVolatile(false);
    data.SetFeatureLayoutIndex(65538);
    auto& layout = storage.layouts[2];
    layout.Add(16);
    layout.Add(12);
    auto& owner = f.mapInstance;
    f.game.map_instance = &owner;
    const auto& features = owner.GetFeaturePlots();
    check(!p.feature_volatile && data.GetFeatureLayoutIndex() == 2 &&
          f.view.GetFeatureLayout() == &layout && view.GetLayout() == &layout &&
          features.GetLayoutIndex(2) == &layout && features.GetLayout(8, 2) == &layout &&
          !features.GetLayoutIndex(0) && !features.GetLayoutIndex(65538) &&
          !features.GetLayout(0, -1) && !features.GetLayout(1, 2), "layout slot and wrapped location");
    auto editable = f.view.EditFeature();
    auto* properties = editable.EditProperties();
    check(properties && properties == &view.GetProperties(), "borrow mutable properties");
    (*properties)[0x4344acef].Set(3);
    check(view.GetDirection() == 3, "keyed feature direction");
    bool rejected = false;
    try { (void)view.EditProperties(); } catch (const std::invalid_argument&) { rejected = true; }
    check(rejected, "const feature edit");
    check(!p.IsForcedWorkedState(), "missing improvement");
    p.improvement = 1;
    check(!p.IsForcedWorkedState(), "missing property");
    auto& improvement = f.view.EditImprovement().EditProperties();
    improvement.SetVariant(0xd4c291d2, -9);
    check(p.IsForcedWorkedState(), "negative forced state");
    improvement.SetVariant(0xd4c291d2, 0);
    check(!p.IsForcedWorkedState(), "zero forced state");
}

void resources() {
    Fixture f;
    auto& tile = f.build.tiles.at(f.p.index);
    tile.SetResourceCount(-1);
    check(tile.GetResourceCount() == 65535, "unsigned quantity");
    tile.ChangeResourceCount(1);
    check(tile.GetResourceCount() == 0, "wrap upward");
    tile.ChangeResourceCount(-2);
    tile.ChangeResourceCount(INT32_MAX);
    check(tile.GetResourceCount() == 65533, "wrap downward and 32-bit overflow");
    check(f.harvest.SetResourceCount(f.p, 77) && !tile.GetResourceCount(),
          "manager clears quantity for missing resource");
    f.live.resource = 1;
    check(f.harvest.SetResourceCount(f.p, 65541) && tile.GetResourceCount() == 5, "live quantity");
    SetStartingPlot(f.game.starts, f.p.index, true);
    check(f.harvest.reveal.IsStartingPlot(f.p), "set start");
    SetStartingPlot(f.game.starts, f.p.index, false);
    check(!f.harvest.reveal.IsStartingPlot(f.p), "clear start");
    UnitPillage::Route route;
    check(!IsRouteBridged(route), "unbridged");
    route.movement.bridged = true;
    check(IsRouteBridged(route), "bridge bit independent of route type");
    check(!f.view.IsUnit(), "empty plot");
    f.grants.layer_zero_counts[f.p.index] = 1;
    check(f.view.IsUnit(), "live count");
    f.grants.layer_zero_counts[f.p.index] = 128;
    check(!f.view.IsUnit(), "negative count");
}

void boundaries() {
    Fixture f;
    auto& v = f.view;
    const auto& c = std::as_const(v);
    check(&v.GetMap() == &f.map && v.IsAt(0, 2) && !v.IsAt(8, 2) && !v.IsAt(0, 1), "identity");
    check(!v.GetArea() && !c.GetArea() && !v.GetLandmass() && !v.GetRegion() && !c.GetRegion(),
          "unresolved geography");
    std::vector<GameCore::Map::Region::Instance*> owners(f.map.GetPlotCount());
    v.regions = owners;
    // Region identities are borrowed opaque pointers and are never dereferenced here.
    alignas(std::max_align_t) std::byte marker{};
    auto* region = reinterpret_cast<GameCore::Map::Region::Instance*>(&marker);
    owners[f.p.index] = region;
    check(v.GetRegion() == region && c.GetRegion() == region, "live region owners");
    auto& city = f.cities.plots[f.p.index];
    auto& world = f.mapInstance;
    f.game.map_instance = &world;
    auto* mass = world.EditLandmasses().Add();
    city.landmass = mass->GetID();
    GameCore::Map::Plot::Instance snapshot(v);
    mass->ChangePlotCount(90);
    check(v.GetLandmass() == mass && snapshot.GetLandmass() == mass &&
          c.GetLandmass()->GetPlotCount() == 90, "live landmass identity before publication");
    city.landmass = -1;
    check(!v.GetLandmass() && snapshot.GetLandmass() == mass, "copied plot retains its landmass");
    f.build.areas[1] = {};
    f.build.areas[2] = {};
    for (auto& tile : f.build.tiles) tile.area = 1;
    v.GetArea()->second.counts.push_back(8);
    check(v.GetAreaID() == 1 && c.GetArea() == &*f.build.areas.find(1) &&
          c.GetArea()->second.counts.at(0) == 8, "mutable area");
    const Id west = f.neighbor(4);
    f.build.tiles[west].area = 2;
    const GameCore::Map::Plot::Instance far{f.terrain, *f.map.GetPlot(4, 0)};
    check(v.IsAdjacentToArea(2) && !far.IsAdjacentToArea(2) &&
          v.SharesAdjacentArea(far), "shared first area, wrapped neighbor");
    for (Id d = 0; d < 6; ++d) f.build.tiles[f.neighbor(d)].area = 2;
    check(!v.SharesAdjacentArea(far), "disjoint neighborhoods");
    check(!v.IsAdjacentOwned() && !v.IsAdjacentPlayer(0, false) &&
          !v.IsAdjacentOwnedByOtherPlayer(0), "unowned neighbors");
    auto& tile = f.yields.plots.at(west);
    tile.owner = 5;
    tile.terrain = 3;
    check(v.IsAdjacentOwned() && v.IsAdjacentPlayer(5, false) && !v.IsAdjacentPlayer(5, true) &&
          v.IsAdjacentOwnedByOtherPlayer(3) && !v.IsAdjacentOwnedByOtherPlayer(5),
          "adjacent owned water");
    tile.terrain = 0;
    check(v.IsAdjacentPlayer(5, true), "adjacent owned land");
    check(v.GetNearestLandPlot() == &f.p && v.GetNearestLandPlot(-1) == &f.p &&
          v.GetNearestLandPlot(1) == f.map.GetPlot(west), "distance zero and first wrapped tie");
    f.live.terrain = 3;
    check(v.GetNearestLandPlot() == f.map.GetPlot(west) && v.GetNearestLandArea()->first == 2,
          "water to land");
    for (auto& entry : f.yields.plots) entry.terrain = 3;
    check(!v.GetNearestLandPlot() && !v.GetNearestLandArea() && !v.GetNearestLandPlot(9),
          "exhausted water map");
}

void rivers() {
    Fixture f;
    auto& v = f.view;
    check(!v.IsRiver() && !v.IsFreshWater() && v.GetRiverCrossingCount() == 0 &&
          v.GetRiverEFlowDirection() == -1 && !v.IsRiverConnection(-1) &&
          !v.IsRiverCrossingFlowClockwise(6) && f.terrain.edges.empty(), "missing river record");
    v.ChangeRiverCrossingCount(127);
    check(v.IsRiver() && v.IsFreshWater() && f.live.river, "live river positive");
    f.live.impassable = true;
    check(!v.IsFreshWater(), "impassable before river");
    f.live.impassable = false;
    for (Id type : {2, 3}) {
        f.live.terrain = type;
        check(!v.IsFreshWater(), "mountain or water before river");
    }
    f.live.terrain = 0;
    v.ChangeRiverCrossingCount(1);
    check(v.GetRiverCrossingCount() == -128 && !v.IsRiver() && !f.live.river, "signed counter wrap");
    v.ChangeRiverCrossingCount(-128);
    check(v.GetRiverCrossingCount() == 0, "counter returns to zero");
    auto& e = f.terrain.edges[f.p.index];
    e.rivers = 10;
    e.cliffs = 4;
    e.flow = {3, 4, 5};
    check(v.IsWOfRiver() && !v.IsNWOfRiver() && v.IsNEOfRiver() &&
          !v.IsWOfCliff() && v.IsNWOfCliff() && !v.IsNEOfCliff(), "local edge order");
    check(v.GetRiverEFlowDirection() == 3 && v.GetRiverSEFlowDirection() == 4 &&
          v.GetRiverSWFlowDirection() == 5, "local flows");
    e.river_count = 2;
    e.river_crossings = 10;
    RiverInfo info{};
    v.GetRiverInfo(nullptr);
    v.GetRiverInfo(&info);
    check(info.flow == std::array<std::int8_t, 6>{3, 4, 5, -1, -1, -1} && info.count == 2 &&
          info.crossings == 10 && info.edges == std::array<bool, 6>{true, false, true, false, false, false},
          "only the three local edges populate river info");
    e.rivers = 4;
    e.cliffs = 10;
    check(!v.IsWOfRiver() && v.IsNWOfRiver() && !v.IsNEOfRiver() &&
          v.IsWOfCliff() && !v.IsNWOfCliff() && v.IsNEOfCliff(), "opposite local bits");
    f.terrain.edges[f.neighbor(0)].flow[2] = 2;
    f.terrain.edges[f.neighbor(4)].flow[0] = 0;
    f.terrain.edges[f.neighbor(5)].flow[1] = 1;
    for (Id d = 0; d < 6; ++d) {
        check(v.IsRiverCrossingFlowClockwise(d), "clockwise flow lookup");
        for (Id i = 0; i < 6; ++i) {
            e.river_crossings = 1 << i;
            check(v.IsRiverConnection(d) == (i == (d + 1) % 6 || i == (d + 5) % 6),
                  "only flanking crossings connect");
        }
    }
    e.flow[0] = 0;
    const GameCore::Map::Plot::Instance edge{f.terrain, *f.map.GetPlot(0, 5)};
    check(!v.IsRiverCrossingFlowClockwise(1) && !edge.IsRiverCrossingFlowClockwise(0),
          "reversed or absent flow");
    e.river_count = 0;
    f.live.river = false;
    f.live.feature = 1;
    check(f.defs.features[1].IsAddsFreshWater() && v.IsFreshWater(), "center included");
    f.live.feature = 0;
    check(!v.IsFreshWater(), "feature without water");
    const Id west = f.neighbor(4);
    f.yields.plots[west].terrain = 3;
    f.cities.plots[west].landmass = 2;
    f.cities.landmass_sizes[2] = 1;
    check(v.IsFreshWater(), "wrapped adjacent lake");
    f.cities.landmass_sizes[2] = 100;
    check(!v.IsFreshWater(), "sea excluded");
    f.yields.plots[west].feature = 1;
    check(v.IsFreshWater(), "adjacent fresh water feature");
}

void eruption_risk() {
    Fixture f;
    ResourceClimate resources{};
    GameCore::Game::Climate::Manager climate{resources, &f.yields};
    Simulation::RandomEvents::Manager events{climate};
    World::RandomEvents game;
    auto& sites = game.volcanoes;
    GameCore::Map::River::Manager rivers{f.yields};
    MapTurn::VolcanoManager manager{f.terrain, game, events, rivers};
    events.features = &manager;
    check(manager.parent == &f.map && &events.features->Rules() == &f.yields &&
          events.features->susceptible.empty() && manager.plot_data.empty() &&
          manager.Rules().features.changes.empty() && manager.terrain.volcano_by_plot.empty() &&
          manager.world.volcanoes.normal.empty() && manager.world.volcanoes.wonders.empty() &&
          manager.events.climate.ice.empty() && manager.natural_wonder_flag == 0x80000000u,
          "feature component starts with shared empty map, climate and event stores");
    const auto center = f.p.index;
    const auto first = f.neighbor(0);
    const auto second = f.neighbor(1);
    f.defs.yields = {{py::food}, {py::production}};
    f.yields.features.changes[center] = {2};
    sites.normal.push_back({3, center});
    manager.Initialize(&f.map);
    check(manager.parent == &f.map && sites.normal.empty() && f.yields.features.changes.empty() &&
          f.terrain.volcanoes == &sites, "initialize binds and resets shared feature state");
    game.configured_realism = 2;
    events.definitions = {{0, Simulation::RandomEvents::volcano, 1}};
    events.definitions.front().frequencies = {{2, 5}};
    f.terrain.AddVolcano(first);
    auto& site = sites.normal.front();
    check(site.periods_q8.at(1).GetRaw() == 100 * 256 && site.affected_plots.size() == 7 &&
          site.affected_plots.front() == first, "terrain placement stores live event data");
    site.type = GameCore::NamedVolcanoTypes{4};
    check(!manager.CanSufferEruption(-1) && manager.CanSufferEruption(center) &&
          !manager.IsTileEruptionSusceptible(center) && !manager.IsActive(first) &&
          !manager.IsActive(center), "inactive adjacent volcano still permits eruption risk");
    site.active_since = 3;
    check(manager.IsActive(first) && manager.IsTileEruptionSusceptible(center), "active neighbor");
    site.eruptions = {{5, 3, 2}};
    Id severity = -1, remaining = -1;
    check(!manager.IsErupting(center, 6, &severity, &remaining) && severity == -1 && remaining == -1 &&
          manager.IsErupting(first, 6, &severity, &remaining) && severity == 2 && remaining == 2,
          "direct eruption dispatch and optional outputs");
    f.terrain.AddNaturalWonderVolcano({second, f.neighbor(2)}, 7);
    sites.wonders.front().eruptions = {{5, 2, 1}};
    check(manager.GetVolcanoType(first) == 4 && manager.GetVolcanoType(second) == -1 &&
          manager.GetVolcanoType(center) == -1 && manager.IsActive(second) &&
          manager.IsErupting(second, 6, &severity) && severity == 1, "wonder dispatch");
    check(manager.IsAffectedByEruption(center, 6, &severity, &remaining) && severity == 2 && remaining == 2,
          "first erupting neighbor in direction order");
    check(!manager.IsAffectedByEruption(second, 7) && manager.IsAffectedByEruption(center, 7),
          "a volcano checks its own history exclusively");
    GameCore::Map::River::Instance river{9, {center, first}};
    rivers.rivers.push_back(&river);
    check(!manager.IsAffectedByEruption(center, 6) && !manager.CanSufferEruption(center) &&
          manager.IsAffectedByEruption(first, 6) && manager.IsTileEruptionSusceptible(center),
          "flooding excludes neighboring damage but not active susceptibility");
    rivers.rivers.clear();
    f.live.impassable = true;
    check(!manager.CanSufferEruption(center) && !manager.IsAffectedByEruption(center, 6) &&
          !manager.IsTileEruptionSusceptible(center), "impassable plot excluded");
    sites.normal.push_back({10, first});
    sites.wonders.push_back({8, {first, center}});
    f.terrain.volcano_by_plot[100] = {false, 0};
    manager.RebuildVolcanoMap();
    check(!f.terrain.IsVolcano(100) && f.terrain.volcano_by_plot.at(first) == std::pair{true, 1u} &&
          f.terrain.volcano_by_plot.at(second) == std::pair{true, 0u} && manager.IsActive(center),
          "rebuild clears stale entries and overlays wonders after normals");
    climate.AddIce(center, 2);
    events.AddPlotYield(center, 0, 3);
    manager.plot_data.at(first).push_back(5);
    manager.Uninitialize();
    check(manager.parent == &f.map && sites.GetTotalVolcanoes() == 4, "uninitialize retains data");
    manager.Reset();
    check(!sites.GetTotalVolcanoes() && f.terrain.volcano_by_plot.empty() && climate.ice.empty() &&
          f.yields.features.fallback == std::vector<Id>{0, 0} &&
          f.yields.features.GetPlotYield(center, 0) == 0 && manager.plot_data.at(first).empty(),
          "reset clears both per-plot stores, ice and both lists");
}

void wonder_notifications() {
    Fixture f;
    f.game.allocation = f.game.lists.ever_alive = {0, 1, 2};
    f.sight.Initialize(8, 6, true, false);
    f.yields.visibility = &f.sight;
    ResourceClimate resources{};
    GameCore::Game::Climate::Manager climate{resources, &f.yields};
    Simulation::RandomEvents::Manager events{climate};
    events.alive_majors = {2, 0, 1};
    events.definitions = {{0, Simulation::RandomEvents::volcano, 0}, {1, Simulation::RandomEvents::volcano, 1},
                          {2, Simulation::RandomEvents::volcano, 2}, {3, Simulation::RandomEvents::volcano, 3}};
    World::Volcanoes sites;
    const auto revealed = f.neighbor(0);
    sites.wonders = {{1, {f.p.index, revealed, f.neighbor(1)}}};
    f.sight.SetGroupRevealed(Visibility::combined, 2, revealed, true);
    f.sight.SetGroupRevealed(Visibility::combined, 1, revealed, true);
    f.sight.SetGroupRevealed(Visibility::combined, 0, f.neighbor(1), true);
    std::vector<std::pair<Id, Hash>> sent;
    events.effects.notify_wonder = [&](Id player, Hash notice, PlotCoord where, Id feature,
                                       Simulation::RandomEvents::Damage damage, Id fertility) {
        check(where == f.map.GetPlotXY(revealed) && feature == 1 && damage.tiles == 5 &&
              damage.population == 2 && damage.units == 3 && fertility == 7, "wonder notification payload");
        sent.emplace_back(player, notice);
    };
    for (Id type : {-1, 0, 1, 2, 3}) events.SendNaturalWonderNotification(sites, 1, type, {5, 2, 3}, 7);
    events.SendNaturalWonderNotification(sites, 9, 0, {}, 1);
    check(sent == decltype(sent){{2, 0xab83acad}, {1, 0xab83acad}, {2, 0xdc849c3b}, {1, 0xdc849c3b},
                                  {2, 0x458dcd81}, {1, 0x458dcd81}},
          "first revealed wonder tile determines recipients across all three severities");
    GameCore::Map::Feature::Manager features{f.yields};
    events.features = &features;
    GameCore::Game::HistoricalEvent record;
    record.start_turn = 6;
    sent.clear();
    events.effects.notify_wonder = [&](Id player, Hash notice, PlotCoord, Id, Simulation::RandomEvents::Damage, Id) {
        check(record.start_plot == -1 && sites.wonders.front().IsErupting(6),
              "eruption history precedes notifications and event location follows them");
        sent.emplace_back(player, notice);
    };
    const auto before = f.gameplay.calls;
    events.TriggerNaturalWonderEvent(sites, {.type = 1, .feature = 1}, record, f.gameplay);
    check(sent == decltype(sent){{2, 0xdc849c3b}, {1, 0xdc849c3b}} && record.start_plot == f.p.index &&
          before == f.gameplay.calls, "eruption dispatch with no damage or fertility rolls");
}

void adjacency_yield() {
    Fixture f;
    f.game.allocation = f.game.lists.ever_alive = {2};
    f.sight.Initialize(8, 6, true, false);
    Components::Context context;
    Components::Game components{context, {}};
    f.game.components = &components;
    auto& manager = GameCore::Rules::Manager::Get(components);
    manager.Register("YIELDS", {});
    manager.CreateRules();
    auto& owner = f.mapInstance;
    f.game.map_instance = &owner;
    py::Player player;
    constexpr Id campus = 2, science = 3;
    constexpr Hash city = 0x81230007u;
    f.yields.players.slots[2] = {0, &player};
    GameCore::Player::Religion religion{2};
    GameCore::City::Instance record{{2, city}, religion};
    f.yields.cities = {record.plot_state};
    f.defs.districts.resize(3);
    // Base districts.xml and Expansion2_Districts.xml on a synthetic map.
    f.defs.adjacency = {{"Jungle_Science", {science, 1}, 2}, {"District_Science", {science, 1}, 2},
        {"Reef_Science", {science, 2}, 1}};
    f.defs.adjacency[0].feature = 0;
    f.defs.adjacency[1].other_district = true;
    f.defs.adjacency[2].feature = 1;
    f.defs.districts[campus].adjacency = {0, 1, 2};
    for (Id d : {0, 1, 2}) f.yields.plots[f.neighbor(d)].feature = 0;
    f.yields.plots[f.neighbor(3)].feature = 1;
    py::DistrictState district{0, true};
    auto& other = f.yields.plots[f.neighbor(4)];
    other.owner = 2;
    other.district = &district;
    const auto before = f.gameplay.calls;
    check(f.view.GetAdjacencyYield(2, city, campus, science) == 3,
        "three rainforests and one district truncate separately, reef adds two");
    record.AddDynamicAdjacencyBonus(DistrictTypes(campus), TerrainTypes(-1), FeatureTypes(0), false, -1, false,
        YieldTypes(science), 2, 3, {});
    check(f.view.GetAdjacencyYield(2, city, campus, science) == 7 &&
          f.view.GetAdjacencyYield(2, 7, campus, science) == 7 &&
          f.view.GetAdjacencyYield(2, 8, campus, science) == 3 &&
          f.view.GetAdjacencyYield(2, city, campus, 0) == 0,
          "unowned preview uses explicit player, city slot, yield and dynamic 9/2 bonus");
    GameCore::Cache::Map::Plot::Instance cached{f.p};
    cached.plot.index = f.neighbor(3);
    auto* rules = GameCore::Rules::Yields::Instance::Get(manager);
    check(rules->GetAdjacencyYield(owner, cached, 2, city, campus, science) == 7 &&
          rules->GetAdjacencyYield(owner, f.p, 2, city, -1, science) == 0 &&
          f.gameplay.calls == before, "cached coordinates resolve to live plot without gameplay draws");
}

void adjacency_types() {
    using enum GameCore::AdjacencyBonusTypes;
    Fixture f;
    py::Player player;
    f.yields.players.slots[2] = {0, &player};
    GameCore::Player::Religion religion{2};
    GameCore::City::Instance city{{2, 7}, religion};
    f.yields.cities = {city.plot_state};
    f.defs.districts[0].adjacency = {-1, 0, 1};
    f.defs.adjacency = {{"inactive", {3, 0}}, {"test", {3, 1}, 2}};
    f.defs.adjacency[0].terrain = 0;
    auto& row = f.defs.adjacency[1];
    auto& tile = f.yields.plots[f.neighbor(1)];
    GameCore::Map::Plot::Instance neighbor{f.terrain, *f.map.GetPlot(f.neighbor(1))};
    Id subtype = 99;
    f.game.allocation = f.game.lists.ever_alive = {0, 1, 2};
    const auto bonus = [&](Id direction = 1) {
        return f.yields.GetAdjacencyBonusType(2, 7, 0, neighbor, direction, subtype);
    };
    f.sight.Initialize(8, 6, true, false);
    f.yields.visibility = &f.sight;
    row.resource = row.sea_resource = true;
    row.resource_class = "RESOURCECLASS_STRATEGIC";
    tile.terrain = 3;
    tile.resource = 0;
    f.defs.resources = PlotRows::resources({{1, 123, row.resource_class}, {2, py::artifact_class, "RESOURCECLASS_ARTIFACT"}});
    check(bonus() == NO_ADJACENCY && subtype == 99, "hidden resource, no subtype write");
    f.sight.SetRevealedResourceType(2, neighbor.plot.index, 0);
    check(bonus() == ADJACENCY_SEA_RESOURCE && subtype == 99, "sea before generic resource");
    tile.terrain = 0;
    check(bonus() == ADJACENCY_RESOURCE, "generic before class");
    row.resource = false;
    check(bonus() == ADJACENCY_RESOURCE_CLASS, "explicit class");
    f.sight.SetRevealedResourceType(2, neighbor.plot.index, 1);
    row.resource = true;
    tile.terrain = 3;
    check(bonus() == NO_ADJACENCY, "artifact excluded");
    row.river = true;
    f.terrain.edges[f.p.index].river_crossings = 1 << 1;
    check(bonus() == ADJACENCY_RIVER && bonus(4) == NO_ADJACENCY && subtype == 99,
          "crossing on the center edge facing the queried neighbor");
    row.river = false;
    row.natural_wonder = true;
    f.defs.features[1].natural_wonder = true;
    tile.feature = row.feature = 1;
    tile.improvement = row.improvement = 5;
    row.terrain = 3;
    check(bonus() == ADJACENCY_NATURAL_WONDER && subtype == 99, "natural wonder before feature");
    row.natural_wonder = false;
    check(bonus() == ADJACENCY_FEATURE && subtype == 1, "matching feature");
    row.feature = -1;
    check(bonus() == ADJACENCY_IMPROVEMENT && subtype == 5, "matching improvement");
    tile.pillaged = true;
    check(bonus() == ADJACENCY_TERRAIN && subtype == 3, "pillaged static improvement skipped");
    row.terrain = -1;
    py::DistrictState district{1, false};
    tile.district = &district;
    row.district = 1;
    check(bonus() == ADJACENCY_WONDER && subtype == 1, "specific internal district before completion");
    row.district = -1;
    row.other_district = true;
    tile.owner = 2;
    district = {0, true};
    check(bonus() == ADJACENCY_DISTRICT && subtype == 0, "complete owned district");
    district.pillaged = true;
    check(bonus() == NO_ADJACENCY, "static generic district excludes pillage");
    city.AddDynamicAdjacencyBonus(DistrictTypes(0), TerrainTypes(-1), FeatureTypes(-1), false, -1, true,
        YieldTypes(4), 1, 2, {});
    check(bonus() == ADJACENCY_DISTRICT, "dynamic district accepts pillage");
    tile.owner = 1;
    city.AddImprovementAdjacencyBonus(DistrictTypes(0), ImprovementTypes(5), YieldTypes(2), 1, 1, {});
    check(bonus() == ADJACENCY_IMPROVEMENT && subtype == 5, "dynamic pillaged improvement");
    city.plot_state.dynamic_adjacency.clear();
    city.AddDynamicAdjacencyBonus(DistrictTypes(0), TerrainTypes(3), FeatureTypes(1), false, -1, false,
        YieldTypes(0), 1, 1, {});
    city.AddDynamicAdjacencyBonus(DistrictTypes(0), TerrainTypes(-1), FeatureTypes(-1), true, -1, false,
        YieldTypes(0), 1, 1, {});
    check(bonus() == ADJACENCY_RIVER && bonus(4) == NO_ADJACENCY, "mixed selectors cannot match");
    city.AddDynamicAdjacencyBonus(DistrictTypes(0), TerrainTypes(-1), FeatureTypes(1), false, -1, false,
        YieldTypes(0), 1, 1, {});
    city.AddDynamicAdjacencyBonus(DistrictTypes(0), TerrainTypes(3), FeatureTypes(-1), false, -1, false,
        YieldTypes(0), 1, 1, {});
    check(bonus(4) == ADJACENCY_FEATURE && subtype == 1, "first matching dynamic row");
    tile.feature = -1;
    check(bonus(4) == ADJACENCY_TERRAIN && subtype == 3, "dynamic terrain");
}

void route_properties() {
    Fixture f;
    UnitPillage::World pillage{f.build, f};
    ResourceClimate climate;
    GameCore::Map::Route::Builder routes{pillage, climate};
    f.harvest.routes = &routes;
    GameCore::Definition::Route early, late;
    early.hash = 1;
    early.SetPlacementValue(1);
    early.era = 3;
    late.hash = 2;
    late.SetPlacementValue(2);
    late.era = 7;
    routes.definitions = {&early, &late};
    constexpr Data::VariantKey key = 0x4aacad17;
    const auto road = std::as_const(f.view).GetRoute();
    check(road.GetExplicitConnections().GetLowBits() == 0 && !road.GetProperties().GetSize() &&
          !f.live.properties && int(f.view.GetRouteEra()) == -1 && routes.route_era.empty(),
          "absent route queries leave sparse plot state empty");

    routes.SetRouteType(&f.p, 0, 0);
    auto& properties = f.view.EditRoute().EditProperties();
    check(&properties == &road.GetProperties() && &properties == &f.live.GetDynamicProperties(0x3cfaf082) &&
          int(f.view.GetRouteEra()) == 3, "both route handles resolve the placed road on this plot");
    f.view.EditDynamicProperties()[key].Set(42);
    check(road.GetExplicitConnections().GetLowBits() == 0, "ignore same key at plot root");
    properties.CreateVariant(key).Set(std::uint64_t{0xfedcba9887654321ULL});
    const auto bits = road.GetExplicitConnections();
    check(Hash(bits.GetHighBits()) == 0xfedcba98 && Hash(bits.GetLowBits()) == 0x87654321,
          "explicit connections retain both halves");
    const GameCore::Map::Plot::Instance saved{f.view};
    routes.SetRouteType(&f.p, 1, 0);
    properties.SetVariant(key, -2);
    check(road.GetExplicitConnections().GetHighBits() == 0 &&
          saved.GetRoute().GetExplicitConnections().GetLowBits() == -2 &&
          int(saved.GetRouteEra()) == 3 && int(f.view.GetRouteEra()) == 7,
          "plot copy shares properties but retains its original route era");
    routes.SetRouteType(&f.p, -1, 0);
    check(int(f.view.GetRouteEra()) == -1 && road.GetExplicitConnections().GetLowBits() == -2,
          "route removal clears era without clearing dynamic properties");
    properties.SetVariant(key, 1.5f);
    check(road.GetExplicitConnections().GetLowBits() == 0 && properties.RemoveVariant(key) &&
          !road.GetProperties().GetSize(), "nonintegral connections and removal");
    properties.SetVariant(key, 19u);
    (void)GameCore::Map::Plot::Instance::Initialize(f.terrain, f.p.index, f.p.location.x, f.p.location.y);
    check(!road.GetProperties().GetSize() && !f.live.properties &&
          saved.GetRoute().GetExplicitConnections().GetLowBits() == 19,
          "existing handle follows plot reset while the copy retains its property map");
}

void initialize() {
    Fixture f;
    auto& owner = f.mapInstance;
    f.game.map_instance = &owner;
    f.view.regions = owner.GetRegionBuilder().owners;
    GameCore::Map::Plot::Instance copy{f.view};
    check(&copy.EditMap() == &owner && &copy.terrain == &f.terrain && &copy.plot == &f.p &&
          copy.regions.data() == f.view.regions.data(), "copy retains live component views");
    copy.EditMap().owned_plots = 17;
    check(f.view.EditMap().owned_plots == 17, "plot edit resolves the active map");
    const Id i = f.p.index;
    UnitPillage::World pillage{f.build, f};
    ResourceClimate climate;
    GameCore::Map::Route::Builder routes{pillage, climate};
    f.harvest.routes = &routes;
    pillage.routes[i] = {1, {true, true, 2.0f}};
    routes.route_era[i] = 7;
    f.live.feature = f.live.improvement = f.live.resource = 3;
    f.live.appeal = 9;
    f.live.feature_volatile = f.live.impassable = f.live.pillaged = true;
    f.live.EditDynamicProperties()[99].Set(12);
    f.cities.EditCityAttributes(f.p);
    f.harvest.feature_plots[i].layout = 3;
    f.grants.layer_zero_counts[i] = 2;
    f.build.tiles[i].area = 5;
    f.build.tiles[i].resource_count = 4;
    f.terrain.edges[i].river_count = 3;
    SetStartingPlot(f.game.starts, i, true);
    std::vector<GameCore::Map::Region::Instance*> owners(f.map.GetPlotCount());
    GameCore::Map::Region::Instance region;
    owners[i] = &region;
    f.view.regions = owners;
    f.build.areas[5] = {};
    auto* properties = f.live.properties.get();
    const GameCore::Map::Plot::Instance saved{f.view};
    check(saved.GetRegion() == &region && saved.GetArea() == &*f.build.areas.find(5) &&
          saved.CopiedFields()->tile.properties.get() == properties, "copy shares resolved pointers");
    using View = GameCore::Map::Plot::Instance;
    using Interface = GameCore::Map::Plot::IInstance;
    static_assert(std::is_abstract_v<Interface> && std::has_virtual_destructor_v<Interface>);
    {
        View assigned(f.terrain, *f.map.GetPlot(i == 0 ? 1 : 0));
        Interface& base = assigned;
        check(&(base = saved) == &base && &assigned.plot != &saved.plot, "base assignment leaves geometry alone");
        check(&(assigned = f.view) == &assigned && &assigned.plot == &f.p &&
              assigned.GetRegion() == &region && assigned.GetAreaID() == 5 &&
              assigned.CopiedFields()->tile.properties.get() == properties, "assignment from live map");
        assigned.ChangeRiverCrossingCount(-1);
        check(&(assigned = assigned) == &assigned && assigned.GetRiverCrossingCount() == 2 &&
              saved.GetRiverCrossingCount() == 3 && f.view.GetRiverCrossingCount() == 3, "independent and self assignment");
        assigned = saved;
        check(assigned.GetRiverCrossingCount() == 3 && assigned.CopiedFields() != saved.CopiedFields(),
              "snapshot assignment copies values");
        const auto refs = f.live.properties.use_count();
        std::unique_ptr<Interface> owned = std::make_unique<View>(assigned);
        check(owned->IsKindOf(0) && owned->IsFinalKindOf(0) && !owned->IsKindOf(1) && !owned->IsFinalKindOf(1) &&
              f.live.properties.use_count() == refs + 1, "derived plot dispatch and shared property reference");
        owned.reset();
        check(f.live.properties.use_count() == refs, "virtual deletion drops the copied property reference");
    }
    const auto identity = GameCore::Map::Plot::Instance::Initialize(f.terrain, i, 65537, 32768, owners);
    const auto& fields = *saved.CopiedFields();
    check(saved.GetRegion() == &region && saved.GetAreaID() == 5 && saved.IsUnit() &&
          saved.GetFeature().GetType() == 3 && saved.GetRiverCrossingCount() == 3 &&
          fields.tile.appeal == 9 && fields.tile.pillaged && fields.tile.feature_volatile &&
          fields.route == 1 && fields.route_era == 7 && fields.bridged && fields.starting &&
          fields.feature.layout == 3 && fields.resources == 4 && fields.attributes,
          "copied fields and object links survive resetting source plot");
    GameCore::Map::Plot::Instance second(saved);
    second.ChangeRiverCrossingCount(-2);
    check(second.GetRiverCrossingCount() == 1 && saved.GetRiverCrossingCount() == 3 &&
          !f.view.IsRiver() && second.CopiedFields()->tile.properties.get() == properties,
          "copying a copy keeps properties shared and river counts independent");
    check(GameCore::Map::Plot::Instance::GetSerializationVersion() == 6 && identity.index == i &&
          identity.location == PlotCoord{1, -32768}, "version and packed coordinates");
    check(f.live.feature == -1 && f.live.terrain == -1 && f.live.improvement == -1 &&
          f.live.resource == -1 && !f.live.appeal && !f.live.pillaged && !f.live.feature_volatile &&
          !f.live.properties && !f.live.impassable && !f.cities.plots[i].HasCityAttributes() &&
          f.cities.free_attributes.empty() && !f.harvest.feature_plots.contains(i) &&
          !f.view.IsUnit() && !f.view.IsRiver() && !f.harvest.reveal.IsStartingPlot(f.p) &&
          f.build.tiles[i].area == -1 && !f.build.tiles[i].resource_count &&
          !pillage.routes[i].IsRoute() && !IsRouteBridged(pillage.routes[i]) &&
          !routes.route_era.contains(i) && f.yields.plots[i + 1].terrain == 0,
          "reset the selected live plot layers");
    const auto blank = GameCore::Map::Plot::Instance::Default(f.terrain, i);
    check(blank.location == PlotCoord::Default() && blank.index == i, "constructor sentinel");
}

} // namespace

int main() {
    try {
        attributes();
        workers();
        terrain_flags();
        features();
        resources();
        boundaries();
        rivers();
        eruption_risk();
        wonder_notifications();
        adjacency_yield();
        adjacency_types();
        route_properties();
        initialize();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2bc84a0 Instance::toString
