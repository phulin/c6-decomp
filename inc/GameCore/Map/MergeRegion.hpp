#pragma once

#include "Libraries.hpp"

namespace GameCore { struct PlotCoord; }

#include "GameCore/Map/FloatCoord.hpp"
#include "GameCore/Map/PlotList.hpp"
#include "GameCore/Map/RegionGraph.hpp"
#include "uint.hpp"

namespace GameCore::Map {

class MergeRegion {
    struct Edge;
    struct Tri;
    struct TempTri;
    struct Edge {
        int verts[2];
    };
    struct Tri {
        uint edges[3];
        int dualCell;
    };
    struct TempTri {
        uint edges[3];
        bool left[3];
        bool right[3];
    };
    const GameCore::Map::PlotList * m_pVerts;
    eastl::vector<int, eastl::allocator> m_vertIndices;
    eastl::vector<GameCore::Map::MergeRegion::Edge, eastl::allocator> m_edges;
    eastl::vector<GameCore::Map::MergeRegion::Tri, eastl::allocator> m_triangles;
    eastl::vector<GameCore::Map::MergeRegion::Edge, eastl::allocator> m_lrEdges;
    eastl::vector<GameCore::Map::MergeRegion::TempTri, eastl::allocator> m_lrTris;
public:
    // XP2 declaration 0x2cf1030
    MergeRegion(const GameCore::Map::PlotList & verts, int a, int b, int c);
    // XP2 declaration 0x2cf1ab0
    MergeRegion(const GameCore::Map::PlotList & verts, GameCore::Map::MergeRegion & left, GameCore::Map::MergeRegion & right);
    MergeRegion(const GameCore::Map::MergeRegion &);
    GameCore::Map::MergeRegion & operator=(const GameCore::Map::MergeRegion &);
    // XP2 declaration 0x2cf37d0
    MergeRegion(GameCore::Map::MergeRegion && rhs);
    // XP2 declaration 0x2cf3890
    GameCore::Map::MergeRegion & operator=(GameCore::Map::MergeRegion && rhs);
    // XP2 declaration 0x2cf3a80
    void PruneUnitFaces();
    // XP2 declaration 0x2cf3c50
    void LogRegion();
    // XP2 declaration 0x2cf3e70
    void CreateDualGraph(GameCore::Map::RegionGraph & graph);
    // XP2 declaration 0x2cf4440
    uint FindTriangleContainingPoint(const GameCore::Map::FloatCoord & point, GameCore::PlotCoord & endPointA, GameCore::PlotCoord & endPointB);
    // XP2 declaration 0x2cf4be0
    bool GetVerts(uint tri, GameCore::PlotCoord & endPointA, GameCore::PlotCoord & endPointB, GameCore::PlotCoord & endPointC);
private:
    // XP2 declaration 0x2cf2580
    bool MakeTriangle(GameCore::Map::MergeRegion & left, GameCore::Map::MergeRegion & right, eastl::fixed_vector<int, 16, true, eastl::allocator> & omitFromConsiderationScratch);
};

} // namespace GameCore::Map
