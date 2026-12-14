#pragma once

#include "xp2/types.hpp"

#include <EASTL/utility.h>
#include <EASTL/vector.h>

namespace GameCore::GameHistoryManager::Reflection {

class Moment1 {
public:
    // XP2 declaration 0x275e360
    bool operator!=(const GameCore::GameHistoryManager::Reflection::Moment1 & rhs) const;
    // XP2 declaration 0x275e530
    ~Moment1();
    // XP2 declaration 0x275e840
    GameCore::GameHistoryManager::Reflection::Moment1 & operator=(const GameCore::GameHistoryManager::Reflection::Moment1 &);
    // XP2 declaration 0x275e980
    Moment1(const GameCore::GameHistoryManager::Reflection::Moment1 &);
    // XP2 declaration 0x275ec40
    bool operator==(const GameCore::GameHistoryManager::Reflection::Moment1 & rhs) const;
    // XP2 declaration 0x275eed0
    Moment1(GameCore::GameHistoryManager::Reflection::Moment1 &&);
    // XP2 declaration 0x275f3e0
    GameCore::GameHistoryManager::Reflection::Moment1 & operator=(GameCore::GameHistoryManager::Reflection::Moment1 &&);
    // XP2 declaration 0x275f580
    Moment1();
private:
    GameCore::MomentTypes m_eTypeHash;  // 0x0
    GameCore::PlayerTypes m_eActingPlayerID;  // 0x4
    GameCore::PlotCoord m_kActionPlot;  // 0x8
    int m_iTurn;  // 0x10
    GameCore::EraTypes m_eGameEra;  // 0x14
    int m_iID;  // 0x18
    int m_iEraScore;  // 0x1c
    bool m_bHasEverBeenCommemorated;  // 0x20
    eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>> m_vExtraData;  // 0x28
    String::Basic m_kInstanceDescription;  // 0x48
};

} // namespace GameCore::GameHistoryManager::Reflection
