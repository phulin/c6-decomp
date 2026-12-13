#include "c6/pillage.hpp"

#include "c6/city_yield.hpp"
#include "c6/fallout.hpp"
#include "c6/found_city.hpp"
#include "c6/turn.hpp"

#include <array>
#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
namespace py = c6::plot_yield;

void Check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture {
    Map map{4, 3, true, false};
    py::Definitions defs{{0, 1, 2, 3, 4, 5}};
    py::Rules world{map, defs};
    std::array<found_city::Plot, 12> plots{};
    world::Fallout fallout{map};
    PillageEffects effects{map};
    CityBuildQueue queue;
    CityBuildings buildings{{{6, 2, false}, {}}};
    std::array<ZoningDefinition, 3> types{};
    PlayerDistrictProduction player{types, {20, 17, 31}};
    py::DistrictState state{1, true};
    int garrison = 4, outer = 7;
    TurnDistrict combat{12, garrison, outer};
    DistrictWork district{state, 6, 11, &combat};
    DistrictProduction districts{player, world, {&district}};
    Fixture() {
        types[0].hash = 0xabcdef12;
        types[1].hash = 0x800;
        types[1].canal = true;
        types[2].hash = 0x7ff;
        world.plots[6].district = &state;
        plots[6].valid_domains = 7;
        fallout.OnMapInitialized();
        effects.plots = plots;
        effects.fallout = &fallout;
        queue.effects.pillage = &effects;
        queue.effects.districts = &districts;
        queue.buildings_q8 = {13, 17};
        queue.construction_plots = {6, -1};
        queue.districts_q8.resize(3);
        queue.zoning_plots.resize(3, -1);
    }
};

void CheckBuilding() {
    Fixture f;
    auto& b = f.buildings;
    auto& q = f.queue;
    City city{2, 0};
    CityCitizens workers;
    py::CityState state{{1, 3}, 5, &b};
    CityYields yields{city, workers, q, f.world, state};
    yields.buildings.resize(2);
    yields.buildings[0].changes = {{1, 3}};
    Check(yields.CalculateYieldFromOwnedBuilding(0, 1) == 768, "building production before damage");
    std::string log;
    f.effects.notify = [&](ProductionItem item, int plot, int actor) {
        Check(item == ProductionItem{ProductionKind::building, 0} && plot == 6 && actor == 9 &&
              b.IsPillaged(0) && q.buildings_q8[0] == 8 * 256 && f.plots[6].valid_domains == 7,
              "owner notified after progress and before bridge closure");
        log += 'n';
    };
    f.effects.bridge = [](int index) { return index == 0; };
    f.effects.building_changed = [&](int index, bool pillaged) {
        Check(index == 0 && b.IsPillaged(0) == pillaged &&
              f.plots[6].valid_domains == (pillaged ? 3 : 7), "bridge and flag before signal");
        log += 's';
    };
    f.effects.report_building = [&](int index, int plot, bool pillaged) {
        Check(index == 0 && plot == 6 && pillaged == b.IsPillaged(0), "building event payload");
        log += 'r';
    };
    f.effects.update_appeal = [&](int plot) { Check(plot == 6, "building appeal"); log += 'a'; };
    b.SetPillaged(0, true, false, 9, q, 11);
    Check(log == "nsra" && yields.CalculateYieldFromOwnedBuilding(0, 1) == 0 &&
          b.HasBuilding(0) && b.GetEraCreated(0) == 2 && q.GetConstructionPlot(0) == 6,
          "building stops producing but ownership, age and plot persist");
    log.clear();
    q.buildings_q8[0] = 33;
    b.SetPillaged(0, true, false, 9, q, 11);
    Check(log.empty() && q.buildings_q8[0] == 33, "repeat without force returns before all effects");
    f.effects.building_repair_percent = 40;
    b.SetPillaged(0, true, true, -1, q, 11);
    Check(log == "sra" && q.buildings_q8[0] == 6 * 256, "forced pillage resets progress, no actor");
    log.clear();
    b.SetPillaged(0, false, false, 9, q, 11);
    Check(log == "sra" && q.buildings_q8[0] == 11 * 256 &&
          yields.CalculateYieldFromOwnedBuilding(0, 1) == 768, "repair restores bridge and yield");
    f.effects.building_repair_percent = 125;
    b.SetPillaged(0, true, false, -1, q, 11);
    Check(q.buildings_q8[0] == -2 * 256, "no clamping and signed division truncates toward zero");
}

