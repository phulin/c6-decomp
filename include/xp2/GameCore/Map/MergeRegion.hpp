#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map {

class MergeRegion {
public:
    // XP2 declaration 0x2cf3c50
    void LogRegion();
    // XP2 declaration 0x2cfc370
    ~MergeRegion();
private:
    const GameCore::Map::PlotList * m_pVerts;  // 0x0
    xp2::Type<"eastl::vector<int, eastl::allocator>"> m_vertIndices;  // 0x8
    xp2::Type<"eastl::vector<GameCore::Map::MergeRegion::Edge, eastl::allocator>"> m_edges;  // 0x28
    xp2::Type<"eastl::vector<GameCore::Map::MergeRegion::Tri, eastl::allocator>"> m_triangles;  // 0x48
    xp2::Type<"eastl::vector<GameCore::Map::MergeRegion::Edge, eastl::allocator>"> m_lrEdges;  // 0x68
    xp2::Type<"eastl::vector<GameCore::Map::MergeRegion::TempTri, eastl::allocator>"> m_lrTris;  // 0x88
};

} // namespace xp2::GameCore::Map
