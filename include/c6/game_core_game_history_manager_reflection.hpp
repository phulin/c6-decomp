#pragma once

#if 0 // XP2 scaffold
// GameCore::GameHistoryManager::Reflection::Moment1
namespace GameCore::GameHistoryManager::Reflection {
struct Moment1 {
public:
    // XP2 declaration 0x275e530
    ~Moment1();
    // XP2 declaration 0x275e840
    GameCore::GameHistoryManager::Reflection::Moment1 & operator=(const GameCore::GameHistoryManager::Reflection::Moment1 &);
    // XP2 declaration 0x275e980
    Moment1(const GameCore::GameHistoryManager::Reflection::Moment1 &);
    // XP2 declaration 0x275eed0
    Moment1(GameCore::GameHistoryManager::Reflection::Moment1 &&);
    // XP2 declaration 0x275f3e0
    GameCore::GameHistoryManager::Reflection::Moment1 & operator=(GameCore::GameHistoryManager::Reflection::Moment1 &&);
    // XP2 declaration 0x275f580
    Moment1();
    GameCore::MomentTypes m_eTypeHash;  // offset 0x0
    GameCore::PlayerTypes m_eActingPlayerID;  // offset 0x4
    GameCore::PlotCoord m_kActionPlot;  // offset 0x8
    int m_iTurn;  // offset 0x10
    GameCore::EraTypes m_eGameEra;  // offset 0x14
    int m_iID;  // offset 0x18
    int m_iEraScore;  // offset 0x1c
    bool m_bHasEverBeenCommemorated;  // offset 0x20
    eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator> m_vExtraData;  // offset 0x28
    String::Basic m_kInstanceDescription;  // offset 0x48
    // XP2 declaration 0x275ec40
    bool operator==(const GameCore::GameHistoryManager::Reflection::Moment1 & rhs) const;
    // XP2 declaration 0x275e360
    bool operator!=(const GameCore::GameHistoryManager::Reflection::Moment1 & rhs) const;
};
}
#endif // XP2 scaffold