void CheckMissingPlot() {
    Fixture f;
    std::vector<int> log;
    auto& b = f.buildings;
    f.effects.building_changed = [&](int index, bool value) {
        Check(index == 1 && value && !b.IsPillaged(index), "missing plot still signals requested value");
        log.push_back(1);
        b.SetBuildingLocation(index, 8);
    };
    f.effects.report_building = [&](int index, int plot, bool value) {
        Check(index == 1 && value, "invalid plot report");
        log.push_back(plot);
        b.SetBuildingLocation(index, 9);
    };
    f.effects.update_appeal = [&](int plot) { log.push_back(plot); };
    f.effects.notify = [](auto, int, int) { throw std::runtime_error("unexpected notification"); };
    for (const auto location : {-1, 12, 7}) {
        log.clear();
        b.SetBuildingLocation(1, location);
        f.effects.editable_map = location != 7;
        b.SetPillaged(1, true, false, 3, f.queue, 11);
        Check(log == std::vector<int>{1, 8, 8} && f.queue.buildings_q8[1] == 17,
              "one fresh location read after signal, shared by report and appeal");
    }
}

void CheckBuildingCompletion() {
    Fixture f;
    auto& b = f.buildings;
    auto& q = f.queue;
    b.SetPillaged(0, true, false, -1, q, 11);
    q.entries = {{{ProductionKind::building, 0}}};
    BuildingCompletion completion{b, 5};
    bool repaired = false;
    f.effects.building_changed = [&](int index, bool value) {
        Check(!q.Front() && !value && index == 0 && q.buildings_q8[0] == 11 * 256 &&
              q.GetConstructionPlot(0) == 6 && b.GetEraCreated(0) == 2, "building repair before cleanup");
        repaired = true;
    };
    Check(q.FinishProgress({.cost = 11}, &completion) && repaired && !b.IsPillaged(0) &&
          q.buildings_q8[0] == 0 && q.GetConstructionPlot(0) == -1 && b.GetEraCreated(0) == 5,
          "ordered production repair updates era");
    f.effects.building_changed = {};
    b.SetPillaged(0, true, false, -1, q, 11);
    f.fallout.AddNuclearReactor(6, 1);
    f.fallout.UpdateNuclearReactorStatus();
    f.fallout.buildings = {{true, 0}};
    f.fallout.district_type = [&](int plot) { return f.world.plots.at(plot).GetDistrictType(); };
    f.fallout.is_city = [&](int plot) { return f.plots.at(plot).city; };
    f.fallout.repair = [&](int plot, int building) {
        Check(plot == 6 && f.fallout.GetReactorAge(plot) == 0, "reactor repair follows age reset");
        b.SetPillaged(building, false, false, -1, q, 11);
    };
    f.fallout.ResetReactorAge(6);
    Check(!b.IsPillaged(0) && q.buildings_q8[0] == 11 * 256 && b.GetEraCreated(0) == 5,
          "reactor reset uses the setter without queue completion");
}

void CheckDistrictInstance() {
    Fixture f;
    auto& d = f.district;
    Check(d.GetType() == 1 && d.GetLocation(f.map) == PlotCoord{2, 1} &&
          d.GetPlot(f.map) == f.map.GetPlot(6), "district location and type");
    DistrictYields yields{f.world, f.state, *d.GetPlot(f.map)};
    yields.ChangeYieldChange(1, 4);
    Check(!d.IsPillaged() && yields.GetBaseYield(1) == 4, "initial district state");
    d.SetPillaged(true);
    Check(d.IsPillaged() && f.districts.IsPillaged(&d) && f.combat.pillaged &&
          f.world.plots[6].district->pillaged && !yields.GetBaseYield(1) &&
          f.queue.GetZoningPlot(1) == -1, "instance write updates both views without city effects");
    d.SetPillaged(false);
    Check(!f.combat.pillaged && !d.IsPillaged() && yields.GetBaseYield(1) == 4 && f.garrison == 4 &&
          f.outer == 7 && f.state.complete, "instance repair preserves damage and completion");
}

