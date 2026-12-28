#pragma once
#include "GameCore/AI/CultureAi_GreatWorks.hpp"
namespace GameCore::AI {
inline void CultureAi_GreatWorks::ResetTurn() {
    m_doneOffTurn = false;
    m_requests.clear();
}
}
#include "AutoVariableString.hpp"
namespace GameCore::AI {
inline AutoVariableString CultureAi_GreatWorks::toString() const {
    AutoVariableString result;
    result.reserve(0x40);
    return result;
}
}
