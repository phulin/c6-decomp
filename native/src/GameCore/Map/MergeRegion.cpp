#include "GameCore/Map/MergeRegion.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x2cf37d0
MergeRegion::MergeRegion(GameCore::Map::MergeRegion && rhs) : m_pVerts(rhs.m_pVerts) {
    *this = std::move(rhs);
}

// Linux XP2 RVA 0x2cf3890
GameCore::Map::MergeRegion & MergeRegion::operator=(GameCore::Map::MergeRegion && rhs) {
    if (this == &rhs) return *this;
    m_pVerts = rhs.m_pVerts;
    m_vertIndices = std::move(rhs.m_vertIndices);
    m_edges = std::move(rhs.m_edges);
    m_triangles = std::move(rhs.m_triangles);
    m_lrEdges = std::move(rhs.m_lrEdges);
    m_lrTris = std::move(rhs.m_lrTris);
    return *this;
}

} // namespace GameCore::Map
