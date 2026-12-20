#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "Simulation/Movement/PathSearch.hpp"
#include "GameCore/Pathfinder/WorkingNode.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::Routes;
using GameCore::Map::Route::Connections;
using GameCore::Map::Route::Manager;
namespace Portal = GameCore::Map::Route::Portal;
using PortalTable = GameCore::Map::SparseAttributeTable<Portal::AreaInstance>;

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

void connections() {
    Connections packed(0xfedcba9887654321ULL);
    check(packed.GetHighBits() == Id(0xfedcba98u) && packed.GetLowBits() == Id(0x87654321u),
          "packed constructor retains both signed halves");
    Connections bits;
    check(bits.GetHighBits() == 0 && bits.GetLowBits() == 0, "zero connections");
    bits.SetConnection(0, 1);
    bits.SetConnection(1, 0);
    bits.SetConnection(0, 5);
    bits.SetConnection(0, 5);
    check(bits.GetHighBits() == 0 && bits.GetLowBits() == 0xf03, "directed, idempotent pairs");
    bits.SetConnection(3, 0);
    bits.SetConnection(3, 1);
    bits.SetConnection(5, 4);
    check(bits.GetHighBits() == 0xc000003 && bits.GetLowBits() == Id(0xc0000f03u),
          "pairs across the word boundary");
    bits.SetBits(0x8000000100000002ULL);
    check(bits.GetHighBits() == Id(0x80000001u) && bits.GetLowBits() == 2, "overwrite both words");
}

void portal() {
    Simulation::Map::LiveCityMap map{10, 6, true, false};
    Portal::Instance p(map);
    check(p.GetEntrancePlotIndex() == 0 && p.GetSourcePlots().empty() && !p.GetExitCount(),
          "empty portal");
    p.Initialize(21);
    check(p.GetEntrancePlot() == map.GetPlot(21) && p.GetEntrancePlotLocation() == PlotCoord{1, 2},
          "entrance identities");
    p.AddExitAt(-2);
    p.AddExitAt(31);
    p.AddExitAt(1, 3);
    p.AddExitAt({2, 3});
    p.AddExitAt(33);
    check(p.GetExitCount() == 3 && p.HasExitAt(31) && p.HasExitAt(2, 3) &&
          p.HasExitAt({3, 3}) && !p.HasExitAt(-2), "unique nonnegative exit indices");
    check(p.GetExitPlot(2) == map.GetPlot(33) && p.GetExitPlotLocation(0) == PlotCoord{1, 3} &&
          !p.GetExitPlot(3) && p.GetExitPlotLocation(3) == PlotCoord::Default(), "exit bounds");
    check(p.GetExitPlotIndex(0) == 31 && p.GetExitPlotIndex(2) == 33, "raw exit indices");
    p.RemoveExitAt({2, 3});
    p.RemoveExitAt(1, 3);
    p.RemoveExitAt(32);
    check(p.GetExitCount() == 1 && p.HasExitAt(33), "ordered erase");
    check(p.AddSourceAt(-2) && !p.AddSourceAt(-1) && p.AddSourceAt(1, 1) &&
          p.AddSourceAt({1, 2}) && !p.AddSourceAt(21), "source sentinel differs from exit");
    check(p.HasSourceAt(-2) && p.HasSourceAt(1, 1) && p.HasSourceAt({1, 2}) &&
          p.GetSourcePlots() == std::vector<Id>{-2, 11, 21}, "source order");
    check(!p.RemoveSourceAt(-1) && p.RemoveSourceAt(-2) && p.RemoveSourceAt({1, 1}) &&
          !p.RemoveSourceAt(11) && p.RemoveSourceAt(1, 2), "source erase");
    p.AddSourceAt(15);
    p.Initialize(12);
    check(p.GetSourcePlots().empty() && p.HasExitAt(33) && p.GetEntrancePlotIndex() == 12,
          "reinitialize clears sources alone");
}

struct World {
    Simulation::Map::LiveCityMap map{10, 6, true, false};
    Area first, second, plain;
    World() { first.mountains = second.mountains = true; }
    Layers layers{
        [&](const GameCore::Map::IInstance::Plot& p) {
            if (p.index == 12) return &second;
            return p.index == 13 ? &plain : &first;
        },
        [](std::uint32_t hash) {
            check(hash == 0xb94f099c, "legacy improvement hash");
            return 7;
        },
        [](const GameCore::Map::IInstance::Plot& p) { return p.index == 21 || p.index == 22 ? 7 : -1; }
    };
};

