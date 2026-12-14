#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map {

class SparseComponentIDGrid {
public:
    // XP2 declaration 0x2a4db70
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x2a4de10
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2a4df00
    SparseComponentIDGrid();
    // XP2 declaration 0x2a4df90
    ~SparseComponentIDGrid();
    // XP2 declaration 0x2a4e0c0
    GameCore::Map::ComponentIDFixedVector * Add(int iX, int iY);
private:
    unsigned int m_uiWidth;  // 0x0
    unsigned int m_uiHeight;  // 0x4
    unsigned int m_uiMaxIndex;  // 0x8
    unsigned int m_uiNumAllocated;  // 0xc
    GameCore::Map::ComponentIDFixedVector ** m_paEntries;  // 0x10
    GameCore::Map::ComponentIDFixedVectorAllocator * m_pkAllocator;  // 0x18
};

} // namespace xp2::GameCore::Map
