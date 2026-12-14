#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::GameNationalParks::Reflection {

class ParkData1 {
public:
    // XP2 declaration 0x2764940
    ~ParkData1();
    // XP2 declaration 0x2764ad0
    GameCore::GameNationalParks::Reflection::ParkData1 & operator=(const GameCore::GameNationalParks::Reflection::ParkData1 &);
    // XP2 declaration 0x2764c20
    ParkData1(const GameCore::GameNationalParks::Reflection::ParkData1 &);
    // XP2 declaration 0x2764cb0
    ParkData1();
    // XP2 declaration 0x27650c0
    ParkData1(GameCore::GameNationalParks::Reflection::ParkData1 &&);
    // XP2 declaration 0x27651a0
    GameCore::GameNationalParks::Reflection::ParkData1 & operator=(GameCore::GameNationalParks::Reflection::ParkData1 &&);
private:
    GameCore::PlayerTypes m_eFounder;  // 0x0
    int m_iTurnFounded;  // 0x4
    xp2::Type<"eastl::vector<int, eastl::allocator>"> m_aPlotIndices;  // 0x8
    xp2::Type<"GameCore::NationalParkID"> m_kID;  // 0x28
    String::Basic m_szName;  // 0x30
};

} // namespace xp2::GameCore::GameNationalParks::Reflection