void areas() {
    World w;
    Portal::AreaInstance p(w.map, w.layers);
    check(p.GetAreas().empty() && !p.LinksAnyArea({&w.first}), "initially disconnected");
    check(p.AddSourceAt(11) && p.AddSourceAt(13) && p.AddSourceAt(14) &&
          p.AddSourceAt(12) && p.AddSourceAt(66) && !p.AddSourceAt(12), "unique source indices");
    p.AttachAreas();
    check(p.GetAreas() == std::vector<const Area*>{&w.first, &w.second} &&
          p.LinksArea(&w.first) && !p.LinksArea(&w.plain) &&
          p.LinksAnyArea({&w.plain, &w.second}), "distinct mountain areas only");
    p.AddArea(&w.plain);
    check(!p.RemoveSourceAt(50) && p.LinksArea(&w.plain), "failed removal leaves attached areas");
    check(p.RemoveSourceAt(11) && !p.LinksArea(&w.plain) && p.LinksArea(&w.first) &&
          p.RemoveSourceAt(14) && !p.LinksArea(&w.first), "rebuild on successful removal");
}

void special_members() {
    World w;
    auto original = std::make_unique<Portal::Instance>(w.map);
    original->Initialize(18);
    for (Id i = 0; i < 10; ++i) {
        original->AddSourceAt(i);
        original->AddExitAt(20 + i);
    }
    Portal::Instance copy(*original);
    Portal::Instance assigned(w.map);
    assigned.AddExitAt(2);
    check(&(assigned = copy) == &assigned, "assignment returns receiver");
    original.reset();
    copy.RemoveSourceAt(0);
    copy.RemoveExitAt(24);
    check(assigned.GetEntrancePlotIndex() == 18 && assigned.GetExitCount() == 10 &&
          assigned.GetExitPlotIndex(4) == 24 && assigned.GetSourcePlots().size() == 10 &&
          assigned.HasSourceAt(0) && !assigned.HasExitAt(2) && copy.GetExitCount() == 9 &&
          !copy.HasSourceAt(0), "copies own independent source and exit lists");

    Portal::AreaInstance source(w.map, w.layers);
    source.Initialize(21);
    source.AddSourceAt(11);
    source.AddExitAt(33);
    source.AddArea(&w.second);
    source.AddArea(&w.plain);
    source.AddArea(&w.first);
    Portal::AreaInstance moved(std::move(source));
    check(source.HasExitAt(33) && source.HasSourceAt(11) && moved.GetEntrancePlotIndex() == 21 &&
          source.GetAreas().size() == 4 && moved.GetAreas() == source.GetAreas(),
          "fixed-vector move preserves the source, including overflow entries");
    Portal::AreaInstance target(w.map, w.layers);
    target.AddSourceAt(12);
    target.AddExitAt(42);
    check(&(target = std::move(moved)) == &target && moved.GetAreas() == target.GetAreas() &&
          moved.HasSourceAt(11) && moved.HasExitAt(33) && target.HasExitAt(33) &&
          !target.HasExitAt(42) && !target.HasSourceAt(12) && target.GetEntrancePlotIndex() == 21,
          "move assignment replaces previous record");
    target.RemoveSourceAt(11);
    check(target.GetAreas().empty() && moved.GetAreas().size() == 4, "area lists are independent");

    auto held = std::make_shared<int>(0);
    std::weak_ptr<int> observer = held;
    Layers layers{[held](const GameCore::Map::IInstance::Plot&) -> const Area* { return nullptr; }};
    held.reset();
    std::unique_ptr<Portal::Instance> base = std::make_unique<Portal::AreaInstance>(w.map, layers);
    std::unique_ptr<Components::Component> component = std::make_unique<Manager>(w.map, layers);
    {
        PortalTable table;
        table.Initialize(10, 6);
        table.AddAt(5, w.map, layers);
        layers.area = {};
        check(observer.use_count() == 3, "three layer owners");
        base.reset();
        check(observer.use_count() == 2, "virtual area portal destruction");
        component.reset();
        check(observer.use_count() == 1, "virtual route manager destruction");
    }
    check(observer.expired(), "table destruction releases remaining portal");
}

