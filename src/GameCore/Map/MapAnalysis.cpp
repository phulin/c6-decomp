#include "GameCore/City/Founding.hpp"
#include "GameCore/Map/MapAnalysis.hpp"
#include "GameCore/Map/Region/RegionSplitter.hpp"

#include <algorithm>
#include <cmath>
#include <tuple>

namespace Simulation::Regions {
namespace {

constexpr Int unit = 256;
Int fixed(float n) { return Int(std::int64_t(std::floor(n * unit))); }
float real(Int v) { return float(v) / unit; }
Int mul(Int a, Int b) { return Int((std::int64_t(a) * b) >> 8); }
Int divide(Int a, Int b) { return Int(std::int64_t(a) * unit / b); }
Int square(Int v) { return mul(v, v); }
Int projected(PlotCoord p) { return 2 * p.x + p.y; }
Int projected(Center p) { return 2 * p.x + p.y; }
Center fixed(PlotCoord p) { return {p.x * unit, p.y * unit}; }
PlotCoord grid(PlotCoord p) { return {Hexspace::XToPlotX(p), p.y}; }

template<class T>
bool has(const auto& v, const T& value) { return std::ranges::find(v, value) != v.end(); }

} // namespace

}

namespace GameCore::Map {

// Linux XP2 RVA 0x2cf4dc0
RegionCell::RegionCell(RegionCell&& other) noexcept {
    *this = std::move(other);
}

// Linux XP2 RVA 0x2cf4e50
RegionCell& RegionCell::operator=(RegionCell&& other) noexcept {
    if (this == &other) return *this;
    center = other.center;
    radius = other.radius;
    faces = std::move(other.faces);
    links = std::move(other.links);
    pairs = std::move(other.pairs);
    region = other.region;
    choke = other.choke;
    pruned = other.pruned;
    return *this;
}

// Linux XP2 RVA 0x2cf37d0
MergeRegion::MergeRegion(MergeRegion&& other) noexcept : vertices(other.vertices) {
    *this = std::move(other);
}

// Linux XP2 RVA 0x2cf3890
MergeRegion& MergeRegion::operator=(MergeRegion&& other) noexcept {
    if (this == &other) return *this;
    vertices = other.vertices;
    indices = std::move(other.indices);
    edges = std::move(other.edges);
    triangles = std::move(other.triangles);
    bridges = std::move(other.bridges);
    joining = std::move(other.joining);
    return *this;
}

// Linux XP2 RVA 0x2cf4d20
RegionCell::RegionCell() = default;

// Linux XP2 RVA 0x2cfbda0
void RegionCell::Set(Simulation::Regions::Center p, Simulation::Regions::Int r, Simulation::Regions::Id face) {
    center = p;
    radius = r;
    faces.push_back(Simulation::Regions::Int(face));
}

// Linux XP2 RVA 0x2cfbcf0
void RegionCell::AddFace(Simulation::Regions::Id face) { faces.push_back(Simulation::Regions::Int(face)); }

// Linux XP2 RVA 0x2cfbdf0
void RegionCell::LinkTo(Simulation::Regions::Id cell) { links.push_back(Simulation::Regions::Int(cell)); }

// Linux XP2 RVA 0x2cfbce0
const Simulation::Regions::Center& RegionCell::Center() const { return center; }

// Linux XP2 RVA 0x2cfc6d0
Simulation::Regions::Int RegionCell::Radius() const { return radius; }

// Linux XP2 RVA 0x2cfc6f0
void RegionCell::ChangeRadius(Simulation::Regions::Int value) { radius = std::min(radius, value); }

// Linux XP2 RVA 0x2cfc6c0
Simulation::Regions::Id RegionCell::Order() const { return links.size(); }

// Linux XP2 RVA 0x2cfc720
Simulation::Regions::Int RegionCell::GetLink(Simulation::Regions::Id index) const { return links.at(index); }

// Linux XP2 RVA 0x2cfc730
void RegionCell::MakeRegionNode() { region = true; }

// Linux XP2 RVA 0x2cfc500
bool RegionCell::IsRegion() const { return region; }

// Linux XP2 RVA 0x2cfc740
void RegionCell::MakeChokePoint(Simulation::Regions::Int a, Simulation::Regions::Int b) {
    choke = true;
    pairs.push_back({a, b});
}

// Linux XP2 RVA 0x2cfc4f0
bool RegionCell::IsChokePoint() const { return choke; }

// Linux XP2 RVA 0x2cfc790
void RegionCell::MarkPruned() { pruned = true; }

// Linux XP2 RVA 0x2cfc780
bool RegionCell::HasBeenPruned() const { return pruned; }

// Linux XP2 RVA 0x2cf51c0
void RegionCell::ChangeChokePoint(Simulation::Regions::Int from, Simulation::Regions::Int to) {
    for (auto& [a, b] : pairs) {
        if (a == from && b != to) a = to;
        if (b == from && a != to) b = to;
    }
}

// Linux XP2 RVA 0x2cf5270
void RegionCell::RemoveLink(Simulation::Regions::Int index) {
    std::erase(links, index);
    for (auto& i : links) if (i > index) --i;
    std::erase_if(pairs, [index](const auto& pair) { return Simulation::Regions::has(pair, index); });
    for (auto& pair : pairs)
        for (auto& i : pair) if (i > index) --i;
}

// Linux XP2 RVA 0x2cf54a0
MapAnalysis::MapAnalysis() = default;

// Linux XP2 RVA 0x2cf99a0
void MapAnalysis::RemoveGraphCell(Simulation::Regions::Int index) {
    for (auto& cell : graph) cell.RemoveLink(index);
    graph.erase(graph.begin() + index);
}

// Linux XP2 RVA 0x2cf7b00
void MapAnalysis::PruneOrphans() {
    for (Simulation::Regions::Id i = 0; i < graph.size();)
        if (!graph[i].Order()) RemoveGraphCell(i);
        else ++i;
}

// Linux XP2 RVA 0x2cf7ec0
bool MapAnalysis::PruneLeaves() {
    const auto before = graph.size();
    for (Simulation::Regions::Id i = 0; i < graph.size();) {
        const auto& c = graph[i];
        if (c.Order() == 1 && c.Radius() < graph[c.GetLink(0)].Radius()) RemoveGraphCell(i);
        else ++i;
    }
    return before != graph.size();
}

// Linux XP2 RVA 0x2cf7fb0
bool MapAnalysis::PruneSmallRegions() {
    const auto before = graph.size();
    for (Simulation::Regions::Id i = 0; i < graph.size();)
        if (graph[i].Order() == 1 && graph[i].Radius() < Simulation::Regions::fixed(1.5f)) RemoveGraphCell(i);
        else ++i;
    return before != graph.size();
}

// Linux XP2 RVA 0x2cf8080
void MapAnalysis::MarkRegions() {
    for (auto& c : graph) {
        if (c.Order() != 2) {
            c.MakeRegionNode();
            continue;
        }
        Simulation::Regions::Int limit = 3 * Simulation::Regions::square(c.Radius());
        if (limit <= 12 * Simulation::Regions::unit) continue;
        bool covered = false;
        for (auto& other : graph) {
            Simulation::Regions::Int x = c.center.x - other.center.x, y = c.center.y - other.center.y;
            Simulation::Regions::Int d = 3 * Simulation::Regions::square(x + y / 2) + Simulation::Regions::mul(Simulation::Regions::square(y), Simulation::Regions::fixed(2.25f));
            if (d > 0 && d <= limit && other.Radius() >= c.Radius()) {
                covered = true;
                break;
            }
        }
        if (!covered) c.MakeRegionNode();
    }
}

// Linux XP2 RVA 0x2cf83d0
void MapAnalysis::FindChokePoints() {
    for (Simulation::Regions::Int i = 0; i < Simulation::Regions::Int(graph.size()); ++i) {
        if (!graph[i].IsRegion()) continue;
        const Simulation::Regions::Id order = graph[i].Order();
        for (Simulation::Regions::Id j = 0; j < order; ++j) {
            Simulation::Regions::Int previous = i, minimum = i, next = graph[i].GetLink(j);
            while (!graph[next].IsRegion()) {
                const auto& c = graph[next];
                if (c.Radius() <= graph[minimum].Radius()) minimum = next;
                Simulation::Regions::Int outgoing = c.GetLink(c.GetLink(0) == previous);
                previous = next;
                next = outgoing;
            }
            if (graph[next].Radius() < graph[minimum].Radius()) minimum = next;
            if (next <= i) continue;
            graph[minimum].MakeChokePoint(i, next);
            for (auto end : {i, next}) {
                if (minimum == end || Simulation::Regions::has(graph[end].links, minimum)) continue;
                if (end == i) {
                    graph[minimum].LinkTo(end);
                    graph[end].LinkTo(minimum);
                } else {
                    graph[end].LinkTo(minimum);
                    graph[minimum].LinkTo(end);
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2cf8740
void MapAnalysis::CleanGraph() {
    for (Simulation::Regions::Id i = 0; i < graph.size();)
        if (!graph[i].IsRegion() && !graph[i].IsChokePoint()) RemoveGraphCell(i);
        else ++i;
}

// Linux XP2 RVA 0x2cf9850
bool MapAnalysis::MergeCells(Simulation::Regions::Int from, Simulation::Regions::Int to, Simulation::Regions::Int choke) {
    for (Simulation::Regions::Int i : graph[from].links) {
        if (i == choke || i == to) continue;
        graph[to].LinkTo(i);
        graph[i].LinkTo(to);
    }
    for (auto& c : graph) c.ChangeChokePoint(from, to);
    RemoveGraphCell(from);
    if (from == choke) return true;
    if (from < choke) --choke;
    if (!graph[choke].pairs.empty()) return false;
    RemoveGraphCell(choke);
    return true;
}

// Linux XP2 RVA 0x2cf87b0
bool MapAnalysis::MergeGraphRegions() {
    Simulation::Regions::Int chosen = -1, radius = 0;
    for (Simulation::Regions::Int i = 0; i < Simulation::Regions::Int(graph.size()); ++i) {
        auto& c = graph[i];
        if (!c.IsChokePoint() || c.HasBeenPruned()) continue;
        if (chosen < 0 || c.Radius() > radius) {
            chosen = i;
            radius = c.Radius();
        }
    }
    if (chosen < 0) return false;
    graph[chosen].MarkPruned();
    for (Simulation::Regions::Id j = 0; j < graph[chosen].pairs.size();) {
        auto [a, b] = graph[chosen].pairs[j];
        auto x = graph[a].Radius(), y = graph[b].Radius();
        bool skip = (graph[a].IsChokePoint() && x > radius) ||
                    (graph[b].IsChokePoint() && y > radius);
        if (a == chosen) skip |= radius < Simulation::Regions::mul(y, Simulation::Regions::fixed(y < x ? .9f : .85f));
        else if (b == chosen) skip |= radius < Simulation::Regions::mul(x, Simulation::Regions::fixed(x < y ? .9f : .85f));
        else skip |= radius < Simulation::Regions::mul(std::min(x, y), Simulation::Regions::fixed(.9f)) &&
                     radius < Simulation::Regions::mul(std::max(x, y), Simulation::Regions::fixed(.85f));
        if (skip) {
            ++j;
            continue;
        }
        Simulation::Regions::Int from = x < y ? a : b;
        if (MergeCells(from, x < y ? b : a, chosen)) break;
        if (from < chosen) --chosen;
    }
    return true;
}

// Linux XP2 RVA 0x2cf7020
void MapAnalysis::MakeDualGraph(const GameCore::Map::Region::Builder& b) {
    regions.at(0).CreateDualGraph(verts, ranged, graph);
    PruneOrphans();
    SetRadii(b);
    while (PruneLeaves()) {}
    while (PruneSmallRegions()) {}
    MarkRegions();
    FindChokePoints();
    CleanGraph();
    if (graph_log_available)
        while (MergeGraphRegions()) {}
}

} // namespace GameCore::Map

namespace Simulation::Regions {

// Linux XP2 RVA 0x2cf0bc0
bool VertOrderLeft(PlotCoord a, PlotCoord b) {
    if (a.x != b.x) return a.x < b.x;
    if (a.y % 2 != b.y % 2) return !(a.y % 2);
    return a.y < b.y;
}

}

namespace GameCore::Map {

// Linux XP2 RVA 0x2cf6d00
void MapAnalysis::MakeAndSortVerts(const GameCore::Map::Region::Builder& b) {
    verts.reserve(b.map.GetPlotCount());
    for (Simulation::Regions::Id i = 0; i < b.map.GetPlotCount(); ++i)
        if (b.impassable(i) || b.water(i)) verts.push_back(b.map.GetPlot(i)->GetLocation());
    std::stable_sort(verts.begin(), verts.end(), Simulation::Regions::VertOrderLeft);
    for (auto& p : verts) p.x = Simulation::Hexspace::PlotXToX(p);
}

// Linux XP2 RVA 0x2cf6e50
void MapAnalysis::MakeRegions() {
    Simulation::Regions::Id extra = verts.size() % 3;
    regions.reserve(verts.size() / 3 + (extra != 0));
    for (Simulation::Regions::Id i = 0; i < verts.size();) {
        bool pair = (extra == 1 && i == 0) || i + 3 > verts.size();
        regions.emplace_back(verts, i, i + 1, pair ? -1 : Simulation::Regions::Int(i + 2));
        i += pair ? 2 : 3;
    }
}

// Linux XP2 RVA 0x2cf78f0
void MapAnalysis::MergeRegionSinglePass(std::vector<MergeRegion>& work) {
    work.clear();
    work.reserve(regions.size() / 2 + 1);
    for (Simulation::Regions::Id i = 0; i < regions.size(); i += 2) {
        if (i + 1 < regions.size()) work.emplace_back(verts, regions[i], regions[i + 1]);
        else work.push_back(std::move(regions[i]));
    }
    work.swap(regions);
}

// Linux XP2 RVA 0x2cf6f80
void MapAnalysis::MergeRegions() {
    std::vector<MergeRegion> work;
    while (regions.size() > 1) MergeRegionSinglePass(work);
}

// Linux XP2 RVA 0x2cf7000
void MapAnalysis::PruneInterior() { regions.at(0).PruneUnitFaces(verts); }

// Linux XP2 RVA 0x2cf5610
void MapAnalysis::AnalyzeWholeMap(const GameCore::Map::Region::Builder* b) {
    points.clear();
    verts.clear();
    regions.clear();
    graph.clear();
    if (!b) return;
    ranged = b->map.GetGridWidth() > 106 || b->map.GetGridHeight() >= 67;
    MakeAndSortVerts(*b);
    MakeRegions();
    MergeRegions();
    if (regions.size() != 1) return;
    PruneInterior();
    MakeDualGraph(*b);
    IdentifyChokePoints(*b);
}

} // namespace GameCore::Map

namespace Simulation::Regions {

// Linux XP2 RVA 0x2166f00
float HexMagnitudeSq(PlotCoord p) {
    const float x = p.x + p.y * .5f;
    return 3.f * x * x + 2.25f * p.y * p.y;
}

// Linux XP2 RVA 0x2166f40
float HexDotProduct(PlotCoord p, PlotCoord q) {
    return 3.f * (p.x + p.y * .5f) * (q.x + q.y * .5f) + 2.25f * p.y * q.y;
}

// Linux XP2 RVA 0x2cf3900
bool IsInCircle(PlotCoord a, PlotCoord b, PlotCoord c, PlotCoord d) {
    const float base = HexMagnitudeSq(d);
    const float u = HexMagnitudeSq(a) - base;
    const float v = HexMagnitudeSq(b) - base;
    const float w = HexMagnitudeSq(c) - base;
    a = {a - d};
    b = {b - d};
    c = {c - d};
    const Int x = projected(a), y = projected(b), z = projected(c);
    return (x * b.y) * w + (y * c.y) * u + (z * a.y) * v
           - x * v * c.y - y * w * a.y - z * u * b.y > 0;
}

}

namespace GameCore::Map {

// Linux XP2 RVA 0x2cf1030
MergeRegion::MergeRegion(Verts v, Simulation::Regions::Int a, Simulation::Regions::Int b, Simulation::Regions::Int c) : vertices(&v) {
    indices.push_back(a);
    if (b > 0) indices.push_back(b);
    if (c > 0) indices.push_back(c);
    if (indices.size() > 1) edges.push_back({0, 1});
    if (indices.size() == 3) {
        if (MapAnalysis::orientation(v[a], v[b], v[c])) {
            edges.push_back({2, 0});
            triangles.push_back({{0, 1, 2}});
        }
        edges.push_back({1, 2});
    }
}

// Linux XP2 RVA 0x2cf2580
bool MergeRegion::MakeTriangle(Verts v, MergeRegion& left, MergeRegion& right) {
    const auto [l, r] = bridges.back();
    Simulation::PlotCoord a = v[left.indices[l]], b = v[right.indices[r]];
    auto candidate = [&](MergeRegion& part, bool is_left) {
        const Simulation::Regions::Int end = is_left ? l : r;
        // Only incident edges are queried. Visit their other ends in vertex order.
        std::vector<Simulation::Regions::Int> neighbors;
        for (auto [i, j] : part.edges) {
            if (i == end) neighbors.push_back(j);
            if (j == end) neighbors.push_back(i);
        }
        std::ranges::sort(neighbors);
        auto pos = [&](Simulation::Regions::Int i) { return v[part.indices[i]]; };
        for (;;) {
            Simulation::Regions::Int best = -1, second = -1;
            float first_dot = 0, second_dot = 0;
            for (auto i : neighbors) {
                auto p = pos(i);
                if (MapAnalysis::orientation(a, b, p) != 2) continue;
                const PlotCoord delta{is_left ? a - p : p - b};
                float dot = Simulation::Regions::HexDotProduct({a - b}, delta) / std::sqrt(Simulation::Regions::HexMagnitudeSq(delta));
                if (best == -1 || dot > first_dot) {
                    second = best;
                    second_dot = first_dot;
                    best = i;
                    first_dot = dot;
                } else if (second == -1 || dot > second_dot) {
                    second = i;
                    second_dot = dot;
                }
            }
            if (second == -1 || !Simulation::Regions::IsInCircle(a, b, pos(best), pos(second))) return best;
            std::erase(neighbors, best);
            auto edge = std::ranges::find_if(part.edges, [&](Edge e) {
                return (e.a == end && e.b == best) || (e.b == end && e.a == best);
            });
            Simulation::Regions::Int index = edge - part.edges.begin();
            std::erase_if(part.triangles, [&](const auto& t) { return Simulation::Regions::has(t.edges, index); });
            std::erase_if(joining, [&](const auto& t) { return t.left == is_left && t.edge == index; });
            for (auto& t : part.triangles)
                for (auto& i : t.edges) if (i >= index) --i;
            for (auto& t : joining) if (t.left == is_left && t.edge >= index) --t.edge;
            part.edges.erase(edge);
        }
    };
    const Simulation::Regions::Int y = candidate(right, false), x = candidate(left, true);
    if (x == -1 && y == -1) return false;
    bool use_left = y == -1 || (x != -1 && Simulation::Regions::IsInCircle(a, b, v[right.indices[y]], v[left.indices[x]]));
    auto& part = use_left ? left : right;
    Simulation::Regions::Int end = use_left ? l : r, chosen = use_left ? x : y;
    Simulation::Regions::Int index = -1;
    for (Simulation::Regions::Id i = 0; i < part.edges.size(); ++i) {
        auto [p, q] = part.edges[i];
        if ((p == end && q == chosen) || (q == end && p == chosen)) index = i;
    }
    Simulation::Regions::Int prev = Simulation::Regions::Int(bridges.size()) - 1;
    bridges.push_back(use_left ? Edge{x, r} : Edge{l, y});
    joining.push_back({use_left, index, use_left ? prev : prev + 1, use_left ? prev + 1 : prev});
    return true;
}

// Linux XP2 RVA 0x2cf1ab0
MergeRegion::MergeRegion(Verts v, MergeRegion& left, MergeRegion& right) : vertices(&v) {
    auto lower = [&](Simulation::Regions::Int i, Simulation::Regions::Int j) {
        return std::tie(v[i].y, v[i].x) < std::tie(v[j].y, v[j].x);
    };
    auto l = left.indices, r = right.indices;
    std::stable_sort(l.begin(), l.end(), lower);
    std::stable_sort(r.begin(), r.end(), lower);
    for (Simulation::Regions::Id i = 0, j = 0; i < l.size() && j < r.size();) {
        auto crosses = [&](const MergeRegion& part) {
            for (auto [p, q] : part.edges)
                if (MapAnalysis::intersects(v[l[i]], v[r[j]], v[part.indices[p]], v[part.indices[q]]))
                    return true;
            return false;
        };
        if (!crosses(left) && !crosses(right)) {
            auto local = [](const auto& entries, Simulation::Regions::Int x) {
                return Simulation::Regions::Int(std::ranges::find(entries, x) - entries.begin());
            };
            bridges.push_back({local(left.indices, l[i]), local(right.indices, r[j])});
            while (MakeTriangle(v, left, right)) {}
            break;
        }
        if (i + 1 == l.size()) ++j;
        else if (j + 1 == r.size() || lower(l[i + 1], r[j + 1])) ++i;
        else ++j;
    }

    indices.swap(left.indices);
    edges.swap(left.edges);
    triangles.swap(left.triangles);
    const Simulation::Regions::Int offset = indices.size(), first = edges.size(), last = first + bridges.size();
    indices.insert(indices.end(), right.indices.begin(), right.indices.end());
    for (auto& e : right.edges) { e.a += offset; e.b += offset; }
    for (auto e : bridges) edges.push_back({e.a, e.b + offset});
    edges.insert(edges.end(), right.edges.begin(), right.edges.end());
    for (auto t : joining)
        triangles.push_back({{t.edge + (t.left ? 0 : last), first + t.second, first + t.third}});
    for (auto& t : right.triangles)
        for (auto& i : t.edges) i += last;
    triangles.insert(triangles.end(), right.triangles.begin(), right.triangles.end());
    bridges.clear();
    joining.clear();
}

// Linux XP2 RVA 0x2cf3a80
void MergeRegion::PruneUnitFaces(Verts v) {
    std::erase_if(triangles, [&](const Triangle& t) {
        bool long_edge = false;
        for (auto i : t.edges) {
            auto [a, b] = edges[i];
            auto d = Simulation::Regions::HexMagnitudeSq({v[a] - v[b]});
            if (d == 3.f) continue;
            if (long_edge || d != 9.f) return false;
            long_edge = true;
        }
        return true;
    });
}

// Linux XP2 RVA 0x2cf4be0
bool MergeRegion::GetVerts(Verts v, Simulation::Regions::Id face, Simulation::PlotCoord& a, Simulation::PlotCoord& b, Simulation::PlotCoord& c) const {
    if (face >= triangles.size()) return false;
    const auto& e = triangles[face].edges;
    auto [i, j] = edges[e[0]];
    auto [k, m] = edges[e[1]];
    a = v[indices[i]];
    b = v[indices[j]];
    c = v[indices[k == i || k == j ? m : k]];
    return true;
}

} // namespace GameCore::Map

namespace Simulation::Regions {

namespace {
Int determinant(std::array<Int, 3> a, std::array<Int, 3> b) {
    return Int(Id(mul(a[0], b[1])) - Id(mul(a[0], b[2])) +
               Id(mul(a[1], b[2])) - Id(mul(a[1], b[0])) +
               Id(mul(a[2], b[0])) - Id(mul(a[2], b[1])));
}
} // namespace

// Linux XP2 RVA 0x2cf6240
bool CircumCircleStd(PlotCoord a, PlotCoord b, PlotCoord c, Center& out, Int& radius) {
    std::array<Int, 3> m{}, x{}, y{};
    int i = 0;
    for (auto p : {a, b, c}) {
        m[i] = fixed(HexMagnitudeSq(p));
        x[i] = projected(p) * 128;
        y[i] = p.y * 384;
        ++i;
    }
    Int u = mul(determinant(m, y), 128), w = mul(determinant(x, m), 128);
    Int d = determinant(x, y);
    if (!d) return false;
    u = divide(u, d);
    w = divide(w, d);
    float z = 0;
    for (i = 0; i < 3; ++i) {
        int j = (i + 1) % 3, k = (i + 2) % 3;
        z += real(x[i]) * real(Int(Id(mul(y[j], m[k])) - Id(mul(y[k], m[j]))));
    }
    Int r2 = Int(Id(divide(fixed(z), d)) + Id(square(u) / 3) + Id(square(w)));
    if (r2 >= 0) radius = fixed(std::sqrt(real(r2)));
    else {
        const PlotCoord p{b - a}, q{c - b}, r{a - c};
        auto length = [](PlotCoord v) { return fixed(std::sqrt(HexMagnitudeSq(v))); };
        Int cross = fixed((projected(q) * r.y - projected(r) * q.y) * .5f * 2.5980761f);
        Int sine = divide(cross, mul(length(q), length(r)));
        if (!sine) return false;
        radius = divide(length(p), 2 * sine);
    }
    out = {(u - w) / 3, w * 2 / 3};
    return true;
}

// Linux XP2 RVA 0x2cf56e0
bool CircumCircleRanged(PlotCoord a, PlotCoord b, PlotCoord c, Center& out, Int& radius) {
    PlotCoord offset{std::min({a.x, b.x, c.x}), std::min({a.y, b.y, c.y})};
    if (!CircumCircleStd({a - offset}, {b - offset}, {c - offset}, out, radius)) return false;
    out.x += offset.x * unit;
    out.y += offset.y * unit;
    return true;
}

}

namespace GameCore::Map {

// Linux XP2 RVA 0x2cf3e70
void MergeRegion::CreateDualGraph(Verts v, bool ranged, std::vector<RegionCell>& graph) {
    graph.reserve(triangles.size());
    auto circle = ranged ? Simulation::Regions::CircumCircleRanged : Simulation::Regions::CircumCircleStd;
    for (Simulation::Regions::Id i = 0; i < triangles.size(); ++i) {
        Simulation::PlotCoord a, b, c;
        GetVerts(v, i, a, b, c);
        Simulation::Regions::Center center;
        Simulation::Regions::Int radius;
        if (!circle(a, b, c, center, radius)) continue;
        auto& face = triangles[i];
        // The strict center coincidence threshold of 0.001 converts to Q8 zero.
        face.cell = graph.size();
        auto& cell = graph.emplace_back();
        cell.Set(center, radius, i);
        for (Simulation::Regions::Id j = 0; j < i; ++j) {
            auto& other = triangles[j];
            for (auto k : other.edges) {
                auto e = edges[k];
                if (Simulation::Regions::HexMagnitudeSq({v[indices[e.a]] - v[indices[e.b]]}) == 3.f) continue;
                if (!Simulation::Regions::has(face.edges, k)) continue;
                if (other.cell != Simulation::Regions::none && other.cell != face.cell) {
                    cell.LinkTo(other.cell);
                    graph[other.cell].LinkTo(face.cell);
                }
                break;
            }
        }
    }
}

} // namespace GameCore::Map

namespace Simulation::Regions {

// Linux XP2 RVA 0x2cf0c00
PlotCoord CoordToPlot(Center p, Center& offset, bool nearest) {
    PlotCoord base{p.x >> 8, p.y >> 8};
    auto result = grid(base);
    offset = {p.x - base.x * unit, p.y - base.y * unit};
    if (!nearest) return result;

    Int x = offset.x, y = offset.y;
    const auto lo = fixed(.3333f), hi = fixed(.6667f);
    if ((y < lo && x > (unit - y) / 2) ||
        (x >= y && y >= lo && y < hi && y < (2 * unit - x) / 2)) {
        ++result.x;
        offset.x -= unit;
    } else if ((x < lo && y > (unit - x) / 2) ||
               (x < y && x >= lo && y >= lo && y < hi && x < (2 * unit - y) / 2)) {
        result.x += base.y % 2;
        ++result.y;
        offset.y -= unit;
    } else if (x > unit / 2 || y > unit / 2) {
        result.x += base.y % 2 + 1;
        ++result.y;
        offset.x -= unit;
        offset.y -= unit;
    }
    return result;
}

// Linux XP2 RVA 0x2cf94b0
Int GetHexDistToCellSq(PlotCoord a, PlotCoord b, Center offset) {
    Int x = (a.x - b.x) * unit - offset.x;
    Int y = (a.y - b.y) * unit - offset.y;
    return square(x + y / 2) + mul(square(y), fixed(.75f));
}

// Linux XP2 RVA 0x2cf9310
Int GetDistToCell(PlotCoord a, PlotCoord b, Center offset) {
    a.x = Hexspace::PlotXToX(a);
    b.x = Hexspace::PlotXToX(b);
    return fixed(std::sqrt(real(GetHexDistToCellSq(a, b, offset))));
}

}

namespace GameCore::Map {

// Linux XP2 RVA 0x2cf7b60
void MapAnalysis::SetRadii(const GameCore::Map::Region::Builder& b) {
    for (auto& cell : graph) {
        Simulation::Regions::Center offset;
        auto base = Simulation::Regions::CoordToPlot(cell.Center(), offset, true);
        for (Simulation::Regions::Int x = 0; x <= (cell.Radius() >> 8); ++x) {
            for (Simulation::Regions::Int y = 0; y <= (cell.Radius() >> 8); ++y) {
                const Simulation::Regions::Int range = (cell.Radius() + 255) >> 8;
                for (Simulation::Regions::Int dx : {x, -x}) {
                    for (Simulation::Regions::Int dy : {y, -y}) {
                        auto* p = b.map.GetPlotFromDeltaWithRangeCheck(base, dx, dy, range);
                        if (p && (b.impassable(p->index) || b.water(p->index)))
                            cell.ChangeRadius(Simulation::Regions::GetDistToCell(p->GetLocation(), base, offset));
                    }
                }
            }
        }
    }
}

} // namespace GameCore::Map

namespace Simulation::Regions {

// Linux XP2 RVA 0x2cf4330
Int Cross(Center a, PlotCoord b) { return projected(a) * b.y - projected(b) * a.y; }

// Linux XP2 RVA 0x2cf4400
Int Cross(PlotCoord a, PlotCoord b) { return (projected(a) * b.y - projected(b) * a.y) * unit; }

}

namespace GameCore::Map {

// Linux XP2 RVA 0x2cf4440
Simulation::Regions::Id MergeRegion::FindTriangleContainingPoint(Verts v, Simulation::Regions::Center p, Simulation::PlotCoord& start, Simulation::PlotCoord& end) const {
    for (Simulation::Regions::Id i = 0; i < triangles.size(); ++i) {
        Simulation::PlotCoord a, b, c;
        GetVerts(v, i, a, b, c);
        const PlotCoord u{b - a}, w{c - a};
        Simulation::Regions::Int d = Simulation::Regions::Cross(u, w);
        Simulation::Regions::Int x = Simulation::Regions::divide(Simulation::Regions::Cross(p, w) - Simulation::Regions::Cross(a, w), d);
        Simulation::Regions::Int y = Simulation::Regions::divide(Simulation::Regions::Cross(a, u) - Simulation::Regions::Cross(p, u), d);
        if (x < 0 || y < 0 || x + y > Simulation::Regions::unit) continue;

        Simulation::Regions::Int best = -Simulation::Regions::unit;
        auto closest = [&](Simulation::PlotCoord from, Simulation::PlotCoord to, Simulation::PlotCoord first) {
            Simulation::Regions::Center delta{p.x - from.x * Simulation::Regions::unit, p.y - from.y * Simulation::Regions::unit};
            const PlotCoord edge{to - from};
            Simulation::Regions::Int h = Simulation::Regions::divide(std::abs(Simulation::Regions::Cross(delta, edge)), Simulation::Regions::fixed(std::sqrt(Simulation::Regions::HexMagnitudeSq(edge))));
            if (best < 0 || h < best) {
                best = h;
                start = first;
                end = to;
            }
        };
        closest(a, b, a);
        closest(b, c, b);
        // The third minimum writes the first vertex to both out parameters.
        closest(c, a, a);
        return i;
    }
    return Simulation::Regions::none;
}

} // namespace GameCore::Map

namespace Simulation::Regions {

// Linux XP2 RVA 0x2cf0850
Int orientation(Center a, Center b, PlotCoord c) {
    Int cross = mul(projected(b) - projected(a), c.y * unit - b.y) -
                mul(projected(c) * unit - projected(b), b.y - a.y);
    return cross == 0 ? 0 : cross < 0 ? 1 : 2;
}

// Linux XP2 RVA 0x2cf0a30
Int orientation(PlotCoord a, PlotCoord b, Center c) {
    Int cross = (projected(b) - projected(a)) * (c.y - b.y * unit) -
                (projected(c) - projected(b) * unit) * (b.y - a.y);
    return cross == 0 ? 0 : cross < 0 ? 1 : 2;
}

namespace {
bool within(Center p, Center a, Center b) {
    return projected(p) <= std::max(projected(a), projected(b)) &&
           projected(p) >= std::min(projected(a), projected(b)) &&
           p.y <= std::max(a.y, b.y) && p.y >= std::min(a.y, b.y);
}
} // namespace

// Linux XP2 RVA 0x2cf12b0
bool onSegment(Center p, PlotCoord a, PlotCoord b) {
    // Both mixed overloads compare the second endpoint's Y twice.
    return p != fixed(a) && p != Center{b.y * unit, b.y * unit} && within(p, fixed(a), fixed(b));
}

// Linux XP2 RVA 0x2cf14b0
bool onSegment(PlotCoord p, Center a, Center b) {
    return fixed(p) != a && fixed(p) != Center{b.y, b.y} && within(fixed(p), a, b);
}

// Linux XP2 RVA 0x2cf19a0
bool intersects(Center a, Center b, PlotCoord c, PlotCoord d) {
    Int u = orientation(a, b, c), v = orientation(a, b, d);
    Int w = orientation(c, d, a), z = orientation(c, d, b);
    if (u != v && w != z && u && v && w && z) return true;
    return (!u && onSegment(c, a, b)) || (!v && onSegment(d, a, b)) ||
           (!w && onSegment(a, c, d)) || (!z && onSegment(b, c, d));
}

// Linux XP2 RVA 0x2cf9600
Int DistToLineSq(PlotCoord a, PlotCoord b, Center p) {
    Int x = (projected(b) - projected(a)) * 128, y = (b.y - a.y) * unit;
    Int cross = mul(p.x + p.y / 2, y) - mul(p.y, x)
              - projected(a) * b.y * 128 + projected(b) * a.y * 128;
    return divide(mul(square(cross), fixed(.75f)), square(x) + mul(square(y), fixed(.75f)));
}

// Linux XP2 RVA 0x2cf8cd0
PlotCoord HexVecIterate(Cube& p, const Cube& delta) {
    p[0] += delta[0];
    p[1] += delta[1];
    p[2] = -p[0] - p[1];
    auto rounded = Round(p);
    return {Int(rounded[0]), Int(rounded[1])};
}

}

namespace GameCore::Map {

// Linux XP2 RVA 0x2cf53a0
MapAnalysis::Line::Line(const GameCore::Map::Region::Builder& b, const IInstance::Plot& p, const IInstance::Plot& q, Simulation::Regions::Id area, Simulation::Regions::Id landmass)
    : start(p.GetLocation()), end(q.GetLocation()), area(area), landmass(landmass),
      start_area(b.area(p.index)), end_area(b.area(q.index)) {}

// Linux XP2 RVA 0x2d00690
bool MapAnalysis::Line::operator==(const Line& line) const { return start == line.start && end == line.end; }

// Linux XP2 RVA 0x2cf5410
bool MapAnalysis::Chain::InChain(const Line* line) const {
    for (const auto& branch : branches) if (Simulation::Regions::has(branch, line)) return true;
    return false;
}

// Linux XP2 RVA 0x2cf8d40
void MapAnalysis::MarkMapCells(const GameCore::Map::Region::Builder& b, Simulation::PlotCoord a, Simulation::PlotCoord z) {
    Simulation::PlotCoord first = a, last = z;
    if (std::tie(first.x, first.y) > std::tie(last.x, last.y)) std::swap(first, last);
    auto d = last - first;
    Simulation::Regions::Int n = Simulation::Hexspace::Distance(d.x, d.y);
    Simulation::Regions::Id area = Simulation::Regions::none, landmass = Simulation::Regions::none;
    bool valid = true;
    if (n) {
        Simulation::Regions::Cube p{float(first.x), float(first.y), float(-first.x - first.y)};
        Simulation::Regions::Cube delta{float(d.x) / n, float(d.y) / n, 0};
        for (Simulation::Regions::Int i = 0; i < n; ++i) {
            auto tile = Simulation::Regions::grid(Simulation::Regions::HexVecIterate(p, delta));
            if (tile != Simulation::Regions::grid(first) && tile != Simulation::Regions::grid(last)) {
                auto index = b.map.GetPlot(tile)->index;
                Simulation::Regions::Id id = b.area(index);
                if (area == Simulation::Regions::none) {
                    area = id;
                    landmass = b.land.builder.game.plots.at(index).landmass;
                } else if (area != id) valid = false;
            }
            if (!Simulation::Regions::has(points, tile)) points.push_back(tile);
        }
    }
    if (!valid) return;
    Line line{b, *b.map.GetPlot(Simulation::Regions::grid(a)), *b.map.GetPlot(Simulation::Regions::grid(z)), area, landmass};
    if (!Simulation::Regions::has(lines, line)) lines.push_back(line);
}

// Linux XP2 RVA 0x2cf72f0
void MapAnalysis::IdentifyChokePoints(const GameCore::Map::Region::Builder& b) {
    for (auto& cell : graph) {
        if (!cell.IsChokePoint()) continue;
        const auto& region = regions.at(0);
        std::array<Simulation::PlotCoord, 3> v;
        auto face = region.FindTriangleContainingPoint(verts, cell.Center(), v[0], v[1]);
        if (!region.GetVerts(verts, face, v[0], v[1], v[2])) continue;
        Simulation::Regions::Int best = -1;
        Simulation::PlotCoord start{}, end{};
        for (auto pair : cell.pairs) {
            for (auto i : pair) {
                auto pos = graph.at(i).Center();
                for (unsigned j = 0; j < 3; ++j) {
                    auto p = v[j], q = v[(j + 1) % 3];
                    if (!Simulation::Regions::intersects(cell.Center(), pos, p, q)) continue;
                    Simulation::Regions::Int d = Simulation::Regions::GetHexDistToCellSq(p, q, {}) >> 8;
                    if (d >= 2 && (best < 0 || d < best)) {
                        start = p;
                        end = q;
                        best = d;
                    }
                    break;
                }
                if (best >= 0 && !(cell.IsRegion() && pos == cell.Center())) continue;
                Simulation::Regions::Int nearest = -Simulation::Regions::unit;
                for (unsigned j = 0; j < 3; ++j) {
                    auto p = v[j], q = v[(j + 1) % 3];
                    Simulation::Regions::Int d = Simulation::Regions::DistToLineSq(p, q, cell.Center());
                    if (nearest < 0 || d < nearest) {
                        start = p;
                        end = q;
                        nearest = d;
                    }
                }
                best = nearest >> 8;
            }
            if (best >= 0) MarkMapCells(b, start, end);
        }
    }
}

// XP2 pending 0x2cf5560
void MapAnalysis::Destruct() {
    /* XP2 assembly
    0x2cf5560: push   rbx
    0x2cf5561: mov    rbx,rdi
    0x2cf5564: lea    rdi,[rbx+0xa8]
    0x2cf556b: call   1f36040 <eastl::vector<GameCore::Map::RegionCell, eastl::allocator>::~vector()@plt>
    0x2cf5570: lea    rdi,[rbx+0x88]
    0x2cf5577: call   1e27400 <eastl::vector<GameCore::Map::MapAnalysis::ChokePointChain, eastl::allocator>::~vector()@plt>
    0x2cf557c: lea    rdi,[rbx+0x68]
    0x2cf5580: call   1e5aa70 <eastl::vector<GameCore::Map::MapAnalysis::ChokePointLine, eastl::allocator>::~vector()@plt>
    0x2cf5585: lea    rdi,[rbx+0x48]
    0x2cf5589: call   1ec3d20 <eastl::vector<GameCore::PlotCoord, eastl::allocator>::~vector()@plt>
    0x2cf558e: lea    rdi,[rbx+0x28]
    0x2cf5592: call   1ee1530 <eastl::vector<GameCore::Map::MergeRegion, eastl::allocator>::~vector()@plt>
    0x2cf5597: add    rbx,0x8
    0x2cf559b: mov    rdi,rbx
    0x2cf559e: pop    rbx
    0x2cf559f: jmp    1ec3d20 <eastl::vector<GameCore::PlotCoord, eastl::allocator>::~vector()@plt>
    */
    ::xp2::unimplemented(0x2cf5560);
}

// XP2 pending 0x2cf7a30
void MapAnalysis::LogRegions() {
    /* XP2 assembly
    0x2cf7a30: push   rbp
    0x2cf7a31: push   r15
    0x2cf7a33: push   r14
    0x2cf7a35: push   rbx
    0x2cf7a36: push   rax
    0x2cf7a37: mov    r14,rdi
    0x2cf7a3a: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2cf7a3f: mov    rbp,QWORD PTR [rax]
    0x2cf7a42: lea    rdx,[rip+0x28bd93]        # 2f837dc <RecycledIDContainerVersion_Current+0x11c>
    0x2cf7a49: lea    r8,[rip+0x28bd4f]        # 2f8379f <RecycledIDContainerVersion_Current+0xdf>
    0x2cf7a50: mov    esi,0x94ee4ab3
    0x2cf7a55: xor    ecx,ecx
    0x2cf7a57: mov    rdi,rax
    0x2cf7a5a: call   QWORD PTR [rbp+0x40]
    0x2cf7a5d: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2cf7a62: mov    rbx,rax
    0x2cf7a65: mov    rax,QWORD PTR [rbx]
    0x2cf7a68: mov    rbp,QWORD PTR [rax+0x28]
    0x2cf7a6c: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2cf7a71: mov    rcx,QWORD PTR [rax]
    0x2cf7a74: mov    esi,0x10b39140
    0x2cf7a79: mov    rdi,rax
    0x2cf7a7c: call   QWORD PTR [rcx+0x20]
    0x2cf7a7f: movzx  edx,al
    0x2cf7a82: mov    esi,0x94ee4ab3
    0x2cf7a87: mov    rdi,rbx
    0x2cf7a8a: call   rbp
    0x2cf7a8c: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2cf7a91: mov    rcx,QWORD PTR [rax]
    0x2cf7a94: mov    esi,0x94ee4ab3
    0x2cf7a99: mov    rdi,rax
    0x2cf7a9c: call   QWORD PTR [rcx+0x48]
    0x2cf7a9f: mov    rbx,rax
    0x2cf7aa2: test   rbx,rbx
    0x2cf7aa5: je     2cf7af1
    0x2cf7aa7: add    r14,0x28
    0x2cf7aab: mov    rdi,r14
    0x2cf7aae: call   1ebdba0 <eastl::vector<GameCore::Map::MergeRegion, eastl::allocator>::size() const@plt>
    0x2cf7ab3: test   eax,eax
    0x2cf7ab5: je     2cf7af1
    0x2cf7ab7: lea    r15,[rip+0x23cade]        # 2f3459c <typeinfo name for GameCore::Emergency::Manager::CheckNewReligiousGoal(GameCore::Definition::EmergencyAlliance const* const&, unsigned int)::$_48+0x2dc>
    0x2cf7abe: xor    ebp,ebp
    0x2cf7ac0: mov    rcx,QWORD PTR [rbx]
    0x2cf7ac3: xor    eax,eax
    0x2cf7ac5: mov    rdi,rbx
    0x2cf7ac8: mov    rsi,r15
    0x2cf7acb: mov    edx,ebp
    0x2cf7acd: call   QWORD PTR [rcx+0x10]
    0x2cf7ad0: mov    rdi,r14
    0x2cf7ad3: mov    esi,ebp
    0x2cf7ad5: call   1fab650 <eastl::vector<GameCore::Map::MergeRegion, eastl::allocator>::operator[](unsigned int)@plt>
    0x2cf7ada: mov    rdi,rax
    0x2cf7add: call   1f4c5e0 <GameCore::Map::MergeRegion::LogRegion()@plt>
    0x2cf7ae2: add    ebp,0x1
    0x2cf7ae5: mov    rdi,r14
    0x2cf7ae8: call   1ebdba0 <eastl::vector<GameCore::Map::MergeRegion, eastl::allocator>::size() const@plt>
    0x2cf7aed: cmp    ebp,eax
    0x2cf7aef: jb     2cf7ac0
    0x2cf7af1: add    rsp,0x8
    0x2cf7af5: pop    rbx
    0x2cf7af6: pop    r14
    0x2cf7af8: pop    r15
    0x2cf7afa: pop    rbp
    0x2cf7afb: ret
    */
    ::xp2::unimplemented(0x2cf7a30);
}

// XP2 pending 0x2cfebe0
void MapAnalysis::Chain::Destruct() {
    /* XP2 assembly
    0x2cfebe0: add    rdi,0x8
    0x2cfebe4: jmp    1f09080 <eastl::vector<eastl::vector<GameCore::Map::MapAnalysis::ChokePointLine const*, eastl::allocator>, eastl::allocator>::~vector()@plt>
    */
    ::xp2::unimplemented(0x2cfebe0);
}

// XP2 pending 0x2d006d0
void MapAnalysis::Line::Construct(const MapAnalysis::Line &) {
    /* XP2 assembly
    0x2d006d0: push   r14
    0x2d006d2: push   rbx
    0x2d006d3: push   rax
    0x2d006d4: mov    rbx,rsi
    0x2d006d7: mov    r14,rdi
    0x2d006da: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d006df: lea    rdi,[r14+0x8]
    0x2d006e3: lea    rsi,[rbx+0x8]
    0x2d006e7: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d006ec: mov    rax,QWORD PTR [rbx+0x1d]
    0x2d006f0: mov    QWORD PTR [r14+0x1d],rax
    0x2d006f4: movups xmm0,XMMWORD PTR [rbx+0x10]
    0x2d006f8: movups XMMWORD PTR [r14+0x10],xmm0
    0x2d006fd: add    rsp,0x8
    0x2d00701: pop    rbx
    0x2d00702: pop    r14
    0x2d00704: ret
    */
    ::xp2::unimplemented(0x2d006d0);
}

// XP2 pending 0x2d00840
void MapAnalysis::Line::Construct(MapAnalysis::Line &&) {
    /* XP2 assembly
    0x2d00840: push   r14
    0x2d00842: push   rbx
    0x2d00843: push   rax
    0x2d00844: mov    rbx,rsi
    0x2d00847: mov    r14,rdi
    0x2d0084a: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d0084f: lea    rdi,[r14+0x8]
    0x2d00853: lea    rsi,[rbx+0x8]
    0x2d00857: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d0085c: mov    rax,QWORD PTR [rbx+0x1d]
    0x2d00860: mov    QWORD PTR [r14+0x1d],rax
    0x2d00864: movups xmm0,XMMWORD PTR [rbx+0x10]
    0x2d00868: movups XMMWORD PTR [r14+0x10],xmm0
    0x2d0086d: add    rsp,0x8
    0x2d00871: pop    rbx
    0x2d00872: pop    r14
    0x2d00874: ret
    */
    ::xp2::unimplemented(0x2d00840);
}

// XP2 pending 0x2cf3c50
void MergeRegion::LogRegion() {
    /* XP2 assembly
    0x2cf3c50: push   rbp
    0x2cf3c51: push   r15
    0x2cf3c53: push   r14
    0x2cf3c55: push   r13
    0x2cf3c57: push   r12
    0x2cf3c59: push   rbx
    0x2cf3c5a: sub    rsp,0x38
    0x2cf3c5e: mov    QWORD PTR [rsp+0x8],rdi
    0x2cf3c63: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2cf3c68: mov    rcx,QWORD PTR [rax]
    0x2cf3c6b: mov    esi,0x94ee4ab3
    0x2cf3c70: mov    rdi,rax
    0x2cf3c73: call   QWORD PTR [rcx+0x48]
    0x2cf3c76: mov    QWORD PTR [rsp+0x30],rax
    0x2cf3c7b: test   rax,rax
    0x2cf3c7e: je     2cf3e57
    0x2cf3c84: mov    rax,QWORD PTR [rsp+0x8]
    0x2cf3c89: lea    rbx,[rax+0x48]
    0x2cf3c8d: mov    rdi,rbx
    0x2cf3c90: call   1e5c8c0 <eastl::vector<GameCore::Map::MergeRegion::Tri, eastl::allocator>::size() const@plt>
    0x2cf3c95: test   eax,eax
    0x2cf3c97: je     2cf3e57
    0x2cf3c9d: mov    rax,QWORD PTR [rsp+0x8]
    0x2cf3ca2: lea    rcx,[rax+0x28]
    0x2cf3ca6: mov    QWORD PTR [rsp+0x28],rcx
    0x2cf3cab: lea    rax,[rax+0x8]
    0x2cf3caf: mov    QWORD PTR [rsp+0x20],rax
    0x2cf3cb4: xor    r15d,r15d
    0x2cf3cb7: mov    QWORD PTR [rsp],rbx
    0x2cf3cbb: nop    DWORD PTR [rax+rax*1+0x0]
    0x2cf3cc0: mov    rdi,rbx
    0x2cf3cc3: mov    esi,r15d
    0x2cf3cc6: call   1ef3e20 <eastl::vector<GameCore::Map::MergeRegion::Tri, eastl::allocator>::operator[](unsigned int)@plt>
    0x2cf3ccb: mov    esi,DWORD PTR [rax]
    0x2cf3ccd: mov    rbp,QWORD PTR [rsp+0x28]
    0x2cf3cd2: mov    rdi,rbp
    0x2cf3cd5: call   1e2e020 <eastl::vector<GameCore::Map::MergeRegion::Edge, eastl::allocator>::operator[](unsigned int)@plt>
    0x2cf3cda: mov    r12d,DWORD PTR [rax]
    0x2cf3cdd: mov    rdi,rbx
    0x2cf3ce0: mov    esi,r15d
    0x2cf3ce3: call   1ef3e20 <eastl::vector<GameCore::Map::MergeRegion::Tri, eastl::allocator>::operator[](unsigned int)@plt>
    0x2cf3ce8: mov    esi,DWORD PTR [rax]
    0x2cf3cea: mov    rdi,rbp
    0x2cf3ced: call   1e2e020 <eastl::vector<GameCore::Map::MergeRegion::Edge, eastl::allocator>::operator[](unsigned int)@plt>
    0x2cf3cf2: mov    r14d,DWORD PTR [rax+0x4]
    0x2cf3cf6: mov    DWORD PTR [rsp+0x10],r14d
    0x2cf3cfb: mov    rdi,rbx
    0x2cf3cfe: mov    esi,r15d
    0x2cf3d01: call   1ef3e20 <eastl::vector<GameCore::Map::MergeRegion::Tri, eastl::allocator>::operator[](unsigned int)@plt>
    0x2cf3d06: mov    esi,DWORD PTR [rax+0x4]
    0x2cf3d09: mov    rdi,rbp
    0x2cf3d0c: call   1e2e020 <eastl::vector<GameCore::Map::MergeRegion::Edge, eastl::allocator>::operator[](unsigned int)@plt>
    0x2cf3d11: mov    ebx,DWORD PTR [rax]
    0x2cf3d13: mov    rdi,QWORD PTR [rsp]
    0x2cf3d17: mov    esi,r15d
    0x2cf3d1a: call   1ef3e20 <eastl::vector<GameCore::Map::MergeRegion::Tri, eastl::allocator>::operator[](unsigned int)@plt>
    0x2cf3d1f: mov    esi,DWORD PTR [rax+0x4]
    0x2cf3d22: mov    rdi,rbp
    0x2cf3d25: call   1e2e020 <eastl::vector<GameCore::Map::MergeRegion::Edge, eastl::allocator>::operator[](unsigned int)@plt>
    0x2cf3d2a: mov    eax,DWORD PTR [rax+0x4]
    0x2cf3d2d: cmp    ebx,r14d
    0x2cf3d30: mov    r13d,ebx
    0x2cf3d33: cmove  r13d,eax
    0x2cf3d37: cmp    ebx,r12d
    0x2cf3d3a: cmove  r13d,eax
    0x2cf3d3e: mov    rdi,QWORD PTR [rsp]
    0x2cf3d42: mov    esi,r15d
    0x2cf3d45: call   1ef3e20 <eastl::vector<GameCore::Map::MergeRegion::Tri, eastl::allocator>::operator[](unsigned int)@plt>
    0x2cf3d4a: mov    esi,DWORD PTR [rax+0x8]
    0x2cf3d4d: mov    rdi,rbp
    0x2cf3d50: call   1e2e020 <eastl::vector<GameCore::Map::MergeRegion::Edge, eastl::allocator>::operator[](unsigned int)@plt>
    0x2cf3d55: mov    rdi,QWORD PTR [rsp]
    0x2cf3d59: mov    esi,r15d
    0x2cf3d5c: call   1ef3e20 <eastl::vector<GameCore::Map::MergeRegion::Tri, eastl::allocator>::operator[](unsigned int)@plt>
    0x2cf3d61: mov    esi,DWORD PTR [rax+0x8]
    0x2cf3d64: mov    rdi,rbp
    0x2cf3d67: call   1e2e020 <eastl::vector<GameCore::Map::MergeRegion::Edge, eastl::allocator>::operator[](unsigned int)@plt>
    0x2cf3d6c: mov    rbx,QWORD PTR [rsp+0x8]
    0x2cf3d71: mov    rbp,QWORD PTR [rbx]
    0x2cf3d74: mov    r14,QWORD PTR [rsp+0x20]
    0x2cf3d79: mov    rdi,r14
    0x2cf3d7c: mov    esi,r12d
    0x2cf3d7f: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2cf3d84: mov    esi,DWORD PTR [rax]
    0x2cf3d86: mov    rdi,rbp
    0x2cf3d89: call   1f432e0 <eastl::vector<GameCore::PlotCoord, eastl::allocator>::at(unsigned int) const@plt>
    0x2cf3d8e: mov    r12,rax
    0x2cf3d91: mov    rbp,QWORD PTR [rbx]
    0x2cf3d94: mov    rdi,r14
    0x2cf3d97: mov    esi,DWORD PTR [rsp+0x10]
    0x2cf3d9b: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2cf3da0: mov    esi,DWORD PTR [rax]
    0x2cf3da2: mov    rdi,rbp
    0x2cf3da5: call   1f432e0 <eastl::vector<GameCore::PlotCoord, eastl::allocator>::at(unsigned int) const@plt>
    0x2cf3daa: mov    rbp,rax
    0x2cf3dad: mov    rbx,QWORD PTR [rbx]
    0x2cf3db0: mov    rdi,r14
    0x2cf3db3: mov    esi,r13d
    0x2cf3db6: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2cf3dbb: mov    esi,DWORD PTR [rax]
    0x2cf3dbd: mov    rdi,rbx
    0x2cf3dc0: call   1f432e0 <eastl::vector<GameCore::PlotCoord, eastl::allocator>::at(unsigned int) const@plt>
    0x2cf3dc5: mov    rbx,rax
    0x2cf3dc8: mov    r13,QWORD PTR [rsp+0x30]
    0x2cf3dcd: mov    rax,QWORD PTR [r13+0x0]
    0x2cf3dd1: mov    rax,QWORD PTR [rax+0x10]
    0x2cf3dd5: mov    QWORD PTR [rsp+0x10],rax
    0x2cf3dda: mov    edi,DWORD PTR [r12]
    0x2cf3dde: mov    esi,DWORD PTR [r12+0x4]
    0x2cf3de3: call   1e1f390 <GameCore::Map::Hexspace::XToPlotX(int, int)@plt>
    0x2cf3de8: mov    DWORD PTR [rsp+0x18],eax
    0x2cf3dec: mov    eax,DWORD PTR [r12+0x4]
    0x2cf3df1: mov    DWORD PTR [rsp+0x1c],eax
    0x2cf3df5: mov    edi,DWORD PTR [rbp+0x0]
    0x2cf3df8: mov    esi,DWORD PTR [rbp+0x4]
    0x2cf3dfb: call   1e1f390 <GameCore::Map::Hexspace::XToPlotX(int, int)@plt>
    0x2cf3e00: mov    r12d,eax
    0x2cf3e03: mov    r14d,DWORD PTR [rbp+0x4]
    0x2cf3e07: mov    edi,DWORD PTR [rbx]
    0x2cf3e09: mov    esi,DWORD PTR [rbx+0x4]
    0x2cf3e0c: call   1e1f390 <GameCore::Map::Hexspace::XToPlotX(int, int)@plt>
    0x2cf3e11: mov    ebp,eax
    0x2cf3e13: mov    ebx,DWORD PTR [rbx+0x4]
    0x2cf3e16: mov    eax,0x0
    0x2cf3e1b: mov    rdi,r13
    0x2cf3e1e: lea    rsi,[rip+0x2133d4]        # 2f071f9 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x1f9>
    0x2cf3e25: mov    edx,DWORD PTR [rsp+0x18]
    0x2cf3e29: mov    ecx,DWORD PTR [rsp+0x1c]
    0x2cf3e2d: mov    r8d,r12d
    0x2cf3e30: mov    r9d,r14d
    0x2cf3e33: push   rbx
    0x2cf3e34: mov    rbx,QWORD PTR [rsp+0x8]
    0x2cf3e39: push   rbp
    0x2cf3e3a: call   QWORD PTR [rsp+0x20]
    0x2cf3e3e: add    rsp,0x10
    0x2cf3e42: add    r15d,0x1
    0x2cf3e46: mov    rdi,rbx
    0x2cf3e49: call   1e5c8c0 <eastl::vector<GameCore::Map::MergeRegion::Tri, eastl::allocator>::size() const@plt>
    0x2cf3e4e: cmp    r15d,eax
    0x2cf3e51: jb     2cf3cc0
    0x2cf3e57: add    rsp,0x38
    0x2cf3e5b: pop    rbx
    0x2cf3e5c: pop    r12
    0x2cf3e5e: pop    r13
    0x2cf3e60: pop    r14
    0x2cf3e62: pop    r15
    0x2cf3e64: pop    rbp
    0x2cf3e65: ret
    */
    ::xp2::unimplemented(0x2cf3c50);
}

// XP2 pending 0x2cfc370
void MergeRegion::Destruct() {
    /* XP2 assembly
    0x2cfc370: push   rbx
    0x2cfc371: mov    rbx,rdi
    0x2cfc374: lea    rdi,[rbx+0x88]
    0x2cfc37b: call   1e5bbb0 <eastl::vector<GameCore::Map::MergeRegion::TempTri, eastl::allocator>::~vector()@plt>
    0x2cfc380: lea    rdi,[rbx+0x68]
    0x2cfc384: call   1ebc550 <eastl::vector<GameCore::Map::MergeRegion::Edge, eastl::allocator>::~vector()@plt>
    0x2cfc389: lea    rdi,[rbx+0x48]
    0x2cfc38d: call   1f17710 <eastl::vector<GameCore::Map::MergeRegion::Tri, eastl::allocator>::~vector()@plt>
    0x2cfc392: lea    rdi,[rbx+0x28]
    0x2cfc396: call   1ebc550 <eastl::vector<GameCore::Map::MergeRegion::Edge, eastl::allocator>::~vector()@plt>
    0x2cfc39b: add    rbx,0x8
    0x2cfc39f: mov    rdi,rbx
    0x2cfc3a2: pop    rbx
    0x2cfc3a3: jmp    1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    */
    ::xp2::unimplemented(0x2cfc370);
}

// XP2 pending 0x2cf4d90
void RegionCell::Destruct() {
    /* XP2 assembly
    0x2cf4d90: push   rbx
    0x2cf4d91: mov    rbx,rdi
    0x2cf4d94: lea    rdi,[rbx+0x50]
    0x2cf4d98: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2cf4d9d: lea    rdi,[rbx+0x30]
    0x2cf4da1: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2cf4da6: add    rbx,0x10
    0x2cf4daa: mov    rdi,rbx
    0x2cf4dad: pop    rbx
    0x2cf4dae: jmp    1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    */
    ::xp2::unimplemented(0x2cf4d90);
}

// XP2 pending 0x2cf4ec0
void RegionCell::Log(GameCore::Interfaces::ILogFile1 * log) {
    /* XP2 assembly
    0x2cf4ec0: push   rbp
    0x2cf4ec1: push   r15
    0x2cf4ec3: push   r14
    0x2cf4ec5: push   r13
    0x2cf4ec7: push   r12
    0x2cf4ec9: push   rbx
    0x2cf4eca: sub    rsp,0x528
    0x2cf4ed1: mov    rbx,rsi
    0x2cf4ed4: mov    rbp,rdi
    0x2cf4ed7: test   rbx,rbx
    0x2cf4eda: je     2cf515f
    0x2cf4ee0: mov    rax,QWORD PTR [rbx]
    0x2cf4ee3: mov    rdi,rbx
    0x2cf4ee6: call   QWORD PTR [rax+0x38]
    0x2cf4ee9: test   al,al
    0x2cf4eeb: je     2cf515f
    0x2cf4ef1: lea    rdi,[rsp+0x48]
    0x2cf4ef6: call   1e194c0 <String::Buffer<128u, (String::Encoding)0>::Buffer()@plt>
    0x2cf4efb: lea    rdi,[rsp+0x300]
    0x2cf4f03: call   1e65b30 <eastl::fixed_string<char, 512, true, eastl::allocator>::fixed_string()@plt>
    0x2cf4f08: mov    QWORD PTR [rsp+0x40],rbx
    0x2cf4f0d: lea    rdi,[rsp+0xd8]
    0x2cf4f15: call   1e65b30 <eastl::fixed_string<char, 512, true, eastl::allocator>::fixed_string()@plt>
    0x2cf4f1a: mov    QWORD PTR [rsp+0x8],rbp
    0x2cf4f1f: lea    rbp,[rbp+0x30]
    0x2cf4f23: mov    rdi,rbp
    0x2cf4f26: call   1ed2ec0 <eastl::vector<int, eastl::allocator>::begin()@plt>
    0x2cf4f2b: mov    rbx,rax
    0x2cf4f2e: mov    rdi,rbp
    0x2cf4f31: call   1f22de0 <eastl::vector<int, eastl::allocator>::end()@plt>
    0x2cf4f36: mov    r13,rax
    0x2cf4f39: cmp    rbx,r13
    0x2cf4f3c: je     2cf4f98
    0x2cf4f3e: lea    r12,[rip+0x268713]        # 2f5d658 <Serialization::CurrentVersion+0x15c>
    0x2cf4f45: lea    rbp,[rsp+0x48]
    0x2cf4f4a: lea    r14,[rsp+0x300]
    0x2cf4f52: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2cf4f60: mov    edx,DWORD PTR [rbx]
    0x2cf4f62: xor    eax,eax
    0x2cf4f64: mov    rdi,rbp
    0x2cf4f67: mov    rsi,r12
    0x2cf4f6a: call   1e1de80 <String::Buffer<128u, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2cf4f6f: mov    rdi,rbp
    0x2cf4f72: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2cf4f77: mov    r15,rax
    0x2cf4f7a: mov    rdi,rbp
    0x2cf4f7d: call   1e297d0 <String::Buffer<128u, (String::Encoding)0>::GetLength() const@plt>
    0x2cf4f82: mov    rdi,r14
    0x2cf4f85: mov    rsi,r15
    0x2cf4f88: mov    edx,eax
    0x2cf4f8a: call   1e83d20 <eastl::basic_string<char, eastl::fixed_vector_allocator<1ul, 512ul, 1ul, 0ul, true, eastl::allocator> >::append(char const*, unsigned int)@plt>
    0x2cf4f8f: add    rbx,0x4
    0x2cf4f93: cmp    r13,rbx
    0x2cf4f96: jne    2cf4f60
    0x2cf4f98: lea    rdi,[rsp+0x20]
    0x2cf4f9d: call   1f19330 <GameCore::TPlotCoord2<FixedPointT<8u> >::TPlotCoord2()@plt>
    0x2cf4fa2: lea    rdi,[rsp+0x28]
    0x2cf4fa7: lea    rdx,[rsp+0x20]
    0x2cf4fac: xor    ecx,ecx
    0x2cf4fae: mov    r15,QWORD PTR [rsp+0x8]
    0x2cf4fb3: mov    rsi,r15
    0x2cf4fb6: call   1ed17d0 <GameCore::Map::CoordToPlot(GameCore::TPlotCoord2<FixedPointT<8u> > const&, GameCore::TPlotCoord2<FixedPointT<8u> >&, bool)@plt>
    0x2cf4fbb: mov    esi,DWORD PTR [rsp+0x28]
    0x2cf4fbf: mov    rdi,rsp
    0x2cf4fc2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2cf4fc7: lea    rdi,[rsp+0x18]
    0x2cf4fcc: lea    rsi,[rsp+0x20]
    0x2cf4fd1: mov    rdx,rsp
    0x2cf4fd4: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2cf4fd9: mov    esi,DWORD PTR [rsp+0x2c]
    0x2cf4fdd: lea    rdi,[rsp+0x10]
    0x2cf4fe2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2cf4fe7: lea    rsi,[rsp+0x24]
    0x2cf4fec: mov    rdi,rsp
    0x2cf4fef: lea    rdx,[rsp+0x10]
    0x2cf4ff4: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2cf4ff9: lea    r14,[r15+0x50]
    0x2cf4ffd: mov    rdi,r14
    0x2cf5000: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2cf5005: test   eax,eax
    0x2cf5007: je     2cf507e
    0x2cf5009: lea    r12,[rip+0x28e6c8]        # 2f836d8 <RecycledIDContainerVersion_Current+0x18>
    0x2cf5010: lea    r13,[rsp+0x48]
    0x2cf5015: xor    ebp,ebp
    0x2cf5017: nop    WORD PTR [rax+rax*1+0x0]
    0x2cf5020: mov    rdi,r14
    0x2cf5023: mov    esi,ebp
    0x2cf5025: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2cf502a: mov    ebx,DWORD PTR [rax]
    0x2cf502c: add    ebp,0x1
    0x2cf502f: mov    rdi,r14
    0x2cf5032: mov    esi,ebp
    0x2cf5034: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2cf5039: mov    ecx,DWORD PTR [rax]
    0x2cf503b: xor    eax,eax
    0x2cf503d: mov    rdi,r13
    0x2cf5040: mov    rsi,r12
    0x2cf5043: mov    edx,ebx
    0x2cf5045: call   1e1de80 <String::Buffer<128u, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2cf504a: mov    rdi,r13
    0x2cf504d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2cf5052: mov    rbx,rax
    0x2cf5055: mov    rdi,r13
    0x2cf5058: call   1e297d0 <String::Buffer<128u, (String::Encoding)0>::GetLength() const@plt>
    0x2cf505d: lea    rdi,[rsp+0xd8]
    0x2cf5065: mov    rsi,rbx
    0x2cf5068: mov    edx,eax
    0x2cf506a: call   1e83d20 <eastl::basic_string<char, eastl::fixed_vector_allocator<1ul, 512ul, 1ul, 0ul, true, eastl::allocator> >::append(char const*, unsigned int)@plt>
    0x2cf506f: mov    rdi,r14
    0x2cf5072: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2cf5077: add    ebp,0x1
    0x2cf507a: cmp    ebp,eax
    0x2cf507c: jb     2cf5020
    0x2cf507e: cmp    BYTE PTR [r15+0x70],0x0
    0x2cf5083: lea    rax,[rip+0x107cc8]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2cf508a: lea    r13,[rip+0x1059c9]        # 2dfaa5a <_fini+0xa86>
    0x2cf5091: cmove  r13,rax
    0x2cf5095: cmp    BYTE PTR [r15+0x71],0x0
    0x2cf509a: lea    rbp,[rip+0x28e63f]        # 2f836e0 <RecycledIDContainerVersion_Current+0x20>
    0x2cf50a1: cmove  rbp,rax
    0x2cf50a5: mov    r12,QWORD PTR [rsp+0x40]
    0x2cf50aa: mov    rax,QWORD PTR [r12]
    0x2cf50ae: mov    rbx,r15
    0x2cf50b1: mov    r15,QWORD PTR [rax+0x10]
    0x2cf50b5: lea    rdi,[rsp+0x18]
    0x2cf50ba: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2cf50bf: cvtss2sd xmm0,xmm0
    0x2cf50c3: movsd  QWORD PTR [rsp+0x38],xmm0
    0x2cf50c9: mov    rdi,rsp
    0x2cf50cc: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2cf50d1: cvtss2sd xmm0,xmm0
    0x2cf50d5: movsd  QWORD PTR [rsp+0x30],xmm0
    0x2cf50db: add    rbx,0x8
    0x2cf50df: mov    rdi,rbx
    0x2cf50e2: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2cf50e7: cvtss2sd xmm0,xmm0
    0x2cf50eb: movsd  QWORD PTR [rsp+0x8],xmm0
    0x2cf50f1: lea    rdi,[rsp+0x300]
    0x2cf50f9: call   1f79860 <eastl::basic_string<char, eastl::fixed_vector_allocator<1ul, 512ul, 1ul, 0ul, true, eastl::allocator> >::c_str() const@plt>
    0x2cf50fe: mov    r14,rax
    0x2cf5101: lea    rdi,[rsp+0xd8]
    0x2cf5109: call   1f79860 <eastl::basic_string<char, eastl::fixed_vector_allocator<1ul, 512ul, 1ul, 0ul, true, eastl::allocator> >::c_str() const@plt>
    0x2cf510e: mov    r9,rax
    0x2cf5111: lea    rsi,[rip+0x28e5ce]        # 2f836e6 <RecycledIDContainerVersion_Current+0x26>
    0x2cf5118: mov    al,0x3
    0x2cf511a: mov    rdi,r12
    0x2cf511d: movsd  xmm0,QWORD PTR [rsp+0x38]
    0x2cf5123: movsd  xmm1,QWORD PTR [rsp+0x30]
    0x2cf5129: movsd  xmm2,QWORD PTR [rsp+0x8]
    0x2cf512f: mov    rdx,r14
    0x2cf5132: mov    rcx,r13
    0x2cf5135: mov    r8,rbp
    0x2cf5138: call   r15
    0x2cf513b: lea    rdi,[rsp+0xd8]
    0x2cf5143: call   1fb4670 <eastl::basic_string<char, eastl::fixed_vector_allocator<1ul, 512ul, 1ul, 0ul, true, eastl::allocator> >::~basic_string()@plt>
    0x2cf5148: lea    rdi,[rsp+0x300]
    0x2cf5150: call   1fb4670 <eastl::basic_string<char, eastl::fixed_vector_allocator<1ul, 512ul, 1ul, 0ul, true, eastl::allocator> >::~basic_string()@plt>
    0x2cf5155: lea    rdi,[rsp+0x48]
    0x2cf515a: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2cf515f: add    rsp,0x528
    0x2cf5166: pop    rbx
    0x2cf5167: pop    r12
    0x2cf5169: pop    r13
    0x2cf516b: pop    r14
    0x2cf516d: pop    r15
    0x2cf516f: pop    rbp
    0x2cf5170: ret
    0x2cf5171: jmp    2cf5187
    0x2cf5173: jmp    2cf5187
    0x2cf5175: jmp    2cf5187
    0x2cf5177: mov    rbx,rax
    0x2cf517a: jmp    2cf5197
    0x2cf517c: mov    rbx,rax
    0x2cf517f: jmp    2cf51a4
    0x2cf5181: jmp    2cf5187
    0x2cf5183: jmp    2cf5187
    0x2cf5185: jmp    2cf5187
    0x2cf5187: mov    rbx,rax
    0x2cf518a: lea    rdi,[rsp+0xd8]
    0x2cf5192: call   1fb4670 <eastl::basic_string<char, eastl::fixed_vector_allocator<1ul, 512ul, 1ul, 0ul, true, eastl::allocator> >::~basic_string()@plt>
    0x2cf5197: lea    rdi,[rsp+0x300]
    0x2cf519f: call   1fb4670 <eastl::basic_string<char, eastl::fixed_vector_allocator<1ul, 512ul, 1ul, 0ul, true, eastl::allocator> >::~basic_string()@plt>
    0x2cf51a4: lea    rdi,[rsp+0x48]
    0x2cf51a9: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2cf51ae: mov    rdi,rbx
    0x2cf51b1: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2cf4ec0);
}

MapAnalysis::Line::Line(Simulation::PlotCoord a, Simulation::PlotCoord b) : start(a), end(b) {}

} // namespace GameCore::Map
