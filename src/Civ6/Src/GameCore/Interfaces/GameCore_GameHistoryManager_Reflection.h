#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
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
