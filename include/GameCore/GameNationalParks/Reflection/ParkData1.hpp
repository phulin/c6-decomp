#pragma once

#include "GameCore/NationalParkID.hpp"
#include "XP2/Types.hpp"

#include <EASTL/vector.h>

namespace GameCore::GameNationalParks::Reflection {

class ParkData1 {
public:
    // Linux XP2 RVA 0x2764940
    ~ParkData1() = default;
    // Linux XP2 RVA 0x2764ad0
    GameCore::GameNationalParks::Reflection::ParkData1 & operator=(const GameCore::GameNationalParks::Reflection::ParkData1 &) = default;
    // Linux XP2 RVA 0x2764c20
    ParkData1(const GameCore::GameNationalParks::Reflection::ParkData1 &) = default;
    // Linux XP2 RVA 0x2764cb0
    ParkData1() = default;
    // Linux XP2 RVA 0x27650c0
    ParkData1(GameCore::GameNationalParks::Reflection::ParkData1 &&) noexcept = default;
    // Linux XP2 RVA 0x27651a0
    GameCore::GameNationalParks::Reflection::ParkData1 & operator=(GameCore::GameNationalParks::Reflection::ParkData1 &&) noexcept = default;

    GameCore::PlayerTypes m_eFounder;  // 0x0
    int m_iTurnFounded;  // 0x4
    eastl::vector<int> m_aPlotIndices{};  // 0x8
    GameCore::NationalParkID m_kID{};  // 0x28
    String::Basic m_szName{};  // 0x30
};

// XP2 DWARF size is 0x38 (32-byte native eastl::vector vs 24-byte host EASTL 3.27.01).
static_assert(sizeof(ParkData1) == 0x8 + sizeof(eastl::vector<int>) + sizeof(GameCore::NationalParkID) + sizeof(String::Basic));

} // namespace GameCore::GameNationalParks::Reflection
