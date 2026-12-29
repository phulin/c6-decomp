#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::AI {
inline AutoVariableString SiteEvaluationJob::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("Player %d, Region %d, %s good spot %d %d", m_playerId, m_regionId,
                 m_hasGoodSpot ? "Has" : "Does not have", m_settleSpot.x, m_settleSpot.y);
    return text;
}
}
namespace GameCore::AI {
inline void SiteEvaluationJob::Reset() {
    m_results.clear();
    m_scanSize = 0;
    m_regionId = static_cast<IDType>(-1);
    m_hasGoodSpot = false;
    m_completed = false;
}
}
namespace GameCore::AI {
inline void SiteEvaluationJob::ResetTurn() {
    m_hasGoodSpot = false;
    m_completed = false;
}
}
