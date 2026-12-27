#include "FixedPointT.inl"
#include "AutoVariable/ToString.inl"
#include "AutoVariableString.hpp"
#include "GameCore/AI/DiplomaticActionHandler.hpp"
#include "au/GameCore/AI/DiplomaticActionHandlerText.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x2084330
AutoVariableString DiplomaticActionHandler::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("Diplo Actions %i to %i, Init=%i, Alliance=%3.2f, War=%3.2f, War Penalty=%3.2f, Desired=",
        m_owner, m_opponent, m_isInitialized, m_allianceValue.AsFloat(), m_warValue.AsFloat(),
        m_warValuePenalties.AsFloat());
    text << m_desirability;
    text.append(", Cost=");
    text << m_cost;
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x20842e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::DiplomaticActionHandler & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
