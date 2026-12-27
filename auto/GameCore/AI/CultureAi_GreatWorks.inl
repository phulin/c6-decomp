#pragma once
#include "GameCore/AI/CultureAi_GreatWorks.hpp"
namespace GameCore::AI {
inline void CultureAi_GreatWorks::ResetTurn() {
    m_doneOffTurn = false;
    m_requests.clear();
}
}
