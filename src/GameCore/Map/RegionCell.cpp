#include <EASTL/fixed_string.h>
#include "FixedPointT.inl"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Map/MapAnalysis.hpp"
#include "GameCore/Map/Region/RegionSplitter.hpp"
#include "GameCore/Map/RegionCell.hpp"
#include "GameCore/TPlotCoord2.inl"
#include "GameCore/Map/Functions.hpp"
#include "String/Buffer.inl"

// Emitted first, so that the compiler knows it cannot throw.
template FixedPointT<8>::FixedPointT(int);

namespace GameCore::Map {

// Linux XP2 RVA 0x2cf4dc0
RegionCell::RegionCell(GameCore::Map::RegionCell && other)
    : m_radius(0.0f), m_isRegion(false), m_isChokePoint(false), m_hasBeenPruned(false) {
    *this = std::move(other);
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2cf4d20
RegionCell::RegionCell()
    : m_radius(0.0f), m_isRegion(false), m_isChokePoint(false), m_hasBeenPruned(false) {}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2cfbce0
const GameCore::Map::FloatCoord & RegionCell::Center() const {
    return m_hexCoord;
}

// Linux XP2 RVA 0x2cfc6d0
GameCore::FixedPoint RegionCell::Radius() const {
    return m_radius;
}

// Linux XP2 RVA 0x2cfbcf0
void RegionCell::AddFace(uint face) {
    m_regionFaces.push_back(static_cast<int>(face));
}

// Linux XP2 RVA 0x2cfbdf0
void RegionCell::LinkTo(uint cell) {
    m_linkedCells.push_back(static_cast<int>(cell));
}

// Linux XP2 RVA 0x2cfc6c0
uint RegionCell::Order() const {
    return m_linkedCells.size();
}

// Linux XP2 RVA 0x2cfc720
int RegionCell::GetLink(uint link) const {
    return m_linkedCells[link];
}

// Linux XP2 RVA 0x2cfc730
void RegionCell::MakeRegionNode() {
    m_isRegion = true;
}

// Linux XP2 RVA 0x2cfc500
bool RegionCell::IsRegion() const {
    return m_isRegion;
}

// Linux XP2 RVA 0x2cfc4f0
bool RegionCell::IsChokePoint() const {
    return m_isChokePoint;
}

// Linux XP2 RVA 0x2cfc790
void RegionCell::MarkPruned() {
    m_hasBeenPruned = true;
}

// Linux XP2 RVA 0x2cfc780
bool RegionCell::HasBeenPruned() const {
    return m_hasBeenPruned;
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2cf4d90
RegionCell::~RegionCell() = default;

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
    const FixedPoint x = delta.x + FixedPoint(plot.x);
    const FixedPoint y = delta.y + FixedPoint(plot.y);
    for (uint i = 0; i < m_chokePointCells.size(); i += 2) {
        text.Format("%d-%d: ", m_chokePointCells[i], m_chokePointCells[i + 1]);
        chokePoints.append(text.c_str(), text.GetLength());
    }
    const char* region = m_isRegion ? "REGION" : "";
    const char* choke = m_isChokePoint ? "CHOKE" : "";
    log->Message(", %3.2f:%3.2f, %3.2f, %s, %s, %s, %s", x.AsFloat(), y.AsFloat(), m_radius.AsFloat(), links.c_str(),
                 region, choke, chokePoints.c_str());
}

// Linux XP2 RVA 0x2cf51c0
void RegionCell::ChangeChokePoint(int from, int to) {
    for (uint i = 0; i < m_chokePointCells.size(); i += 2) {
        if (m_chokePointCells[i] == from && m_chokePointCells[i + 1] != to) {
            m_chokePointCells[i] = to;
        }
        if (m_chokePointCells[i + 1] == from && m_chokePointCells[i] != to) {
            m_chokePointCells[i + 1] = to;
        }
    }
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

// Linux XP2 RVA 0x2cfc740
void RegionCell::MakeChokePoint(int regionA, int regionB) {
    m_isChokePoint = true;
    m_chokePointCells.push_back(regionA);
    m_chokePointCells.push_back(regionB);
}

// Linux XP2 RVA 0x2cfc6f0
void RegionCell::ChangeRadius(GameCore::FixedPoint newRadius) {
    m_radius = m_radius < newRadius ? m_radius : newRadius;
}

// Linux XP2 RVA 0x2cfbda0
void RegionCell::Set(const GameCore::Map::FloatCoord& center, GameCore::FixedPoint radius, uint face) {
    m_hexCoord = center;
    m_radius = radius;
    m_regionFaces.push_back(static_cast<int>(face));
}

} // namespace GameCore::Map
