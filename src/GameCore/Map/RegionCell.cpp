#include <EASTL/fixed_string.h>
#include "FixedPointT.inl"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Map/MapAnalysis.hpp"
#include "GameCore/Map/Region/RegionSplitter.hpp"
#include "GameCore/Map/RegionCell.hpp"
#include "GameCore/TPlotCoord2.inl"
#include "GameCore/Map/Functions.hpp"
#include "String/Buffer.inl"
#include "au/GameCore/Map/RegionCell.cpp.h"

// Emitted first, so that the compiler knows it cannot throw.
template FixedPointT<8>::FixedPointT(int);

namespace GameCore::Map {



} // namespace GameCore::Map

namespace GameCore::Map {



} // namespace GameCore::Map

namespace GameCore::Map {























} // namespace GameCore::Map

namespace GameCore::Map {



// Linux XP2 RVA 0x2cf4e50
GameCore::Map::RegionCell & RegionCell::operator=(GameCore::Map::RegionCell && rhs) {
    if (this == &rhs) return *this;
    m_hexCoord = rhs.m_hexCoord;
    m_radius = rhs.m_radius;
    m_regionFaces = std::move(rhs.m_regionFaces);
    m_linkedCells = std::move(rhs.m_linkedCells);
    m_chokePointCells = std::move(rhs.m_chokePointCells);
    m_isRegion = rhs.m_isRegion;
    m_isChokePoint = rhs.m_isChokePoint;
    m_hasBeenPruned = rhs.m_hasBeenPruned;
    return *this;
}

// Linux XP2 RVA 0x2cf4ec0
void RegionCell::Log(Interfaces::ILogFile1* log) {
    if (!log || !log->IsEnabled()) return;
    ::String::Buffer<128, ::String::ASCII> text;
    eastl::fixed_string<char, 512, true> links;
    eastl::fixed_string<char, 512, true> chokePoints;
    for (const int cell : m_linkedCells) {
        text.Format("%d: ", cell);
        links.append(text.c_str(), text.GetLength());
    }
    FloatCoord delta;
    PlotCoord plot = CoordToPlot(m_hexCoord, delta, false);
    const FixedPoint y = delta.y + FixedPoint(plot.y);
    const FixedPoint x = delta.x + FixedPoint(plot.x);
    for (uint i = 0; i < m_chokePointCells.size(); i += 2) {
        text.Format("%d-%d: ", m_chokePointCells[i], m_chokePointCells[i + 1]);
        chokePoints.append(text.c_str(), text.GetLength());
    }
    char* region = "";
    if (m_isRegion) region = "REGION";
    char* choke = "";
    if (m_isChokePoint) choke = "CHOKE";
    log->Message(", %3.2f:%3.2f, %3.2f, %s, %s, %s, %s", x.AsFloat(), y.AsFloat(), m_radius.AsFloat(), links.c_str(),
                 region, choke, chokePoints.c_str());
}



// Linux XP2 RVA 0x2cf5270
void RegionCell::RemoveLink(int link) {
    for (auto it = m_linkedCells.begin(); it != m_linkedCells.end();) {
        if (*it == link) {
            it = m_linkedCells.erase(it);
        } else {
            if (*it > link) --*it;
            ++it;
        }
    }
    for (uint i = 0; i < m_chokePointCells.size();) {
        if (m_chokePointCells[i] == link || m_chokePointCells[i + 1] == link) {
            m_chokePointCells.erase(m_chokePointCells.begin() + (i + 1));
            m_chokePointCells.erase(m_chokePointCells.begin() + i);
        } else {
            if (m_chokePointCells[i] > link) --m_chokePointCells[i];
            if (m_chokePointCells[i + 1] > link) --m_chokePointCells[i + 1];
            i += 2;
        }
    }
}







} // namespace GameCore::Map

namespace GameCore::Map {

RegionCell::RegionCell(GameCore::Map::RegionCell && other)
    : m_radius(0.0f), m_isRegion(false), m_isChokePoint(false), m_hasBeenPruned(false) {
    *this = std::move(other);
}

} // namespace GameCore::Map
