#include "c6/regions.hpp"

#include <algorithm>
#include <cmath>
#include <tuple>

namespace c6::regions {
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
void RegionCell::Set(regions::Center p, Int r, Id face) {
    center = p;
    radius = r;
    faces.push_back(Int(face));
}

// Linux XP2 RVA 0x2cfbcf0
void RegionCell::AddFace(Id face) { faces.push_back(Int(face)); }

// Linux XP2 RVA 0x2cfbdf0
void RegionCell::LinkTo(Id cell) { links.push_back(Int(cell)); }

// Linux XP2 RVA 0x2cfbce0
const Center& RegionCell::Center() const { return center; }

// Linux XP2 RVA 0x2cfc6d0
Int RegionCell::Radius() const { return radius; }

// Linux XP2 RVA 0x2cfc6f0
void RegionCell::ChangeRadius(Int value) { radius = std::min(radius, value); }

// Linux XP2 RVA 0x2cfc6c0
Id RegionCell::Order() const { return links.size(); }

// Linux XP2 RVA 0x2cfc720
Int RegionCell::GetLink(Id index) const { return links.at(index); }

// Linux XP2 RVA 0x2cfc730
void RegionCell::MakeRegionNode() { region = true; }

// Linux XP2 RVA 0x2cfc500
bool RegionCell::IsRegion() const { return region; }

// Linux XP2 RVA 0x2cfc740
void RegionCell::MakeChokePoint(Int a, Int b) {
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
void RegionCell::ChangeChokePoint(Int from, Int to) {
    for (auto& [a, b] : pairs) {
        if (a == from && b != to) a = to;
        if (b == from && a != to) b = to;
    }
}

// Linux XP2 RVA 0x2cf5270
void RegionCell::RemoveLink(Int index) {
    std::erase(links, index);
    for (auto& i : links) if (i > index) --i;
    std::erase_if(pairs, [index](const auto& pair) { return has(pair, index); });
    for (auto& pair : pairs)
        for (auto& i : pair) if (i > index) --i;
}

// Linux XP2 RVA 0x2cf54a0
Analysis::Analysis() = default;

// Linux XP2 RVA 0x2cf99a0
void Analysis::RemoveGraphCell(Int index) {
    for (auto& cell : graph) cell.RemoveLink(index);
    graph.erase(graph.begin() + index);
}

// Linux XP2 RVA 0x2cf7b00
void Analysis::PruneOrphans() {
    for (Id i = 0; i < graph.size();)
        if (!graph[i].Order()) RemoveGraphCell(i);
        else ++i;
}

// Linux XP2 RVA 0x2cf7ec0
bool Analysis::PruneLeaves() {
    const auto before = graph.size();
    for (Id i = 0; i < graph.size();) {
        const auto& c = graph[i];
        if (c.Order() == 1 && c.Radius() < graph[c.GetLink(0)].Radius()) RemoveGraphCell(i);
        else ++i;
    }
    return before != graph.size();
}

// Linux XP2 RVA 0x2cf7fb0
bool Analysis::PruneSmallRegions() {
    const auto before = graph.size();
    for (Id i = 0; i < graph.size();)
        if (graph[i].Order() == 1 && graph[i].Radius() < fixed(1.5f)) RemoveGraphCell(i);
        else ++i;
    return before != graph.size();
}

// Linux XP2 RVA 0x2cf8080
void Analysis::MarkRegions() {
    for (auto& c : graph) {
        if (c.Order() != 2) {
            c.MakeRegionNode();
            continue;
        }
        Int limit = 3 * square(c.Radius());
        if (limit <= 12 * unit) continue;
        bool covered = false;
        for (auto& other : graph) {
            Int x = c.center.x - other.center.x, y = c.center.y - other.center.y;
            Int d = 3 * square(x + y / 2) + mul(square(y), fixed(2.25f));
            if (d > 0 && d <= limit && other.Radius() >= c.Radius()) {
                covered = true;
                break;
            }
        }
        if (!covered) c.MakeRegionNode();
    }
}

// Linux XP2 RVA 0x2cf83d0
void Analysis::FindChokePoints() {
    for (Int i = 0; i < Int(graph.size()); ++i) {
        if (!graph[i].IsRegion()) continue;
        const Id order = graph[i].Order();
        for (Id j = 0; j < order; ++j) {
            Int previous = i, minimum = i, next = graph[i].GetLink(j);
            while (!graph[next].IsRegion()) {
                const auto& c = graph[next];
                if (c.Radius() <= graph[minimum].Radius()) minimum = next;
                Int outgoing = c.GetLink(c.GetLink(0) == previous);
                previous = next;
                next = outgoing;
            }
            if (graph[next].Radius() < graph[minimum].Radius()) minimum = next;
            if (next <= i) continue;
            graph[minimum].MakeChokePoint(i, next);
            for (auto end : {i, next}) {
                if (minimum == end || has(graph[end].links, minimum)) continue;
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
void Analysis::CleanGraph() {
    for (Id i = 0; i < graph.size();)
        if (!graph[i].IsRegion() && !graph[i].IsChokePoint()) RemoveGraphCell(i);
        else ++i;
}

// Linux XP2 RVA 0x2cf9850
bool Analysis::MergeCells(Int from, Int to, Int choke) {
    for (Int i : graph[from].links) {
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
bool Analysis::MergeGraphRegions() {
    Int chosen = -1, radius = 0;
    for (Int i = 0; i < Int(graph.size()); ++i) {
        auto& c = graph[i];
        if (!c.IsChokePoint() || c.HasBeenPruned()) continue;
        if (chosen < 0 || c.Radius() > radius) {
            chosen = i;
            radius = c.Radius();
        }
    }
    if (chosen < 0) return false;
    graph[chosen].MarkPruned();
    for (Id j = 0; j < graph[chosen].pairs.size();) {
        auto [a, b] = graph[chosen].pairs[j];
        auto x = graph[a].Radius(), y = graph[b].Radius();
        bool skip = (graph[a].IsChokePoint() && x > radius) ||
                    (graph[b].IsChokePoint() && y > radius);
        if (a == chosen) skip |= radius < mul(y, fixed(y < x ? .9f : .85f));
        else if (b == chosen) skip |= radius < mul(x, fixed(x < y ? .9f : .85f));
        else skip |= radius < mul(std::min(x, y), fixed(.9f)) &&
                     radius < mul(std::max(x, y), fixed(.85f));
        if (skip) {
            ++j;
            continue;
        }
        Int from = x < y ? a : b;
        if (MergeCells(from, x < y ? b : a, chosen)) break;
        if (from < chosen) --chosen;
    }
    return true;
}

// Linux XP2 RVA 0x2cf7020
void Analysis::MakeDualGraph(const Builder& b) {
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

// Linux XP2 RVA 0x2cf0bc0
bool VertOrderLeft(PlotCoord a, PlotCoord b) {
    if (a.x != b.x) return a.x < b.x;
    if (a.y % 2 != b.y % 2) return !(a.y % 2);
    return a.y < b.y;
}

// Linux XP2 RVA 0x2cf6d00
void Analysis::MakeAndSortVerts(const Builder& b) {
    verts.reserve(b.map.GetPlotCount());
    for (Id i = 0; i < b.map.GetPlotCount(); ++i)
        if (b.impassable(i) || b.water(i)) verts.push_back(b.map.GetPlot(i)->GetLocation());
    std::stable_sort(verts.begin(), verts.end(), VertOrderLeft);
    for (auto& p : verts) p.x = Hexspace::PlotXToX(p);
}

// Linux XP2 RVA 0x2cf6e50
void Analysis::MakeRegions() {
    Id extra = verts.size() % 3;
    regions.reserve(verts.size() / 3 + (extra != 0));
    for (Id i = 0; i < verts.size();) {
        bool pair = (extra == 1 && i == 0) || i + 3 > verts.size();
        regions.emplace_back(verts, i, i + 1, pair ? -1 : Int(i + 2));
        i += pair ? 2 : 3;
    }
}

// Linux XP2 RVA 0x2cf78f0
void Analysis::MergeRegionSinglePass(std::vector<MergeRegion>& work) {
    work.clear();
    work.reserve(regions.size() / 2 + 1);
    for (Id i = 0; i < regions.size(); i += 2) {
        if (i + 1 < regions.size()) work.emplace_back(verts, regions[i], regions[i + 1]);
        else work.push_back(std::move(regions[i]));
    }
    work.swap(regions);
}

// Linux XP2 RVA 0x2cf6f80
void Analysis::MergeRegions() {
    std::vector<MergeRegion> work;
    while (regions.size() > 1) MergeRegionSinglePass(work);
}

// Linux XP2 RVA 0x2cf7000
void Analysis::PruneInterior() { regions.at(0).PruneUnitFaces(verts); }

// Linux XP2 RVA 0x2cf5610
void Analysis::AnalyzeWholeMap(const Builder* b) {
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
    a = a - d;
    b = b - d;
    c = c - d;
    const Int x = projected(a), y = projected(b), z = projected(c);
    return (x * b.y) * w + (y * c.y) * u + (z * a.y) * v
           - x * v * c.y - y * w * a.y - z * u * b.y > 0;
}

// Linux XP2 RVA 0x2cf1030
MergeRegion::MergeRegion(Verts v, Int a, Int b, Int c) : vertices(&v) {
    indices.push_back(a);
    if (b > 0) indices.push_back(b);
    if (c > 0) indices.push_back(c);
    if (indices.size() > 1) edges.push_back({0, 1});
    if (indices.size() == 3) {
        if (Analysis::orientation(v[a], v[b], v[c])) {
            edges.push_back({2, 0});
            triangles.push_back({{0, 1, 2}});
        }
        edges.push_back({1, 2});
    }
}

// Linux XP2 RVA 0x2cf2580
bool MergeRegion::MakeTriangle(Verts v, MergeRegion& left, MergeRegion& right) {
    const auto [l, r] = bridges.back();
    PlotCoord a = v[left.indices[l]], b = v[right.indices[r]];
    auto candidate = [&](MergeRegion& part, bool is_left) {
        const Int end = is_left ? l : r;
        // Only incident edges are queried. Visit their other ends in vertex order.
        std::vector<Int> neighbors;
        for (auto [i, j] : part.edges) {
            if (i == end) neighbors.push_back(j);
            if (j == end) neighbors.push_back(i);
        }
        std::ranges::sort(neighbors);
        auto pos = [&](Int i) { return v[part.indices[i]]; };
        for (;;) {
            Int best = -1, second = -1;
            float first_dot = 0, second_dot = 0;
            for (auto i : neighbors) {
                auto p = pos(i);
                if (Analysis::orientation(a, b, p) != 2) continue;
                auto delta = is_left ? a - p : p - b;
                float dot = HexDotProduct(a - b, delta) / std::sqrt(HexMagnitudeSq(delta));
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
            if (second == -1 || !IsInCircle(a, b, pos(best), pos(second))) return best;
            std::erase(neighbors, best);
            auto edge = std::ranges::find_if(part.edges, [&](Edge e) {
                return (e.a == end && e.b == best) || (e.b == end && e.a == best);
            });
            Int index = edge - part.edges.begin();
            std::erase_if(part.triangles, [&](const auto& t) { return has(t.edges, index); });
            std::erase_if(joining, [&](const auto& t) { return t.left == is_left && t.edge == index; });
            for (auto& t : part.triangles)
                for (auto& i : t.edges) if (i >= index) --i;
            for (auto& t : joining) if (t.left == is_left && t.edge >= index) --t.edge;
            part.edges.erase(edge);
        }
    };
    const Int y = candidate(right, false), x = candidate(left, true);
    if (x == -1 && y == -1) return false;
    bool use_left = y == -1 || (x != -1 && IsInCircle(a, b, v[right.indices[y]], v[left.indices[x]]));
    auto& part = use_left ? left : right;
    Int end = use_left ? l : r, chosen = use_left ? x : y;
    Int index = -1;
    for (Id i = 0; i < part.edges.size(); ++i) {
        auto [p, q] = part.edges[i];
        if ((p == end && q == chosen) || (q == end && p == chosen)) index = i;
    }
    Int prev = Int(bridges.size()) - 1;
    bridges.push_back(use_left ? Edge{x, r} : Edge{l, y});
    joining.push_back({use_left, index, use_left ? prev : prev + 1, use_left ? prev + 1 : prev});
    return true;
}

// Linux XP2 RVA 0x2cf1ab0
MergeRegion::MergeRegion(Verts v, MergeRegion& left, MergeRegion& right) : vertices(&v) {
    auto lower = [&](Int i, Int j) {
        return std::tie(v[i].y, v[i].x) < std::tie(v[j].y, v[j].x);
    };
    auto l = left.indices, r = right.indices;
    std::stable_sort(l.begin(), l.end(), lower);
    std::stable_sort(r.begin(), r.end(), lower);
    for (Id i = 0, j = 0; i < l.size() && j < r.size();) {
        auto crosses = [&](const MergeRegion& part) {
            for (auto [p, q] : part.edges)
                if (Analysis::intersects(v[l[i]], v[r[j]], v[part.indices[p]], v[part.indices[q]]))
                    return true;
            return false;
        };
        if (!crosses(left) && !crosses(right)) {
            auto local = [](const auto& entries, Int x) {
                return Int(std::ranges::find(entries, x) - entries.begin());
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
    const Int offset = indices.size(), first = edges.size(), last = first + bridges.size();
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
            auto d = HexMagnitudeSq(v[a] - v[b]);
            if (d == 3.f) continue;
            if (long_edge || d != 9.f) return false;
            long_edge = true;
        }
        return true;
    });
}

// Linux XP2 RVA 0x2cf4be0
bool MergeRegion::GetVerts(Verts v, Id face, PlotCoord& a, PlotCoord& b, PlotCoord& c) const {
    if (face >= triangles.size()) return false;
    const auto& e = triangles[face].edges;
    auto [i, j] = edges[e[0]];
    auto [k, m] = edges[e[1]];
    a = v[indices[i]];
    b = v[indices[j]];
    c = v[indices[k == i || k == j ? m : k]];
    return true;
}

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
        auto p = b - a, q = c - b, r = a - c;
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
    if (!CircumCircleStd(a - offset, b - offset, c - offset, out, radius)) return false;
    out.x += offset.x * unit;
    out.y += offset.y * unit;
    return true;
}

// Linux XP2 RVA 0x2cf3e70
void MergeRegion::CreateDualGraph(Verts v, bool ranged, std::vector<RegionCell>& graph) {
    graph.reserve(triangles.size());
    auto circle = ranged ? CircumCircleRanged : CircumCircleStd;
    for (Id i = 0; i < triangles.size(); ++i) {
        PlotCoord a, b, c;
        GetVerts(v, i, a, b, c);
        Center center;
        Int radius;
        if (!circle(a, b, c, center, radius)) continue;
        auto& face = triangles[i];
        // The strict center coincidence threshold of 0.001 converts to Q8 zero.
        face.cell = graph.size();
        auto& cell = graph.emplace_back();
        cell.Set(center, radius, i);
        for (Id j = 0; j < i; ++j) {
            auto& other = triangles[j];
            for (auto k : other.edges) {
                auto e = edges[k];
                if (HexMagnitudeSq(v[indices[e.a]] - v[indices[e.b]]) == 3.f) continue;
                if (!has(face.edges, k)) continue;
                if (other.cell != none && other.cell != face.cell) {
                    cell.LinkTo(other.cell);
                    graph[other.cell].LinkTo(face.cell);
                }
                break;
            }
        }
    }
}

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

// Linux XP2 RVA 0x2cf7b60
void Analysis::SetRadii(const Builder& b) {
    for (auto& cell : graph) {
        Center offset;
        auto base = CoordToPlot(cell.Center(), offset, true);
        for (Int x = 0; x <= (cell.Radius() >> 8); ++x) {
            for (Int y = 0; y <= (cell.Radius() >> 8); ++y) {
                const Int range = (cell.Radius() + 255) >> 8;
                for (Int dx : {x, -x}) {
                    for (Int dy : {y, -y}) {
                        auto* p = b.map.GetPlotFromDeltaWithRangeCheck(base, dx, dy, range);
                        if (p && (b.impassable(p->index) || b.water(p->index)))
                            cell.ChangeRadius(GetDistToCell(p->GetLocation(), base, offset));
                    }
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2cf4330
Int Cross(Center a, PlotCoord b) { return projected(a) * b.y - projected(b) * a.y; }

// Linux XP2 RVA 0x2cf4400
Int Cross(PlotCoord a, PlotCoord b) { return (projected(a) * b.y - projected(b) * a.y) * unit; }

// Linux XP2 RVA 0x2cf4440
Id MergeRegion::FindTriangleContainingPoint(Verts v, Center p, PlotCoord& start, PlotCoord& end) const {
    for (Id i = 0; i < triangles.size(); ++i) {
        PlotCoord a, b, c;
        GetVerts(v, i, a, b, c);
        auto u = b - a, w = c - a;
        Int d = Cross(u, w);
        Int x = divide(Cross(p, w) - Cross(a, w), d);
        Int y = divide(Cross(a, u) - Cross(p, u), d);
        if (x < 0 || y < 0 || x + y > unit) continue;

        Int best = -unit;
        auto closest = [&](PlotCoord from, PlotCoord to, PlotCoord first) {
            Center delta{p.x - from.x * unit, p.y - from.y * unit};
            auto edge = to - from;
            Int h = divide(std::abs(Cross(delta, edge)), fixed(std::sqrt(HexMagnitudeSq(edge))));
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
    return none;
}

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

// Linux XP2 RVA 0x2cf53a0
Analysis::Line::Line(const Builder& b, const Map::Plot& p, const Map::Plot& q, Id area, Id landmass)
    : start(p.GetLocation()), end(q.GetLocation()), area(area), landmass(landmass),
      start_area(b.area(p.index)), end_area(b.area(q.index)) {}

// Linux XP2 RVA 0x2d00690
bool Analysis::Line::operator==(const Line& line) const { return start == line.start && end == line.end; }

// Linux XP2 RVA 0x2cf5410
bool Analysis::Chain::InChain(const Line* line) const {
    for (const auto& branch : branches) if (has(branch, line)) return true;
    return false;
}

// Linux XP2 RVA 0x2cf8d40
void Analysis::MarkMapCells(const Builder& b, PlotCoord a, PlotCoord z) {
    PlotCoord first = a, last = z;
    if (std::tie(first.x, first.y) > std::tie(last.x, last.y)) std::swap(first, last);
    auto d = last - first;
    Int n = Hexspace::Distance(d.x, d.y);
    Id area = none, landmass = none;
    bool valid = true;
    if (n) {
        Cube p{float(first.x), float(first.y), float(-first.x - first.y)};
        Cube delta{float(d.x) / n, float(d.y) / n, 0};
        for (Int i = 0; i < n; ++i) {
            auto tile = grid(HexVecIterate(p, delta));
            if (tile != grid(first) && tile != grid(last)) {
                auto index = b.map.GetPlot(tile)->index;
                Id id = b.area(index);
                if (area == none) {
                    area = id;
                    landmass = b.land.builder.game.plots.at(index).landmass;
                } else if (area != id) valid = false;
            }
            if (!has(points, tile)) points.push_back(tile);
        }
    }
    if (!valid) return;
    Line line{b, *b.map.GetPlot(grid(a)), *b.map.GetPlot(grid(z)), area, landmass};
    if (!has(lines, line)) lines.push_back(line);
}

// Linux XP2 RVA 0x2cf72f0
void Analysis::IdentifyChokePoints(const Builder& b) {
    for (auto& cell : graph) {
        if (!cell.IsChokePoint()) continue;
        const auto& region = regions.at(0);
        std::array<PlotCoord, 3> v;
        auto face = region.FindTriangleContainingPoint(verts, cell.Center(), v[0], v[1]);
        if (!region.GetVerts(verts, face, v[0], v[1], v[2])) continue;
        Int best = -1;
        PlotCoord start{}, end{};
        for (auto pair : cell.pairs) {
            for (auto i : pair) {
                auto pos = graph.at(i).Center();
                for (unsigned j = 0; j < 3; ++j) {
                    auto p = v[j], q = v[(j + 1) % 3];
                    if (!regions::intersects(cell.Center(), pos, p, q)) continue;
                    Int d = GetHexDistToCellSq(p, q, {}) >> 8;
                    if (d >= 2 && (best < 0 || d < best)) {
                        start = p;
                        end = q;
                        best = d;
                    }
                    break;
                }
                if (best >= 0 && !(cell.IsRegion() && pos == cell.Center())) continue;
                Int nearest = -unit;
                for (unsigned j = 0; j < 3; ++j) {
                    auto p = v[j], q = v[(j + 1) % 3];
                    Int d = DistToLineSq(p, q, cell.Center());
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

} // namespace c6::regions

#if 0 // XP2 scaffold
// GameCore::Map::MapAnalysis
// XP2 pending 0x2cf5560
c6::regions::Analysis::~Analysis() {
    throw "TODO: reconstruct 0x2cf5560";
}
// XP2 pending 0x2cf7a30
void c6::regions::Analysis::LogRegions() {
    throw "TODO: reconstruct 0x2cf7a30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::MapAnalysis::ChokePointChain
// XP2 pending 0x2cfebe0
c6::regions::Analysis::Chain::~Chain() {
    throw "TODO: reconstruct 0x2cfebe0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::MapAnalysis::ChokePointLine
// XP2 pending 0x2d006d0
c6::regions::Analysis::Line::Line(const GameCore::Map::MapAnalysis::ChokePointLine &) {
    throw "TODO: reconstruct 0x2d006d0";
}
// XP2 pending 0x2d00840
c6::regions::Analysis::Line::Line(GameCore::Map::MapAnalysis::ChokePointLine &&) {
    throw "TODO: reconstruct 0x2d00840";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::MergeRegion
// XP2 pending 0x2cfc370
c6::regions::MergeRegion::~MergeRegion() {
    throw "TODO: reconstruct 0x2cfc370";
}
// XP2 pending 0x2cf3c50
void c6::regions::MergeRegion::LogRegion() {
    throw "TODO: reconstruct 0x2cf3c50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::RegionCell
// XP2 pending 0x2cf4d90
c6::regions::RegionCell::~RegionCell() {
    throw "TODO: reconstruct 0x2cf4d90";
}
// XP2 pending 0x2cf4ec0
void c6::regions::RegionCell::Log(GameCore::Interfaces::ILogFile1 * log) {
    throw "TODO: reconstruct 0x2cf4ec0";
}
#endif // XP2 scaffold