void CheckLookup() {
    Fixture f;
    auto& d = f.districts;
    const auto hash = static_cast<int>(0xabcdef12u);
    Check(!IsHash(0x7ff) && IsHash(0x800) && IsHash(0xffffffff), "unsigned hash threshold");
    Check(DistrictTypeIndex(f.types, 2) == 2 && DistrictTypeIndex(f.types, 3) == -1 &&
          DistrictTypeIndex(f.types, 0x7ff) == -1 && DistrictTypeIndex(f.types, 0x800) == 1 &&
          DistrictTypeIndex(f.types, hash) == 0 && DistrictTypeIndex(f.types, 0x801) == -1,
          "catalog index before hash lookup");
    Check(f.player.GetDistrictIndex(hash) == 0 && f.player.GetDistrictIndex(-1) == -1,
          "owner district catalog");
    f.defs.districts = {{f.types[0].hash}, {f.types[1].hash}, {f.types[2].hash}};
    f.defs.districts[0].replaced_by = {-1, 1, 2};
    Check(!d.GetDistrict(0) && d.GetDistrict(0x800) == &f.district &&
          d.GetDistrict(hash, true) == &f.district && !d.GetDistrict(0x801, true),
          "replacement mode and type normalization");
    py::DistrictState other{0};
    DistrictWork duplicate{other, 6};
    d.districts = {nullptr, &f.district, &duplicate};
    Check(!d.GetDistrict(1) && d.EditDistrictAt({2, 1}) == &f.district &&
          !d.EditDistrictAt({6, 1}), "location search skips missing IDs and compares coordinates exactly");
    Check(d.GetDistrictAt({2, 1}) == &f.district && !d.GetDistrictAt({6, 1}) &&
          d.IsComplete(hash, {2, 1}) && !d.IsComplete(-1, {2, 1}) && !d.IsComplete(1, {3, 1}),
          "completion uses the first district at the location after validating the type");
    f.district.SetPillaged(true);
    Check(d.IsPillaged(2, {2, 1}) && !d.IsPillaged(-1, {2, 1}) && !d.IsPillaged(1, {3, 1}),
          "a valid type need not match the pillaged district at the specified location");
    d.districts = {&f.district, &duplicate};
    Check(d.GetDistrict(0, true) == &f.district && d.GetDistrict(0) == &duplicate,
          "first matching replacement can precede the exact type");
}

