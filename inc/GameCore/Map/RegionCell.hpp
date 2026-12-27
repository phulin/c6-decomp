#pragma once

#include "Libraries.hpp"

namespace GameCore::Interfaces { class ILogFile1; }
namespace GameCore::Map { class MapAnalysis; }

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/Map/FloatCoord.hpp"
#include "GameCore/TPlotCoord2.hpp"
#include "uint.hpp"

namespace GameCore::Map {

class RegionCell {
    friend class MapAnalysis;
    GameCore::Map::FloatCoord m_hexCoord;
    GameCore::FixedPoint m_radius;
    eastl::vector<int, eastl::allocator> m_regionFaces;
    eastl::vector<int, eastl::allocator> m_linkedCells;
    eastl::vector<int, eastl::allocator> m_chokePointCells;
    bool m_isRegion;
    bool m_isChokePoint;
    bool m_hasBeenPruned;
public:
    // XP2 declaration 0x2cf4d20
    RegionCell();
    // XP2 declaration 0x2cf4d90
    ~RegionCell() = default;
    RegionCell(const GameCore::Map::RegionCell &);
    GameCore::Map::RegionCell & operator=(const GameCore::Map::RegionCell &);
    // XP2 declaration 0x2cf4dc0
    RegionCell(GameCore::Map::RegionCell && rhs);
    // XP2 declaration 0x2cf4e50
    GameCore::Map::RegionCell & operator=(GameCore::Map::RegionCell && rhs);
    // XP2 declaration 0x2cfbce0
    const GameCore::Map::FloatCoord & Center() const;
    // XP2 declaration 0x2cfc6d0
    GameCore::FixedPoint Radius() const;
    // XP2 declaration 0x2cfbda0
    void Set(const GameCore::Map::FloatCoord & center, GameCore::FixedPoint radius, uint face);
    // XP2 declaration 0x2cfc6f0
    void ChangeRadius(GameCore::FixedPoint newRadius);
    // XP2 declaration 0x2cfbcf0
    void AddFace(uint face);
    // XP2 declaration 0x2cfbdf0
    void LinkTo(uint cell);
    // XP2 declaration 0x2cfc6c0
    uint Order() const;
    // XP2 declaration 0x2cfc720
    int GetLink(uint link) const;
    // XP2 declaration 0x2cf51c0
    void ChangeChokePoint(int from, int to);
    // XP2 declaration 0x2cf5270
    void RemoveLink(int link);
    // XP2 declaration 0x2cfc730
    void MakeRegionNode();
    // XP2 declaration 0x2cfc740
    void MakeChokePoint(int regionA, int regionB);
    // XP2 declaration 0x2cfc500
    bool IsRegion() const;
    // XP2 declaration 0x2cfc4f0
    bool IsChokePoint() const;
    // XP2 declaration 0x2cfc790
    void MarkPruned();
    // XP2 declaration 0x2cfc780
    bool HasBeenPruned() const;
    // XP2 declaration 0x2cf4ec0
    void Log(GameCore::Interfaces::ILogFile1 * log);
};

} // namespace GameCore::Map
