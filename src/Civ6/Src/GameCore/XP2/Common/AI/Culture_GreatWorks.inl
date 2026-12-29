#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.h"
namespace GameCore::AI {
inline void CultureAi_GreatWorks::ResetTurn() {
    m_doneOffTurn = false;
    m_requests.clear();
}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