void sparse_table() {
    World w;
    PortalTable t;
    const auto& read = t;
    check(!t.GetWidth() && !t.GetHeight() && !t.GetInstanceCount() &&
          t.begin() == t.end() && read.begin() == read.end(), "zero-sized table");
    t.Reserve(5);
    t.Initialize(10, 6);
    check(t.portals.capacity() >= 5 && t.GetWidth() == 10 && t.GetHeight() == 6 &&
          !t.GetInstanceCount(), "reserve does not populate slots");
    check(t.slots.size() == 60 && !t.EditAt(-1) && !t.AddAt(60, w.map, w.layers) &&
          !t.GetAt(3, 3), "empty slots and invalid indices");
    auto* p = t.AddAt(12, w.map, w.layers);
    p->Initialize(12);
    check(t.AddAt({2, 1}, w.map, w.layers) == p && t.GetAt(12) == p && t.GetAt(12, 0) == p &&
          t.EditAt(12) == p && t.EditAt({2, 1}) == p && t.GetAtInstanceIndex(0) == p &&
          !t.GetAtInstanceIndex(1), "one-based slots and linear coordinate lookup");
    t.AddAt({5, 4}, w.map, w.layers)->Initialize(45);
    t.AddAt(28, w.map, w.layers)->Initialize(28);
    check(t.GetInstanceCount() == 3 && &*t.begin() == p && &*read.begin() == p &&
          (t.end() - 1)->GetEntrancePlotIndex() == 28 && read.end() - read.begin() == 3,
          "mutable and const ranges visit dense records");
    t.RemoveAt({2, 1});
    t.RemoveAt(12);
    check(t.slots[12] == 0 && t.slots[28] == 1 && t.GetAt(28) == t.GetAtInstanceIndex(0) &&
          t.GetAt(28)->GetEntrancePlotIndex() == 28 && t.GetAt(45) == t.GetAtInstanceIndex(1),
          "last portal fills gap and its slot follows");
    t.Initialize(10, 6);
    check(!t.GetAt(45) && t.GetAtInstanceIndex(1), "initialization resets slots alone");
}

void links() {
    World w;
    Manager m(w.map, w.layers);
    bool registered = false;
    m.Initialize(w.map, [&](std::string_view key) { registered = key == "Route"; });
    check(registered && !m.GetPortalAtPlot(nullptr) && !m.GetPortalAtPlot(0), "manager start");
    const PlotCoord a{0, 2}, b{4, 2}, c{9, 2}, d{7, 4};
    const PlotCoord first{1, 1}, second{2, 1};
    m.AddPortalAtPlot(a, first);
    m.AddPortalAtPlot(c, first);
    check(!m.GetPortalAtPlot(a)->HasExitAt(c), "wrapped neighbors excluded");
    auto* p = m.AddPortalAtPlot(b, first);
    check(m.GetPortalCount() == 3 && p == m.GetIndexedPortal(2) && p == m.GetPortalAtPlot(24) && p == m.GetPortalAtPlot(4, 2) &&
          p == m.GetPortalAtPlot(w.map.GetPlot(b)) && p->GetExitPlotLocation(0) == a &&
          p->GetExitPlotLocation(1) == c && m.GetPortalAtPlot(a)->HasExitAt(b),
          "shared mountain creates reciprocal exits in table order");
    m.AddPortalLinks(b, nullptr);
    m.AddPortalLinks(b, p);
    check(p->GetExitCount() == 2 && m.GetSharedArea(a, b) == &w.first &&
          !m.GetSharedArea(a, d), "idempotent links and missing endpoint");
    m.AddPortalAtPlot(d, second);
    m.AddPortalAtPlot(b, second);
    check(m.GetSharedArea(b, d) == &w.second && m.GetPortalAtPlot(d)->HasExitAt(b) &&
          m.GetSourcePlotInArea(&w.second, {-1, 11, 12, 13}) == 12 &&
          m.GetSourcePlotInArea(&w.plain, {11, 12}) == -1, "two areas and first source match");
    Simulation::Movement::PathQueries queries;
    m.BindExits(queries);
    Simulation::Movement::PathSearch search{};
    search.queries = queries;
    GameCore::Pathfinder::WorkingNode origin{b.x, b.y};
    PlotCoord exit{};
    const auto* linked = m.GetPortalAtPlot(b);
    check(search.PathNodeExtraChildrenCount(origin) == 3 &&
          search.PathNodeGetExtraChildren(origin, 0, exit) && exit == linked->GetExitPlotLocation(0) &&
          search.PathNodeGetExtraChildren(origin, 1, exit) && exit == linked->GetExitPlotLocation(1) &&
          search.PathNodeGetExtraChildren(origin, 2, exit) && exit == linked->GetExitPlotLocation(2),
          "movement reads live portal exits in table order");
    m.RemovePortalAtPlot(b, first);
    check(!m.GetSharedArea(a, b) && !m.GetPortalAtPlot(a)->HasExitAt(b) &&
          m.GetPortalAtPlot(b)->HasExitAt(a) && m.GetPortalAtPlot(d)->HasExitAt(b),
          "partial source removal only prunes other portals");
    m.RemovePortalLinks(m.GetPortalAtPlot(b));
    m.RemovePortalAtPlot(b, first);
    m.RemovePortalAtPlot(b, second);
    check(search.PathNodeExtraChildrenCount(origin) == 0 && !m.GetPortalAtPlot(d)->HasExitAt(b) &&
          m.GetIndexedPortal(2) == m.GetPortalAtPlot(d), "remove last source and compact");
    m.AddPortalAtPlot(a, second);
    m.RemoveAllPortalsAtPlot(a);
    m.RemoveAllPortalsAtPlot(a);
    m.Reset();
    m.Uninitialize();
    check(!m.GetPortalAtPlot(a) && m.GetPortalAtPlot(c) && m.GetPortalAtPlot(d) &&
          !m.GetPortalAtPlot(d)->HasExitAt(a), "remove all sources, no-op reset and uninitialize");
}

