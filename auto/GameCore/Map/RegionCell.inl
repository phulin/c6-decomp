#pragma once
#include "GameCore/Map/RegionCell.hpp"
namespace GameCore::Map {
inline RegionCell::RegionCell(GameCore::Map::RegionCell && other)
    : m_radius(0.0f), m_isRegion(false), m_isChokePoint(false), m_hasBeenPruned(false) {
    *this = std::move(other);
}
}
namespace GameCore::Map {
inline RegionCell::RegionCell()
    : m_radius(0.0f), m_isRegion(false), m_isChokePoint(false), m_hasBeenPruned(false) {}
}
namespace GameCore::Map {
inline const GameCore::Map::FloatCoord & RegionCell::Center() const {
    return m_hexCoord;
}
}
namespace GameCore::Map {
inline GameCore::FixedPoint RegionCell::Radius() const {
    return m_radius;
}
}
namespace GameCore::Map {
inline void RegionCell::AddFace(uint face) {
    m_regionFaces.push_back(static_cast<int>(face));
}
}
namespace GameCore::Map {
inline void RegionCell::LinkTo(uint cell) {
    m_linkedCells.push_back(static_cast<int>(cell));
}
}
namespace GameCore::Map {
inline uint RegionCell::Order() const {
    return m_linkedCells.size();
}
}
namespace GameCore::Map {
inline int RegionCell::GetLink(uint link) const {
    return m_linkedCells[link];
}
}
namespace GameCore::Map {
inline void RegionCell::MakeRegionNode() {
    m_isRegion = true;
}
}
namespace GameCore::Map {
inline bool RegionCell::IsRegion() const {
    return m_isRegion;
}
}
namespace GameCore::Map {
inline bool RegionCell::IsChokePoint() const {
    return m_isChokePoint;
}
}
namespace GameCore::Map {
inline void RegionCell::MarkPruned() {
    m_hasBeenPruned = true;
}
}
namespace GameCore::Map {
inline bool RegionCell::HasBeenPruned() const {
    return m_hasBeenPruned;
}
}
namespace GameCore::Map {
inline RegionCell::~RegionCell() = default;
}
namespace GameCore::Map {
inline void RegionCell::ChangeChokePoint(int from, int to) {
    for (uint i = 0; i < m_chokePointCells.size(); i += 2) {
        if (m_chokePointCells[i] == from && m_chokePointCells[i + 1] != to) {
            m_chokePointCells[i] = to;
        }
        if (m_chokePointCells[i + 1] == from && m_chokePointCells[i] != to) {
            m_chokePointCells[i + 1] = to;
        }
    }
}
}
namespace GameCore::Map {
inline void RegionCell::MakeChokePoint(int regionA, int regionB) {
    m_isChokePoint = true;
    m_chokePointCells.push_back(regionA);
    m_chokePointCells.push_back(regionB);
}
}
namespace GameCore::Map {
inline void RegionCell::ChangeRadius(GameCore::FixedPoint newRadius) {
    m_radius = m_radius < newRadius ? m_radius : newRadius;
}
}
namespace GameCore::Map {
inline void RegionCell::Set(const GameCore::Map::FloatCoord& center, GameCore::FixedPoint radius, uint face) {
    m_hexCoord = center;
    m_radius = radius;
    m_regionFaces.push_back(static_cast<int>(face));
}
}