void CheckDistrictTransitions() {
    Fixture f;
    auto& q = f.queue;
    auto& d = f.districts;
    auto& e = f.effects;
    std::string log;
    e.building_repair_percent = 40;
    f.fallout.AddFallout(6, 5);
    f.combat.contaminated = true;
    e.disable_canal = [&](int plot) {
        Check(plot == 6 && f.plots[plot].valid_domains == 6 && f.combat.pillaged &&
              q.GetZoningPlot(1) == 6, "canal closes after queue update");
        log += 'c';
    };
    d.enable_canal = [&](int plot) {
        Check(plot == 6 && f.plots[plot].valid_domains == 7 && !f.combat.pillaged &&
              q.GetZoningPlot(1) == -1, "canal opens after progress removal");
        log += 'o';
    };
    e.district_pillaged = [&](DistrictWork& district) {
        Check(&district == &f.district && f.fallout.HasFallout(6), "pillage signal preserves fallout");
        log += 's';
    };
    e.notify = [&](ProductionItem item, int plot, int actor) {
        Check(item == ProductionItem{ProductionKind::district, 1} && plot == 6 && actor == 3,
              "notification uses actual instance type");
        log += 'n';
    };
    d.report = [&](DistrictEvent kind, int index, int plot, int percent) {
        Check(kind == DistrictEvent::repair && index == 1 && plot == 6 &&
              percent == (f.state.pillaged ? 60 : 100), "district event carries percent");
        log += 'r';
    };
    e.update_appeal = [&](int plot) { Check(plot == 6, "district appeal"); log += 'a'; };
    f.fallout.signal = [&](PlotCoord location, int turns, bool) {
        Check(location == PlotCoord{2, 1} && !turns && !f.combat.contaminated,
              "live fallout and combat state cleared");
        log += 'f';
    };
    d.repaired = [&](DistrictWork& district) {
        Check(!district.IsPillaged() && !f.fallout.HasFallout(6), "repair signal after fallout");
        log += 's';
    };
    d.SetPillaged(nullptr, true, 3, -1, q);
    d.SetPillaged(-1, {2, 1}, true, 3, -1, q);
    d.SetPillaged(0x801, {2, 1}, true, 3, -1, q);
    d.SetPillaged(1, {1, 1}, true, 3, -1, q);
    Check(log.empty() && !f.state.pillaged && !q.districts_q8[1], "rejected district requests");
    d.SetPillaged(static_cast<int>(0xabcdef12u), {2, 1}, true, 3, -1, q);
    Check(log == "csnra" && q.districts_q8[1] == 6 * 256 && !q.districts_q8[0],
          "valid unrelated type admits the actual district at location");
    log.clear();
    q.districts_q8[1] = 17;
    d.SetPillaged(&f.district, true, -1, -1, q);
    Check(log == "csra" && q.districts_q8[1] == 17, "repeat signals without reseeding progress");
    log.clear();
    d.SetPillaged(&f.district, false, 3, -1, q);
    Check(log == "ofsra" && !q.districts_q8[1], "ordered repair and fallout removal");
    log.clear();
    d.SetPillaged(1, {2, 1}, true, 3, 0, q);
    d.SetPillaged(&f.district, false, -1, 0, q);
    Check(log == "cnraofra", "transfer suppresses both gameplay signals only");
    log.clear();
    d.report = {};
    f.fallout.signal = {};
    f.fallout.AddFallout(6, 1);
    f.state.type = -1;
    d.SetPillaged(&f.district, true, 3, -1, q);
    Check(log == "sa", "undefined instance type still signals but cannot notify or close a canal");
}

void CheckDistrictCompletion() {
    Fixture f;
    auto& q = f.queue;
    auto& d = f.districts;
    f.types[1].canal = false;
    py::DistrictState state{1, true};
    DistrictWork next{state, 5, 27};
    d.districts.push_back(&next);
    d.SetPillaged(&f.district, true, -1, -1, q);
    d.SetPillaged(&next, true, -1, -1, q);
    Check(q.GetZoningPlot(1) == 6 && q.districts_q8[1] == 8 * 256 && f.plots[6].valid_domains == 7,
          "non-canal damage and only first district seeded");
    q.entries = {{{ProductionKind::district, 1}, 0, 6}};
    q.districts_q8[1] = 11 * 256;
    bool repaired = false;
    d.repaired = [&](DistrictWork& district) {
        Check(&district == &f.district && q.Front() && q.GetZoningPlot(1) == 5 &&
              q.districts_q8[1] == 8 * 256, "next target inherits progress before queue pop");
        repaired = true;
    };
    BuildProgressStatus status;
    Check(q.CheckIfDistrictFinished({}, status) && repaired && !q.Front() &&
          !f.state.pillaged && next.IsPillaged(), "district repair completion");
}

} // namespace

int main() {
    try {
        CheckBuilding();
        CheckMissingPlot();
        CheckBuildingCompletion();
        CheckDistrictInstance();
        CheckLookup();
        CheckDistrictTransitions();
        CheckDistrictCompletion();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::HashID
// XP2 test 0x264cca0
void test_0x264cca0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x264cca0";
}
// XP2 test 0x27807f0
void test_0x27807f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27807f0";
}
// XP2 test 0x2d98960
void test_0x2d98960() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d98960";
}
// XP2 test 0x2817890
void test_0x2817890() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2817890";
}
// XP2 test 0x270bba0
void test_0x270bba0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x270bba0";
}
#endif // XP2 scaffold
