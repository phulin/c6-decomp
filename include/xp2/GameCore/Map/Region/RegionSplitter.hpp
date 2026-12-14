#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map::Region {

class RegionSplitter {
public:
    class ContinentData;
    class MarkData;
    // XP2 declaration 0x2d07140
    ~RegionSplitter();
private:
    GameCore::Map::Instance * m_pMap;  // 0x0
    xp2::Type<"GameCore::Map::Region::RegionSplitter::DynamicMarkGrid"> m_kTerrainGrid;  // 0x8
    xp2::Type<"GameCore::Map::Region::RegionSplitter::DynamicMarkGrid"> m_kTempGridA;  // 0x30
    xp2::Type<"GameCore::Map::Region::RegionSplitter::DynamicMarkGrid"> m_kTempGridB;  // 0x58
    xp2::Type<"Types::DynamicArray<HEXVec_i, Platform::HeapAllocator<0, 0>, false>"> m_aStack;  // 0x80
};

class RegionSplitter::ContinentData {
public:
    // XP2 declaration 0x2d07cd0
    ContinentData();
    // XP2 declaration 0x2d08ab0
    ContinentData(const RegionSplitter::ContinentData &);
    // XP2 declaration 0x2d08b30
    ContinentData(RegionSplitter::ContinentData &&);
private:
    unsigned int nPlots;  // 0x0
    xp2::Type<"HEXVec_i"> hiSingularPoint;  // 0x4
};

class RegionSplitter::MarkData {
public:
    // XP2 declaration 0x2d075e0
    MarkData();
    // XP2 declaration 0x2d090a0
    MarkData(uint8_t m);
private:
    uint8_t mMark;  // 0x0
};

} // namespace xp2::GameCore::Map::Region
