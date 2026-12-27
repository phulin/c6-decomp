#pragma once

#include "Libraries.hpp"

#include "GameCore/EraTypes.hpp"
#include "GameCore/MomentDataTypes.hpp"
#include "GameCore/MomentTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PlotCoord.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"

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
