#pragma once

#if 0 // XP2 scaffold
// GameCore::GameNationalParks::Reflection::ParkData1
namespace GameCore::GameNationalParks::Reflection {
struct ParkData1 {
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
    GameCore::PlayerTypes m_eFounder;  // offset 0x0
    int m_iTurnFounded;  // offset 0x4
    eastl::vector<int, eastl::allocator> m_aPlotIndices;  // offset 0x8
    GameCore::NationalParkID m_kID;  // offset 0x28
    String::Basic m_szName;  // offset 0x30
    // No separate body
    bool operator==(const GameCore::GameNationalParks::Reflection::ParkData1 &) const;
};
}
#endif // XP2 scaffold
