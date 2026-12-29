#pragma once

#include <EASTL/utility.h>
#include <EASTL/vector.h>

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::GameHistoryManager::Reflection {

struct Moment1 {
    GameCore::MomentTypes m_eTypeHash;
    GameCore::PlayerTypes m_eActingPlayerID;
    GameCore::PlotCoord m_kActionPlot;
    int m_iTurn;
    GameCore::EraTypes m_eGameEra;
    int m_iID;
    int m_iEraScore;
    bool m_bHasEverBeenCommemorated;
    eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator> m_vExtraData;
    ::String::Basic m_kInstanceDescription;
    // XP2 declaration 0x275ec40
    bool operator==(const GameCore::GameHistoryManager::Reflection::Moment1 & rhs) const;
    // XP2 declaration 0x275e360
    bool operator!=(const GameCore::GameHistoryManager::Reflection::Moment1 & rhs) const;
};

} // namespace GameCore::GameHistoryManager::Reflection

namespace GameCore::GameHistoryManager::Reflection {

// Linux XP2 RVA 0x275ec40. The formatted description is excluded from the comparison.
inline bool Moment1::operator==(const Moment1& rhs) const {
    return m_iID == rhs.m_iID && m_iEraScore == rhs.m_iEraScore && m_eTypeHash == rhs.m_eTypeHash &&
           m_eActingPlayerID == rhs.m_eActingPlayerID && m_kActionPlot == rhs.m_kActionPlot &&
           m_iTurn == rhs.m_iTurn && m_eGameEra == rhs.m_eGameEra &&
           m_bHasEverBeenCommemorated == rhs.m_bHasEverBeenCommemorated && m_vExtraData == rhs.m_vExtraData;
}

} // namespace GameCore::GameHistoryManager::Reflection

#ifdef _MSC_VER
namespace GameCore::GameHistoryManager::Reflection {

inline bool Moment1::operator!=(const Moment1& rhs) const { return !(*this == rhs); }

} // namespace GameCore::GameHistoryManager::Reflection
#endif
