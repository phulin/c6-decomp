#include "FixedPointT.inl"
#include "AutoVariable/ToString.inl"
#include "AutoVariableString.hpp"
#include "GameCore/AI/DiplomaticState.hpp"
#include "au/GameCore/AI/DiplomaticStateText.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x2095280
AutoVariableString DiplomaticState::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("From=%i, To=%i, State=%s, StateID=%i, Active=%i, Updating=%i, Bonus=%3.2f, AllowedActions=",
        m_owner, m_opponent, m_stateName.c_str(), m_stateIndex, m_isActive, m_isUpdating,
        m_diplomaticBonus.AsFloat());
    text << m_allowedActions;
    text << m_responseActions;
    text += " DesiredActions=";
    text << m_desiredActions;
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x2095230
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::DiplomaticState & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
