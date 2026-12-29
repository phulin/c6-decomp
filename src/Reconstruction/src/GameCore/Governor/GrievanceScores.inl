#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"

namespace GameCore::Governor::Detail {

inline __attribute__((always_inline)) void RemoveGrievances(GrievenceScoreModifierList& scores, int iDelta, int iTurns) {
    auto original = scores;
    scores.clear();
    for (const auto& entry : original) {
        if (entry.m_iScore != iDelta || entry.m_iTurns != iTurns)
            scores.push_back(entry);
    }
}

} // namespace GameCore::Governor::Detail
