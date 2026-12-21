#include "FixedPointT.inl"
#include "GameCore/TPlotCoord2.inl"
#include "GameCore/Map/Region/RegionSplitter.hpp"
#include "GameCore/Map/MapAnalysis.hpp"
#include "GameCore/Map/Plot/Instance.hpp"

// Linux XP2 RVA 0x2cf55b0
void GameCore::Map::MapAnalysis::Initialize() {
    this->m_isInitialized = true;
}

namespace GameCore::Map {

// Linux XP2 RVA 0x2cf54a0
MapAnalysis::MapAnalysis() : m_isInitialized(false) {}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2d07170
const eastl::vector<GameCore::PlotCoord, eastl::allocator> & MapAnalysis::GetChokePoints() {
    return m_chokePoints;
}

// Linux XP2 RVA 0x2d063a0
const eastl::vector<GameCore::Map::MapAnalysis::ChokePointLine, eastl::allocator> & MapAnalysis::GetChokePointLines() {
    return m_storedChokePoints;
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2cf5560
MapAnalysis::~MapAnalysis() = default;

// Linux XP2 RVA 0x2cf55c0
void MapAnalysis::Uninitialize() {
    m_isInitialized = false;
    m_verts.clear();
    m_regions.clear();
    m_chokePoints.clear();
    m_storedChokePoints.clear();
    m_chokePointChains.clear();
    m_graph.clear();
}

// Linux XP2 RVA 0x2cf99a0
void MapAnalysis::RemoveGraphCell(int i) {
    for (auto& cell : m_graph) cell.RemoveLink(i);
    m_graph.erase(m_graph.begin() + i);
}

// Linux XP2 RVA 0x2cf7b00
void MapAnalysis::PruneOrphans() {
    for (uint i = 0; i < m_graph.size();)
        if (!m_graph[i].Order()) RemoveGraphCell(i);
        else ++i;
}

// Linux XP2 RVA 0x2cf8740
void MapAnalysis::CleanGraph() {
    for (uint i = 0; i < m_graph.size();)
        if (!m_graph[i].IsRegion() && !m_graph[i].IsChokePoint()) RemoveGraphCell(i);
        else ++i;
}

// Linux XP2 RVA 0x2cf6e50
void MapAnalysis::MakeRegions() {
    const uint extra = m_verts.size() % 3;
    m_regions.reserve(m_verts.size() / 3 + (extra != 0));
    for (uint i = 0; i < m_verts.size();) {
        const bool pair = (extra == 1 && i == 0) || (extra && i + 3 > m_verts.size());
        m_regions.push_back(MergeRegion(m_verts, i, i + 1, pair ? -1 : int(i + 2)));
        i += pair ? 2 : 3;
    }
}

// Linux XP2 RVA 0x2cf7000
void MapAnalysis::PruneInterior() {
    m_regions[0].PruneUnitFaces();
    LogRegions();
}

// Linux XP2 RVA 0x2cf7ec0
bool MapAnalysis::PruneLeaves() {
    bool changed = false;
    for (uint i = 0; i < m_graph.size();) {
        const auto& cell = m_graph[i];
        if (cell.Order() == 1 && cell.Radius() < m_graph[cell.GetLink(0)].Radius()) {
            RemoveGraphCell(i);
            changed = true;
        } else {
            ++i;
        }
    }
    return changed;
}

// Linux XP2 RVA 0x2cf7fb0
bool MapAnalysis::PruneSmallRegions() {
    bool changed = false;
    for (uint i = 0; i < m_graph.size();) {
        const auto& cell = m_graph[i];
        if (cell.Order() == 1 && cell.Radius() < FixedPoint(1.5f)) {
            RemoveGraphCell(i);
            changed = true;
        } else {
            ++i;
        }
    }
    return changed;
}

// Linux XP2 RVA 0x2cf8080
void MapAnalysis::MarkRegions() {
    for (auto& cell : m_graph) {
        if (cell.Order() != 2) {
            cell.MakeRegionNode();
            continue;
        }
        const auto limit = cell.Radius() * cell.Radius() * FixedPoint(3);
        if (!(limit > FixedPoint(12.0f))) continue;
        bool covered = false;
        for (const auto& other : m_graph) {
            FloatCoord delta;
            delta.x = cell.Center().x - other.Center().x;
            delta.y = cell.Center().y - other.Center().y;
            const auto distance = (delta.x + delta.y / FixedPoint(2)) *
                                  (delta.x + delta.y / FixedPoint(2)) * FixedPoint(3) +
                                  delta.y * delta.y * FixedPoint(2.25f);
            if (distance > FixedPoint(0.0f) && distance <= limit && other.Radius() >= cell.Radius()) {
                covered = true;
                break;
            }
        }
        if (!covered) cell.MakeRegionNode();
    }
}

// Linux XP2 RVA 0x2cf83d0
void MapAnalysis::FindChokePoints() {
    const int size = m_graph.size();
    for (int i = 0; i < size; ++i) {
        if (!m_graph[i].IsRegion()) continue;
        const uint order = m_graph[i].Order();
        for (uint j = 0; j < order; ++j) {
            auto radius = m_graph[i].Radius();
            int previous = i, minimum = i, next = m_graph[i].GetLink(j);
            while (!m_graph[next].IsRegion()) {
                if (m_graph[next].Radius() <= radius) {
                    radius = m_graph[next].Radius();
                    minimum = next;
                }
                const int outgoing = m_graph[next].GetLink(m_graph[next].GetLink(0) == previous);
                previous = next;
                next = outgoing;
            }
            if (m_graph[next].Radius() < radius) {
                radius = m_graph[next].Radius();
                minimum = next;
            }
            if (next <= i) continue;
            m_graph[minimum].MakeChokePoint(i, next);
            for (int end : {i, next}) {
                uint k = 0;
                while (k < m_graph[end].Order() && m_graph[end].GetLink(k) != minimum) ++k;
                if (k != m_graph[end].Order() || minimum == end) continue;
                if (end == i) {
                    m_graph[minimum].LinkTo(end);
                    m_graph[end].LinkTo(minimum);
                } else {
                    m_graph[end].LinkTo(minimum);
                    m_graph[minimum].LinkTo(end);
                }
            }
        }
    }
}

} // namespace GameCore::Map