std::string words(std::initializer_list<Id> fields) {
    std::string bytes;
    for (std::uint32_t field : fields)
        for (Id i = 0; i < 4; ++i) bytes.push_back(char(field >> (8 * i)));
    return bytes;
}

void streams() {
    World w;
    Portal::AreaInstance p(w.map, w.layers);
    std::stringstream legacy(words({21, 1, 43, 987}));
    p.AddSourceAt(50);
    check(!p.Read(legacy, 3) && legacy.tellg() == 0 && p.Read(legacy, 1) &&
          legacy.tellg() == 12 && p.HasExitAt(43) &&
          p.GetSourcePlots() == std::vector<Id>{21, 22}, "legacy source recovery includes center");
    p.VisitLegacySource(*w.map.GetPlot(21), 7);
    p.VisitLegacySource(*w.map.GetPlot(23), 7);
    std::ostringstream raw;
    check(p.Write(raw) && raw.str() == words({21, 1, 43, 3, 21, 22, 21}), "raw record sequence");
    std::istringstream extra(words({22, 2, 43, -1, 1, 12}));
    check(p.Read(extra, 2) && p.GetExitCount() == 3 && p.HasExitAt(-1) && p.LinksArea(&w.second) &&
          p.GetSourcePlots().size() == 4, "version two appends without insertion filtering");

    Manager m(w.map, w.layers);
    m.Initialize(w.map, [](std::string_view) {});
    std::ostringstream empty;
    check(m.WritePortals(empty) && empty.str() == words({1, 10, 6, 0}), "empty table omits version");
    std::istringstream zero(words({0, 1}));
    check(m.Read(zero, 0) && zero.tellg() == 0 && m.ReadPortals(zero) && zero.tellg() == 4,
          "zero versions stop before payload");
    const auto bytes = words({1, 1, 10, 6, 2, 2, 21, 1, 45, 1, 11, 45, 0, 1, 12});
    std::istringstream saved(bytes);
    check(m.Read(saved, 1) && m.GetPortalAtPlot(21)->HasExitAt(45) &&
          !m.GetPortalAtPlot(45)->HasExitAt(21) && !m.GetPortalAtPlot(11) &&
          m.GetPortalAtPlot(45)->LinksArea(&w.second), "lookup by entrance preserves directed exits");
    std::ostringstream restored;
    check(m.Write(restored) && restored.str() == bytes, "shared version, no serialized areas");
    Manager repeated(w.map, w.layers);
    std::istringstream duplicates(words({1, 10, 6, 2, 2, 21, 0, 1, 11, 21, 0, 1, 12}));
    check(repeated.ReadPortals(duplicates) && !repeated.GetIndexedPortal(1) &&
          repeated.GetPortalAtPlot(21)->GetSourcePlots() == std::vector<Id>{12},
          "later entrance record replaces earlier one");
}
} // namespace

int main() {
    try {
        connections();
        portal();
        areas();
        special_members();
        sparse_table();
        links();
        streams();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
