#pragma once
#include "GameCore/Map/MergeRegion.hpp"
#include "FixedPointT.inl"
#include "GameCore/TPlotCoord2.inl"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/CircumCircleFuncPtr.hpp"
#include "GameCore/Map/MapAnalysis.hpp"
#include "GameCore/Map/RegionCell.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Hexspace/Functions.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
namespace GameCore::Map {
inline bool MergeRegion::GetVerts(uint tri, GameCore::PlotCoord & endPointA,
                           GameCore::PlotCoord & endPointB, GameCore::PlotCoord & endPointC) {
    if (m_triangles.size() >= tri) {
        const int a = m_edges[m_triangles[tri].edges[0]].verts[0];
        const int b = m_edges[m_triangles[tri].edges[0]].verts[1];
        int c = m_edges[m_triangles[tri].edges[1]].verts[0];
        if (c == a || c == b) c = m_edges[m_triangles[tri].edges[1]].verts[1];
        endPointA = m_pVerts->at(m_vertIndices[a]);
        endPointB = m_pVerts->at(m_vertIndices[b]);
        endPointC = m_pVerts->at(m_vertIndices[c]);
        return true;
    }
    return false;
}
}
