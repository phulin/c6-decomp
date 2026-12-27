#include "AutoVariableString.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "au/GameCore/Player/PromiseData.cpp.h"

namespace GameCore::Player {



// Linux XP2 RVA 0x2ab8b40
AutoVariableString PromiseData::toString() const {
    AutoVariableString text;
    text.sprintf("m_TurnMade=%d, m_bPromiseSkipped=%d, m_bPromiseBroken=%d, m_bPromiseBrokenNotificationSent=%d, m_bPromiseReportRepeatOffense=%d, m_TurnBroken=%d",
        m_TurnMade, m_bPromiseSkipped, m_bPromiseBroken, m_bPromiseBrokenNotificationSent,
        m_bPromiseReportRepeatOffense, m_TurnBroken);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2ab1350
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::PromiseData & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
