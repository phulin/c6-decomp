#include "AutoVariableString.hpp"
#include "GameCore/District/AppealYieldChange.hpp"
#include "au/GameCore/District/AppealYieldChange.cpp.h"

namespace GameCore::District {

// Linux XP2 RVA 0x291d450
AutoVariableString AppealYieldChange::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eYield=%i, m_iMinimumAppeal=%i, m_iYieldChange=%i",
        m_eYield, m_iRequiredAppeal, m_iYieldChange);
    return text;
}

} // namespace GameCore::District

// Linux XP2 RVA 0x2920b50
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::District::AppealYieldChange & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
